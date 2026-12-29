#!/usr/bin/env python3
"""
Compounding segment-matching helper for Realmz 1.2.2.

Builds a segment source with THINK C 5.0.1 (--multi-segment) and automatically
locates each function in rebuilt CODE 2 (by matching function order / link.w a6
boundaries), reporting per-function byte parity and first mismatch snippets.
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_thinkc5
import segment_diff


def split_code_functions(code: bytes) -> list[tuple[int, int]]:
    """Split a THINK C 5.0.1 CODE segment (starting at +4) into (offset, length) function spans.

    Detects function prologues (`4e56 xxxx` link.w a6 or frameless `48e7`/`2f0c`/`2f07`)
    following `4e75` (rts) — including after inline switch jump tables trailing `4e75`.
    """
    starts = [4]
    off = 4
    n = len(code)
    while off + 4 <= n:
        w = struct.unpack_from(">H", code, off)[0]
        if w == 0x4E75:
            nxt = off + 2
            if nxt + 4 <= n:
                nw = struct.unpack_from(">H", code, nxt)[0]
                if nw in (0x4E56, 0x48E7, 0x2F0C, 0x2F0B, 0x2F07, 0x2F06, 0x3F3C, 0x0C39, 0x2F39, 0x4AB9, 0x2F3C):
                    starts.append(nxt)
                    off = nxt
                    continue
                scan = nxt
                while scan + 2 <= n and struct.unpack_from(">h", code, scan)[0] <= 0 and scan - nxt < 512:
                    scan += 2
                if scan > nxt and scan + 4 <= n:
                    sw = struct.unpack_from(">H", code, scan)[0]
                    if sw in (0x4E56, 0x48E7, 0x2F0C, 0x2F0B, 0x2F07, 0x2F06, 0x3F3C, 0x0C39, 0x2F39, 0x4AB9, 0x2F3C):
                        starts.append(scan)
                        off = scan
                        continue
                # Also handle trailing SANE float constant pools (e.g. CODE 8 partyselect)
                # between rts (4e75) and the next function's link.w a6 / movem.l prologue.
                if off >= 6 and struct.unpack_from(">H", code, off - 2)[0] == 0x4E5E:
                    fscan = nxt + 2
                    flim = min(n - 4, nxt + 64)
                    found_pool = False
                    while fscan <= flim:
                        fw, fw2 = struct.unpack_from(">Hh", code, fscan)
                        if (fw == 0x4E56 and fw2 <= 0 and (fw2 & 1) == 0) or (
                            fw == 0x48E7 and fw2 != 0 and (fw2 & 0x0003) == 0
                        ):
                            starts.append(fscan)
                            off = fscan
                            found_pool = True
                            break
                        fscan += 2
                    if found_pool:
                        continue
        off += 2
    spans = []
    for i, s in enumerate(starts):
        e = starts[i + 1] if i + 1 < len(starts) else n
        spans.append((s, e - s))
    return spans


def match_segment_spec(
    seg_id: int,
    src_path: Path,
    stubs_path: Path,
    func_specs: list[dict],
    out_rsrc: Path,
    *,
    src2_path: Path | None = None,
    extracted_dir: Path = Path("extracted"),
    ignore_crel: bool = True,
    ignore_jt: bool = True,
    show_diffs: bool = True,
    disasm_funcs: set[str] | None = None,
) -> tuple[bool, list[dict]]:
    out_rsrc.parent.mkdir(parents=True, exist_ok=True)
    res_build = build_thinkc5.build_application(
        src_path,
        out_rsrc,
        src2_path=src2_path,
        stubs_src=stubs_path,
        multi_segment=True,
        work_dir=Path(f"build/_thinkc_work_{out_rsrc.stem}"),
    )
    res = res_build["parsed"]
    c1 = res[(b"CODE", 1)]["data"]
    c2 = res[(b"CODE", 2)]["data"]
    crel2 = res.get((b"CREL", 2), {}).get("data", b"")

    orig_c1 = (extracted_dir / "code" / "CODE_01.bin").read_bytes()
    rep_c1 = segment_diff.diff_segments(orig_c1, c1, skip_header=16)

    orig_seg = (extracted_dir / "code" / f"CODE_{seg_id:02d}.bin").read_bytes()
    full_crel = (
        segment_diff.load_crel_mask(extracted_dir / "data" / f"CREL_{seg_id:02d}.bin", len(orig_seg))
        if ignore_crel
        else set()
    )

    spans = split_code_functions(c2)
    print(
        f"Built {out_rsrc} in {res_build['elapsed_sec']:.2f}s | "
        f"CODE 1={'OK' if rep_c1['exact_match'] else 'DIFF'} | "
        f"CODE 2={len(c2)}B ({len(spans)} funcs) | CREL 2={len(crel2)//2} fixups"
    )

    reports = []
    all_ok = rep_c1["exact_match"]
    for idx, spec in enumerate(func_specs):
        name = spec["name"]
        ooff = int(spec["orig_off"], 0) if isinstance(spec["orig_off"], str) else spec["orig_off"]
        olen = spec["orig_len"]
        if idx >= len(spans):
            print(f"  [{idx:02d}] {name:<18s} MISSING in rebuilt CODE 2")
            all_ok = False
            continue
        roff, rlen = spans[idx]
        orig_slice = orig_seg[ooff : ooff + olen]
        reb_slice = c2[roff : roff + rlen]

        mask: set[int] = set()
        if ignore_crel:
            mask |= {m - ooff for m in full_crel if ooff <= m < ooff + olen}
        if ignore_jt:
            mask |= segment_diff.load_jt_mask(orig_slice)

        rep = segment_diff.diff_segments(orig_slice, reb_slice, crel_mask=mask, max_diffs=3)
        rep["name"] = name
        rep["orig_off"] = f"0x{ooff:04X}"
        rep["orig_len"] = olen
        rep["reb_off"] = f"0x{roff:04X}"
        rep["reb_len"] = rlen
        reports.append(rep)

        tag = "EXACT 100%" if rep["exact_match"] else f"DIFF {rep['match_percent']:5.2f}%"
        print(
            f"  [{idx:02d}] {name:<18s} orig=0x{ooff:04X}({olen:4d}B) reb=0x{roff:04X}({rlen:4d}B) "
            f"-> {tag} ({rep['matched_bytes']}/{rep['compared_bytes']}B)"
        )
        if disasm_funcs and name in disasm_funcs:
            print(f"       --- REBUILT DISASM ({name}, {rlen}B) ---")
            for ln in segment_diff.disasm_slice(reb_slice, 0, len(reb_slice)):
                print("        ", ln)
        if not rep["exact_match"]:
            all_ok = False
            if show_diffs and rep["snippets"]:
                s = rep["snippets"][0]
                print(f"       1st diff @ {s['offset']}: orig={s['orig_hex'][:24]} vs reb={s['rebuilt_hex'][:24]}")
                for ln in s["orig_disasm"][:3]:
                    print("         ORIG:", ln)
                for ln in s["rebuilt_disasm"][:3]:
                    print("         REBT:", ln)
    return all_ok, reports


def main() -> int:
    parser = argparse.ArgumentParser(description="Auto-match functions in a rebuilt Realmz 1.2.2 segment")
    parser.add_argument("--segment", type=int, required=True)
    parser.add_argument("--src", type=Path, required=True)
    parser.add_argument("--src2", type=Path)
    parser.add_argument("--stubs", type=Path, required=True)
    parser.add_argument("--spec", type=Path, required=True, help="JSON list of {name, orig_off, orig_len} in source order")
    parser.add_argument("--out", type=Path, default=Path("build/seg_match_out.rsrc"))
    parser.add_argument("--extracted-dir", type=Path, default=Path("extracted"), help="Extracted segments directory (default: extracted)")
    parser.add_argument("--disasm", action="append", default=[], help="Function name to disassemble rebuilt bytes")
    args = parser.parse_args()

    specs = json.loads(args.spec.read_text(encoding="utf-8"))
    ok, _ = match_segment_spec(
        args.segment,
        args.src,
        args.stubs,
        specs,
        args.out,
        src2_path=args.src2,
        extracted_dir=args.extracted_dir,
        disasm_funcs=set(args.disasm) if args.disasm else None,
    )
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
