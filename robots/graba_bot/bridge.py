#!/usr/bin/env python3
"""
Unified multi-transport execution & .bdb archive replay bridge for bcroner/GrabABot.
Supports: udp, ros2, grpc, websockets, serial_can + --realtime + --replay-bdb <file.bdb>
"""

import argparse
import json
import socket
import struct
import subprocess
import time
import zlib
from abc import ABC, abstractmethod

BDB_MAGIC = b"BDB\x01BDD\x00"
REC_BATCH_METADATA = 0x0001
REC_GRABABOT_PLAN = 0x0002
REC_NUTRITIONAL_BOM = 0x0003
REC_POWER_SCHEDULE = 0x0004
REC_EQUIPMENT_STD = 0x0005

class TransportAdapter(ABC):
    @abstractmethod
    def send_step(self, recipe_id: str, step: dict) -> str:
        pass

class UDPKernelAdapter(TransportAdapter):
    def __init__(self, host: str = "127.0.0.1", port: int = 5570):
        self.addr = (host, port)
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    def send_step(self, recipe_id: str, step: dict) -> str:
        header = struct.pack(
            "<4sHffff",
            b"BDD1",
            int(step["seq"]),
            float(step["temp_c"]),
            float(step["force_n"]),
            float(step["rpm_or_bar"]),
            float(step["duration_sec"]),
        )
        meta = json.dumps({"recipe": recipe_id, "tool": step["tool"], "action": step["action"]}).encode()
        self.sock.sendto(header + meta, self.addr)
        return f"UDP->{self.addr[0]}:{self.addr[1]} ({len(header) + len(meta)}B)"

class ROS2Adapter(TransportAdapter):
    def __init__(self, topic: str = "/grababot/culinary/trajectory"):
        self.topic = topic

    def send_step(self, recipe_id: str, step: dict) -> str:
        msg = {
            "header": {"frame_id": "kitchen_base_link"},
            "recipe_id": recipe_id,
            "joint_tool": step["tool"],
            "command": step["action"],
            "setpoints": {
                "temp_c": step["temp_c"],
                "force_n": step["force_n"],
                "rpm_or_bar": step["rpm_or_bar"],
                "duration_sec": step["duration_sec"],
            },
        }
        return f"ROS2[{self.topic}] <- {json.dumps(msg)}"

class GRPCAdapter(TransportAdapter):
    def __init__(self, target: str = "localhost:50051"):
        self.target = target

    def send_step(self, recipe_id: str, step: dict) -> str:
        rpc_call = f"GrabABotKitchen/ExecuteActuatorStep(recipe='{recipe_id}', seq={step['seq']}, tool='{step['tool']}')"
        return f"gRPC[{self.target}] -> {rpc_call}"

class WebSocketsAdapter(TransportAdapter):
    def __init__(self, uri: str = "ws://localhost:8765/grababot"):
        self.uri = uri

    def send_step(self, recipe_id: str, step: dict) -> str:
        frame = {"jsonrpc": "2.0", "method": "actuator.step", "params": {"recipe_id": recipe_id, **step}}
        return f"WS[{self.uri}] >> {json.dumps(frame)}"

class SerialCANAdapter(TransportAdapter):
    def __init__(self, device: str = "/dev/tty.usbmodem_grababot", can_id: int = 0x18BDD001):
        self.device = device
        self.can_id = can_id

    def send_step(self, recipe_id: str, step: dict) -> str:
        temp_dc = max(-32768, min(32767, int(round(step["temp_c"] * 10))))
        force_dn = max(0, min(65535, int(round(step["force_n"] * 10))))
        rpm_int = max(0, min(65535, int(round(step["rpm_or_bar"]))))
        can_payload = struct.pack("<BhHHB", int(step["seq"]) & 0xFF, temp_dc, force_dn, rpm_int, 0x01)
        return f"CAN[{self.device} ID=0x{self.can_id:08X}] DATA={can_payload.hex().upper()}"

ADAPTERS = {
    "udp": UDPKernelAdapter,
    "ros2": ROS2Adapter,
    "grpc": GRPCAdapter,
    "websockets": WebSocketsAdapter,
    "serial_can": SerialCANAdapter,
}

