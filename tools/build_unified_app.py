#!/usr/bin/env python3
"""
Headless unified multi-segment Classic Mac application builder using THINK C 5.0.1
inside Systemless oracle.

Builds a complete, bootable Realmz application (.rsrc) from:
  - versions/<ver>/src/*.c, *.h (variables.h, prototypes.h, globals_1..3.c, mactraps_glue.c)
  - versions/<ver>/project/seg*.c + segments.json
  - versions/<ver>/resources/Realmz_<ver>_resources.rsrc
  - Ref/THINKC/Think C/C Libraries/ANSI.rsrc

Uses genuine LearnOOP.π.rsrc (APPL project with ANSI pre-linked) with creator 'RLMZ',
adds 7 extra .c slots via Cmd+O / Cmd+E / Cmd+W, splits all 10 game .c slots + ANSI
into 11 separate CODE segments (< 28 KB each) via drag_click, then runs Cmd+U -> Cmd+B.

Never modifies any file under Ref/.
"""

from __future__ import annotations

import argparse
import json
import re
import shutil
import struct
import subprocess
import sys
import time
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import boot_realmz
import build_thinkc5
import export_resources as er
import thinkc_unpack

# Mac key codes
KEY_RETURN = (36, 13)
KEY_DOWN = (125, 31)

CLEAN_C_SLOTS_33 = [
    "00s01.c",          # Slot 0:  globals_1 + mactraps_glue + 11c+08c
    "00s02.c",          # Slot 1:  globals_2 + 04b+03a1
    "00s03.c",          # Slot 2:  globals_3 + 10a+07a
    "00s04.c",          # Slot 3:  07b+03b
    "00s05.c",          # Slot 4:  09+14b
    "00s06.c",          # Slot 5:  02a+16a
    "00s07.c",          # Slot 6:  06b+15a
    "00s08.c",          # Slot 7:  02b+05b
    "00s09.c",          # Slot 8:  10b+11a
    "00s10.c",          # Slot 9:  16c+15c+16d
    "00s11.c",          # Slot 10: 04c+03a2+11b+05c
    "00s12.c",          # Slot 11: 15b+16b+16e
    "LearnOOP.c",       # Slot 12: 08a+05d+05a
    "LearnOOPShapes.c", # Slot 13: 12+04a+03c
    "windowUtils.c",    # Slot 14: 06a+14a+08b
]

SLOT_ASSIGNMENT_33 = {
    "seg11_c.c": 0, "seg11_c_p2.c": 0, "seg08_c.c": 0, "seg08_c_p2.c": 0,
    "seg04_b.c": 1, "seg03_a1.c": 1,
    "seg10_a.c": 2, "seg10_a_p2.c": 2, "seg07_a.c": 2, "seg07_a_p2.c": 2,
    "seg07_b.c": 3, "seg03_b.c": 3,
    "seg09.c": 4, "seg09_p2.c": 4, "seg14_b.c": 4, "seg14_b_p2.c": 4,
    "seg02_a.c": 5, "seg02_a_p2.c": 5, "seg16_a.c": 5, "seg16_a_p2.c": 5,
    "seg06_b.c": 6, "seg06_b_p2.c": 6, "seg15_a.c": 6, "seg15_a_p2.c": 6,
    "seg02_b.c": 7, "seg02_b_p2.c": 7, "seg05_b.c": 7,
    "seg10_b.c": 8, "seg10_b_p2.c": 8, "seg11_a.c": 8, "seg11_a_p2.c": 8,
    "seg16_c.c": 9, "seg15_c.c": 9, "seg16_d.c": 9,
    "seg04_c.c": 10, "seg03_a2.c": 10, "seg11_b.c": 10, "seg05_c.c": 10,
    "seg15_b.c": 11, "seg15_b_p2.c": 11, "seg16_b.c": 11, "seg16_b_p2.c": 11, "seg16_e.c": 11,
    "seg08_a.c": 12, "seg08_a_p2.c": 12, "seg05_d.c": 12, "seg05_a.c": 12,
    "seg12.c": 13, "seg12_p2.c": 13, "seg04_a.c": 13, "seg03_c.c": 13,
    "seg06_a.c": 14, "seg14_a.c": 14, "seg14_a_p2.c": 14, "seg08_b.c": 14, "seg08_b_p2.c": 14,
}

SLOT_ASSIGNMENT_515 = {
    **SLOT_ASSIGNMENT_33,
    "seg03_c.c": 9,      # Move from Slot 13 -> Slot 9 (00s10.c)
    "seg08_b_p2.c": 9,   # Move from Slot 14 (windowUtils.c) -> Slot 9 (00s10.c)
}

SLOT_ASSIGNMENT_51 = {
    **SLOT_ASSIGNMENT_515,
    "seg10_a_p2.c": 8,   # Balance Slot 2 (00s03.c) -> Slot 8 (00s09.c) after temple.c moved to seg10_a.c
}

SLOT_ASSIGNMENT_612 = {
    **SLOT_ASSIGNMENT_515,
    "seg14_b.c": 1,      # Move from Slot 4 -> Slot 1 (00s02.c)
    "seg08_b.c": 10,     # Move from Slot 14 (windowUtils.c) -> Slot 10 (00s11.c)
    "seg08_b_p2.c": 11,  # Move from Slot 9 (00s10.c) -> Slot 11 (00s12.c)
}

