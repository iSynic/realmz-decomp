#!/usr/bin/env python3
"""
Dual-mode Ghidra 12.2 MCP Server & CLI for Realmz 1.2.2 (68000:BE:32:Mac).

Connects to a persistent local Java GhidraScript daemon (RealmzGhidraBridge.java)
listening on 127.0.0.1:<port> (auto-started on first request).

Modes:
  1. MCP stdio server (default when invoked with no subcommand or `--mcp`):
       python tools/ghidra_mcp.py
  2. Direct CLI (sub-100ms queries once warm):
       python tools/ghidra_mcp.py ping
       python tools/ghidra_mcp.py list-functions --segment 5 --limit 20
       python tools/ghidra_mcp.py decompile 0x00152e96
       python tools/ghidra_mcp.py disassemble 0x00152e96
       python tools/ghidra_mcp.py xrefs 0x7fff2234
       python tools/ghidra_mcp.py rename 0x7fff2234 tempselection
       python tools/ghidra_mcp.py search-strings "Bywater"
       python tools/ghidra_mcp.py stop
"""

from __future__ import annotations

import argparse
import json
import os
import socket
import subprocess
import sys
import time
from pathlib import Path
from typing import Any

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_GHIDRA_DIR = Path(os.environ.get("GHIDRA_INSTALL_DIR", r"F:\Ghidra\ghidra_12.2_PUBLIC"))
DEFAULT_JAVA_HOME = os.environ.get(
    "JAVA_HOME", r"C:\Program Files\Eclipse Adoptium\jdk-25.0.5.10002-hotspot"
)
DEFAULT_PORT = int(os.environ.get("REALMZ_GHIDRA_PORT", "18422"))
PROJECT_DIR = REPO_ROOT / "build" / "ghidra_projects"
PROJECT_NAME = "Realmz122"
PROGRAM_NAME = "realmz_122.elf"
SCRIPT_DIR = REPO_ROOT / "tools" / "ghidra"
BRIDGE_LOG = REPO_ROOT / "build" / "_ghidra_bridge.log"


class GhidraBridgeClient:
    def __init__(self, port: int = DEFAULT_PORT) -> None:
        self.port = port
        self._req_id = 0

    def _raw_call(self, method: str, params: dict[str, Any] | None = None, timeout: float = 60.0) -> dict[str, Any]:
        self._req_id += 1
        payload = json.dumps({"id": self._req_id, "method": method, "params": params or {}}) + "\n"
        with socket.create_connection(("127.0.0.1", self.port), timeout=timeout) as sock:
            sock.settimeout(timeout)
            sock.sendall(payload.encode("utf-8"))
            chunks: list[bytes] = []
            while True:
                data = sock.recv(65536)
                if not data:
                    break
                chunks.append(data)
                if b"\n" in data:
                    break
        raw = b"".join(chunks).decode("utf-8", errors="replace").strip()
        if not raw:
            raise RuntimeError("Empty response from Ghidra bridge")
        resp = json.loads(raw.splitlines()[0])
        if "error" in resp:
            err = resp["error"]
            raise RuntimeError(f"Ghidra bridge error ({err.get('type', 'Error')}): {err.get('message')}")
        return resp["result"]

    def is_alive(self) -> bool:
        try:
            self._raw_call("ping", timeout=2.0)
            return True
        except Exception:
            return False

    def ensure_started(self, startup_timeout: float = 60.0) -> None:
        if self.is_alive():
            return

        headless = DEFAULT_GHIDRA_DIR / "support" / "analyzeHeadless.bat"
        if not headless.exists():
            raise FileNotFoundError(f"Ghidra analyzeHeadless.bat not found at {headless}")

        env = os.environ.copy()
        env["JAVA_HOME"] = DEFAULT_JAVA_HOME
        env["PATH"] = f"{DEFAULT_JAVA_HOME}\\bin;{env.get('PATH', '')}"

        BRIDGE_LOG.parent.mkdir(parents=True, exist_ok=True)
        log_fh = BRIDGE_LOG.open("wb")
        creationflags = 0
        if sys.platform == "win32":
            creationflags = subprocess.CREATE_NO_WINDOW | subprocess.CREATE_NEW_PROCESS_GROUP

        cmd = [
            str(headless),
            r"build\ghidra_projects",
            PROJECT_NAME,
            "-process",
            PROGRAM_NAME,
            "-noanalysis",
            "-scriptPath",
            r"tools\ghidra",
            "-postScript",
            "RealmzGhidraBridge.java",
            str(self.port),
        ]
        proc = subprocess.Popen(
            cmd,
            cwd=str(REPO_ROOT),
            env=env,
            stdin=subprocess.DEVNULL,
            stdout=log_fh,
            stderr=subprocess.STDOUT,
            creationflags=creationflags,
        )

        deadline = time.monotonic() + startup_timeout
        while time.monotonic() < deadline:
            if self.is_alive():
                log_fh.close()
                return
            if proc.poll() is not None:
                log_fh.close()
                tail = BRIDGE_LOG.read_text(encoding="utf-8", errors="replace")[-2000:]
                raise RuntimeError(
                    f"RealmzGhidraBridge exited early (code {proc.returncode}).\n"
                    f"Log tail ({BRIDGE_LOG}):\n{tail}"
                )
            time.sleep(0.3)

        log_fh.close()

        tail = ""
        if BRIDGE_LOG.exists():
            tail = BRIDGE_LOG.read_text(encoding="utf-8", errors="replace")[-1500:]
        raise RuntimeError(
            f"Timed out waiting for RealmzGhidraBridge on 127.0.0.1:{self.port}.\n"
            f"Log tail ({BRIDGE_LOG}):\n{tail}"
        )

    def call(self, method: str, params: dict[str, Any] | None = None, timeout: float = 60.0) -> dict[str, Any]:
        if method != "shutdown":
            self.ensure_started()
        return self._raw_call(method, params, timeout=timeout)


