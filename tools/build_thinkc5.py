#!/usr/bin/env python3
"""
Headless THINK C 5.0.1 build & byte-diff CLI driven via Systemless oracle.

Compiles Classic Mac 68k C sources using the exact THINK C 5.0.1 compiler
(Ref/THINKC/Think C/THINK C 5.0.rsrc) inside Systemless with zero ROM/VM and
zero GUI dialog clicking, exports the built Classic Mac application resource
fork (.rsrc), and optionally diffs segments/functions against Realmz 1.2.2.

Never modifies any file under Ref/.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import zipfile
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import segment_diff
import thinkc_unpack

DEFAULT_THINKC_DIR = Path("Ref/THINKC")
DEFAULT_ORACLE = Path(
    os.environ.get("SYSTEMLESS_ORACLE", r"D:\systemless-oracle\target\fast\centurions-oracle.exe")
)
DEFAULT_WORK_DIR = Path("build/_thinkc_work")
HELLO_REL_DIR = Path("Think C/THINK Demos/Hello")
LEARNOOP_REL_DIR = Path("Think C/THINK Demos/OOP Demos/LearnOOP Folder")
ANSI_REL_RSRC = Path("Think C/C Libraries/ANSI.rsrc")


@dataclass
class CompilerConfig:
    m68020: bool = True         # CNFG[11] bit 1 (0x02): Generate 68020 instructions
    m68881: bool = False        # CNFG[10] bit 6 (0x40): Generate 68881 instructions (OFF -> SANE _FP68K)
    far_data: bool = True       # KIND[2]  bit 7 (0x80) + CNFG[13] bit 0 (0x01): Far DATA + CREL
    far_code: bool = False      # KIND[2]  bit 3 (0x08): Far CODE
    separate_strs: bool = False # KIND[2]  bit 6 (0x40) + CNFG[14] bit 5 (0x20): Separate STRS
    macsbug: bool = False       # CNFG[12] bit 7 (0x80): Macsbug Names
    honor_register: bool = True # CNFG[12] bit 4 (0x10): Honor 'register' first
    global_opt: bool = True     # CNFG[13] bit 7 (0x80): Use Global Optimizer
    always_frames: bool = False # CNFG[12] bit 3 (0x08): Always generate stack frames


def to_mac_cr(data: bytes) -> bytes:
    """Convert CRLF / LF line endings to Classic Mac CR (0x0D) for THINK C."""
    return data.replace(b"\r\n", b"\r").replace(b"\n", b"\r")


def patch_thinkc_menu(raw_ad: bytes) -> bytes:
    """Bind Project -> Build Application... to Cmd+B in an in-memory copy of THINK C 5.0.rsrc."""
    buf = bytearray(raw_ad)
    needle = b"\x12Build Application\xc9\x00\x00\x00\x00"
    idx = buf.find(needle)
    if idx == -1:
        raise RuntimeError("Could not locate 'Build Application...' in THINK C 5.0 MENU 5")
    buf[idx + len(needle) - 3] = ord("B")
    return bytes(buf)


HELLO_CNFG6_BASELINE = bytes.fromhex("0000000000000000220011ccc778400000714c340071496c")


def patch_project_rsrc(
    orig_ad: bytes,
    cfg: CompilerConfig,
    *,
    use_hello_cnfg_baseline: bool = False,
    move_indx_to_seg3: list[int] | None = None,
) -> bytes:
    """Patch CNFG 6, KIND 0, and optional INDX 0 segment assignments in a THINK C 5.0.1 project."""
    ne = struct.unpack(">H", orig_ad[24:26])[0]
    rsrc_off = rsrc_len = None
    for i in range(ne):
        eid, off, ln = struct.unpack(">III", orig_ad[26 + i * 12 : 38 + i * 12])
        if eid == 2:
            rsrc_off, rsrc_len = off, ln
            break
    if rsrc_off is None or rsrc_len is None:
        raise ValueError("Project file is missing AppleDouble resource fork entry (id=2)")

    buf = bytearray(orig_ad)
    rsrc = buf[rsrc_off : rsrc_off + rsrc_len]
    data_off, map_off, _, _ = struct.unpack(">IIII", rsrc[:16])
    tl_off, _ = struct.unpack(">HH", rsrc[map_off + 24 : map_off + 28])
    tl = map_off + tl_off
    nt = struct.unpack(">H", rsrc[tl : tl + 2])[0] + 1

    found_cnfg = False
    found_kind = False
    for i in range(nt):
        rtype, cnt, roff = struct.unpack(">4sHH", rsrc[tl + 2 + i * 8 : tl + 10 + i * 8])
        for j in range(cnt + 1):
            r = tl + roff + j * 12
            rid, _, attr_doff, _ = struct.unpack(">HhII", rsrc[r : r + 12])
            doff = attr_doff & 0xFFFFFF
            rlen = struct.unpack(">I", rsrc[data_off + doff : data_off + doff + 4])[0]
            pos = rsrc_off + data_off + doff + 4

            if rtype == b"CNFG" and rid == 6:
                c = bytearray(HELLO_CNFG6_BASELINE if (use_hello_cnfg_baseline and len(HELLO_CNFG6_BASELINE) == rlen) else buf[pos : pos + rlen])
                # 68881
                c[10] = (c[10] | 0x40) if cfg.m68881 else (c[10] & ~0x40)
                # 68020
                c[11] = (c[11] | 0x02) if cfg.m68020 else (c[11] & ~0x02)
                # Macsbug Names, Honor 'register' first, Always generate stack frames
                c[12] = (c[12] | 0x80) if cfg.macsbug else (c[12] & ~0x80)
                c[12] = (c[12] | 0x10) if cfg.honor_register else (c[12] & ~0x10)
                c[12] = (c[12] | 0x08) if cfg.always_frames else (c[12] & ~0x08)
                # Far DATA compiler flag + Global Optimizer
                c[13] = (c[13] | 0x01) if cfg.far_data else (c[13] & ~0x01)
                c[13] = (c[13] | 0x80) if cfg.global_opt else (c[13] & ~0x80)
                # Separate STRS compiler flag
                c[14] = (c[14] | 0x20) if cfg.separate_strs else (c[14] & ~0x20)
                buf[pos : pos + rlen] = c
                found_cnfg = True
            elif rtype == b"KIND" and rid == 0:
                k = bytearray(buf[pos : pos + rlen])
                k[2] = (k[2] | 0x80) if cfg.far_data else (k[2] & ~0x80)
                k[2] = (k[2] | 0x08) if cfg.far_code else (k[2] & ~0x08)
                k[2] = (k[2] | 0x40) if cfg.separate_strs else (k[2] & ~0x40)
                buf[pos : pos + rlen] = k
                found_kind = True
            elif rtype == b"INDX" and rid == 0 and move_indx_to_seg3:
                for entry_idx in move_indx_to_seg3:
                    epos = pos + entry_idx * 64
                    if epos + 64 <= pos + rlen:
                        buf[epos + 60] = 2  # 1-based segment index 2
                        buf[epos + 61] = 3  # CODE resource ID 3

    if not (found_cnfg and found_kind):
        raise RuntimeError(f"Expected CNFG 6 and KIND 0 in project template (found_cnfg={found_cnfg}, found_kind={found_kind})")
    return bytes(buf)


def ensure_base_zip(thinkc_dir: Path, work_dir: Path) -> Path:
    """Create or reuse a cached AppleDouble base ZIP of THINK C 5.0.1."""
    work_dir.mkdir(parents=True, exist_ok=True)
    base_zip = work_dir / "base_thinkc5.zip"
    tc5_rsrc = thinkc_dir / "Think C" / "THINK C 5.0.rsrc"
    if not tc5_rsrc.exists():
        raise FileNotFoundError(f"THINK C 5.0.1 compiler not found at {tc5_rsrc}")

    if base_zip.exists() and base_zip.stat().st_mtime >= tc5_rsrc.stat().st_mtime:
        return base_zip

    tc5_patched = patch_thinkc_menu(tc5_rsrc.read_bytes())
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


def _collect_inc_dirs(src_path: Path, include_dirs: list[Path] | None) -> list[Path]:
    """Build ordered include search list; auto-add sibling ../src when src_path is in harness/."""
    inc_list: list[Path] = []
    for d in include_dirs or []:
        if d.exists() and d not in inc_list:
            inc_list.append(d)
    if src_path.parent.exists() and src_path.parent not in inc_list:
        inc_list.append(src_path.parent)
    if src_path.parent.name == "harness":
        sibling_src = src_path.parent.parent / "src"
        if sibling_src.exists() and sibling_src not in inc_list:
            inc_list.append(sibling_src)
    return inc_list


_INCLUDE_C_RE = re.compile(r'^\s*#\s*include\s+"([^"]+\.c)"', re.MULTILINE)


def _stage_includes(
    zf: zipfile.ZipFile,
    inc_list: list[Path],
    source_blobs: list[bytes],
    rsrc_bytes: bytes,
    reserved_names: set[str],
) -> int:
    """Stage all *.h files and any #include "*.c" files from inc_list into THINKC/Think C/.

    Returns total byte size of staged included .c files (for compile wait_ticks scaling).
    """
    staged: set[str] = set(reserved_names)
    scan_queue: list[bytes] = list(source_blobs)

    for inc_dir in inc_list:
        for hdr in sorted(inc_dir.glob("*.h")):
            if hdr.name in staged:
                continue
            data = to_mac_cr(hdr.read_bytes())
            zf.writestr(f"THINKC/Think C/{hdr.name}", data)
            zf.writestr(f"__MACOSX/THINKC/Think C/._{hdr.name}", rsrc_bytes)
            staged.add(hdr.name)
            scan_queue.append(data)

    staged_c_bytes = 0
    idx = 0
    while idx < len(scan_queue):
        txt = scan_queue[idx].decode("latin1", errors="replace").replace("\r", "\n")
        idx += 1
        for inc_name in _INCLUDE_C_RE.findall(txt):
            base_name = Path(inc_name).name
            if base_name in staged:
                continue
            for inc_dir in inc_list:
                cand = inc_dir / base_name
                if cand.is_file():
                    data = to_mac_cr(cand.read_bytes())
                    zf.writestr(f"THINKC/Think C/{base_name}", data)
                    zf.writestr(f"__MACOSX/THINKC/Think C/._{base_name}", rsrc_bytes)
                    staged.add(base_name)
                    staged_c_bytes += len(data)
                    scan_queue.append(data)
                    break
    return staged_c_bytes


def build_application(
    src_path: Path,
    out_rsrc: Path,
    *,
    globals_src: Path | None = None,
    src2_path: Path | None = None,
    stubs_src: Path | None = None,
    multi_segment: bool = False,
    include_dirs: list[Path] | None = None,
    cfg: CompilerConfig | None = None,
    thinkc_dir: Path = DEFAULT_THINKC_DIR,
    oracle_exe: Path = DEFAULT_ORACLE,
    work_dir: Path = DEFAULT_WORK_DIR,
    compile_ticks: int = 300,
    link_ticks: int = 360,
    save_screenshot: Path | None = None,
) -> dict:
    """Compile C source(s) with THINK C 5.0.1 in Systemless and export the built .rsrc.

    When multi_segment=True (or stubs_src/src2_path is provided):
      - Segment 1 (CODE 2): src_path (LearnOOP.c) + optional src2_path (LearnOOPShapes.c)
      - Segment 2 (CODE 3): ANSI library + stubs_src/globals_src (windowUtils.c)
      Every call from CODE 2 into ANSI or stubs_src compiles to a real cross-segment
      `jsr d16(a5)` (4ead xxxx) jump-table call, and globals in CODE 3 emit real CREL 2 fixups.
    """
    t0 = time.perf_counter()
    cfg = cfg or CompilerConfig()
    if not oracle_exe.exists():
        raise FileNotFoundError(f"Systemless oracle not found at {oracle_exe}")

    use_multiseg = multi_segment or (stubs_src is not None) or (src2_path is not None)
    base_zip = ensure_base_zip(thinkc_dir, work_dir)
    work_zip = work_dir / "build_image.zip"
    shutil.copy2(base_zip, work_zip)

    vfs_dir = work_dir / "vfs_out"
    if vfs_dir.exists():
        shutil.rmtree(vfs_dir)
    err_png = save_screenshot or (work_dir / "last_build.png")

    if use_multiseg:
        oop_dir = thinkc_dir / LEARNOOP_REL_DIR
        c_rsrc = (oop_dir / "LearnOOP.c.rsrc").read_bytes()
        ansi_rsrc = (thinkc_dir / ANSI_REL_RSRC).read_bytes()
        proj_bytes = patch_project_rsrc(
            (oop_dir / "LearnOOP.π.rsrc").read_bytes(),
            cfg,
            use_hello_cnfg_baseline=True,
            move_indx_to_seg3=[4],  # windowUtils.c -> CODE 3 alongside ANSI
        )
        c1_src = to_mac_cr(src_path.read_bytes())
        c2_src = to_mac_cr(src2_path.read_bytes()) if src2_path else b"void _dummy_slot2(void);\rvoid _dummy_slot2(void) {}\r"
        seg3_file = stubs_src or globals_src
        seg3_src = (
            to_mac_cr(seg3_file.read_bytes())
            if seg3_file
            else b"void main(void) {}\r"
        )

        inc_list = _collect_inc_dirs(src_path, include_dirs)
        with zipfile.ZipFile(work_zip, "a", compression=zipfile.ZIP_STORED) as zf:
            zf.writestr("THINKC/Think C/0Multi.pi", b"")
            zf.writestr("__MACOSX/THINKC/Think C/._0Multi.pi", proj_bytes)
            zf.writestr("THINKC/Think C/ANSI", b"")
            zf.writestr("__MACOSX/THINKC/Think C/._ANSI", ansi_rsrc)
            zf.writestr("THINKC/Think C/LearnOOP.c", c1_src)
            zf.writestr("__MACOSX/THINKC/Think C/._LearnOOP.c", c_rsrc)
            zf.writestr("THINKC/Think C/LearnOOPShapes.c", c2_src)
            zf.writestr("__MACOSX/THINKC/Think C/._LearnOOPShapes.c", c_rsrc)
            zf.writestr("THINKC/Think C/windowUtils.c", seg3_src)
            zf.writestr("__MACOSX/THINKC/Think C/._windowUtils.c", c_rsrc)
            staged_c_bytes = _stage_includes(
                zf,
                inc_list,
                [c1_src, c2_src, seg3_src],
                c_rsrc,
                {"LearnOOP.c", "LearnOOPShapes.c", "windowUtils.c"},
            )

        total_c_bytes = len(c1_src) + len(c2_src) + len(seg3_src) + staged_c_bytes
        steps = [
            {"op": "run_ticks", "ticks": 90},
            {"op": "key_tap", "mac_key": 36, "character": 13, "hold_ticks": 3, "wait_ticks": 120},
            # Bring Up To Date (Cmd+U) -> reloads ANSI + compiles all 3 .c files across CODE 2 & CODE 3
            {"op": "key_chord", "modifier_key": 55, "mac_key": 32, "character": 117, "hold_ticks": 4, "wait_ticks": max(2400, compile_ticks * 3, total_c_bytes // 3)},
            # Project -> Build Application... (Cmd+B) -> Out -> Return
            {"op": "key_chord", "modifier_key": 55, "mac_key": 11, "character": 98, "hold_ticks": 4, "wait_ticks": 300},
            {"op": "key_tap", "mac_key": 31, "character": 79, "hold_ticks": 2, "wait_ticks": 4},
            {"op": "key_tap", "mac_key": 32, "character": 117, "hold_ticks": 2, "wait_ticks": 4},
            {"op": "key_tap", "mac_key": 17, "character": 116, "hold_ticks": 2, "wait_ticks": 8},
            {"op": "key_tap", "mac_key": 36, "character": 13, "hold_ticks": 3, "wait_ticks": max(420, link_ticks)},
            {"op": "screenshot", "path": str(err_png)},
            {"op": "export_vfs", "dir": str(vfs_dir), "contains": "Think C/Out"},
        ]
    else:
        hello_dir = thinkc_dir / HELLO_REL_DIR
        proj_bytes = patch_project_rsrc((hello_dir / "Hello project.rsrc").read_bytes(), cfg)
        carre_rsrc = (hello_dir / "carre.c.rsrc").read_bytes()
        hello_rsrc = (hello_dir / "hello.c.rsrc").read_bytes()

        hello_c = to_mac_cr(src_path.read_bytes())
        carre_c = to_mac_cr(globals_src.read_bytes()) if globals_src else b"void dummy_carre(void) {}\r"

        inc_list = _collect_inc_dirs(src_path, include_dirs)
        with zipfile.ZipFile(work_zip, "a", compression=zipfile.ZIP_STORED) as zf:
            zf.writestr("THINKC/Think C/0Hello.pi", b"")
            zf.writestr("__MACOSX/THINKC/Think C/._0Hello.pi", proj_bytes)
            zf.writestr("THINKC/Think C/carre.c", carre_c)
            zf.writestr("__MACOSX/THINKC/Think C/._carre.c", carre_rsrc)
            zf.writestr("THINKC/Think C/hello.c", hello_c)
            zf.writestr("__MACOSX/THINKC/Think C/._hello.c", hello_rsrc)
            staged_c_bytes = _stage_includes(
                zf,
                inc_list,
                [hello_c, carre_c],
                hello_rsrc,
                {"hello.c", "carre.c"},
            )

        steps = [
            {"op": "run_ticks", "ticks": 90},
            # Open 0Hello.pi from Standard File dialog (top entry selected)
            {"op": "key_tap", "mac_key": 36, "character": 13, "hold_ticks": 3, "wait_ticks": 120},
            # Select carre.c (row 2) and Compile (Cmd+K)
            {"op": "click", "x": 465, "y": 73, "hold_ticks": 3, "wait_ticks": 10},
            {"op": "key_chord", "modifier_key": 55, "mac_key": 40, "character": 107, "hold_ticks": 4, "wait_ticks": 180},
            # Select hello.c (row 3) and Compile (Cmd+K)
            {"op": "click", "x": 465, "y": 88, "hold_ticks": 3, "wait_ticks": 10},
            {"op": "key_chord", "modifier_key": 55, "mac_key": 40, "character": 107, "hold_ticks": 4, "wait_ticks": max(compile_ticks, (len(hello_c) + staged_c_bytes) // 3)},
            # Project -> Build Application... (patched to Cmd+B) -> type "Out" -> Return
            {"op": "key_chord", "modifier_key": 55, "mac_key": 11, "character": 98, "hold_ticks": 4, "wait_ticks": 260},
            {"op": "key_tap", "mac_key": 31, "character": 79, "hold_ticks": 2, "wait_ticks": 4},
            {"op": "key_tap", "mac_key": 32, "character": 117, "hold_ticks": 2, "wait_ticks": 4},
            {"op": "key_tap", "mac_key": 17, "character": 116, "hold_ticks": 2, "wait_ticks": 8},
            {"op": "key_tap", "mac_key": 36, "character": 13, "hold_ticks": 3, "wait_ticks": link_ticks},
            {"op": "screenshot", "path": str(err_png)},
            {"op": "export_vfs", "dir": str(vfs_dir), "contains": "Think C/Out"},
        ]
    script_path = work_dir / "build_script.json"
    script_path.write_text(json.dumps({"steps": steps}, indent=2), encoding="utf-8")

    proc = subprocess.run(
        [
            str(oracle_exe),
            "--image",
            str(work_zip),
            "--executable",
            "THINKC/Think C/THINK C 5.0",
            "--script",
            str(script_path),
            "--quiet",
        ],
        capture_output=True,
        text=True,
    )
    if proc.returncode != 0:
        raise RuntimeError(
            f"Systemless oracle failed (exit {proc.returncode}). Screenshot: {err_png}\n"
            f"stderr: {proc.stderr[-1000:]}"
        )

    exported = vfs_dir / "THINKC" / "Think C" / "Out.rsrc"
    if not exported.exists():
        raise RuntimeError(
            f"THINK C 5.0.1 did not emit Out.rsrc (likely compile or link error). "
            f"Inspect screenshot: {err_png}"
        )

    out_rsrc.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(exported, out_rsrc)
    res = thinkc_unpack.parse_resource_fork(out_rsrc.read_bytes())
    elapsed = round(time.perf_counter() - t0, 2)

    return {
        "out_rsrc": str(out_rsrc),
        "elapsed_sec": elapsed,
        "resources": {
            f"{t.decode('latin1').strip()}:{rid}": len(info["data"])
            for (t, rid), info in sorted(res.items())
        },
        "parsed": res,
    }


def parse_slice_spec(spec: str) -> tuple[int, int, int]:
    """Parse 'seg:off:len' where off and len accept hex (0x...) or decimal."""
    parts = spec.split(":")
    if len(parts) != 3:
        raise ValueError(f"Expected seg:off:len, got {spec!r}")
    return int(parts[0], 0), int(parts[1], 0), int(parts[2], 0)


def load_crel_mask_from_bytes(crel: bytes, code_len: int) -> set[int]:
    masked: set[int] = set()
    for pos in range(0, len(crel), 2):
        off = struct.unpack_from(">H", crel, pos)[0] & ~1
        for k in range(4):
            if 0 <= off + k < code_len:
                masked.add(off + k)
    return masked


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Build Classic Mac 68k code with THINK C 5.0.1 via Systemless and diff against Realmz 1.2.2"
    )
    parser.add_argument("--src", type=Path, required=True, help="Primary C source file (CODE 2)")
    parser.add_argument("--src2", type=Path, help="Optional second C source file in CODE 2 (enables multi-segment mode)")
    parser.add_argument("--globals-src", type=Path, help="Optional secondary C source file for extern globals")
    parser.add_argument("--stubs-src", type=Path, help="Optional CODE 3 stubs+globals+main C file (enables multi-segment mode with ANSI)")
    parser.add_argument("--multi-segment", action="store_true", help="Use 2-segment LearnOOP+ANSI template (CODE 2 target, CODE 3 ANSI+stubs)")
    parser.add_argument("--include-dir", type=Path, action="append", default=[], help="Directory containing .h/.c includes")
    parser.add_argument("--out", type=Path, default=Path("build/thinkc5_out.rsrc"), help="Output .rsrc path")
    parser.add_argument("--extract-code", type=Path, help="Optional directory to write CODE_*.bin and CREL_*.bin")

    # Compiler/linker options (defaults match fingerprinted Realmz 1.2.2 flags)
    parser.add_argument("--no-m68020", action="store_true", help="Disable 68020 codegen")
    parser.add_argument("--m68881", action="store_true", help="Enable 68881 FPU codegen (default OFF -> SANE)")
    parser.add_argument("--no-far-data", action="store_true", help="Disable Far DATA (default ON)")
    parser.add_argument("--far-code", action="store_true", help="Enable Far CODE (default OFF)")
    parser.add_argument("--macsbug", action="store_true", help="Enable Macsbug symbols (default OFF)")
    parser.add_argument("--no-honor-register", action="store_true", help="Disable Honor 'register' first")
    parser.add_argument("--no-global-opt", action="store_true", help="Disable THINK C Global Optimizer (default ON)")
    parser.add_argument("--always-frames", action="store_true", help="Always generate stack frames")

    # Verification / diff options
    parser.add_argument("--check-code1", action="store_true", help="Verify CODE 1 body (1198B) matches Realmz 1.2.2")
    parser.add_argument("--diff-segment", type=int, help="Diff rebuilt CODE 2 against extracted/code/CODE_<N>.bin")
    parser.add_argument("--diff-orig-slice", type=str, help="Diff original slice seg:off:len (e.g. 9:0x14a6:56)")
    parser.add_argument("--diff-rebuilt-slice", type=str, help="Diff rebuilt slice seg:off:len (e.g. 2:0x52:56)")
    parser.add_argument(
        "--diff-slice",
        action="append",
        default=[],
        help="Repeatable slice diff: [label@]origSeg:origOff:len=rebSeg:rebOff:len",
    )
    parser.add_argument("--ignore-crel", action="store_true", help="Mask 4-byte CREL relocation slots during diff")
    parser.add_argument("--ignore-jt", action="store_true", help="Mask 2-byte jump-table offsets in jsr d16(a5) calls during diff")
    parser.add_argument("--oracle", type=Path, default=DEFAULT_ORACLE, help="Path to centurions-oracle.exe")
    parser.add_argument("--compile-ticks", type=int, default=300, help="Systemless ticks to wait for hello.c compile")
    parser.add_argument("--link-ticks", type=int, default=360, help="Systemless ticks to wait for Build Application")
    parser.add_argument("--screenshot", type=Path, help="Optional path to save end-of-build screenshot")
    args = parser.parse_args()

    cfg = CompilerConfig(
        m68020=not args.no_m68020,
        m68881=args.m68881,
        far_data=not args.no_far_data,
        far_code=args.far_code,
        macsbug=args.macsbug,
        honor_register=not args.no_honor_register,
        global_opt=not args.no_global_opt,
        always_frames=args.always_frames,
    )

    result = build_application(
        args.src,
        args.out,
        globals_src=args.globals_src,
        src2_path=args.src2,
        stubs_src=args.stubs_src,
        multi_segment=args.multi_segment,
        include_dirs=args.include_dir,
        cfg=cfg,
        oracle_exe=args.oracle,
        compile_ticks=args.compile_ticks,
        link_ticks=args.link_ticks,
        save_screenshot=args.screenshot,
    )
    res = result["parsed"]
    c1 = res.get((b"CODE", 1), {}).get("data", b"")
    c2 = res.get((b"CODE", 2), {}).get("data", b"")
    crel2 = res.get((b"CREL", 2), {}).get("data", b"")

    print(
        f"Built {args.out} in {result['elapsed_sec']:.2f}s "
        f"(CODE 1={len(c1)}B, CODE 2={len(c2)}B, CREL 2={len(crel2)}B [{len(crel2)//2} fixups])"
    )

    if args.extract_code:
        args.extract_code.mkdir(parents=True, exist_ok=True)
        for (rtype, rid), info in sorted(res.items()):
            if rtype in (b"CODE", b"CREL", b"DATA", b"ZERO", b"DREL"):
                fname = f"{rtype.decode('ascii')}_{rid:02d}.bin"
                (args.extract_code / fname).write_bytes(info["data"])

    exit_code = 0

    if args.check_code1:
        orig_c1 = Path("extracted/code/CODE_01.bin").read_bytes()
        rep = segment_diff.diff_segments(orig_c1, c1, skip_header=16)
        status = "EXACT MATCH" if rep["exact_match"] else "MISMATCH"
        print(
            f"CODE 01 body: {status} — {rep['matched_bytes']} / {rep['compared_bytes']} bytes "
            f"({rep['match_percent']:.2f}%)"
        )
        if not rep["exact_match"]:
            exit_code = 1

    if args.diff_segment is not None:
        orig = Path(f"extracted/code/CODE_{args.diff_segment:02d}.bin").read_bytes()
        crel_mask = (
            segment_diff.load_crel_mask(Path(f"extracted/data/CREL_{args.diff_segment:02d}.bin"), len(orig))
            if args.ignore_crel
            else set()
        )
        rep = segment_diff.diff_segments(orig, c2, crel_mask=crel_mask)
        status = "EXACT MATCH" if rep["exact_match"] else "MISMATCH"
        print(
            f"CODE {args.diff_segment:02d} vs rebuilt CODE 02: {status} — "
            f"{rep['matched_bytes']} / {rep['compared_bytes']} bytes ({rep['match_percent']:.2f}%)"
        )
        if not rep["exact_match"]:
            exit_code = 1

    slice_pairs: list[tuple[str, str, str]] = []
    if args.diff_orig_slice and args.diff_rebuilt_slice:
        slice_pairs.append(("", args.diff_orig_slice, args.diff_rebuilt_slice))
    for item in args.diff_slice:
        label = ""
        rest = item
        if "@" in item:
            label, rest = item.split("@", 1)
        orig_s, reb_s = rest.split("=", 1)
        slice_pairs.append((label, orig_s, reb_s))

    for label, orig_s, reb_s in slice_pairs:
        oseg, ooff, olen = parse_slice_spec(orig_s)
        rseg, roff, rlen = parse_slice_spec(reb_s)
        orig_full = Path(f"extracted/code/CODE_{oseg:02d}.bin").read_bytes()
        reb_full = res[(b"CODE", rseg)]["data"]
        orig_slice = orig_full[ooff : ooff + olen]
        reb_slice = reb_full[roff : roff + rlen]

        crel_mask: set[int] = set()
        if args.ignore_crel:
            full_mask = segment_diff.load_crel_mask(Path(f"extracted/data/CREL_{oseg:02d}.bin"), len(orig_full))
            crel_mask |= {m - ooff for m in full_mask if ooff <= m < ooff + olen}
        if args.ignore_jt:
            crel_mask |= segment_diff.load_jt_mask(orig_slice)

        rep = segment_diff.diff_segments(orig_slice, reb_slice, crel_mask=crel_mask)
        status = "EXACT MATCH" if rep["exact_match"] else "MISMATCH"
        prefix = f"[{label}] " if label else ""
        print(
            f"{prefix}CODE {oseg:02d}+0x{ooff:04X} ({olen}B) vs rebuilt CODE {rseg:02d}+0x{roff:04X} ({rlen}B): "
            f"{status} — {rep['matched_bytes']} / {rep['compared_bytes']} bytes ({rep['match_percent']:.2f}%)"
        )
        for s in rep["snippets"]:
            print(f"  Diff @ {s['offset']}: orig={s['orig_hex']} vs rebuilt={s['rebuilt_hex']}")
            for ln in s["orig_disasm"][:4]:
                print("    ORIG:", ln)
            for ln in s["rebuilt_disasm"][:4]:
                print("    REBT:", ln)
        if not rep["exact_match"]:
            exit_code = 1

    return exit_code


if __name__ == "__main__":
    sys.exit(main())
