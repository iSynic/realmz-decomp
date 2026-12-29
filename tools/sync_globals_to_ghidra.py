#!/usr/bin/env python3
"""Sync all globals in docs/globals_map.json into Realmz122.gpr in one batch RPC."""
from __future__ import annotations

import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ghidra_mcp


def main() -> int:
    data = json.loads(Path("docs/globals_map.json").read_text(encoding="utf-8"))
    items = [
        {
            "target": g["address"],
            "name": g["name"],
            "comment": f"{g['c_type']} ({g['size']}B, A5{g['a5_offset']})",
        }
        for g in data["globals"]
    ]
    client = ghidra_mcp.GhidraBridgeClient()
    res = client.call("batch_rename", {"items": items})
    print(f"Synced {res['renamed']} globals to Realmz122.gpr (errors={res['errors_count']}).")
    return 0 if res["errors_count"] == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