MCP_TOOLS: list[dict[str, Any]] = [
    {
        "name": "ghidra_ping",
        "description": "Check Realmz122 Ghidra 12.2 bridge status, language (68000:BE:32:Mac), function count, and memory blocks.",
        "inputSchema": {"type": "object", "properties": {}},
    },
    {
        "name": "ghidra_list_functions",
        "description": "List functions in Realmz 1.2.2, optionally filtered by CODE segment (e.g. '5' or '.code5') or name substring.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "segment": {"type": "string", "description": "CODE segment number or block name (e.g. '5', '.code5', 'CODE 5')"},
                "name_contains": {"type": "string", "description": "Case-insensitive substring filter on function name"},
                "offset": {"type": "integer", "default": 0},
                "limit": {"type": "integer", "default": 100},
            },
        },
    },
    {
        "name": "ghidra_decompile",
        "description": "Decompile a Realmz 1.2.2 function by hex address or symbol name, returning C pseudocode, callers, and callees.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "target": {"type": "string", "description": "Hex address (e.g. '0x00152e96') or function/symbol name"},
                "timeout": {"type": "integer", "default": 45},
            },
            "required": ["target"],
        },
    },
    {
        "name": "ghidra_disassemble",
        "description": "Disassemble a Realmz 1.2.2 function or address range, including annotated Classic Mac A-trap comments.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "target": {"type": "string", "description": "Hex address or function/symbol name"},
                "max_instructions": {"type": "integer", "default": 150},
                "raw": {"type": "boolean", "default": False, "description": "If true, disassemble starting at target even inside a function"},
            },
            "required": ["target"],
        },
    },
    {
        "name": "ghidra_xrefs",
        "description": "List cross-references to and/or from a Realmz 1.2.2 address or symbol (e.g. belowA5 globals at 0x7FFE/0x7FFFxxxx).",
        "inputSchema": {
            "type": "object",
            "properties": {
                "target": {"type": "string", "description": "Hex address or symbol name"},
                "direction": {"type": "string", "enum": ["to", "from", "both"], "default": "both"},
                "limit": {"type": "integer", "default": 100},
            },
            "required": ["target"],
        },
    },
    {
        "name": "ghidra_rename_symbol",
        "description": "Rename a function or belowA5 global label in Realmz122.gpr and save immediately to disk.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "target": {"type": "string", "description": "Hex address or existing symbol name"},
                "name": {"type": "string", "description": "New symbol/function name"},
                "comment": {"type": "string", "description": "Optional EOL comment to attach"},
            },
            "required": ["target", "name"],
        },
    },
    {
        "name": "ghidra_set_comment",
        "description": "Set an EOL, pre, post, or plate comment at an address in Realmz122.gpr and save.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "target": {"type": "string", "description": "Hex address or symbol name"},
                "comment": {"type": "string", "description": "Comment text"},
                "kind": {"type": "string", "enum": ["eol", "pre", "post", "plate"], "default": "eol"},
            },
            "required": ["target", "comment"],
        },
    },
    {
        "name": "ghidra_search_strings",
        "description": "Search strings in Realmz 1.2.2 (.globals DATA 0 and defined strings) by case-insensitive substring.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "query": {"type": "string", "default": ""},
                "limit": {"type": "integer", "default": 50},
            },
        },
    },
    {
        "name": "ghidra_read_bytes",
        "description": "Read raw bytes from Realmz 1.2.2 memory at a hex address or symbol.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "target": {"type": "string", "description": "Hex address or symbol name"},
                "length": {"type": "integer", "default": 64},
            },
            "required": ["target"],
        },
    },
]

