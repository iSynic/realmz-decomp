#!/usr/bin/env python3
"""
Initialize and render Realmz 1.2.2 decompilation progress ledgers:
  - docs/match_progress.json
  - docs/match_progress.md

Usage:
  python tools/update_progress.py --init     # Pull all game CODE segment functions from Ghidra bridge & seed known matches
  python tools/update_progress.py            # Re-render docs/match_progress.md from docs/match_progress.json
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ghidra_mcp

PROGRESS_JSON = Path("docs/match_progress.json")
PROGRESS_MD = Path("docs/match_progress.md")
MANIFEST_JSON = Path("extracted/manifest.json")

GAME_SEGMENTS = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 15]

SEEDED_MATCHES = {
    "0xa0045b04": {"name": "delay", "status": "matched_100", "source": "src/canary_match.c", "notes": "44/44 non-CREL bytes (100.00%)"},
    "0xa0052e96": {"name": "getselection", "status": "matched_100", "source": "src/canary_match.c", "notes": "24/24 non-CREL bytes (100.00%)"},
    "0xa006170c": {"name": "loaditem", "status": "matched_100", "source": "src/code06_segment.c", "notes": "88/88 non-CREL/JT bytes (100.00%)"},
    "0xa0061784": {"name": "loadland", "status": "matched_100", "source": "src/code06_segment.c", "notes": "154/154 non-CREL/JT bytes (100.00%)"},
    "0xa0061858": {"name": "loadpixmap", "status": "matched_100", "source": "src/code06_segment.c", "notes": "Part of 938B contiguous 100.00% block"},
    "0xa0061972": {"name": "loadspell2", "status": "matched_100", "source": "src/code06_segment.c", "notes": "142/142 non-CREL/JT bytes (100.00%)"},
    "0xa0061a3c": {"name": "loadspell", "status": "matched_100", "source": "src/code06_segment.c", "notes": "94/94 non-CREL/JT bytes (100.00%)"},
    "0xa00914a6": {"name": "Rand", "status": "matched_100", "source": "src/canary_match.c", "notes": "56/56 exact bytes (100.00%)"},
}


def init_progress() -> dict:
    manifest = json.loads(MANIFEST_JSON.read_text(encoding="utf-8"))
    seg_meta = {s["id"]: s for s in manifest["segments"]}
    client = ghidra_mcp.GhidraBridgeClient()

    segments_out = []
    for seg_id in GAME_SEGMENTS:
        meta = seg_meta[seg_id]
        res = client.call("list_functions", {"segment": str(seg_id), "limit": 500})
        funcs = []
        for f in res["functions"]:
            addr = f["address"].lower()
            seed = SEEDED_MATCHES.get(addr)
            funcs.append({
                "address": addr,
                "offset": f"0x{int(addr, 16) - meta['vaddr']:04X}",
                "size": f["size"],
                "name": seed["name"] if seed else f["name"],
                "status": seed["status"] if seed else "unmatched",
                "source": seed["source"] if seed else "",
                "notes": seed["notes"] if seed else "",
            })
        segments_out.append({
            "segment": seg_id,
            "vaddr": f"0x{meta['vaddr']:08X}",
            "size": meta["size"],
            "crel_count": meta["crel_count"],
            "functions": funcs,
        })

    data = {
        "runtime_verified": {
            "CODE_01": {"size": 1214, "body_matched": 1198, "status": "matched_100"},
            "CODE_13": {"size": 334, "library": "THINK C 5.0.1 MacTraps.rsrc", "status": "library_exact"},
            "CODE_16": {"size": 25206, "library": "THINK C 5.0.1 ANSI.rsrc", "status": "library_exact"},
        },
        "segments": segments_out,
    }
    PROGRESS_JSON.parent.mkdir(parents=True, exist_ok=True)
    PROGRESS_JSON.write_text(json.dumps(data, indent=2), encoding="utf-8")
    return data


def render_markdown(data: dict) -> str:
    lines = [
        "# Realmz 1.2.2 Byte-Match Progress Ledger",
        "",
        "Generated from [match_progress.json](match_progress.json). Globals tracked in [globals_map.json](globals_map.json).",
        "",
        "## Runtime Segments (THINK C 5.0.1)",
        "- `CODE 01` (`1,214` B): **100.00% matched** (`1,198 / 1,198` B loader body)",
        "- `CODE 13` (`334` B): THINK C 5.0.1 `MacTraps.rsrc` library",
        "- `CODE 16` (`25,206` B): THINK C 5.0.1 `ANSI.rsrc` library",
        "",
        "## Game Segments Summary",
        "",
        "| Segment | Size (B) | Functions | Matched (100%) | Matched Bytes | % Matched |",
        "|---:|---:|---:|---:|---:|---:|",
    ]
    tot_size = tot_funcs = tot_mfuncs = tot_mbytes = 0
    for seg in data["segments"]:
        funcs = seg["functions"]
        mfuncs = [f for f in funcs if f["status"] == "matched_100"]
        mbytes = sum(f["size"] for f in mfuncs)
        pct = (mbytes / seg["size"] * 100.0) if seg["size"] else 0.0
        tot_size += seg["size"]
        tot_funcs += len(funcs)
        tot_mfuncs += len(mfuncs)
        tot_mbytes += mbytes
        lines.append(
            f"| `CODE {seg['segment']:02d}` | {seg['size']:,} | {len(funcs)} | {len(mfuncs)} | {mbytes:,} | {pct:.2f}% |"
        )
    tot_pct = (tot_mbytes / tot_size * 100.0) if tot_size else 0.0
    lines.append(
        f"| **Total** | **{tot_size:,}** | **{tot_funcs}** | **{tot_mfuncs}** | **{tot_mbytes:,}** | **{tot_pct:.2f}%** |"
    )

    lines.append("")
    lines.append("## Active Priority Segments")
    for seg in data["segments"]:
        if seg["segment"] in (6, 11, 9) or any(f["status"] != "unmatched" for f in seg["functions"]):
            lines.append("")
            lines.append(f"### CODE {seg['segment']:02d} (`{seg['vaddr']}`, {seg['size']:,} B)")
            lines.append("")
            lines.append("| Offset | Size | Name | Status | Source | Notes |")
            lines.append("|---|---:|---|---|---|---|")
            for f in seg["functions"]:
                lines.append(
                    f"| `{f['offset']}` | {f['size']} | `{f['name']}` | `{f['status']}` | `{f['source']}` | {f['notes']} |"
                )

    md = "\n".join(lines) + "\n"
    PROGRESS_MD.write_text(md, encoding="utf-8")
    return md


def main() -> int:
    parser = argparse.ArgumentParser(description="Initialize or re-render Realmz 1.2.2 match progress ledgers")
    parser.add_argument("--init", action="store_true", help="Initialize docs/match_progress.json from Ghidra bridge")
    args = parser.parse_args()

    if args.init or not PROGRESS_JSON.exists():
        data = init_progress()
    else:
        data = json.loads(PROGRESS_JSON.read_text(encoding="utf-8"))
    render_markdown(data)
    tot_funcs = sum(len(s["functions"]) for s in data["segments"])
    matched = sum(1 for s in data["segments"] for f in s["functions"] if f["status"] == "matched_100")
    print(f"Updated {PROGRESS_JSON} & {PROGRESS_MD}: {matched} / {tot_funcs} game functions matched (100%).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