SLOT_ASSIGNMENT_7XX = {
    **SLOT_ASSIGNMENT_612,
    "seg08_c.c": 8,      # Move from Slot 0 (00s01.c) -> Slot 8 (00s09.c, 23.1 KB -> ~27 KB)
    "seg11_c.c": 10,     # Move from Slot 0 (00s01.c) -> Slot 10 (00s11.c, 17.4 KB -> ~24 KB)
    "seg14_b_p2.c": 10,  # Move from Slot 4 (00s05.c) -> Slot 10 (00s11.c, ~24 KB -> ~28 KB)
    "seg05_a.c": 13,     # Move from Slot 12 (LearnOOP.c) -> Slot 13 (LearnOOPShapes.c, 23.8 KB -> ~27 KB)
    "seg08_c_p2.c": 14,  # Move from Slot 0 (00s01.c) -> Slot 14 (windowUtils.c, 24.9 KB -> ~29.9 KB)
    "seg03_b.c": 0,      # Move from Slot 3 (00s04.c, 32.4+ KB) -> Slot 0 (00s01.c, ~10 KB -> ~18 KB)
}

SLOT_ASSIGNMENT_8XX = {
    **SLOT_ASSIGNMENT_7XX,
    "seg14_a_p2.c": 0,   # Move from Slot 14 (windowUtils.c) -> Slot 0 (00s01.c, 17.9 KB headroom) after quickinfo/new_8r1 added
    "seg14_b_p2.c": 0,   # Move from Slot 10 (00s11.c, 1.5 KB headroom) -> Slot 0 (00s01.c) after 800x600 UI growth
}

CLEAN_C_SLOTS = [
    "00s3.c",            # Slot 0 (Seg 1, CODE 2):  globals_1.c (main) + mactraps_glue.c + CODE 2a
    "00s4.c",            # Slot 1 (Seg 3, CODE 4):  globals_2.c + CODE 2b
    "00s5.c",            # Slot 2 (Seg 4, CODE 5):  globals_3.c + CODE 3
    "00s6.c",            # Slot 3 (Seg 5, CODE 6):  CODE 4
    "00s7.c",            # Slot 4 (Seg 6, CODE 7):  CODE 5a+b
    "00s8.c",            # Slot 5 (Seg 7, CODE 8):  CODE 5c+6
    "00s9.c",            # Slot 6 (Seg 8, CODE 9):  CODE 7
    "LearnOOP.c",        # Slot 7 (Seg 9, CODE 10): CODE 8+9
    "LearnOOPShapes.c",  # Slot 8 (Seg 10, CODE 11): CODE 10
    "windowUtils.c",     # Slot 9 (Seg 11, CODE 12): CODE 11+15
]


def patch_thinkc_menus_unified(raw_ad: bytes) -> bytes:
    """Bind Source -> Add (Cmd+E), Build App (Cmd+B), and bump SIZE memory partition to 8 MB."""
    buf = bytearray(build_thinkc5.patch_thinkc_menu(raw_ad))
    # Clear Search -> Enter Selection Cmd+E so Cmd+E uniquely triggers Source -> Add
    es = b"\x0fEnter Selection\x00E\x00\x00"
    idx_es = buf.find(es)
    if idx_es == -1:
        raise RuntimeError("Could not locate Enter Selection in THINK C 5.0")
    buf[idx_es + len(es) - 3] = 0

    for needle, key in [
        (b"\x03Add\x00\x00\x00\x00", ord("E")),
        (b"\x04Add\xc9\x00\x00\x00\x00", ord("9")),
        (b"\x0cLoad Library\x00\x00\x00\x00", ord("6")),
    ]:
        idx = buf.find(needle)
        if idx == -1:
            raise RuntimeError(f"Could not locate menu item {needle!r} in THINK C 5.0")
        buf[idx + len(needle) - 3] = key

    # Bump THINK C 5.0 SIZE resources (1 MB / 2 MB -> 8 MB) so large multi-segment projects never OOM
    for old_sz in (struct.pack(">I", 1024000), struct.pack(">I", 2048000)):
        new_sz = struct.pack(">I", 8388608)
        pos = 0
        while True:
            pos = buf.find(old_sz, pos)
            if pos == -1:
                break
            buf[pos : pos + 4] = new_sz
            pos += 4
    return bytes(buf)


def ensure_unified_base_zip(thinkc_dir: Path, work_dir: Path) -> Path:
    """Cached base THINK C 5.0.1 zip with Cmd+E (Source->Add) and Cmd+B (Build App)."""
    work_dir.mkdir(parents=True, exist_ok=True)
    base_zip = work_dir / "base_thinkc5_unified.zip"
    tc5_rsrc = thinkc_dir / "Think C" / "THINK C 5.0.rsrc"
    if (
        base_zip.exists()
        and base_zip.stat().st_mtime >= tc5_rsrc.stat().st_mtime
        and base_zip.stat().st_mtime >= Path(__file__).stat().st_mtime
    ):
        return base_zip

    tc5_patched = patch_thinkc_menus_unified(tc5_rsrc.read_bytes())
    all_files = sorted(p for p in thinkc_dir.rglob("*") if p.is_file())
    data_rel_set = {p.relative_to(thinkc_dir) for p in all_files if not p.name.endswith(".rsrc")}

    with zipfile.ZipFile(base_zip, "w", compression=zipfile.ZIP_STORED) as zf:
        for p in all_files:
            rel = p.relative_to(thinkc_dir)
            if p.name.endswith(".rsrc"):
                continue
            zf.write(p, f"THINKC/{rel.as_posix()}")
        for p in all_files:
            rel = p.relative_to(thinkc_dir)
            if not p.name.endswith(".rsrc"):
                continue
            base_name = p.name[:-5]
            base_rel = rel.with_name(base_name)
            if base_rel not in data_rel_set:
                zf.writestr(f"THINKC/{base_rel.as_posix()}", b"")
            parent_posix = base_rel.parent.as_posix()
            ad_arc = (
                f"__MACOSX/THINKC/._{base_name}"
                if parent_posix == "."
                else f"__MACOSX/THINKC/{parent_posix}/._{base_name}"
            )
            data = tc5_patched if p == tc5_rsrc else p.read_bytes()
            zf.writestr(ad_arc, data)
    return base_zip