TOOL_TO_METHOD = {
    "ghidra_ping": "ping",
    "ghidra_list_functions": "list_functions",
    "ghidra_decompile": "decompile",
    "ghidra_disassemble": "disassemble",
    "ghidra_xrefs": "xrefs",
    "ghidra_rename_symbol": "rename_symbol",
    "ghidra_batch_rename": "batch_rename",
    "ghidra_set_comment": "set_comment",
    "ghidra_search_strings": "search_strings",
    "ghidra_read_bytes": "read_bytes",
}


def run_mcp_stdio(port: int) -> int:
    client = GhidraBridgeClient(port=port)
    stdin_buf = sys.stdin.buffer
    stdout_buf = sys.stdout.buffer

    def send(obj: dict[str, Any]) -> None:
        line = (json.dumps(obj, ensure_ascii=False) + "\n").encode("utf-8")
        stdout_buf.write(line)
        stdout_buf.flush()

    while True:
        line = stdin_buf.readline()
        if not line:
            break
        text = line.decode("utf-8", errors="replace").strip()
        if not text:
            continue
        # Support optional Content-Length framing if a client sends it
        if text.lower().startswith("content-length:"):
            clen = int(text.split(":", 1)[1].strip())
            while True:
                hdr = stdin_buf.readline()
                if not hdr or hdr in (b"\r\n", b"\n"):
                    break
            body = stdin_buf.read(clen).decode("utf-8", errors="replace")
            req = json.loads(body)
        else:
            req = json.loads(text)

        req_id = req.get("id")
        method = req.get("method", "")
        params = req.get("params") or {}

        if method == "notifications/initialized":
            continue
        if method == "initialize":
            send({
                "jsonrpc": "2.0",
                "id": req_id,
                "result": {
                    "protocolVersion": "2024-11-05",
                    "capabilities": {"tools": {}},
                    "serverInfo": {"name": "realmz-ghidra", "version": "1.0.0"},
                },
            })
            continue
        if method == "ping":
            send({"jsonrpc": "2.0", "id": req_id, "result": {}})
            continue
        if method == "tools/list":
            send({"jsonrpc": "2.0", "id": req_id, "result": {"tools": MCP_TOOLS}})
            continue
        if method == "tools/call":
            tname = params.get("name", "")
            targs = params.get("arguments") or {}
            bridge_method = TOOL_TO_METHOD.get(tname)
            if not bridge_method:
                send({
                    "jsonrpc": "2.0",
                    "id": req_id,
                    "error": {"code": -32601, "message": f"Unknown tool: {tname}"},
                })
                continue
            try:
                res = client.call(bridge_method, targs)
                send({
                    "jsonrpc": "2.0",
                    "id": req_id,
                    "result": {
                        "content": [{"type": "text", "text": json.dumps(res, indent=2)}],
                        "isError": False,
                    },
                })
            except Exception as exc:
                send({
                    "jsonrpc": "2.0",
                    "id": req_id,
                    "result": {
                        "content": [{"type": "text", "text": f"Error: {exc}"}],
                        "isError": True,
                    },
                })
            continue

        if req_id is not None:
            send({
                "jsonrpc": "2.0",
                "id": req_id,
                "error": {"code": -32601, "message": f"Method not found: {method}"},
            })
    return 0


