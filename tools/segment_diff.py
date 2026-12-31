#!/usr/bin/env python3
"""
Byte-perfect segment & function diff harness for Realmz 1.2.2 decompilation.

Compares a rebuilt 68k CODE segment against extracted/code/CODE_<NN>.bin,
reporting exact byte match percentage, per-function match status, and
side-by-side Capstone 68k disassembly diffs for mismatches.
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

import capstone


def load_crel_mask(crel_path: Path | None, code_len: int) -> set[int]:
    """Return set of byte offsets covered by 4-byte CREL relocations."""
    masked: set[int] = set()
    if not crel_path or not crel_path.exists():
        return masked
    crel = crel_path.read_bytes()
    for pos in range(0, len(crel), 2):
        off = struct.unpack_from(">H", crel, pos)[0] & ~1
        for k in range(4):
            if 0 <= off + k < code_len:
                masked.add(off + k)
    return masked


def load_jt_mask(code: bytes) -> set[int]:
    """Return byte offsets of 2-byte displacements in cross-segment `jsr d16(a5)` (4ead xxxx) calls."""
    masked: set[int] = set()
    md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_M68K_020)
    off = 0
    end = len(code)
    while off + 2 <= end:
        w = struct.unpack_from(">H", code, off)[0]
        if (w & 0xF000) == 0xA000:
            off += 2
            continue
        insns = list(md.disasm(code[off : min(end, off + 16)], off, count=1))
        if insns:
            ins = insns[0]
            if ins.size == 4 and code[off : off + 2] == b"\x4e\xad":
                masked.add(off + 2)
                masked.add(off + 3)
            off += ins.size
        else:
            off += 2
    return masked


def disasm_slice(data: bytes, start_off: int, length: int = 32) -> list[str]:
    md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_M68K_020)
    end = min(len(data), start_off + length)
    off = start_off
    lines = []
    while off < end:
        if off + 2 > end:
            break
        w = struct.unpack_from(">H", data, off)[0]
        if (w & 0xF000) == 0xA000:
            lines.append(f"+0x{off:04X}: {w:04x}          atrap #${w:04X}")
            off += 2
            continue
        insns = list(md.disasm(data[off:min(len(data), off+16)], off, count=1))
        if insns:
            ins = insns[0]
            lines.append(f"+0x{ins.address:04X}: {ins.bytes.hex():<12s} {ins.mnemonic} {ins.op_str}")
            off += ins.size
        else:
            lines.append(f"+0x{off:04X}: {w:04x}          .word ${w:04X}")
            off += 2
    return lines


def diff_segments(
    orig: bytes,
    rebuilt: bytes,
    skip_header: int = 0,
    crel_mask: set[int] | None = None,
    max_diffs: int = 12,
) -> dict:
    masked = crel_mask or set()
    orig_body = orig[skip_header:]
    rebuilt_body = rebuilt[skip_header:]
    max_len = max(len(orig_body), len(rebuilt_body))
    min_len = min(len(orig_body), len(rebuilt_body))

    compared = 0
    matched = 0
    diff_offsets: list[int] = []

    for i in range(max_len):
        abs_off = i + skip_header
        if abs_off in masked:
            continue
        compared += 1
        if i < min_len and orig_body[i] == rebuilt_body[i]:
            matched += 1
        else:
            diff_offsets.append(abs_off)

    pct = (matched / compared * 100.0) if compared else 100.0
    exact = (len(orig_body) == len(rebuilt_body)) and (len(diff_offsets) == 0)

    # Group contiguous diff offsets into clusters
    clusters: list[tuple[int, int]] = []
    for off in diff_offsets:
        if clusters and off <= clusters[-1][1] + 4:
            clusters[-1] = (clusters[-1][0], off)
        else:
            clusters.append((off, off))

    snippets = []
    for start, end in clusters[:max_diffs]:
        aligned = start & ~1
        snippets.append({
            "offset": f"0x{start:04X}..0x{end:04X}",
            "orig_hex": orig[start : min(len(orig), end + 1)].hex(),
            "rebuilt_hex": rebuilt[start : min(len(rebuilt), end + 1)].hex(),
            "orig_disasm": disasm_slice(orig, aligned, max(16, (end - aligned) + 8)),
            "rebuilt_disasm": disasm_slice(rebuilt, aligned, max(16, (end - aligned) + 8)),
        })

    return {
        "orig_size": len(orig),
        "rebuilt_size": len(rebuilt),
        "skip_header": skip_header,
        "masked_crel_bytes": len(masked),
        "compared_bytes": compared,
        "matched_bytes": matched,
        "mismatched_bytes": len(diff_offsets),
        "match_percent": round(pct, 4),
        "exact_match": exact,
        "diff_clusters": len(clusters),
        "snippets": snippets,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description="Byte-perfect diff for Realmz 1.2.2 CODE segments")
    parser.add_argument("--segment", type=int, required=True, help="CODE segment ID (e.g. 13)")
    parser.add_argument("--original", type=Path, help="Path to original CODE_NN.bin")
    parser.add_argument("--rebuilt", type=Path, required=True, help="Path to rebuilt CODE_NN.bin")
    parser.add_argument("--skip-header", type=int, default=0, help="Skip N header bytes (e.g. 4)")
    parser.add_argument("--ignore-crel", action="store_true", help="Ignore 4-byte CREL relocation slots")
    parser.add_argument("--ignore-jt", action="store_true", help="Ignore 2-byte d16(a5) jump-table offsets in jsr d16(a5)")
    parser.add_argument("--json-out", type=Path, help="Optional JSON report output path")
    args = parser.parse_args()

    orig_path = args.original or Path(f"extracted/code/CODE_{args.segment:02d}.bin")
    orig = orig_path.read_bytes()
    rebuilt = args.rebuilt.read_bytes()

    crel_mask = set()
    if args.ignore_crel:
        crel_mask |= load_crel_mask(Path(f"extracted/data/CREL_{args.segment:02d}.bin"), len(orig))
    if args.ignore_jt:
        crel_mask |= load_jt_mask(orig)

    report = diff_segments(orig, rebuilt, skip_header=args.skip_header, crel_mask=crel_mask)
    if args.json_out:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(json.dumps(report, indent=2), encoding="utf-8")

    status = "EXACT MATCH" if report["exact_match"] else "MISMATCH"
    print(
        f"CODE {args.segment:02d}: {status} — "
        f"{report['matched_bytes']} / {report['compared_bytes']} bytes "
        f"({report['match_percent']:.2f}%) "
        f"[orig={report['orig_size']}B, rebuilt={report['rebuilt_size']}B]"
    )
    for s in report["snippets"]:
        print(f"\n--- Diff @ {s['offset']} (orig={s['orig_hex']} vs rebuilt={s['rebuilt_hex']}) ---")
        print("  ORIGINAL:")
        for ln in s["orig_disasm"][:6]:
            print("   ", ln)
        print("  REBUILT:")
        for ln in s["rebuilt_disasm"][:6]:
            print("   ", ln)
    return 0 if report["exact_match"] else 1


if __name__ == "__main__":
    sys.exit(main())