def build_10_slot_wrappers(ver_dir: Path, thinkc_dir: Path = build_thinkc5.DEFAULT_THINKC_DIR) -> list[tuple[str, bytes]]:
    """Pack globals_1..3.c + mactraps_glue.c + all project/seg*.c into 10 CODE-segment wrappers (< 28 KB code each).
    Pre-inlines C stdlib headers so THINK C's ZONE 0 dependency table stays near-empty across all 10 slots."""
    src_dir = ver_dir / "src"
    proj_dir = ver_dir / "project"
    segments = json.loads((proj_dir / "segments.json").read_text(encoding="utf-8"))

    buckets: list[list[str]] = [
        ["globals_1.c"],  # Slot 0: Seg 1 (main + globals_1 + CODE 2a + mactraps_glue at end)
        ["globals_2.c"],                      # Slot 1: globals_2 + CODE 2b
        ["globals_3.c"],                      # Slot 2: globals_3 + CODE 3
        [],                                   # Slot 3: CODE 4
        [],                                   # Slot 4: CODE 5a+b
        [],                                   # Slot 5: CODE 5c+6
        [],                                   # Slot 6: CODE 7
        [],                                   # Slot 7: CODE 8+9
        [],                                   # Slot 8: CODE 10
        [],                                   # Slot 9: CODE 11+15
    ]

    ver_name = ver_dir.name
    for seg in segments:
        fname = seg["file"]
        cid = int(seg["code_id"])
        if ver_name in ("1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5"):
            # Balanced 10-slot packing for Realmz 1.6.2 - 2.5 (all slots < 28 KB, < 32 KB limit)
            if cid == 2:
                if "seg02_a" in fname:
                    buckets[0].append(fname)
                else:
                    buckets[1].append(fname)
            elif cid == 12:
                buckets[0].append(fname)
            elif cid == 11:
                buckets[1].append(fname)
            elif cid == 3:
                if "seg03_d" in fname:
                    buckets[3].append(fname)
                else:
                    buckets[2].append(fname)
            elif cid == 4:
                if "seg04_a" in fname:
                    buckets[3].append(fname)
                else:
                    buckets[4].append(fname)
            elif cid == 5:
                if "seg05_c" in fname:
                    buckets[5].append(fname)
                else:
                    buckets[4].append(fname)
            elif cid == 6:
                if "seg06_a" in fname:
                    buckets[5].append(fname)
                else:
                    buckets[6].append(fname)
            elif cid == 17:
                buckets[5].append(fname)
            elif cid == 7:
                if "seg07_a" in fname:
                    buckets[7].append(fname)
                elif "seg07_b" in fname:
                    buckets[9].append(fname)
                else:
                    buckets[6].append(fname)
            elif cid == 8:
                buckets[7].append(fname)
            elif cid == 9:
                buckets[8].append(fname)
            elif cid == 10:
                if "seg10_b" in fname:
                    buckets[8].append(fname)
                else:
                    buckets[9].append(fname)
            else:
                buckets[9].append(fname)
        else:
            if cid == 2:
                if "seg02_a" in fname:
                    buckets[0].append(fname)
                else:
                    buckets[1].append(fname)
            elif cid == 3:
                buckets[2].append(fname)
            elif cid == 4:
                buckets[3].append(fname)
            elif cid == 5:
                if "seg05_c" in fname:
                    buckets[5].append(fname)
                else:
                    buckets[4].append(fname)
            elif cid == 6:
                buckets[5].append(fname)
            elif cid == 7:
                buckets[6].append(fname)
            elif cid in (8, 9):
                buckets[7].append(fname)
            elif cid == 10:
                buckets[8].append(fname)
            else:
                buckets[9].append(fname)
    buckets[0].append("mactraps_glue.c")

    def _expand_file(fname: str) -> list[str]:
        p = (proj_dir / fname) if (proj_dir / fname).exists() else (src_dir / fname)
        raw_lines = p.read_text(encoding="utf-8", errors="replace").splitlines()
        if p.parent == src_dir:
            body = [
                ln for ln in raw_lines
                if ln.strip() not in ('#include "variables.h"', '#include "prototypes.h"')
            ]
            return ["\n".join(body) + "\n"]
        blocks: list[str] = []
        prefix_lines: list[str] = []
        seg_defines: list[str] = []
        for ln in raw_lines:
            s = ln.strip()
            if s in ('#include "variables.h"', '#include "prototypes.h"') or s.startswith("#define DEFINING_"):
                continue
            if s.startswith('#include "') and s.endswith('.c"'):
                inc_name = s[len('#include "') : -1]
                inc_txt = (src_dir / inc_name).read_text(encoding="utf-8", errors="replace")
                blk = ("\n".join(prefix_lines) + "\n" if prefix_lines else "") + inc_txt + "\n"
                prefix_lines = []
                blocks.append(blk)
            elif s.startswith("#undef "):
                if blocks:
                    blocks[-1] += s + "\n"
                else:
                    prefix_lines.append(s)
            elif s.startswith("#define "):
                parts = s.split()
                if len(parts) >= 2:
                    mname = parts[1].split("(")[0]
                    prefix_lines.append(f"#undef {mname}")
                    if mname not in seg_defines:
                        seg_defines.append(mname)
                prefix_lines.append(s)
        if blocks and seg_defines:
            cleanup: list[str] = []
            for mname in seg_defines:
                cleanup.append(f"#undef {mname}")
                if mname == "monster":
                    cleanup.append("#define monster (*monster_ptr)")
                elif mname == "monster204":
                    cleanup.append("#define monster204 (*monster204_ptr)")
            blocks[-1] += "\n".join(cleanup) + "\n"
        return blocks

    # Pre-inline THINK C 5.0.1 C stdlib headers + Sound.h so 0 #include records hit ZONE 0
    c_hdr_dir = thinkc_dir / "Think C" / "C Libraries" / "headers"
    mac_hdr_dir = thinkc_dir / "Think C" / "Mac #includes" / "Apple #includes"
    stdlib_inlined_parts: list[str] = []
    for hp in [
        *(c_hdr_dir / h for h in ("size_t.h", "wchar_t.h", "stdio.h", "stdlib.h", "string.h", "math.h", "time.h")),
        mac_hdr_dir / "Sound.h",
        mac_hdr_dir / "QDOffscreen.h",
    ]:
        if hp.exists():
            htxt = hp.read_bytes().decode("mac_roman", errors="replace").replace("\r\n", "\n").replace("\r", "\n")
            htxt = "\n".join(
                ln for ln in htxt.splitlines()
                if not ln.strip().startswith("#include") and not ln.strip().startswith("#pragma once")
            )
            stdlib_inlined_parts.append(htxt)
    stdlib_inlined = "\n".join(stdlib_inlined_parts)

    def _strip_sys_includes(txt: str) -> str:
        drop = ("<stdio.h>", "<stdlib.h>", "<string.h>", "<math.h>", "<time.h>", "<Sound.h>", "<Packages.h>", "<pascal.h>")
        return "\n".join(
            ln for ln in txt.splitlines()
            if not (ln.strip().startswith("#include") and any(d in ln for d in drop))
        )

    rg_txt = _strip_sys_includes((src_dir / "realmz_globals.h").read_text(encoding="utf-8", errors="replace"))
    vh_txt = _strip_sys_includes(
        (src_dir / "variables.h").read_text(encoding="utf-8", errors="replace").replace('#include "realmz_globals.h"', rg_txt)
    )
    ph_txt = _strip_sys_includes((src_dir / "prototypes.h").read_text(encoding="utf-8", errors="replace"))

    slot_wrappers: list[tuple[str, bytes]] = []
    for slot_idx, slot_name in enumerate(CLEAN_C_SLOTS):
        blocks: list[str] = []
        for f in buckets[slot_idx]:
            blocks.extend(_strip_sys_includes(b) for b in _expand_file(f))

        lines = [f"/* Unified Realmz slot {slot_idx}: {slot_name} */", "#define REALMZ_UNIFIED_BUILD 1", stdlib_inlined]
        if any("seg02_a" in f for f in buckets[slot_idx]):
            lines.append("#define DEFINING_BODYGROUND")
        if any("seg10_b" in f for f in buckets[slot_idx]):
            lines.append("#define DEFINING_TEXTBOX")
        lines.append(vh_txt)
        lines.append(ph_txt)
        lines.extend(blocks)
        src = ("\n".join(lines) + "\n").encode("latin1", errors="replace")
        slot_wrappers.append((slot_name, build_thinkc5.to_mac_cr(src)))
    return slot_wrappers


