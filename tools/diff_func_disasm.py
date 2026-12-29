"""Align and diff m68k disassembly of original vs rebuilt function (from last seg_match_out.rsrc).

Normalizes CREL/JT/branch-target addresses so SequenceMatcher highlights real structural diffs.
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
from pathlib import Path

import match_segment
import segment_diff
import thinkc_unpack

HEX_ADDR_RE = re.compile(r"\$ffff[0-9a-f]{4}|\$fff[0-9a-f]{5}|\$[0-9a-f]+\(a5\)|\$[0-9a-f]+")


def normalize_insn(line: str) -> str:
    # Input format from disasm_bytes: "+0x0010: 4e56fff8     link.w a6, #$fff8"
    parts = line.split(None, 2)
    if len(parts) < 3:
        return line.strip()
    mnem = parts[2].strip()
    # Mask 32-bit belowA5 globals and JT offsets, keep small immediates
    mnem = re.sub(r"\$fff[ef][0-9a-f]{4}(\.l)?", "$GLOB", mnem)
    mnem = re.sub(r"\$[0-9a-f]+\(a5\)", "$JT(a5)", mnem)
    # Mask branch target offsets in bra/beq/bne/bge/blt/ble/bgt/bhi/bls/dbra
    mnem = re.sub(r"\b(b[a-z]{2}\.[bw]|dbra d\d+,)\s+\$[0-9a-f]+", r"\1 $TGT", mnem)
    return mnem


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--segment", type=int, required=True)
    ap.add_argument("--spec", type=Path, required=True)
    ap.add_argument("--func", required=True)
    ap.add_argument("--rsrc", type=Path, default=Path("build/seg_match_out.rsrc"))
    args = ap.parse_args()

    specs = json.loads(args.spec.read_text(encoding="utf-8"))
    idx = next(i for i, s in enumerate(specs) if s["name"] == args.func)
    spec = specs[idx]
    ooff = int(spec["orig_off"], 0) if isinstance(spec["orig_off"], str) else spec["orig_off"]
    olen = spec["orig_len"]

    orig_seg = Path(f"extracted/code/CODE_{args.segment:02d}.bin").read_bytes()
    orig_slice = orig_seg[ooff : ooff + olen]

    parsed = thinkc_unpack.parse_resource_fork(args.rsrc.read_bytes())
    c2 = parsed[(b"CODE", 2)]["data"]
    spans = match_segment.split_code_functions(c2)
    roff, rlen = spans[idx]
    reb_slice = c2[roff : roff + rlen]

    orig_lines = segment_diff.disasm_slice(orig_slice, 0, len(orig_slice))
    reb_lines = segment_diff.disasm_slice(reb_slice, 0, len(reb_slice))
    orig_norm = [normalize_insn(x) for x in orig_lines]
    reb_norm = [normalize_insn(x) for x in reb_lines]

    print(f"{args.func}: orig={olen}B ({len(orig_lines)} insns) vs reb={rlen}B ({len(reb_lines)} insns)")
    sm = difflib.SequenceMatcher(None, orig_norm, reb_norm, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        print(f"--- {tag} ORIG[{i1}:{i2}] vs REBT[{j1}:{j2}] ---")
        for k in range(i1, i2):
            print(f"  - {orig_lines[k]}")
        for k in range(j1, j2):
            print(f"  + {reb_lines[k]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
