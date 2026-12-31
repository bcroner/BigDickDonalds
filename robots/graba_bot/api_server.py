#!/usr/bin/env python3
"""
Zero-dependency HTTP REST + RFC 6455 WebSocket Kitchen API Server for bcroner/BigDickDonalds.
Exposes menus, SophiesBakeries equipment standard, macro/grocery BOMs, breaker schedules,
BriansDB (.bdb) archive generation/inspection, and live GrabABot dispatch.
"""

import argparse
import base64
import hashlib
import json
import os
import socketserver
import struct
import subprocess
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

from bridge import ADAPTERS, execute_plan_steps, load_bdb_archive

BDD_CLI = os.environ.get("BDD_CLI_PATH", "./build/bdd_cli")
BDB_DATA_DIR = os.environ.get("BDD_TELEMETRY_DIR", "/tmp")
WS_CLIENTS = set()
WS_LOCK = threading.Lock()


def run_bdd_cli(args: list[str]) -> str:
    return subprocess.check_output([BDD_CLI, *args], text=True, stderr=subprocess.STDOUT)


def broadcast_ws(payload: dict) -> None:
    raw = json.dumps(payload).encode("utf-8")
    length = len(raw)
    if length < 126:
        frame = struct.pack("!BB", 0x81, length) + raw
    elif length < 65536:
        frame = struct.pack("!BBH", 0x81, 126, length) + raw
    else:
        frame = struct.pack("!BBQ", 0x81, 127, length) + raw

    dead = []
    with WS_LOCK:
        for sock in WS_CLIENTS:
            try:
                sock.sendall(frame)
            except OSError:
                dead.append(sock)
        for sock in dead:
            WS_CLIENTS.discard(sock)


class ThreadedKitchenHTTPServer(ThreadingHTTPServer):
    allow_reuse_address = True
    daemon_threads = True