def build_clean_appl_project_rsrc(thinkc_dir: Path, cfg: build_thinkc5.CompilerConfig) -> bytes:
    """Patch genuine LearnOOP.π.rsrc (APPL + ANSI) with creator 'RLMZ' and compiler settings."""
    learnoop_pi = (thinkc_dir / build_thinkc5.LEARNOOP_REL_DIR / "LearnOOP.π.rsrc").read_bytes()
    buf = bytearray(learnoop_pi)
    # Patch creator in KIND 0 ('APPL????' -> 'APPLRLMZ')
    appl_pos = buf.rfind(b"APPL")
    if appl_pos != -1 and appl_pos + 8 <= len(buf):
        buf[appl_pos + 4 : appl_pos + 8] = b"RLMZ"

    # Clear CNFG[11] bit 3 (Infer Prototypes) so K&R multi-arity calls compile cleanly
    orig_baseline = build_thinkc5.HELLO_CNFG6_BASELINE
    c_mod = bytearray(orig_baseline)
    c_mod[11] &= ~0x08
    build_thinkc5.HELLO_CNFG6_BASELINE = bytes(c_mod)
    try:
        return build_thinkc5.patch_project_rsrc(bytes(buf), cfg, use_hello_cnfg_baseline=True)
    finally:
        build_thinkc5.HELLO_CNFG6_BASELINE = orig_baseline