def load_bdb_archive(bdb_path: str) -> dict:
    with open(bdb_path, "rb") as f:
        raw = f.read()

    if len(raw) < 32:
        raise ValueError(f"Truncated .bdb header in {bdb_path}")

    magic, version, rec_count, created_epoch, payload_crc, _ = struct.unpack("<8sIIQII", raw[:32])
    if magic != BDB_MAGIC:
        raise ValueError(f"Invalid .bdb magic bytes in {bdb_path}")

    body = raw[32:]
    actual_crc = zlib.crc32(body) & 0xFFFFFFFF
    if actual_crc != payload_crc:
        raise ValueError(f"Archive CRC32 mismatch: expected 0x{payload_crc:08X}, got 0x{actual_crc:08X}")

    parsed = {"version": version, "created_epoch": created_epoch, "plans": {}, "metadata": None, "bom": None, "schedule": None}
    offset = 0
    for idx in range(rec_count):
        if offset + 12 > len(body):
            raise ValueError(f"Truncated record header at index {idx}")
        rec_type, _flags, payload_bytes, rec_crc = struct.unpack("<HHII", body[offset:offset + 12])
        offset += 12

        payload = body[offset:offset + payload_bytes]
        offset += payload_bytes
        if (zlib.crc32(payload) & 0xFFFFFFFF) != rec_crc:
            raise ValueError(f"Record #{idx + 1} CRC32 verification failed")

        doc = json.loads(payload.decode("utf-8"))
        if rec_type == REC_BATCH_METADATA:
            parsed["metadata"] = doc
        elif rec_type == REC_GRABABOT_PLAN:
            parsed["plans"][doc["recipe_id"]] = doc
        elif rec_type == REC_NUTRITIONAL_BOM:
            parsed["bom"] = doc
        elif rec_type == REC_POWER_SCHEDULE:
            parsed["schedule"] = doc

    return parsed

def execute_plan_steps(adapter: TransportAdapter, plan: dict, protocol: str, realtime: bool, speed: float, batch_label: str = "") -> None:
    mode_label = f"REALTIME ({speed}x)" if realtime else "BURST"
    tag = f" [{batch_label}]" if batch_label else ""
    print(f"[GrabABot] Dispatching '{plan['recipe_id']}'{tag} via {protocol.upper()} [{mode_label}]")

    for step in plan["trajectory_steps"]:
        ack = adapter.send_step(plan["recipe_id"], step)
        dur = float(step["duration_sec"])
        wait_sec = (dur / max(speed, 0.01)) if realtime else 0.0
        print(f"  [{step['seq']}] {ack} | hold={dur:.1f}s (sim_wait={wait_sec:.2f}s)")
        if realtime and wait_sec > 0.0:
            time.sleep(wait_sec)

def dispatch_plan(item_id: str, protocol: str = "udp", realtime: bool = False, speed: float = 1.0, binary_path: str = "./build/bdd_cli") -> dict:
    raw = subprocess.check_output([binary_path, "--plan", item_id, "--protocol", protocol], text=True)
    plan = json.loads(raw)
    adapter = ADAPTERS[protocol]()
    execute_plan_steps(adapter, plan, protocol, realtime, speed)
    print(f"[GrabABot] Completed '{plan['recipe_id']}'.")
    return plan

def replay_bdb(bdb_path: str, protocol: str = "udp", realtime: bool = False, speed: float = 1.0) -> dict:
    archive = load_bdb_archive(bdb_path)
    adapter = ADAPTERS[protocol]()
    order_lines = (archive["metadata"] or {}).get("order", [])
    if not order_lines:
        order_lines = [{"item_id": rid, "quantity": 1} for rid in archive["plans"]]

    if archive["bom"]:
        summary = archive["bom"]["batch_summary"]
        print(f"[BriansDB] Verified '{bdb_path}' | Total Cost: ${summary['total_cost_usd']:.2f} | Energy: {summary['total_kcal']:.0f} kcal")
    if archive["schedule"]:
        sched = archive["schedule"]["telemetry_summary"]
        print(f"[PowerGuard] Peak Draw: {sched['peak_total_watts']:.0f} W | Makespan: {sched['makespan_sec']:.0f} s | Deferrals: {sched['load_shed_deferrals']}")

    for line in order_lines:
        rid = line["item_id"]
        qty = int(line.get("quantity", 1))
        plan = archive["plans"].get(rid)
        if not plan:
            raise KeyError(f"Recipe '{rid}' missing from .bdb archive")
        for b in range(1, qty + 1):
            execute_plan_steps(adapter, plan, protocol, realtime, speed, batch_label=f"Batch {b}/{qty}")

    print(f"[GrabABot] Finished replaying .bdb archive '{bdb_path}'.")
    return archive

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="BigDickDonalds -> GrabABot Multi-Transport & .bdb Replay Bridge")
    parser.add_argument("item_id", nargs="?", default="double_quarter_smash")
    parser.add_argument("--protocol", choices=list(ADAPTERS.keys()), default="udp")
    parser.add_argument("--realtime", action="store_true", help="Pace execution by each step's duration_sec")
    parser.add_argument("--speed", type=float, default=1.0, help="Time-scale multiplier when --realtime is set")
    parser.add_argument("--replay-bdb", metavar="FILE", help="Replay persisted .bdb batch archive instead of querying bdd_cli")
    args = parser.parse_args()

    if args.replay_bdb:
        replay_bdb(args.replay_bdb, args.protocol, args.realtime, args.speed)
    else:
        dispatch_plan(args.item_id, args.protocol, args.realtime, args.speed)