class KitchenAPIHandler(BaseHTTPRequestHandler):
    server_version = "BigDickDonalds-KitchenAPI/1.5.0"

    def log_message(self, fmt: str, *args) -> None:
        print(f"[KitchenAPI] {self.address_string()} - {fmt % args}")

    def _send_json(self, code: int, obj: dict | list) -> None:
        body = json.dumps(obj, indent=2).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.end_headers()
        self.wfile.write(body)

    def _send_html(self, code: int, html_bytes: bytes) -> None:
        self.send_response(code)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(html_bytes)))
        self.end_headers()
        self.wfile.write(html_bytes)

    def do_OPTIONS(self) -> None:
        self.send_response(204)
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.end_headers()

    def _handle_websocket(self) -> None:
        key = self.headers.get("Sec-WebSocket-Key", "")
        magic = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"
        accept = base64.b64encode(hashlib.sha1((key + magic).encode("utf-8")).digest()).decode("ascii")

        self.send_response(101, "Switching Protocols")
        self.send_header("Upgrade", "websocket")
        self.send_header("Connection", "Upgrade")
        self.send_header("Sec-WebSocket-Accept", accept)
        self.end_headers()

        sock = self.connection
        with WS_LOCK:
            WS_CLIENTS.add(sock)

        broadcast_ws({"event": "client_connected", "active_clients": len(WS_CLIENTS)})
        try:
            while True:
                hdr = sock.recv(2)
                if len(hdr) < 2:
                    break
                opcode = hdr[0] & 0x0F
                if opcode == 0x8:  # Close frame
                    break
                masked = (hdr[1] & 0x80) != 0
                length = hdr[1] & 0x7F
                if length == 126:
                    length = struct.unpack("!H", sock.recv(2))[0]
                elif length == 127:
                    length = struct.unpack("!Q", sock.recv(8))[0]
                mask = sock.recv(4) if masked else b"\x00\x00\x00\x00"
                data = bytearray(sock.recv(length))
                if masked:
                    for i in range(len(data)):
                        data[i] ^= mask[i % 4]
                if opcode == 0x1:
                    msg = json.loads(data.decode("utf-8"))
                    if msg.get("cmd") == "ping":
                        broadcast_ws({"event": "pong", "ts": time.time()})
        except (OSError, json.JSONDecodeError):
            pass
        finally:
            with WS_LOCK:
                WS_CLIENTS.discard(sock)

    def do_GET(self) -> None:
        if self.headers.get("Upgrade", "").lower() == "websocket":
            self._handle_websocket()
            return

        parsed = urlparse(self.path)
        qs = parse_qs(parsed.query)

        try:
            if parsed.path in ("/", "/index.html"):
                kiosk_path = os.path.join(os.path.dirname(__file__), "kiosk.html")
                with open(kiosk_path, "rb") as kf:
                    self._send_html(200, kf.read())
            elif parsed.path == "/health":
                self._send_json(200, {
                    "status": "ok",
                    "service": "BigDickDonalds & SophiesBakeries Kitchen API",
                    "version": "1.5.0",
                    "ws_clients": len(WS_CLIENTS),
                })
            elif parsed.path == "/api/menu":
                filters = []
                for key in ("chain", "category", "search"):
                    if qs.get(key):
                        filters += [f"--{key}", qs[key][0]]
                raw = run_bdd_cli(["--menu", *filters])
                lines = [line.strip() for line in raw.splitlines() if line.strip().startswith("[")]
                items = json.loads(run_bdd_cli(["--menu", *filters, "--json"]))
                self._send_json(200, {"count": len(items), "items": items, "catalog": lines})
            elif parsed.path == "/api/chains":
                self._send_json(200, json.loads(run_bdd_cli(["--chains", "--json"])))
            elif parsed.path.startswith("/api/item/"):
                item_id = parsed.path.split("/api/item/", 1)[1]
                self._send_json(200, json.loads(run_bdd_cli(["--info", item_id, "--json"])))
            elif parsed.path == "/api/standard":
                self._send_json(200, json.loads(run_bdd_cli(["--standard", "--json"])))
            elif parsed.path.startswith("/api/plan/"):
                item_id = parsed.path.split("/api/plan/", 1)[1]
                proto = qs.get("protocol", ["udp"])[0]
                self._send_json(200, json.loads(run_bdd_cli(["--plan", item_id, "--protocol", proto])))
            elif parsed.path == "/api/bdb/list":
                files = sorted(f for f in os.listdir(BDB_DATA_DIR) if f.endswith(".bdb"))
                self._send_json(200, {"directory": BDB_DATA_DIR, "archives": files})
            elif parsed.path == "/api/bdb/inspect":
                fname = os.path.basename(qs.get("file", [""])[0])
                full_path = os.path.join(BDB_DATA_DIR, fname)
                archive = load_bdb_archive(full_path)
                self._send_json(200, {"file": full_path, "archive": archive})
            else:
                self._send_json(404, {"error": f"Unknown endpoint: {parsed.path}"})
        except subprocess.CalledProcessError as exc:
            self._send_json(400, {"error": (exc.output or str(exc)).strip()})
        except Exception as exc:
            self._send_json(400, {"error": str(exc)})

    def do_POST(self) -> None:
        parsed = urlparse(self.path)
        content_len = int(self.headers.get("Content-Length", "0"))
        body = json.loads(self.rfile.read(content_len).decode("utf-8")) if content_len > 0 else {}

        try:
            if parsed.path == "/api/bom":
                tokens = [f"{line['item_id']}:{int(line.get('quantity', 1))}" for line in body.get("order", [])]
                self._send_json(200, json.loads(run_bdd_cli(["--bom", *tokens, "--json"])))

            elif parsed.path == "/api/schedule":
                tokens = [f"{line['item_id']}:{int(line.get('quantity', 1))}" for line in body.get("order", [])]
                max_w = str(float(body.get("max_watts", 7200.0)))
                self._send_json(200, json.loads(run_bdd_cli(["--schedule", *tokens, "--max-watts", max_w, "--json"])))

            elif parsed.path == "/api/bdb/export":
                fname = os.path.basename(body.get("filename", f"batch_{int(time.time())}.bdb"))
                out_path = os.path.join(BDB_DATA_DIR, fname)
                tokens = [f"{line['item_id']}:{int(line.get('quantity', 1))}" for line in body.get("order", [])]
                max_w = str(float(body.get("max_watts", 7200.0)))
                proto = body.get("protocol", "udp")
                summary = run_bdd_cli(["--export-bdb", out_path, *tokens, "--max-watts", max_w, "--protocol", proto])
                broadcast_ws({"event": "bdb_exported", "file": out_path})
                self._send_json(200, {"file": out_path, "summary": summary})

            elif parsed.path == "/api/dispatch":
                item_id = body.get("item_id", "double_quarter_smash")
                proto = body.get("protocol", "udp")
                realtime = bool(body.get("realtime", False))
                speed = float(body.get("speed", 15.0))
                plan = json.loads(run_bdd_cli(["--plan", item_id, "--protocol", proto]))
                adapter = ADAPTERS[proto]()

                def _worker() -> None:
                    broadcast_ws({"event": "dispatch_started", "recipe_id": item_id, "protocol": proto})
                    execute_plan_steps(adapter, plan, proto, realtime, speed)
                    broadcast_ws({"event": "dispatch_completed", "recipe_id": item_id})

                threading.Thread(target=_worker, daemon=True).start()
                self._send_json(202, {"status": "dispatched", "recipe_id": item_id, "protocol": proto})
            else:
                self._send_json(404, {"error": f"Unknown endpoint: {parsed.path}"})
        except subprocess.CalledProcessError as exc:
            self._send_json(400, {"error": (exc.output or str(exc)).strip()})
        except Exception as exc:
            self._send_json(400, {"error": str(exc)})


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="BigDickDonalds & SophiesBakeries HTTP/WebSocket API Server")
    parser.add_argument("--host", default="0.0.0.0")
    parser.add_argument("--port", type=int, default=8080)
    args = parser.parse_args()

    with ThreadedKitchenHTTPServer((args.host, args.port), KitchenAPIHandler) as httpd:
        print(f"[KitchenAPI] Listening on http://{args.host}:{args.port} (REST + WebSocket)")
        httpd.serve_forever()