def stage_zip(
    ver_dir: Path,
    thinkc_dir: Path,
    work_dir: Path,
    slot_wrappers: list[tuple[str, bytes]],
    proj_rsrc: bytes,
    zip_name: str,
) -> Path:
    base_zip = ensure_unified_base_zip(thinkc_dir, work_dir)
    work_zip = work_dir / zip_name
    shutil.copy2(base_zip, work_zip)

    oop_dir = thinkc_dir / build_thinkc5.LEARNOOP_REL_DIR
    c_rsrc = (oop_dir / "LearnOOP.c.rsrc").read_bytes()
    ansi_rsrc = (thinkc_dir / build_thinkc5.ANSI_REL_RSRC).read_bytes()
    src_dir = ver_dir / "src"

    with zipfile.ZipFile(work_zip, "a", compression=zipfile.ZIP_STORED) as zf:
        zf.writestr("THINKC/Think C/00Realmz.pi", b"")
        zf.writestr("__MACOSX/THINKC/Think C/._00Realmz.pi", proj_rsrc)
        zf.writestr("THINKC/Think C/ANSI", b"")
        zf.writestr("__MACOSX/THINKC/Think C/._ANSI", ansi_rsrc)

        for slot_name, data in slot_wrappers:
            zf.writestr(f"THINKC/Think C/{slot_name}", data)
            zf.writestr(f"__MACOSX/THINKC/Think C/._{slot_name}", c_rsrc)

        for p in sorted(src_dir.glob("*.h")):
            data = build_thinkc5.to_mac_cr(p.read_bytes())
            zf.writestr(f"THINKC/Think C/C #includes/{p.name}", data)
            zf.writestr(f"__MACOSX/THINKC/Think C/C #includes/._{p.name}", c_rsrc)

    return work_zip


