#!/usr/bin/env python3
"""
Audit a version directory (versions/<ver>/) for unified single-app buildability:
- Lists harness segment wrappers & their #include'd src/*.c files
- Finds duplicate function definitions across src/*.c
- Finds all stub_*, helper_*, reg_helper_* references in src/*.c
- Summarizes globals declared in harness/*_stubs.c vs src/realmz_globals.h
"""

from __future__ import annotations

import argparse
import re
from pathlib import Path


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("ver_dir", type=Path, help="e.g. versions/1.2.2")
    args = ap.parse_args()

    src_dir = args.ver_dir / "src"
    harness_dir = args.ver_dir / "harness"

    seg_files = sorted(harness_dir.glob("code*_segment.c"))
    print(f"=== HARNESS SEGMENTS ({len(seg_files)}) ===")
    seg_includes: dict[str, list[str]] = {}
    for f in seg_files:
        txt = f.read_text(encoding="utf-8", errors="replace")
        incs = re.findall(r'#include\s+"([^"]+)"', txt)
        c_incs = [i for i in incs if i.endswith(".c")]
        h_incs = [i for i in incs if i.endswith(".h")]
        seg_includes[f.name] = c_incs
        print(f"  {f.name}: {len(c_incs)} .c files, headers={h_incs}")

    # Check if any src/*.c is NOT included by any harness segment
    all_inc_c = {c for lst in seg_includes.values() for c in lst}
    all_src_c = {f.name for f in src_dir.glob("*.c")}
    unreferenced = sorted(all_src_c - all_inc_c)
    print(f"\n=== UNREFERENCED src/*.c ({len(unreferenced)}) ===")
    for u in unreferenced:
        print(f"  {u}")

    # Check duplicate function definitions across all included src/*.c
    func_defs: dict[str, list[str]] = {}
    stub_refs: dict[str, set[str]] = {}
    for fname in sorted(all_src_c):
        txt = (src_dir / fname).read_text(encoding="utf-8", errors="replace")
        # Strip comments for cleaner regex
        clean = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
        for m in re.finditer(
            r"^(?:static\s+)?(?:(?:unsigned|signed|short|long|int|char|void|Boolean|OSErr|Handle|Ptr|WindowPtr|DialogPtr|PicHandle|GrafPtr|RGBColor|Point|Rect|Fixed|OSType|ResType|ControlHandle|MenuHandle|CWindowPtr|CGrafPtr|GDHandle|GWorldPtr|Str255|StringPtr|FILE|struct\s+\w+)\s*\*?\s*)+([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:[^;{]*;)*\s*\{",
            clean,
            re.M,
        ):
            name = m.group(1)
            if name in ("if", "for", "while", "switch", "else", "do"):
                continue
            func_defs.setdefault(name, []).append(fname)
        for m in re.finditer(r"\b((?:stub|helper|reg_helper)_[A-Za-z0-9_]+)\b", clean):
            stub_refs.setdefault(m.group(1), set()).add(fname)

    dups = {k: v for k, v in func_defs.items() if len(v) > 1}
    print(f"\n=== DUPLICATE FUNCTION DEFS ({len(dups)}) ===")
    for k, v in sorted(dups.items()):
        print(f"  {k}: {v}")

    print(f"\n=== STUB / HELPER REFS IN src/*.c ({len(stub_refs)}) ===")
    for k in sorted(stub_refs):
        print(f"  {k}: {sorted(stub_refs[k])}")

    # Check harness header/stubs files
    print(f"\n=== HARNESS HEADERS / STUBS ===")
    for f in sorted(harness_dir.glob("*")):
        if not f.name.endswith("_segment.c"):
            print(f"  {f.name} ({f.stat().st_size} B)")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
