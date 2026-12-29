#!/usr/bin/env python3
"""
Map Realmz 1.2.2 CODE segments (CODE 2..15) and functions to the untouched
Classic C reference tree (Ref/realmz-orig-47b4d099/src/realmz_orig/*.c) using
CREL-relocated DATA 0 string xrefs and jump-table entries.
"""

from __future__ import annotations

import json
import struct
from collections import defaultdict
from pathlib import Path


def build_source_string_index(src_dir: Path) -> dict[str, list[str]]:
    """Index literal substrings appearing in each .c/.h file."""
    file_texts: dict[str, str] = {}
    for p in sorted(src_dir.glob("*.c")) + sorted(src_dir.glob("*.h")):
        try:
            file_texts[p.name] = p.read_text(encoding="mac_roman", errors="ignore")
        except Exception:
            file_texts[p.name] = p.read_text(encoding="latin-1", errors="ignore")
    return file_texts


def map_segments(extracted_dir: Path, ref_src_dir: Path, out_dir: Path) -> dict:
    manifest = json.loads((extracted_dir / "manifest.json").read_text(encoding="utf-8"))
    a5_base = manifest["a5_base"]
    below_a5 = manifest["below_a5_size"]

    # Map virtual address -> string info (exact and +1 for Pascal length byte)
    addr_to_str: dict[int, dict] = {}
    for s in manifest["strings"]:
        vaddr = s["vaddr"]
        addr_to_str[vaddr] = s
        if s["kind"] == "pascal":
            addr_to_str[vaddr + 1] = s

    file_texts = build_source_string_index(ref_src_dir)
    jt_by_seg: dict[int, list[dict]] = defaultdict(list)
    for jt in manifest["jump_table"]:
        jt_by_seg[jt["seg_id"]].append(jt)

    seg_reports = []
    for seg in manifest["segments"]:
        rid = seg["id"]
        reloc_code = (extracted_dir / "relocated" / f"CODE_{rid:02d}.reloc.bin").read_bytes()
        crel_path = extracted_dir / "data" / f"CREL_{rid:02d}.bin"

        referenced_strings = []
        seen_strs = set()
        file_hits: dict[str, list[str]] = defaultdict(list)

        if crel_path.exists():
            crel = crel_path.read_bytes()
            for pos in range(0, len(crel), 2):
                raw_w = struct.unpack_from(">h", crel, pos)[0]
                off = raw_w & ~1
                target_vaddr = struct.unpack_from(">I", reloc_code, off)[0]
                if target_vaddr in addr_to_str:
                    s = addr_to_str[target_vaddr]
                    key = (s["vaddr"], s["text"])
                    if key not in seen_strs:
                        seen_strs.add(key)
                        txt = s["text"]
                        # Match against source files (use >= 6 char strings to avoid noise)
                        matched_files = []
                        if len(txt) >= 6:
                            needle = txt[:40]
                            for fname, ftxt in file_texts.items():
                                if needle in ftxt:
                                    matched_files.append(fname)
                                    file_hits[fname].append(txt[:50])
                        referenced_strings.append({
                            "code_offset": f"0x{off:04X}",
                            "vaddr": f"0x{target_vaddr:08X}",
                            "kind": s["kind"],
                            "text": txt,
                            "matched_files": matched_files,
                        })

        ranked_files = sorted(
            ((fname, len(hits), hits[:4]) for fname, hits in file_hits.items()),
            key=lambda x: (-x[1], x[0]),
        )
        seg_reports.append({
            "segment_id": rid,
            "vaddr": f"0x{seg['vaddr']:08X}",
            "size": seg["size"],
            "crel_count": seg["crel_count"],
            "jump_table_entries": len(jt_by_seg.get(rid, [])),
            "string_refs_count": len(referenced_strings),
            "candidate_source_files": [
                {"file": fn, "string_matches": cnt, "sample_strings": smp}
                for fn, cnt, smp in ranked_files
            ],
            "string_refs": referenced_strings,
        })

    out_dir.mkdir(parents=True, exist_ok=True)
    result = {
        "reference_source": str(ref_src_dir),
        "segments": seg_reports,
    }
    (out_dir / "function_map.json").write_text(json.dumps(result, indent=2), encoding="utf-8")

    # Also render concise Markdown overview
    lines = [
        "# Realmz 1.2.2 Segment-to-Source Mapping",
        "",
        f"Generated from `extracted/manifest.json` against `{ref_src_dir}`.",
        "",
        "| Segment | Base VAddr | Size | CREL | JT Entries | String Refs | Top Candidate Source Files |",
        "|---:|---|---:|---:|---:|---:|---|",
    ]
    for s in seg_reports:
        top_files = ", ".join(
            f"`{c['file']}` ({c['string_matches']})" for c in s["candidate_source_files"][:6]
        ) or "_(no string matches — runtime/helper/pure logic)_"
        lines.append(
            f"| `CODE {s['segment_id']}` | `{s['vaddr']}` | {s['size']:,} | {s['crel_count']} | "
            f"{s['jump_table_entries']} | {s['string_refs_count']} | {top_files} |"
        )
    lines.append("")
    for s in seg_reports:
        if not s["candidate_source_files"]:
            continue
        lines.append(f"## CODE {s['segment_id']} (`{s['vaddr']}`, {s['size']:,} bytes)")
        for c in s["candidate_source_files"][:12]:
            samples = "; ".join(f"`{t}`" for t in c["sample_strings"][:3])
            lines.append(f"- **{c['file']}** ({c['string_matches']} string hits): {samples}")
        lines.append("")

    (out_dir / "function_map.md").write_text("\n".join(lines), encoding="utf-8")
    return result


def main() -> None:
    ref_dir = Path("Ref/realmz-orig-47b4d099/src/realmz_orig")
    if not ref_dir.exists():
        ref_dir = Path("Ref/realmz-main/src/realmz_orig")
    res = map_segments(Path("extracted"), ref_dir, Path("docs"))
    for s in res["segments"]:
        top = ", ".join(f"{c['file']}({c['string_matches']})" for c in s["candidate_source_files"][:4])
        print(f"CODE {s['segment_id']:2d} ({s['size']:6d} B, {s['jump_table_entries']:3d} JT, {s['string_refs_count']:2d} strs): {top}")


if __name__ == "__main__":
    main()
