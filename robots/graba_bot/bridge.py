#!/usr/bin/env python3
"""
Unified multi-transport execution bridge for bcroner/GrabABot.
Supports: udp, ros2, grpc, websockets, serial_can + paced --realtime playback.
"""

import argparse
import json
import socket
import struct
import subprocess
import time
from abc import ABC, abstractmethod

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

def dispatch_plan(
    item_id: str,
    protocol: str = "udp",
    realtime: bool = False,
    speed: float = 1.0,
    binary_path: str = "./build/bdd_cli",
) -> dict:
    raw = subprocess.check_output([binary_path, "--plan", item_id, "--protocol", protocol], text=True)
    plan = json.loads(raw)
    adapter = ADAPTERS[protocol]()
    mode_label = f"REALTIME ({speed}x)" if realtime else "BURST"
    print(f"[GrabABot] Dispatching '{plan['recipe_id']}' via {protocol.upper()} [{mode_label}]")

    for step in plan["trajectory_steps"]:
        ack = adapter.send_step(plan["recipe_id"], step)
        dur = float(step["duration_sec"])
        wait_sec = (dur / max(speed, 0.01)) if realtime else 0.0
        print(f"  [{step['seq']}] {ack} | hold={dur:.1f}s (sim_wait={wait_sec:.2f}s)")
        if realtime and wait_sec > 0.0:
            time.sleep(wait_sec)

    print(f"[GrabABot] Completed '{plan['recipe_id']}'.")
    return plan

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="BigDickDonalds -> GrabABot Multi-Transport Bridge")
    parser.add_argument("item_id", nargs="?", default="double_quarter_smash")
    parser.add_argument("--protocol", choices=list(ADAPTERS.keys()), default="udp")
    parser.add_argument("--realtime", action="store_true", help="Pace execution by each step's duration_sec")
    parser.add_argument("--speed", type=float, default=1.0, help="Time-scale multiplier when --realtime is set (e.g. 10.0 = 10x faster)")
    args = parser.parse_args()
    dispatch_plan(args.item_id, args.protocol, args.realtime, args.speed)