def build_13_slot_wrappers_33(ver_dir: Path, thinkc_dir: Path = build_thinkc5.DEFAULT_THINKC_DIR) -> list[tuple[str, bytes]]:
    """Pack Realmz 3.3 globals_1..3.c + mactraps_glue.c + all 56 project/seg*.c into 13 CODE-segment wrappers."""
    src_dir = ver_dir / "src"
    proj_dir = ver_dir / "project"
    segments = json.loads((proj_dir / "segments.json").read_text(encoding="utf-8"))

    buckets: list[list[str]] = [[] for _ in CLEAN_C_SLOTS_33]
    buckets[0].append("globals_1.c")
    buckets[1].append("globals_2.c")
    buckets[2].append("globals_3.c")
    if ver_dir.name in ("8.0.7-beta", "8r1"):
        slot_map = SLOT_ASSIGNMENT_8XX
    elif ver_dir.name in ("6.2", "7.0.4", "7.0.9", "7.1.2"):
        slot_map = SLOT_ASSIGNMENT_7XX
    elif ver_dir.name == "6.1.2":
        slot_map = SLOT_ASSIGNMENT_612
    elif ver_dir.name == "5.1":
        slot_map = SLOT_ASSIGNMENT_51
    elif ver_dir.name == "5.1.5":
        slot_map = SLOT_ASSIGNMENT_515
    else:
        slot_map = SLOT_ASSIGNMENT_33
    for seg in segments:
        fname = seg["file"]
        if fname not in slot_map:
            raise RuntimeError(f"Unassigned 3.3+ segment file: {fname}")
        buckets[slot_map[fname]].append(fname)
    buckets[0].append("mactraps_glue.c")

    def _inline_local_headers(txt: str) -> str:
        out = []
        for ln in txt.splitlines():
            m = re.match(r'^\s*#include\s+"(code07_b_part\d+\.h)"\s*$', ln)
            if m:
                out.append((src_dir / m.group(1)).read_text(encoding="utf-8", errors="replace"))
            else:
                out.append(ln)
        return "\n".join(out)

    def _ansi_to_kr_defs(txt: str) -> str:
        def _conv_match(m: re.Match) -> str:
            ret_and_name, params_str, brace = m.group(1), m.group(2).strip(), m.group(3)
            if not params_str or params_str == "void" or "..." in params_str:
                return m.group(0)
            if ret_and_name.lstrip().startswith(("pascal ", "static ", "typedef ", "extern ")):
                return m.group(0)
            names, decls = [], []
            for p in [x.strip() for x in params_str.split(",")]:
                pm = re.match(r'^(.+?[\s\*])(\w+)(\s*\[[^\]]*\])?$', p)
                if not pm:
                    return m.group(0)
                names.append(pm.group(2))
                decls.append(f"{p};")
            return f"{ret_and_name}({', '.join(names)})\n" + "\n".join(decls) + f"\n{brace}"

        txt = re.sub(
            r'^#ifdef REALMZ_UNIFIED_BUILD\n([^\n]+)\n#else\n[^\n]+\n#endif\n(\{)',
            r'\1\n\2',
            txt,
            flags=re.M,
        )
        return re.sub(r'^([A-Za-z_][\w\s\*]*?\b\w+)\s*\(([^()\{\};]+)\)\s*\n(\{)', _conv_match, txt, flags=re.M)

    def _expand_file(fname: str) -> list[str]:
        p = (proj_dir / fname) if (proj_dir / fname).exists() else (src_dir / fname)
        raw_lines = p.read_text(encoding="utf-8", errors="replace").splitlines()
        if p.parent == src_dir:
            body = [ln for ln in raw_lines if ln.strip() not in ('#include "variables.h"', '#include "prototypes.h"')]
            return ["\n".join(body) + "\n"]
        out_lines: list[str] = [f"/* --- {fname} --- */"]
        defined_macros: list[str] = []
        for ln in raw_lines:
            s = ln.strip()
            if s in ('#include "variables.h"', '#include "prototypes.h"') or s.startswith("#define DEFINING_"):
                continue
            if s.startswith('#include "') and s.endswith('.c"'):
                inc_name = s[len('#include "') : -1]
                inc_txt = _ansi_to_kr_defs(_inline_local_headers((src_dir / inc_name).read_text(encoding="utf-8", errors="replace")))
                out_lines.append(inc_txt)
            else:
                out_lines.append(ln)
                m = re.match(r'^#\s*define\s+(\w+)\b', s)
                if m and m.group(1) not in defined_macros:
                    defined_macros.append(m.group(1))
        for mac in defined_macros:
            out_lines.append(f"#undef {mac}")
            if mac == "monster":
                out_lines.append("#define monster (*monster_ptr)")
            elif mac == "mon33":
                out_lines.append("#define mon33 (*mon33_ptr)")
        return ["\n".join(out_lines) + "\n"]

    c_hdr_dir = thinkc_dir / "Think C" / "C Libraries" / "headers"
    mac_hdr_dir = thinkc_dir / "Think C" / "Mac #includes" / "Apple #includes"
    stdlib_inlined_parts: list[str] = []
    for hp in [
        *(c_hdr_dir / h for h in ("size_t.h", "wchar_t.h", "ctype.h", "stdio.h", "stdlib.h", "string.h", "math.h", "time.h")),
        mac_hdr_dir / "Sound.h",
        mac_hdr_dir / "Retrace.h",
        mac_hdr_dir / "QDOffscreen.h",
        mac_hdr_dir / "PrintTraps.h",
        mac_hdr_dir / "Palettes.h",
        mac_hdr_dir / "Folders.h",
    ]:
        if hp.exists():
            htxt = hp.read_bytes().decode("mac_roman", errors="replace").replace("\r\n", "\n").replace("\r", "\n")
            htxt = "\n".join(
                ln for ln in htxt.splitlines()
                if not ln.strip().startswith("#include") and not ln.strip().startswith("#pragma once")
            )
            stdlib_inlined_parts.append(htxt)
    stdlib_inlined_parts.append("#ifndef smSystemScript\n#define smSystemScript (-1)\n#endif")
    stdlib_inlined = "\n".join(stdlib_inlined_parts)

    def _strip_sys_includes(txt: str) -> str:
        drop = (
            "<stdio.h>", "<stdlib.h>", "<string.h>", "<math.h>", "<time.h>",
            "<Sound.h>", "<Packages.h>", "<pascal.h>", "<Retrace.h>", "<OSUtils.h>",
            "<DiskInit.h>", "<Palettes.h>", "<Folders.h>", "<Script.h>",
        )
        return "\n".join(
            ln for ln in txt.splitlines()
            if not (ln.strip().startswith("#include") and any(d in ln for d in drop))
        )

    rg_txt = _strip_sys_includes((src_dir / "realmz_globals.h").read_text(encoding="utf-8", errors="replace"))
    vh_txt = _strip_sys_includes(
        (src_dir / "variables.h").read_text(encoding="utf-8", errors="replace").replace('#include "realmz_globals.h"', rg_txt)
    )
    ph_txt = _strip_sys_includes((src_dir / "prototypes.h").read_text(encoding="utf-8", errors="replace"))

    slot_wrappers: list[tuple[str, bytes]] = []
    for slot_idx, slot_name in enumerate(CLEAN_C_SLOTS_33):
        blocks: list[str] = []
        for f in buckets[slot_idx]:
            blocks.extend(_strip_sys_includes(b) for b in _expand_file(f))
        lines = [f"/* Unified Realmz 3.3 slot {slot_idx}: {slot_name} */", "#define REALMZ_UNIFIED_BUILD 1", stdlib_inlined]
        if any("seg02_a" in f for f in buckets[slot_idx]):
            lines.append("#define DEFINING_BODYGROUND")
        if any("seg10_b" in f for f in buckets[slot_idx]):
            lines.append("#define DEFINING_TEXTBOX")
        lines.append(vh_txt)
        lines.append(ph_txt)
        lines.extend(blocks)
        src = ("\n".join(lines) + "\n").encode("latin1", errors="replace")
        slot_wrappers.append((slot_name, build_thinkc5.to_mac_cr(src)))
    return slot_wrappers