def run_cli(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Realmz 1.2.2 Ghidra 12.2 MCP Server & CLI")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT, help="Local bridge TCP port")
    parser.add_argument("--json", action="store_true", help="Print raw JSON output")
    parser.add_argument("--mcp", action="store_true", help="Run as stdio MCP server")
    sub = parser.add_subparsers(dest="cmd")

    sub.add_parser("ping", help="Check bridge status")
    sub.add_parser("stop", help="Shut down running Ghidra bridge cleanly")

    p_lf = sub.add_parser("list-functions", help="List functions")
    p_lf.add_argument("--segment", default="", help="Segment filter (e.g. 5 or .code5)")
    p_lf.add_argument("--name", default="", help="Name substring filter")
    p_lf.add_argument("--offset", type=int, default=0)
    p_lf.add_argument("--limit", type=int, default=50)

    p_dec = sub.add_parser("decompile", help="Decompile function")
    p_dec.add_argument("target", help="Hex address or function name")

    p_dis = sub.add_parser("disassemble", help="Disassemble function or address")
    p_dis.add_argument("target", help="Hex address or function name")
    p_dis.add_argument("--max", type=int, default=120)
    p_dis.add_argument("--raw", action="store_true")

    p_xr = sub.add_parser("xrefs", help="Show cross-references")
    p_xr.add_argument("target", help="Hex address or symbol name")
    p_xr.add_argument("--direction", choices=["to", "from", "both"], default="both")
    p_xr.add_argument("--limit", type=int, default=100)

    p_ren = sub.add_parser("rename", help="Rename function or global symbol")
    p_ren.add_argument("target", help="Hex address or existing name")
    p_ren.add_argument("name", help="New symbol name")
    p_ren.add_argument("--comment", help="Optional EOL comment")

    p_bren = sub.add_parser("batch-rename", help="Batch rename symbols from JSON file [{target, name, comment?}, ...]")
    p_bren.add_argument("json_file", type=Path, help="Path to JSON array of rename objects")

    p_com = sub.add_parser("comment", help="Set comment at address")
    p_com.add_argument("target", help="Hex address or symbol name")
    p_com.add_argument("comment", help="Comment text")
    p_com.add_argument("--kind", choices=["eol", "pre", "post", "plate"], default="eol")

    p_str = sub.add_parser("search-strings", help="Search strings in Realmz 1.2.2")
    p_str.add_argument("query", nargs="?", default="")
    p_str.add_argument("--limit", type=int, default=50)

    p_rb = sub.add_parser("read-bytes", help="Read memory bytes")
    p_rb.add_argument("target", help="Hex address or symbol name")
    p_rb.add_argument("--length", type=int, default=64)

    args = parser.parse_args(argv)
    if args.mcp or args.cmd is None:
        return run_mcp_stdio(args.port)

    client = GhidraBridgeClient(port=args.port)
    if args.cmd == "stop":
        if not client.is_alive():
            print("Bridge is not running.")
            return 0
        res = client.call("shutdown")
        print(json.dumps(res, indent=2) if args.json else "Ghidra bridge stopped.")
        return 0

    if args.cmd == "ping":
        res = client.call("ping")
    elif args.cmd == "list-functions":
        res = client.call("list_functions", {
            "segment": args.segment,
            "name_contains": args.name,
            "offset": args.offset,
            "limit": args.limit,
        })
    elif args.cmd == "decompile":
        res = client.call("decompile", {"target": args.target})
    elif args.cmd == "disassemble":
        res = client.call("disassemble", {
            "target": args.target,
            "max_instructions": args.max,
            "raw": args.raw,
        })
    elif args.cmd == "xrefs":
        res = client.call("xrefs", {
            "target": args.target,
            "direction": args.direction,
            "limit": args.limit,
        })
    elif args.cmd == "rename":
        params: dict[str, Any] = {"target": args.target, "name": args.name}
        if args.comment is not None:
            params["comment"] = args.comment
        res = client.call("rename_symbol", params)
    elif args.cmd == "batch-rename":
        items = json.loads(args.json_file.read_text(encoding="utf-8"))
        res = client.call("batch_rename", {"items": items})
    elif args.cmd == "comment":
        res = client.call("set_comment", {
            "target": args.target,
            "comment": args.comment,
            "kind": args.kind,
        })
    elif args.cmd == "search-strings":
        res = client.call("search_strings", {"query": args.query, "limit": args.limit})
    elif args.cmd == "read-bytes":
        res = client.call("read_bytes", {"target": args.target, "length": args.length})
    else:
        parser.print_help()
        return 1

    if args.json:
        print(json.dumps(res, indent=2))
        return 0

    if args.cmd == "decompile":
        print(f"=== {res['name']} @ {res['address']} ({res['segment']}, {res['size']}B) ===")
        print(res.get("c", ""))
    elif args.cmd == "disassemble":
        print(f"=== {res.get('function', res['target'])} @ {res['address']} ({res['count']} insns) ===")
        for ins in res["instructions"]:
            cmt = f"  ; {ins['comment']}" if "comment" in ins else ""
            print(f"  {ins['address']}: {ins['bytes']:<12s} {ins['text']}{cmt}")
    elif args.cmd == "list-functions":
        print(f"Functions ({res['returned']} / {res['total']}):")
        for f in res["functions"]:
            print(f"  {f['address']}  {f['segment']:<7s} {f['size']:5d}B  {f['name']}")
    elif args.cmd == "xrefs":
        print(f"Xrefs for {res['address']} ({res.get('symbol', '')}):")
        print(f"  Refs TO ({len(res['refs_to'])}):")
        for r in res["refs_to"]:
            print(f"    {r['from']} ({r.get('from_function','')} {r.get('from_segment','')}) [{r['type']}]")
        print(f"  Refs FROM ({len(res['refs_from'])}):")
        for r in res["refs_from"]:
            print(f"    {r['from']} -> {r['to']} ({r.get('to_symbol','')}) [{r['type']}]")
    elif args.cmd == "search-strings":
        print(f"Strings ({res['count']}):")
        for s in res["strings"]:
            print(f"  {s['address']} ({s.get('a5_offset','')}) {s['symbol']}: {s['text']!r}")
    else:
        print(json.dumps(res, indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(run_cli(sys.argv[1:]))