def build_unified_app(
    ver: str,
    out_rsrc: Path,
    thinkc_dir: Path = build_thinkc5.DEFAULT_THINKC_DIR,
    oracle_exe: Path = build_thinkc5.DEFAULT_ORACLE,
    rebuild_pi: bool = False,
) -> Path:
    t0 = time.time()
    ver_dir = Path("versions") / ver
    work_dir = Path(f"build/_unified_{ver}")
    work_dir.mkdir(parents=True, exist_ok=True)

    is_33 = ver in ("2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1")
    slot_wrappers = build_13_slot_wrappers_33(ver_dir, thinkc_dir) if is_33 else build_10_slot_wrappers(ver_dir, thinkc_dir)
    # IMPORTANT: m68020=False is required for unified builds! THINK C 5.0.1's 68020
    # emitter has a compiler bug where &(*gS_ptr).array[i] computes the index in a3
    # then emits `4870 89b6` (pea.l ([gS_ptr], a0.l, offset)) using garbage a0 instead
    # of a3 (~25 silent memory-corruption sites per binary in 3.3..6.1.2). Pure 68000
    # codegen avoids 68020 memory-indirect addressing completely and is 100% clean.
    cfg = build_thinkc5.CompilerConfig(
        m68020=False,
        separate_strs=(ver in ("1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1")),
    )
    proj_rsrc = build_clean_appl_project_rsrc(thinkc_dir, cfg)
    n_segs = len(slot_wrappers) + 1
    print(f"[{ver}] Building {n_segs}-segment unified app ({len(slot_wrappers)} game CODE segments + ANSI)...")

    work_zip = stage_zip(ver_dir, thinkc_dir, work_dir, slot_wrappers, proj_rsrc, f"unified_{n_segs}seg.zip")
    vfs_out = work_dir / "vfs_out"
    if vfs_out.exists():
        shutil.rmtree(vfs_out)
    vfs_out.mkdir(parents=True, exist_ok=True)
    png_open = work_dir / "phase1_done.png"
    png_compile = work_dir / "after_compile.png"
    png_build = work_dir / "phase2_build.png"

    row_ys = [101, 116, 130, 145, 160, 175, 190]
    steps: list[dict] = [
        {"op": "run_ticks", "ticks": 90},
        {"op": "key_tap", "mac_key": KEY_RETURN[0], "character": KEY_RETURN[1], "hold_ticks": 3, "wait_ticks": 90},
        # Select ANSI (row 3, y=104) and Load Library (Cmd+6), then click row 0 so added .c files land in Seg 1
        {"op": "click", "x": 500, "y": 104, "hold_ticks": 3, "wait_ticks": 15},
        {"op": "key_chord", "modifier_key": 55, "mac_key": 22, "character": 54, "hold_ticks": 3, "wait_ticks": 5000},
    ]
    if is_33:
        steps.append({"op": "drag_click", "x1": 629, "y1": 213, "x2": 629, "y2": 465, "wait_ticks": 25})
    steps.append({"op": "click", "x": 500, "y": 62, "hold_ticks": 3, "wait_ticks": 15})

    if is_33:
        for i in range(12):
            steps.append({"op": "key_chord", "modifier_key": 55, "mac_key": 31, "character": 111, "hold_ticks": 3, "wait_ticks": 35})
            if i < len(row_ys):
                steps.append({"op": "click", "x": 220, "y": row_ys[i], "hold_ticks": 3, "wait_ticks": 12})
            else:
                steps.append({"op": "click", "x": 220, "y": row_ys[-1], "hold_ticks": 3, "wait_ticks": 10})
                for _ in range(i - len(row_ys) + 1):
                    steps.append({"op": "key_tap", "mac_key": KEY_DOWN[0], "character": KEY_DOWN[1], "hold_ticks": 2, "wait_ticks": 6})
            steps.extend([
                {"op": "key_tap", "mac_key": KEY_RETURN[0], "character": KEY_RETURN[1], "hold_ticks": 3, "wait_ticks": 35},
                {"op": "key_chord", "modifier_key": 55, "mac_key": 14, "character": 101, "hold_ticks": 3, "wait_ticks": 25},
                {"op": "key_chord", "modifier_key": 55, "mac_key": 13, "character": 119, "hold_ticks": 3, "wait_ticks": 25},
            ])
        for _ in range(14):
            steps.append({"op": "drag_click", "x1": 500, "y1": 76, "x2": 500, "y2": 385, "wait_ticks": 18})
        steps.append({"op": "screenshot", "path": str(png_open)})
        if ver == "3.1":
            compile_rows = [62, 90, 104, 118, 132, 146, 160, 174, 188, 202, 216, 230, 244, 258, 272]
        else:
            compile_rows = [272, 258, 244, 230, 216, 202, 188, 174, 160, 146, 132, 118, 104, 90, 62]
    else:
        for y in row_ys:
            steps.extend([
                {"op": "key_chord", "modifier_key": 55, "mac_key": 31, "character": 111, "hold_ticks": 3, "wait_ticks": 35},
                {"op": "click", "x": 220, "y": y, "hold_ticks": 3, "wait_ticks": 12},
                {"op": "key_tap", "mac_key": KEY_RETURN[0], "character": KEY_RETURN[1], "hold_ticks": 3, "wait_ticks": 35},
                {"op": "key_chord", "modifier_key": 55, "mac_key": 14, "character": 101, "hold_ticks": 3, "wait_ticks": 25},
                {"op": "key_chord", "modifier_key": 55, "mac_key": 13, "character": 119, "hold_ticks": 3, "wait_ticks": 25},
            ])
        steps.append({"op": "drag_click", "x1": 629, "y1": 213, "x2": 629, "y2": 450, "wait_ticks": 20})
        for _ in range(9):
            steps.append({"op": "drag_click", "x1": 500, "y1": 76, "x2": 500, "y2": 420, "wait_ticks": 15})
        steps.append({"op": "drag_click", "x1": 500, "y1": 160, "x2": 500, "y2": 420, "wait_ticks": 15})
        steps.append({"op": "screenshot", "path": str(png_open)})
        compile_rows = [132, 146, 160, 174, 188, 202, 118, 104, 90, 62]

    for row_y in compile_rows:
        steps.extend([
            {"op": "click", "x": 500, "y": row_y, "hold_ticks": 3, "wait_ticks": 10},
            {"op": "key_chord", "modifier_key": 55, "mac_key": 40, "character": 107, "hold_ticks": 3, "wait_ticks": 45000 if is_33 else 40000},
        ])
    steps.extend([
        {"op": "screenshot", "path": str(png_compile)},
        # Build Application... (Cmd+B) -> type "Out" -> Return
        {"op": "key_chord", "modifier_key": 55, "mac_key": 11, "character": 98, "hold_ticks": 4, "wait_ticks": 12000 if is_33 else 4000},
        {"op": "key_tap", "mac_key": 31, "character": 79, "hold_ticks": 2, "wait_ticks": 4},
        {"op": "key_tap", "mac_key": 32, "character": 117, "hold_ticks": 2, "wait_ticks": 4},
        {"op": "key_tap", "mac_key": 17, "character": 116, "hold_ticks": 2, "wait_ticks": 8},
        {"op": "key_tap", "mac_key": KEY_RETURN[0], "character": KEY_RETURN[1], "hold_ticks": 3, "wait_ticks": 25000 if is_33 else 10000},
        {"op": "screenshot", "path": str(png_build)},
        {"op": "export_vfs", "dir": str(vfs_out), "contains": "Think C/Out"},
    ])
    script_path = work_dir / "unified_script.json"
    script_path.write_text(json.dumps({"steps": steps}, indent=2), encoding="utf-8")
    proc = subprocess.run(
        [
            str(oracle_exe),
            "--image", str(work_zip),
            "--executable", "THINKC/Think C/THINK C 5.0",
            "--steps-per-tick", "2000000",
            "--script", str(script_path),
            "--quiet",
        ],
        capture_output=True, text=True,
    )
    exported_out = vfs_out / "THINKC" / "Think C" / "Out.rsrc"
    if proc.returncode != 0 or not exported_out.exists():
        raise RuntimeError(
            f"Unified compile/link failed (rc={proc.returncode}). Inspect screenshots: {png_compile} / {png_build}\n{proc.stderr[-800:]}"
        )

    # Merge CODE/CREL/DATA/DREL/ZERO/STRS from Out.rsrc with version's non-code resource fork
    code_res = thinkc_unpack.parse_resource_fork(er.unwrap_appledouble(exported_out.read_bytes()))
    base_res_path = ver_dir / "resources" / f"Realmz_{ver}_resources.rsrc"
    merged = thinkc_unpack.parse_resource_fork(er.unwrap_appledouble(base_res_path.read_bytes()))

    code_count = 0
    bad_020_hits = 0
    for (rtype, rid), entry in code_res.items():
        if rtype in (b"CODE", b"CREL", b"DATA", b"DREL", b"ZERO", b"STRS"):
            if rtype == b"CODE" and rid != 0:
                bad_020_hits += entry["data"].count(b"\x48\x70\x89\xb6")
            merged[(rtype, rid)] = entry
            code_count += 1
    if bad_020_hits:
        raise RuntimeError(
            f"[{ver}] Found {bad_020_hits} THINK C 5.0.1 68020 mem-indirect bug(s) (4870 89b6) in CODE! "
            f"Ensure m68020=False."
        )

    out_rsrc.parent.mkdir(parents=True, exist_ok=True)
    out_rsrc.write_bytes(er.build_resource_fork(merged))
    print(
        f"[{ver}] SUCCESS! Built {out_rsrc} ({out_rsrc.stat().st_size:,} B, "
        f"{code_count} code/data resources + {len(merged)-code_count} app resources) in {time.time()-t0:.1f}s!"
    )
    return out_rsrc


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("version", default="1.2.2", nargs="?")
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument("--rebuild-pi", action="store_true")
    ap.add_argument("--package", action="store_true", help="Bundle rebuilt binary with runtime support files from assets/")
    ap.add_argument("--package-dir", type=Path, default=None, help="Output directory for --package (default: build/packages/Realmz <ver>)")
    ap.add_argument("--zip", action="store_true", help="Also create build/releases/Realmz_<ver>_rebuilt.zip (implies --package)")
    args = ap.parse_args()

    out_path = args.out or Path(f"build/Realmz_{args.version}_rebuilt.rsrc")
    build_unified_app(args.version, out_path, rebuild_pi=args.rebuild_pi)
    if args.package or args.zip:
        import package_release
        pkg_dir = package_release.materialize_package(args.version, out_path, args.package_dir)
        print(f"[{args.version}] Packaged full playable release -> {pkg_dir}")
        if args.zip:
            zp = package_release.build_zip(args.version, pkg_dir)
            print(f"[{args.version}] Created release archive -> {zp} ({zp.stat().st_size / 1048576.0:.2f} MB)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
