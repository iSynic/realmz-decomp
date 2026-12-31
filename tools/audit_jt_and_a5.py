#!/usr/bin/env python3
"""Comprehensive binary-ground-truth auditor for Realmz (1.2.2 - 6.1.2).

Closes decompilation-stitching blind spots across all 6 versions:
  1. Jump-Table & Arity Audit of EVERY `#define fnA fnB` in `prototypes.h`:
     - Verifies each `#define fnA fnB` against the original binary's CODE segments
       + CODE 0 jump table (THINK C for 1.2.2-5.1.5, CodeWarrior 68k for 6.1.2).
     - Checks whether caller functions in the original binary actually call `fnB`'s
       original `(CODE seg, offset)`, and reports unmatched original callees when not.
     - Checks parameter count mismatches between `fnA` call sites and `fnB`'s C definition.
  2. True A5-Offset Global Alias Collision Audit:
     - Attributes C globals to exact original A5 offsets via trap-anchored binary
       alignment (GetNewControl, GetNew[C]Window, GetPicture, GetCCursor, GetPixPat,
       GetNewDialog, SetRect, SetPort, FindControl, Show/Hide/HiliteControl,
       SetCtlValue/GetCtlValue, PtInRect, Erase/Frame/Invert/PaintRect, DrawPicture,
       SetCCursor) + docs/globals_map.json + A5 comments.
     - Compares original CODE vs rebuilt CODE (`build/Realmz_<ver>_rebuilt.rsrc`)
       across trap-matched functions to detect split globals (same orig A5 offset
       mapped to 2+ distinct rebuilt A5 offsets, even when both are read AND written).
  3. Control-ID & FindControl / SetPort / GlobalToLocal Audit:
     - Verifies every `GetNewControl(id, win)` assignment against original binary
       trap `0xA9BE` (catching wrong IDs, swapped ControlHandles, unaliased handles).
     - Audits `FindControl`, `PtInRect`, `GlobalToLocal`, and `SetPort` in UI/combat
       event loops for port/window mismatches (both static and vs original binary
       `SetPort` 0xA873 A5 offsets) and coordinate-space bugs.

Usage:
  python tools/audit_jt_and_a5.py --all
  python tools/audit_jt_and_a5.py 1.2.2 2.0.4
  python tools/audit_jt_and_a5.py --all --json
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

import capstone

ROOT = Path(__file__).resolve().parent.parent
TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import cw68k_unpack
import thinkc_unpack

ALL_VERSIONS = ["1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"]
CW68K_VERSIONS = {"6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"}

# Priority UI / combat event loop files for Pillar 3
PRIORITY_UI_FILES = {
    "combat.c",
    "combatinfo-combatchoice.c",
    "buttonchoice.c",
    "items.c",
    "booty.c",
    "openmain.c",
    "flashrange-loaddoor.c",
    "main.c",
    "shop.c",
    "shop2.c",
    "castspell.c",
    "spellselect.c",
    "viewcharacter.c",
    "viewchar.c",
}

# Mac Toolbox A-line traps relevant to anchor attribution & UI auditing
TRAP_NAMES: dict[int, str] = {
    0xA873: "SetPort",
    0xA874: "GetPort",
    0xA871: "GlobalToLocal",
    0xA870: "LocalToGlobal",
    0xA8AD: "PtInRect",
    0xA8A7: "SetRect",
    0xA8A1: "FrameRect",
    0xA8A2: "PaintRect",
    0xA8A3: "EraseRect",
    0xA8A4: "InvertRect",
    0xA8A5: "FillRect",
    0xA8F6: "DrawPicture",
    0xA912: "InitWindows",
    0xA913: "GetNewWindow",
    0xA914: "NewWindow",
    0xA915: "ShowWindow",
    0xA916: "HideWindow",
    0xA91F: "SelectWindow",
    0xA92D: "DisposeWindow",
    0xA92E: "CloseWindow",
    0xA954: "NewControl",
    0xA955: "DisposeControl",
    0xA957: "ShowControl",
    0xA958: "HideControl",
    0xA959: "MoveControl",
    0xA95D: "HiliteControl",
    0xA960: "GetCtlValue",
    0xA963: "SetCtlValue",
    0xA964: "SetCtlMin",
    0xA965: "SetCtlMax",
    0xA968: "TrackControl",
    0xA96C: "FindControl",
    0xA96D: "DrawControls",
    0xA97C: "GetNewDialog",
    0xA981: "DrawDialog",
    0xA982: "CloseDialog",
    0xA983: "DisposDialog",
    0xA991: "ModalDialog",
    0xA9BC: "GetPicture",
    0xA9BD: "GetNewWindow",
    0xA9BE: "GetNewControl",
    0xAA07: "GetPixPat",
    0xAA1B: "GetCCursor",
    0xAA1C: "SetCCursor",
    0xAA26: "DisposCCursor",
    0xAA46: "GetNewCWindow",
}

# Standard toolbox glue macros in prototypes.h (not game function redirects)
TOOLBOX_GLUE_MACROS = {
    "REALMZ_PROTOTYPES_H",
    "GetIndString",
    "NumToString",
    "StringToNum",
    "GetFInfo",
    "SetFInfo",
    "SetSoundVol",
    "GetSoundVol",
    "HandToHand",
    "DIBadMount",
    "FSOpen",
    "FSClose",
    "FSRead",
    "GetVInfo",
    "GetVol",
    "SetVol",
    "GetEOF",
    "SetFPos",
    "HGetVol",
    "NGetTrapAddress",
    "GetPtrSize",
    "GetHandleSize",
    "Gestalt",
    "FindFolder",
}

C_KEYWORDS = {
    "if", "else", "for", "while", "do", "switch", "case", "default", "break",
    "continue", "return", "goto", "sizeof", "typedef", "struct", "union",
    "enum", "extern", "static", "register", "auto", "const", "volatile",
    "void", "char", "short", "int", "long", "float", "double", "signed",
    "unsigned", "Boolean", "TRUE", "FALSE", "NULL", "NIL",
}

_CAPSTONE = capstone.Cs(
    capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020
)


# ---------------------------------------------------------------------------
# Source preprocessing helpers
# ---------------------------------------------------------------------------

def strip_comments(code: str) -> str:
    code = re.sub(r"/\*[\s\S]*?\*/", lambda m: "\n" * m.group(0).count("\n"), code)
    code = re.sub(r"//[^\n]*", "", code)
    return code


def filter_unified_lines(text: str) -> list[str]:
    """Return lines with non-REALMZ_UNIFIED_BUILD branches blanked (1-based line numbers preserved)."""
    out: list[str] = []
    stack: list[tuple[bool, bool]] = []
    for line in text.splitlines():
        st = line.strip()
        if st.startswith("#ifdef REALMZ_UNIFIED_BUILD") or st.startswith("#if defined(REALMZ_UNIFIED_BUILD)"):
            parent_active = all(a for _, a in stack)
            stack.append((True, parent_active))
            out.append("")
            continue
        if st.startswith("#ifndef REALMZ_UNIFIED_BUILD"):
            stack.append((True, False))
            out.append("")
            continue
        if st.startswith("#if"):
            parent_active = all(a for _, a in stack)
            stack.append((False, parent_active))
            out.append("")
            continue
        if st.startswith("#else"):
            if stack:
                is_u, was_active = stack.pop()
                parent_active = all(a for _, a in stack)
                if is_u:
                    stack.append((True, parent_active and not was_active))
                else:
                    stack.append((False, parent_active))
            out.append("")
            continue
        if st.startswith("#endif"):
            if stack:
                stack.pop()
            out.append("")
            continue
        if all(a for _, a in stack):
            out.append(line)
        else:
            out.append("")
    return out


def active_c_files(src: Path) -> list[Path]:
    out: list[Path] = []
    if not src.exists():
        return out
    for p in sorted(src.glob("*.c")):
        if p.name.startswith("seg") and p.name.endswith(".c"):
            continue
        if p.name.startswith("globals"):
            continue
        if p.name.endswith("_stubs.c"):
            continue
        out.append(p)
    return out


def split_top_level_args(arg_str: str) -> list[str]:
    s = arg_str.strip()
    if not s:
        return []
    args: list[str] = []
    depth = 0
    in_str: str | None = None
    start = 0
    i = 0
    while i < len(s):
        c = s[i]
        if in_str:
            if c == "\\":
                i += 2
                continue
            if c == in_str:
                in_str = None
        else:
            if c in ('"', "'"):
                in_str = c
            elif c in "([":
                depth += 1
            elif c in ")]":
                depth -= 1
            elif c == "," and depth == 0:
                args.append(s[start:i].strip())
                start = i + 1
        i += 1
    args.append(s[start:].strip())
    return args


def count_args(arg_str: str) -> int:
    s = arg_str.strip()
    if not s:
        return 0
    return len(split_top_level_args(s))


def extract_balanced_call(text: str, open_paren_pos: int) -> tuple[str, int] | None:
    """Given index of '(' in text, return (inner_args, close_paren_index) or None."""
    depth = 1
    in_str: str | None = None
    j = open_paren_pos + 1
    n = len(text)
    while j < n and depth > 0:
        c = text[j]
        if in_str:
            if c == "\\":
                j += 2
                continue
            if c == in_str:
                in_str = None
        else:
            if c in ('"', "'"):
                in_str = c
            elif c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
        j += 1
    if depth != 0:
        return None
    return text[open_paren_pos + 1 : j - 1], j - 1


def clean_var_expr(expr: str) -> str | None:
    """Extract canonical base global variable identifier from a C expression like `&rect` or `(WindowPtr)mainwin`."""
    s = expr.strip()
    # Strip outer parens and C casts
    for _ in range(4):
        s = re.sub(r"^\(\s*[A-Za-z_][\w\s\*]*\)\s*", "", s).strip()
        if s.startswith("(") and s.endswith(")"):
            # verify balanced
            d = 0
            ok = True
            for k, ch in enumerate(s):
                if ch == "(":
                    d += 1
                elif ch == ")":
                    d -= 1
                    if d == 0 and k != len(s) - 1:
                        ok = False
                        break
            if ok:
                s = s[1:-1].strip()
                continue
        break
    if s.startswith("&"):
        s = s[1:].strip()
    m = re.match(r"^([A-Za-z_]\w*)$", s)
    if m and m.group(1) not in C_KEYWORDS:
        return m.group(1)
    return None


# ---------------------------------------------------------------------------
# Disassembly helpers
# ---------------------------------------------------------------------------

@dataclass
class Insn:
    addr: int
    size: int
    mnemonic: str
    op_str: str
    trap: int | None = None  # 0xA000..0xAFFF if Mac Toolbox trap


def disasm_range(code: bytes, start: int, end: int, base: int) -> list[Insn]:
    """Disassemble m68k code range with Mac Toolbox A-line trap handling."""
    out: list[Insn] = []
    pos = start
    limit = min(end, len(code))
    while pos + 2 <= limit:
        w = struct.unpack_from(">H", code, pos)[0]
        if (w & 0xF000) == 0xA000:
            out.append(Insn(base + pos, 2, TRAP_NAMES.get(w, f"TRAP_{w:04X}"), "", trap=w))
            pos += 2
            continue
        insns = list(_CAPSTONE.disasm(code[pos : min(limit, pos + 16)], base + pos, count=1))
        if insns:
            ins = insns[0]
            out.append(Insn(ins.address, ins.size, ins.mnemonic, ins.op_str, trap=None))
            pos += ins.size
        else:
            out.append(Insn(base + pos, 2, "dc.w", f"${w:x}", trap=None))
            pos += 2
    return out


_RE_A5_DISP = re.compile(r"(-?\$[0-9a-fA-F]+|-?\d+)\(a5\)")
_RE_ABS32 = re.compile(r"(?<!#)\$([0-9a-fA-F]{7,8})(?:\.l)?\b")
_RE_IMM_HEX = re.compile(r"#(-?\$[0-9a-fA-F]+|-?\d+)")


def parse_m68k_num(tok: str) -> int:
    tok = tok.strip()
    neg = tok.startswith("-")
    if neg:
        tok = tok[1:]
    if tok.startswith("$"):
        val = int(tok[1:], 16)
    else:
        val = int(tok, 0)
    return -val if neg else val


def extract_a5_offsets_from_insn(ins: Insn, is_cw68k: bool = False) -> list[int]:
    """Return signed A5-relative offsets referenced by an m68k instruction."""
    if ins.trap is not None:
        return []
    offs: list[int] = []
    op = ins.op_str
    # 1. Direct (d16, a5) — exclude jump table calls (jsr +d16(a5))
    if not ins.mnemonic.startswith("jsr"):
        for m in _RE_A5_DISP.finditer(op):
            val = parse_m68k_num(m.group(1))
            # Filter out positive JT offsets on THINK C (belowA5 is negative)
            if is_cw68k or val < 0:
                offs.append(val)
    # 2. Relocated absolute 32-bit address in A5 data range:
    #    THINK C: [0x7FFC0000, 0x80000000) -> signed A5 offset = addr - 0x80000000
    #    CW68k:   [0x7FFF0000, 0x80060000) -> signed A5 offset = addr - 0x80000000
    for m in _RE_ABS32.finditer(op):
        addr = int(m.group(1), 16)
        if is_cw68k:
            if 0x7FFF0000 <= addr < 0x80060000:
                offs.append(addr - 0x80000000)
        else:
            if 0x7FFC0000 <= addr < 0x80000000:
                offs.append(addr - 0x80000000)
    # Also handle `adda.l #$7ffexxxx, a0` / `movea.l #$7ffexxxx, a0` / `pea $7ffexxxx`
    if ins.mnemonic in ("adda.l", "movea.l", "move.l", "lea.l", "pea.l"):
        for m in re.finditer(r"#\$([0-9a-fA-F]{7,8})\b", op):
            addr = int(m.group(1), 16)
            if is_cw68k:
                if 0x7FFF0000 <= addr < 0x80060000:
                    offs.append(addr - 0x80000000)
            else:
                if 0x7FFC0000 <= addr < 0x80000000:
                    offs.append(addr - 0x80000000)
    return offs


def extract_imm_from_insn(ins: Insn) -> int | None:
    if ins.trap is not None:
        return None
    m = _RE_IMM_HEX.search(ins.op_str)
    if not m:
        return None
    return parse_m68k_num(m.group(1))


# ---------------------------------------------------------------------------
# Version Context: Binary + Function Maps + C Source + Globals
# ---------------------------------------------------------------------------

@dataclass
class OrigFunc:
    name: str
    seg: int
    start: int
    end: int
    source: str


@dataclass
class CFunc:
    name: str
    file: str
    start_line: int
    end_line: int
    params: list[str]
    arity: int  # -1 for varargs
    body_lines: list[tuple[int, str]]  # (1-based lineno, text)
    local_vars: set[str] = field(default_factory=set)


class UnionFind:
    def __init__(self) -> None:
        self.parent: dict[str, str] = {}

    def find(self, x: str) -> str:
        self.parent.setdefault(x, x)
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a: str, b: str) -> None:
        ra, rb = self.find(a), self.find(b)
        if ra != rb:
            # Prefer shorter/cleaner non-hex name as root
            if (len(rb), rb) < (len(ra), ra):
                ra, rb = rb, ra
            self.parent[rb] = ra

    def same(self, a: str, b: str) -> bool:
        return self.find(a) == self.find(b)


class VersionContext:
    def __init__(self, ver: str) -> None:
        self.ver = ver
        self.vshort = ver.replace(".", "").replace("-beta", "b")
        self.is_cw68k = (ver in CW68K_VERSIONS)
        self.src_dir = ROOT / "versions" / ver / "src"
        self.docs_dir = ROOT / "versions" / ver / "docs"
        if ver == "1.2.2":
            self.extracted_dir = ROOT / "extracted"
        else:
            cand_dirs = [
                ROOT / f"extracted_{self.vshort}",
                ROOT / "build" / f"extracted_{self.vshort}" / "extracted",
                ROOT / "build" / f"extracted_{self.vshort}",
            ]
            self.extracted_dir = next((d for d in cand_dirs if (d / "manifest.json").exists()), cand_dirs[0])

        self.manifest: dict[str, Any] = {}
        self.code_segs: dict[int, bytes] = {}
        self.jt_by_thunk_off: dict[int, tuple[int, int]] = {}  # (a5_off + 2) -> (seg_id, seg_offset)
        self.jt_targets: set[tuple[int, int]] = set()

        self.orig_funcs_by_name: dict[str, list[OrigFunc]] = defaultdict(list)
        self.orig_func_by_addr: dict[tuple[int, int], OrigFunc] = {}

        self.c_funcs: dict[str, list[CFunc]] = defaultdict(list)
        self.uf = UnionFind()
        self.declared_globals: dict[str, str] = {}  # name -> type
        self.disasm_cache: dict[tuple[int, int, int], list[Insn]] = {}

        self._load_binary()
        self._load_orig_func_map()
        self._load_globals_and_aliases()
        self._load_c_functions()

    def _load_binary(self) -> None:
        mpath = self.extracted_dir / "manifest.json"
        if not mpath.exists():
            # Fallback: unpack 1.2.2 from Ref if needed
            if self.ver == "1.2.2":
                rsrc_p = ROOT / "Ref" / "Realmz 1.2.2" / "Realmz 1.2.2.rsrc"
                if rsrc_p.exists():
                    thinkc_unpack.unpack_realmz(rsrc_p, self.extracted_dir)
        if not mpath.exists():
            return
        self.manifest = json.loads(mpath.read_text(encoding="utf-8"))
        if self.is_cw68k:
            c1 = self.extracted_dir / "relocated" / "CODE_01.reloc.bin"
            if c1.exists():
                self.code_segs[1] = c1.read_bytes()
        else:
            for s in self.manifest.get("segments", []):
                sid = s["id"]
                p = self.extracted_dir / "relocated" / f"CODE_{sid:02d}.reloc.bin"
                if p.exists():
                    self.code_segs[sid] = p.read_bytes()
            for e in self.manifest.get("jump_table", []):
                # JSR (d16, A5) targets a5_offset + 2 (the JMP abs32 instruction)
                thunk_off = e["a5_offset"] + 2
                target = (e["seg_id"], e["seg_offset"])
                self.jt_by_thunk_off[thunk_off] = target
                self.jt_targets.add(target)

    def _is_valid_entry(self, seg: int, off: int) -> bool:
        if seg not in self.code_segs:
            return False
        buf = self.code_segs[seg]
        if off < 4 or off + 2 > len(buf):
            return False
        if (seg, off) in self.jt_targets:
            return True
        w = struct.unpack_from(">H", buf, off)[0]
        if w == 0x4E56:  # LINK A6
            return True
        if off >= 2 and struct.unpack_from(">H", buf, off - 2)[0] in (0x4E75, 0x4E74):
            return True
        return False

    def _register_orig_func(self, fn: OrigFunc) -> None:
        key = (fn.seg, fn.start)
        if key not in self.orig_func_by_addr:
            self.orig_func_by_addr[key] = fn
        if not any(f.seg == fn.seg and f.start == fn.start for f in self.orig_funcs_by_name[fn.name]):
            self.orig_funcs_by_name[fn.name].append(fn)

    def _load_orig_func_map(self) -> None:
        # 1. 6.1.2: MacsBug symbols in extracted_612/manifest.json
        if self.is_cw68k:
            for f in self.manifest.get("functions", []):
                name = f["name"]
                fn = OrigFunc(name, 1, f["start_off"], f["sym_off"], "macsbug")
                self._register_orig_func(fn)
            return

        # 2. 4.1.2 / 5.1.5: docs/jt_symbol_map.txt (authoritative!)
        jt_map_path = self.docs_dir / "jt_symbol_map.txt"
        if jt_map_path.exists():
            entries_by_seg: dict[int, list[tuple[int, str]]] = defaultdict(list)
            txt = jt_map_path.read_text(encoding="utf-8", errors="ignore")
            for m in re.finditer(
                r"^\|\s*jt_\d+_seg(\d+)\s*\|\s*seg\d+_entry_([0-9a-fA-F]+)\s*\|\s*0x[0-9A-Fa-f]+\s*\|\s*([A-Za-z_]\w*)\s*\|",
                txt,
                re.M,
            ):
                seg = int(m.group(1))
                off = int(m.group(2), 16)
                name = m.group(3)
                entries_by_seg[seg].append((off, name))
            for seg, items in entries_by_seg.items():
                if seg not in self.code_segs:
                    continue
                seg_len = len(self.code_segs[seg])
                items.sort(key=lambda x: x[0])
                for idx, (off, name) in enumerate(items):
                    end = items[idx + 1][0] if idx + 1 < len(items) else seg_len
                    # Tighten end if there's an obvious next LINK A6 after RTS inside a huge gap
                    end = min(end, off + 0x4000)
                    if not name.startswith("sub_a00"):
                        self._register_orig_func(OrigFunc(name, seg, off, end, "jt_symbol_map"))
                    else:
                        # Still register addr_to_func so unmatched callees have names
                        self.orig_func_by_addr.setdefault((seg, off), OrigFunc(name, seg, off, end, "jt_symbol_map"))

        # 3. 1.2.2 / 2.0.4 / 3.3: docs/match_progress.json (authoritative!)
        mp_path = self.docs_dir / "match_progress.json"
        if mp_path.exists():
            mp = json.loads(mp_path.read_text(encoding="utf-8"))
            for seg_obj in mp.get("segments", []):
                seg = seg_obj["segment"]
                if seg not in self.code_segs:
                    continue
                for f in seg_obj.get("functions", []):
                    name = f.get("name", "")
                    if not name:
                        continue
                    if "offset" in f:
                        off = int(f["offset"], 16)
                    elif "address" in f:
                        off = int(f["address"], 16) & 0xFFFF
                    else:
                        continue
                    sz = int(f.get("size", 0))
                    if sz <= 0 or not self._is_valid_entry(seg, off):
                        continue
                    self._register_orig_func(OrigFunc(name, seg, off, off + sz, "match_progress"))

        # 4. Fallback: verified /* funcname (CODE N + 0xXXXX, NNNB) */ headers in src/*.c
        hdr_re = re.compile(
            r"/\*[^\n]*?\b([A-Za-z_]\w*)\s*\(CODE\s+(\d+)\s*\+\s*0x([0-9A-Fa-f]+)(?:,\s*(\d+)B)?\)"
        )
        for p in active_c_files(self.src_dir):
            txt = p.read_text(encoding="latin-1", errors="ignore")
            for m in hdr_re.finditer(txt):
                name = m.group(1)
                seg = int(m.group(2))
                off = int(m.group(3), 16)
                sz = int(m.group(4)) if m.group(4) else 0
                if name in self.orig_funcs_by_name:
                    continue
                if not self._is_valid_entry(seg, off):
                    continue
                if sz <= 0:
                    # Estimate end from next JT target in same segment
                    next_offs = sorted(o for (s, o) in self.jt_targets if s == seg and o > off)
                    end = next_offs[0] if next_offs else len(self.code_segs[seg])
                    end = min(end, off + 0x2000)
                else:
                    end = off + sz
                self._register_orig_func(OrigFunc(name, seg, off, end, f"header:{p.name}"))

    def _load_globals_and_aliases(self) -> None:
        scan_files = [
            p
            for p in [self.src_dir / "variables.h", self.src_dir / "realmz_globals.h"]
            + sorted(self.src_dir.glob("globals_*.c"))
            if p.exists()
        ]
        skip_rhs = {"0", "1", "0L", "NULL", "NIL", "TRUE", "FALSE"}
        for p in scan_files:
            raw = p.read_text(encoding="latin-1", errors="ignore")
            txt = "\n".join(filter_unified_lines(strip_comments(raw)))
            # Union all #define aliases
            for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(?gS\.([A-Za-z_]\w*)\)?\s*$", txt, re.M):
                self.uf.union(m.group(1), m.group(2))
            for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(?([A-Za-z_]\w*)\)?\s*$", txt, re.M):
                lhs, rhs = m.group(1), m.group(2)
                if rhs not in skip_rhs and not rhs[0].isdigit():
                    self.uf.union(lhs, rhs)
            for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(\*([A-Za-z_]\w*)_ptr\)\s*$", txt, re.M):
                self.uf.union(m.group(1), m.group(2))
            for m in re.finditer(
                r"^\s*#define\s+([A-Za-z_]\w*)\s+\(+\s*\*?\s*\([^)]+\)\s*&?\s*([A-Za-z_]\w*)\s*\)+",
                txt,
                re.M,
            ):
                lhs, rhs = m.group(1), m.group(2)
                if rhs not in skip_rhs and not rhs[0].isdigit():
                    self.uf.union(lhs, rhs)
            for m in re.finditer(r"\b([A-Za-z_]\w*)_ptr\s*=\s*\([^)]+\)\s*&?([A-Za-z_]\w*)", txt):
                lhs, rhs = m.group(1), m.group(2)
                if rhs.endswith("_ptr"):
                    rhs = rhs[:-4]
                if rhs != "NewPtrClear":
                    self.uf.union(lhs, rhs)
            # Collect declared globals
            for m in re.finditer(
                r"^\s*(?:extern\s+)?((?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)(?:\[[^\]]*\])*\s*;",
                txt,
                re.M,
            ):
                ty, name = m.group(1).strip(), m.group(2)
                if ty not in ("typedef", "return", "void", "goto", "case") and name not in C_KEYWORDS:
                    self.declared_globals[name] = ty

    def _load_c_functions(self) -> None:
        ret_types = (
            r"(?:static\s+|pascal\s+|extern\s+)*"
            r"(?:unsigned\s+|signed\s+)?"
            r"(?:void|short|long|int|char|Boolean|OSErr|OSType|Ptr|Handle|WindowPtr|CWindowPtr|DialogPtr|"
            r"PicHandle|ControlHandle|Fixed|Size|StringPtr|GrafPtr|RgnHandle|MenuHandle|CCrsrHandle|"
            r"GWorldPtr|PixMapHandle|CTabHandle|SndChannelPtr|FILE)"
            r"(?:\s*\*+|\s+)"
        )
        def_re = re.compile(
            r"^" + ret_types + r"([A-Za-z_]\w*)\s*\(([^)]*)\)\s*([\s\S]{0,400}?)\{",
            re.M,
        )
        for p in active_c_files(self.src_dir):
            raw = p.read_text(encoding="latin-1", errors="ignore")
            lines = filter_unified_lines(strip_comments(raw))
            text = "\n".join(lines)
            for m in def_re.finditer(text):
                name = m.group(1)
                params_s = m.group(2).strip()
                between = m.group(3).strip()
                if name in C_KEYWORDS:
                    continue
                if "=" in between or "{" in between or "return" in between:
                    continue
                if not params_s or params_s == "void":
                    params: list[str] = []
                    arity = 0
                elif "..." in params_s:
                    params = split_top_level_args(params_s)
                    arity = -1
                else:
                    params = split_top_level_args(params_s)
                    arity = len(params)

                # Find closing brace of function body
                start_line = text[: m.start()].count("\n") + 1
                brace_pos = m.end() - 1
                depth = 1
                j = brace_pos + 1
                in_str: str | None = None
                n = len(text)
                while j < n and depth > 0:
                    c = text[j]
                    if in_str:
                        if c == "\\":
                            j += 2
                            continue
                        if c == in_str:
                            in_str = None
                    else:
                        if c in ('"', "'"):
                            in_str = c
                        elif c == "{":
                            depth += 1
                        elif c == "}":
                            depth -= 1
                    j += 1
                end_line = text[:j].count("\n") + 1
                body = [(ln, lines[ln - 1]) for ln in range(start_line, min(end_line + 1, len(lines) + 1))]
                # Collect parameter names and local variable declarations inside this function
                local_vars: set[str] = set()
                for prm in params:
                    pm_id = re.findall(r"\b([A-Za-z_]\w*)\b", prm)
                    if pm_id:
                        local_vars.add(pm_id[-1])
                local_decl_re = re.compile(
                    r"^\s*(?:static\s+|register\s+|const\s+|struct\s+)*"
                    r"(?:unsigned\s+|signed\s+)?"
                    r"(?:char|short|int|long|float|double|Boolean|OSErr|OSType|Size|Fixed|Ptr|Handle|"
                    r"WindowPtr|CWindowPtr|GrafPtr|CGrafPtr|DialogPtr|ControlHandle|PicHandle|PixPatHandle|"
                    r"CCrsrHandle|CursHandle|RgnHandle|MenuHandle|GWorldPtr|Rect|Point|RGBColor|EventRecord|"
                    r"Str255|Str63|Str32|Str31|Str15|FILE)\b\s*([^;]+);"
                )
                for _, bl in body[1:]:
                    ldm = local_decl_re.match(bl)
                    if ldm:
                        for part in ldm.group(1).split(","):
                            part = part.split("=")[0].strip()
                            vm = re.match(r"^\*?\s*([A-Za-z_]\w*)", part)
                            if vm:
                                local_vars.add(vm.group(1))
                self.c_funcs[name].append(CFunc(name, p.name, start_line, end_line, params, arity, body, local_vars))

    def disasm_func(self, fn: OrigFunc) -> list[Insn]:
        key = (fn.seg, fn.start, fn.end)
        if key not in self.disasm_cache:
            buf = self.code_segs.get(fn.seg, b"")
            base = (cw68k_unpack.CODE1_BASE if self.is_cw68k else 0xA0000000 + fn.seg * 0x10000)
            self.disasm_cache[key] = disasm_range(buf, fn.start, fn.end, base)
        return self.disasm_cache[key]

    def orig_callees(self, fn: OrigFunc) -> list[tuple[int, int, str]]:
        """Return list of (seg, off, resolved_name) called by `fn` in original binary."""
        insns = self.disasm_func(fn)
        base = (cw68k_unpack.CODE1_BASE if self.is_cw68k else 0xA0000000 + fn.seg * 0x10000)
        targets: list[tuple[int, int, str]] = []
        seen: set[tuple[int, int]] = set()
        for ins in insns:
            if ins.trap is not None:
                continue
            mn = ins.mnemonic
            op = ins.op_str
            tgt: tuple[int, int] | None = None
            if mn == "jsr":
                m_a5 = _RE_A5_DISP.search(op)
                if m_a5 and not self.is_cw68k:
                    disp = parse_m68k_num(m_a5.group(1))
                    if disp in self.jt_by_thunk_off:
                        tgt = self.jt_by_thunk_off[disp]
                elif op.startswith("$"):
                    # JSR abs32 or JSR (pc) resolved by capstone
                    m_hex = re.match(r"^\$([0-9a-fA-F]+)", op)
                    if m_hex:
                        addr = int(m_hex.group(1), 16)
                        if self.is_cw68k:
                            if cw68k_unpack.CODE1_BASE <= addr < cw68k_unpack.CODE1_BASE + len(self.code_segs.get(1, b"")):
                                tgt = (1, addr - cw68k_unpack.CODE1_BASE)
                        elif base <= addr < base + 0x10000:
                            tgt = (fn.seg, addr - base)
            elif mn in ("bsr.b", "bsr.w", "bsr.l", "bsr"):
                m_hex = re.match(r"^\$([0-9a-fA-F]+)", op)
                if m_hex:
                    addr = int(m_hex.group(1), 16)
                    if self.is_cw68k:
                        if cw68k_unpack.CODE1_BASE <= addr < cw68k_unpack.CODE1_BASE + len(self.code_segs.get(1, b"")):
                            tgt = (1, addr - cw68k_unpack.CODE1_BASE)
                    elif base <= addr < base + 0x10000:
                        tgt = (fn.seg, addr - base)
            if tgt and tgt not in seen:
                seen.add(tgt)
                of = self.orig_func_by_addr.get(tgt)
                name = of.name if of else f"CODE{tgt[0]}+0x{tgt[1]:04x}"
                targets.append((tgt[0], tgt[1], name))
        return targets


# ---------------------------------------------------------------------------
# PILLAR 1: Jump-Table & Arity Audit of EVERY #define fnA fnB in prototypes.h
# ---------------------------------------------------------------------------

def audit_pillar_1_prototypes(ctx: VersionContext) -> dict[str, Any]:
    proto_path = ctx.src_dir / "prototypes.h"
    if not proto_path.exists():
        return {"error": "prototypes.h not found", "total_macros": 0, "findings": []}

    raw = proto_path.read_text(encoding="latin-1", errors="ignore")
    lines = filter_unified_lines(strip_comments(raw))

    # Parse every #define macro in prototypes.h
    macros: list[dict[str, Any]] = []
    macro_re = re.compile(r"^\s*#define\s+([A-Za-z_]\w*)(?:\(([^)]*)\))?\s+(.+?)\s*$")
    for ln, line in enumerate(lines, 1):
        m = macro_re.match(line)
        if not m:
            continue
        fnA = m.group(1)
        m_params = m.group(2)
        rhs = m.group(3).strip()
        if fnA in TOOLBOX_GLUE_MACROS or rhs.startswith("realmz_") or rhs.startswith("FindFolder_glue"):
            continue
        # Extract target function identifier fnB
        tm = re.match(r"^(?:\([^)]*\)\s*)?([A-Za-z_]\w*)(?:\((.*)\))?$", rhs)
        if not tm:
            continue
        fnB = tm.group(1)
        rhs_args_str = tm.group(2)
        if fnB in C_KEYWORDS or fnA == fnB:
            continue
        macros.append({
            "line": ln,
            "fnA": fnA,
            "fnB": fnB,
            "macro_params": split_top_level_args(m_params) if m_params is not None else None,
            "rhs_args": split_top_level_args(rhs_args_str) if rhs_args_str is not None else None,
            "raw_rhs": rhs,
        })

    # Index all call sites of every fnA in active C functions
    macro_names = {mc["fnA"] for mc in macros}
    call_sites: dict[str, list[dict[str, Any]]] = defaultdict(list)
    if macro_names:
        call_pat = re.compile(r"\b(" + "|".join(sorted(macro_names, key=len, reverse=True)) + r")\s*\(")
        for caller_name, cfunc_list in ctx.c_funcs.items():
            for cf in cfunc_list:
                for ln, line in cf.body_lines:
                    if ln == cf.start_line:
                        continue  # Skip function's own definition header!
                    st = line.strip()
                    if not st or st.startswith("#"):
                        continue
                    for cm in call_pat.finditer(line):
                        fnA = cm.group(1)
                        pre = line[: cm.start()].rstrip()
                        if pre.endswith(".") or pre.endswith("->"):
                            continue
                        bal = extract_balanced_call(line, cm.end() - 1)
                        nargs = count_args(bal[0]) if bal else -1
                        call_sites[fnA].append({
                            "caller": caller_name,
                            "file": cf.file,
                            "line": ln,
                            "nargs": nargs,
                            "snippet": st[:90],
                        })

    findings: list[dict[str, Any]] = []
    verified_ok = 0
    unused_macros = 0

    for mc in macros:
        fnA = mc["fnA"]
        fnB = mc["fnB"]
        sites = call_sites.get(fnA, [])
        if not sites:
            unused_macros += 1
            continue

        # Expected arity of fnB
        b_defs = ctx.c_funcs.get(fnB, [])
        b_arities = {d.arity for d in b_defs if d.arity >= 0}
        # Effective arity when macro expands
        arity_too_few: list[str] = []
        arity_too_many: list[str] = []
        for s in sites:
            if s["nargs"] < 0 or not b_arities:
                continue
            if mc["rhs_args"] is not None:
                eff_arity = len(mc["rhs_args"])
            else:
                eff_arity = s["nargs"]
            if eff_arity not in b_arities:
                msg = f"{s['file']}:{s['line']}({s['caller']}) passes {eff_arity}, {fnB} takes {sorted(b_arities)}"
                if eff_arity < min(b_arities):
                    arity_too_few.append(msg)
                else:
                    arity_too_many.append(msg)

        # Binary ground-truth verification:
        # Check if fnA has its own distinct original binary entry!
        a_origs = ctx.orig_funcs_by_name.get(fnA, [])
        b_origs = ctx.orig_funcs_by_name.get(fnB, [])
        b_addrs = {(o.seg, o.start) for o in b_origs}
        a_addrs = {(o.seg, o.start) for o in a_origs}

        # Check every caller that we have in original binary
        callers_checked = 0
        callers_calling_b = 0
        callers_missing_b: list[dict[str, Any]] = []

        if b_addrs:
            checked_caller_names: set[str] = set()
            for s in sites:
                cname = s["caller"]
                if cname in checked_caller_names:
                    continue
                checked_caller_names.add(cname)
                c_origs = ctx.orig_funcs_by_name.get(cname, [])
                if not c_origs:
                    continue
                callers_checked += 1
                # Union of all original callees across c_origs
                orig_calls: list[tuple[int, int, str]] = []
                for co in c_origs:
                    orig_calls.extend(ctx.orig_callees(co))
                orig_call_addrs = {(seg, off) for seg, off, _ in orig_calls}
                if orig_call_addrs & b_addrs:
                    callers_calling_b += 1
                else:
                    # Find which C function calls exist in this caller so we can show UNMATCHED orig callees!
                    cf_list = ctx.c_funcs.get(cname, [])
                    c_text = "\n".join(ln_s for cf in cf_list for _, ln_s in cf.body_lines)
                    c_tokens = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", c_text))
                    unmatched_orig = [
                        f"{nm}(CODE {seg}+0x{off:04x})"
                        for seg, off, nm in orig_calls
                        if nm not in c_tokens and not nm.startswith(("sub_a001", "sub_a00c", "sub_a00d", "CODE13+", "CODE16+", "CODE1+0x0", "CODE1+0x1", "CODE1+0x3", "CODE1+0x7"))
                    ]
                    callers_missing_b.append({
                        "caller": cname,
                        "file": s["file"],
                        "line": s["line"],
                        "orig_unmatched_callees": unmatched_orig[:6],
                    })

        # Determine severity
        issues: list[str] = []
        severity = "OK"
        if not b_defs and not b_origs:
            issues.append(f"target `{fnB}` not defined in C or binary")
            severity = "HIGH"
        if arity_too_few:
            issues.append(f"MISSING ARGS: {arity_too_few[0]}" + (f" (+{len(arity_too_few)-1} more)" if len(arity_too_few) > 1 else ""))
            severity = "CRITICAL"
        if callers_checked > 0 and callers_calling_b == 0:
            issues.append(
                f"BINARY MISMATCH: 0/{callers_checked} matched callers call {fnB} in original binary"
            )
            severity = "CRITICAL"
        elif callers_checked >= 2 and callers_calling_b < callers_checked:
            issues.append(
                f"PARTIAL BINARY MISMATCH: only {callers_calling_b}/{callers_checked} matched callers call {fnB} in original binary"
            )
            if severity == "OK":
                severity = "HIGH"
        if a_addrs and b_addrs and not (a_addrs & b_addrs):
            a_str = ", ".join(f"CODE {s}+0x{o:04x}" for s, o in sorted(a_addrs))
            b_str = ", ".join(f"CODE {s}+0x{o:04x}" for s, o in sorted(b_addrs))
            issues.append(f"`{fnA}` exists as SEPARATE original function ({a_str}) != `{fnB}` ({b_str})")
            severity = "CRITICAL"
        if arity_too_many:
            issues.append(f"extra args (cdecl): {arity_too_many[0]}" + (f" (+{len(arity_too_many)-1} more)" if len(arity_too_many) > 1 else ""))
            if severity == "OK":
                severity = "MEDIUM"

        if issues:
            findings.append({
                "severity": severity,
                "proto_line": mc["line"],
                "fnA": fnA,
                "fnB": fnB,
                "raw_rhs": mc["raw_rhs"],
                "call_site_count": len(sites),
                "callers_checked": callers_checked,
                "callers_calling_b": callers_calling_b,
                "issues": issues,
                "missing_callers": callers_missing_b[:4],
                "sample_sites": [f"{s['file']}:{s['line']}({s['caller']})" for s in sites[:4]],
            })
        else:
            verified_ok += 1

    # Sort CRITICAL first, then HIGH
    sev_rank = {"CRITICAL": 0, "HIGH": 1, "MEDIUM": 2}
    findings.sort(key=lambda x: (sev_rank.get(x["severity"], 9), x["fnA"]))

    return {
        "total_macros": len(macros),
        "unused_macros": unused_macros,
        "verified_ok": verified_ok,
        "findings": findings,
    }


# ---------------------------------------------------------------------------
# PILLAR 2: True A5-Offset Global Alias Collision Audit
# ---------------------------------------------------------------------------

def _extract_orig_trap_anchors(insns: list[Insn], is_cw68k: bool) -> list[dict[str, Any]]:
    """Extract ordered Mac Toolbox trap anchors with their A5-offset operands from m68k disassembly."""
    anchors: list[dict[str, Any]] = []
    n = len(insns)
    for i, ins in enumerate(insns):
        if ins.trap is None:
            continue
        tname = TRAP_NAMES.get(ins.trap)
        if not tname:
            continue

        # Gather A5 offsets & immediates in small window before (args) and after (return store)
        pre_a5: list[int] = []
        pre_move_a5: list[int] = []  # move.l <a5>, -(a7) (value pushes: WindowPtr, PicHandle, ControlHandle)
        pre_addr_a5: list[int] = []  # pea.l <a5> / lea.l <a5> (pointer pushes: &rect, &ctrl)
        pre_imms: list[int] = []
        for k in range(max(0, i - 6), i):
            ik = insns[k]
            if ik.trap is not None or ik.mnemonic.startswith(("jsr", "bsr")):
                pre_a5.clear()
                pre_move_a5.clear()
                pre_addr_a5.clear()
                pre_imms.clear()
                continue
            offs_k = extract_a5_offsets_from_insn(ik, is_cw68k)
            pre_a5.extend(offs_k)
            if offs_k:
                if ik.mnemonic in ("pea.l", "pea", "lea.l", "lea"):
                    pre_addr_a5.extend(offs_k)
                elif ik.mnemonic in ("move.l", "movea.l") and "-(a7)" in ik.op_str:
                    if "#$" in ik.op_str:
                        pre_addr_a5.extend(offs_k)
                    else:
                        pre_move_a5.extend(offs_k)
            imm = extract_imm_from_insn(ik)
            if imm is not None:
                pre_imms.append(imm)

        # Strict return-value store extraction: ONLY accept direct pop from (a7)+ into A5,
        # or pop (a7)+ into a register immediately followed by move.l reg, <a5>
        post_a5: list[int] = []
        if i + 1 < n:
            i1 = insns[i + 1]
            if "(a7)+" in i1.op_str or "(sp)+" in i1.op_str:
                offs1 = extract_a5_offsets_from_insn(i1, is_cw68k)
                if offs1:
                    post_a5.extend(offs1)
                elif i + 2 < n:
                    # Check `move.l (a7)+, d0/a0` followed by `move.l d0/a0, <a5>`
                    rm = re.search(r",\s*([ad][0-7])\b", i1.op_str)
                    if rm:
                        reg = rm.group(1)
                        i2 = insns[i + 2]
                        if i2.trap is None and i2.op_str.startswith(reg + ","):
                            post_a5.extend(extract_a5_offsets_from_insn(i2, is_cw68k))

        # Capture next trap name for alignment verification
        next_trap = None
        for k in range(i + 1, min(n, i + 12)):
            if insns[k].trap is not None:
                next_trap = TRAP_NAMES.get(insns[k].trap)
                break

        entry: dict[str, Any] = {
            "trap": tname,
            "addr": ins.addr,
            "pre_a5": pre_a5,
            "post_a5": post_a5,
            "pre_imms": pre_imms,
            "next_trap": next_trap,
        }

        if tname == "GetNewControl":
            # GetNewControl(short controlID, WindowPtr owner) -> ControlHandle
            ctrl_id = pre_imms[0] if pre_imms else None
            for im in pre_imms:
                if 100 <= im <= 32000:
                    ctrl_id = im
                    break
            entry["res_id"] = ctrl_id
            entry["win_a5"] = pre_move_a5[-1] if pre_move_a5 else None
            entry["ret_a5"] = post_a5[0] if post_a5 else None
        elif tname in ("GetNewWindow", "GetNewCWindow", "GetNewDialog", "GetPicture", "GetCCursor", "GetPixPat"):
            res_id = None
            for im in pre_imms:
                if 100 <= im <= 32000:
                    res_id = im
                    break
            entry["res_id"] = res_id
            entry["ret_a5"] = post_a5[0] if post_a5 else None
        elif tname == "SetPort":
            entry["arg_a5"] = pre_move_a5[-1] if pre_move_a5 else None
        elif tname == "FindControl":
            # FindControl(Point thePoint, WindowPtr theWindow, ControlHandle *theControl)
            # theWindow is pushed via move.l win, -(a7); &theControl via pea.l ctrl
            entry["win_a5"] = pre_move_a5[-1] if pre_move_a5 else None
            entry["ctrl_a5"] = pre_addr_a5[-1] if pre_addr_a5 else None
        elif tname in ("ShowControl", "HideControl", "HiliteControl", "SetCtlValue", "GetCtlValue", "DisposeControl", "SetCCursor"):
            entry["arg_a5"] = pre_move_a5[0] if pre_move_a5 else None
        elif tname in ("PtInRect", "EraseRect", "FrameRect", "InvertRect", "PaintRect"):
            entry["rect_a5"] = pre_addr_a5[-1] if pre_addr_a5 else None
        elif tname == "SetRect":
            entry["rect_a5"] = pre_addr_a5[0] if pre_addr_a5 else None
        elif tname == "DrawPicture":
            entry["pic_a5"] = pre_move_a5[0] if pre_move_a5 else None
            entry["rect_a5"] = pre_addr_a5[-1] if pre_addr_a5 else None

        anchors.append(entry)
    return anchors


def _extract_c_trap_anchors(cf: CFunc) -> list[dict[str, Any]]:
    """Extract ordered Mac Toolbox calls from a C function body."""
    watched = (
        "GetNewControl", "GetNewWindow", "GetNewCWindow", "GetNewDialog",
        "GetPicture", "GetCCursor", "GetPixPat", "SetPort", "FindControl",
        "ShowControl", "HideControl", "HiliteControl", "SetCtlValue", "GetCtlValue",
        "DisposeControl", "DisposControl", "SetCCursor",
        "PtInRect", "EraseRect", "FrameRect", "InvertRect", "PaintRect",
        "SetRect", "DrawPicture",
    )
    pat = re.compile(r"\b(" + "|".join(watched) + r")\s*\(")
    anchors: list[dict[str, Any]] = []
    for ln, line in cf.body_lines:
        st = line.strip()
        if not st or st.startswith("#"):
            continue
        for m in pat.finditer(line):
            tname = m.group(1)
            if tname == "DisposControl":
                tname = "DisposeControl"
            bal = extract_balanced_call(line, m.end() - 1)
            if not bal:
                continue
            args = split_top_level_args(bal[0])
            # Check for `lhs = Trap(...)`
            lhs_var = None
            pre = line[: m.start()].rstrip()
            am = re.search(r"([A-Za-z_]\w*)\s*=\s*(?:\([^)]*\)\s*)?$", pre)
            if am and am.group(1) not in C_KEYWORDS:
                lhs_var = am.group(1)

            entry: dict[str, Any] = {"trap": tname, "line": ln, "args": args, "lhs": lhs_var}
            if tname == "GetNewControl" and len(args) >= 2:
                try:
                    entry["res_id"] = int(args[0].strip(), 0)
                except ValueError:
                    entry["res_id"] = None
                entry["win_var"] = clean_var_expr(args[1])
                entry["ret_var"] = lhs_var
            elif tname in ("GetNewWindow", "GetNewCWindow", "GetNewDialog", "GetPicture", "GetCCursor", "GetPixPat") and len(args) >= 1:
                try:
                    entry["res_id"] = int(args[0].strip(), 0)
                except ValueError:
                    entry["res_id"] = None
                entry["ret_var"] = lhs_var
            elif tname == "SetPort" and len(args) >= 1:
                entry["arg_var"] = clean_var_expr(args[0])
            elif tname == "FindControl" and len(args) >= 3:
                entry["win_var"] = clean_var_expr(args[1])
                entry["ctrl_var"] = clean_var_expr(args[2])
            elif tname in ("ShowControl", "HideControl", "HiliteControl", "SetCtlValue", "GetCtlValue", "DisposeControl", "SetCCursor") and len(args) >= 1:
                entry["arg_var"] = clean_var_expr(args[0])
            elif tname == "PtInRect" and len(args) >= 2:
                entry["rect_var"] = clean_var_expr(args[1])
            elif tname in ("EraseRect", "FrameRect", "InvertRect", "PaintRect", "SetRect") and len(args) >= 1:
                entry["rect_var"] = clean_var_expr(args[0])
            elif tname == "DrawPicture" and len(args) >= 2:
                entry["pic_var"] = clean_var_expr(args[0])
                entry["rect_var"] = clean_var_expr(args[1])
            anchors.append(entry)
    return anchors


def _load_rebuilt_binary(ver: str) -> tuple[dict[int, bytes], dict[int, list[tuple[int, int]]]]:
    """Load rebuilt CODE segments (relocated) and list of (start, end) function ranges per seg."""
    p = ROOT / "build" / f"Realmz_{ver}_rebuilt.rsrc"
    if not p.exists():
        return {}, {}
    rsrc = thinkc_unpack.extract_rsrc_fork(p)
    res = thinkc_unpack.parse_resource_fork(rsrc)
    if (b"CODE", 0) not in res:
        return {}, {}
    c0 = res[(b"CODE", 0)]["data"]
    _above, _below, jt_len, _jt_off = struct.unpack(">IIII", c0[:16])
    jt_by_seg: dict[int, set[int]] = defaultdict(set)
    for idx in range(jt_len // 8):
        seg_off, push_op, seg_id, trap_op = struct.unpack_from(">HHHH", c0, 16 + idx * 8)
        if push_op == 0x3F3C and trap_op == 0xA9F0:
            jt_by_seg[seg_id].add(4 + seg_off)

    segs: dict[int, bytes] = {}
    ranges: dict[int, list[tuple[int, int]]] = {}
    for (rtype, rid), meta in res.items():
        if rtype != b"CODE" or rid <= 1:
            continue
        buf = bytearray(meta["data"])
        if (b"CREL", rid) in res:
            thinkc_unpack.apply_crel(buf, res[(b"CREL", rid)]["data"], thinkc_unpack.A5_BASE)
        else:
            buf[0] &= 0x7F
        segs[rid] = bytes(buf)
        # Collect function start offsets: JT entries + LINK A6 following RTS
        starts = set(jt_by_seg.get(rid, set()))
        for off in range(4, len(buf) - 2, 2):
            if struct.unpack_from(">H", buf, off)[0] == 0x4E56:
                if off == 4 or struct.unpack_from(">H", buf, off - 2)[0] in (0x4E75, 0x4E74):
                    starts.add(off)
        s_sorted = sorted(o for o in starts if 4 <= o < len(buf))
        fn_ranges = []
        for idx, st in enumerate(s_sorted):
            en = s_sorted[idx + 1] if idx + 1 < len(s_sorted) else len(buf)
            fn_ranges.append((st, min(en, st + 0x4000)))
        ranges[rid] = fn_ranges
    return segs, ranges


def _trap_sig(insns: list[Insn]) -> tuple[int, ...]:
    return tuple(ins.trap for ins in insns if ins.trap is not None)


def audit_pillar_2_a5_collisions(ctx: VersionContext) -> dict[str, Any]:
    # --- Sub-check 2A: Trap-anchored Original-A5 Attribution (Orig Binary <-> C Source) ---
    # Map orig_a5_off -> dict[canon_global -> list[evidence_str]]
    a5_to_globals: dict[int, dict[str, list[str]]] = defaultdict(lambda: defaultdict(list))
    global_to_a5: dict[str, Counter[int]] = defaultdict(Counter)

    # Ingest docs/globals_map.json if available (1.2.2)
    gmap_path = ctx.docs_dir / "globals_map.json"
    if gmap_path.exists():
        gm = json.loads(gmap_path.read_text(encoding="utf-8"))
        for g in gm.get("globals", []):
            name = g.get("name", "")
            off_s = g.get("a5_offset", "")
            if name and off_s and name in ctx.declared_globals:
                try:
                    a5_off = int(off_s, 16)
                    canon = ctx.uf.find(name)
                    a5_to_globals[a5_off][canon].append(f"globals_map.json:{name}")
                    global_to_a5[canon][a5_off] += 2
                except ValueError:
                    pass

    def record_attr(a5_off: int | None, var: str | None, prov: str, locals_set: set[str]) -> None:
        if a5_off is None or var is None:
            return
        if var in locals_set:
            return  # Skip function-local variables that shadow a global name!
        if var not in ctx.declared_globals and ctx.uf.find(var) not in ctx.declared_globals:
            return  # Skip undeclared/local variables!
        canon = ctx.uf.find(var)
        a5_to_globals[a5_off][canon].append(prov)
        global_to_a5[canon][a5_off] += 1

    # Walk all matched functions
    matched_fn_count = 0
    for fn_name, orig_list in ctx.orig_funcs_by_name.items():
        cf_list = ctx.c_funcs.get(fn_name)
        if not cf_list or len(orig_list) != 1 or len(cf_list) != 1:
            continue
        of = orig_list[0]
        cf = cf_list[0]
        matched_fn_count += 1

        orig_insns = ctx.disasm_func(of)
        o_anchors = _extract_orig_trap_anchors(orig_insns, ctx.is_cw68k)
        c_anchors = _extract_c_trap_anchors(cf)

        # Group by trap type and align when counts match OR by unique res_id
        o_by_trap: dict[str, list[dict[str, Any]]] = defaultdict(list)
        c_by_trap: dict[str, list[dict[str, Any]]] = defaultdict(list)
        for a in o_anchors:
            o_by_trap[a["trap"]].append(a)
        for a in c_anchors:
            c_by_trap[a["trap"]].append(a)

        for tname, o_list in o_by_trap.items():
            c_list = c_by_trap.get(tname, [])
            if not c_list:
                continue
            pairs: list[tuple[dict[str, Any], dict[str, Any]]] = []
            if len(o_list) == len(c_list):
                pairs = list(zip(o_list, c_list))
            elif tname in ("GetNewControl", "GetNewWindow", "GetNewCWindow", "GetNewDialog", "GetPicture", "GetCCursor", "GetPixPat"):
                # Pair by unique res_id
                o_by_id = defaultdict(list)
                c_by_id = defaultdict(list)
                for a in o_list:
                    if a.get("res_id") is not None:
                        o_by_id[a["res_id"]].append(a)
                for a in c_list:
                    if a.get("res_id") is not None:
                        c_by_id[a["res_id"]].append(a)
                for rid, ol in o_by_id.items():
                    cl = c_by_id.get(rid, [])
                    if len(ol) == 1 and len(cl) == 1:
                        pairs.append((ol[0], cl[0]))

            for oa, ca in pairs:
                prov = f"{fn_name}:{tname}(L{ca['line']})"
                loc = cf.local_vars
                if tname == "GetNewControl":
                    if oa.get("res_id") is not None and ca.get("res_id") is not None and oa["res_id"] != ca["res_id"]:
                        continue  # Handled in Pillar 3 as ID mismatch!
                    record_attr(oa.get("ret_a5"), ca.get("ret_var"), prov + "[ret]", loc)
                    record_attr(oa.get("win_a5"), ca.get("win_var"), prov + "[win]", loc)
                elif tname in ("GetNewWindow", "GetNewCWindow", "GetNewDialog", "GetPicture", "GetCCursor", "GetPixPat"):
                    if oa.get("res_id") is not None and ca.get("res_id") is not None and oa["res_id"] != ca["res_id"]:
                        continue
                    record_attr(oa.get("ret_a5"), ca.get("ret_var"), prov + "[ret]", loc)
                elif tname in ("SetPort", "ShowControl", "HideControl", "HiliteControl", "SetCtlValue", "GetCtlValue", "DisposeControl", "SetCCursor"):
                    record_attr(oa.get("arg_a5"), ca.get("arg_var"), prov, loc)
                elif tname == "FindControl":
                    record_attr(oa.get("win_a5"), ca.get("win_var"), prov + "[win]", loc)
                    record_attr(oa.get("ctrl_a5"), ca.get("ctrl_var"), prov + "[ctrl]", loc)
                elif tname in ("PtInRect", "EraseRect", "FrameRect", "InvertRect", "PaintRect", "SetRect"):
                    record_attr(oa.get("rect_a5"), ca.get("rect_var"), prov, loc)
                elif tname == "DrawPicture":
                    record_attr(oa.get("pic_a5"), ca.get("pic_var"), prov + "[pic]", loc)
                    record_attr(oa.get("rect_a5"), ca.get("rect_var"), prov + "[rect]", loc)

    # Detect collisions: same orig_a5_off attributed to >= 2 distinct canonical C globals
    # Filter noise: each global in a collision must have this a5_off as its dominant (or tied-top) A5 offset!
    anchor_collisions: list[dict[str, Any]] = []
    for a5_off, gdict in sorted(a5_to_globals.items()):
        if len(gdict) < 2:
            continue
        strong_globals = []
        for gname, provs in sorted(gdict.items()):
            counts = global_to_a5[gname]
            top_cnt = counts.most_common(1)[0][1]
            if counts[a5_off] >= max(1, top_cnt * 0.5):
                strong_globals.append((gname, len(provs), provs[:3]))
        if len(strong_globals) >= 2:
            # Skip if all are already unioned (shouldn't happen since keyed by canon)
            anchor_collisions.append({
                "orig_a5_offset": f"A5{a5_off:+#08x}",
                "vaddr": f"0x{(0x80000000 + a5_off) & 0xFFFFFFFF:08X}",
                "globals": [
                    {"name": gn, "type": ctx.declared_globals.get(gn, "?"), "hits": cnt, "evidence": ev}
                    for gn, cnt, ev in strong_globals
                ],
            })

    # --- Sub-check 2B: Orig Binary vs Rebuilt Binary A5-Offset Split Audit ---
    reb_segs, reb_ranges = _load_rebuilt_binary(ctx.ver)
    binary_splits: list[dict[str, Any]] = []
    reb_matched_fns = 0

    if reb_segs:
        # Index rebuilt functions by exact Mac Toolbox trap sequence (length >= 3)
        reb_by_sig: dict[tuple[int, ...], list[tuple[int, int, int, list[Insn]]]] = defaultdict(list)
        for rid, fn_list in reb_ranges.items():
            buf = reb_segs[rid]
            base = 0xA0000000 + rid * 0x10000
            for st, en in fn_list:
                insns = disasm_range(buf, st, en, base)
                sig = _trap_sig(insns)
                if len(sig) >= 3:
                    reb_by_sig[sig].append((rid, st, en, insns))

        # Pair orig_a5_off -> reb_a5_off across uniquely trap-matched functions
        # Track: orig_a5 -> dict[reb_a5 -> set[fn_name]]
        orig_to_reb: dict[int, dict[int, set[str]]] = defaultdict(lambda: defaultdict(set))
        reb_to_orig: dict[int, Counter[int]] = defaultdict(Counter)

        for fn_name, orig_list in ctx.orig_funcs_by_name.items():
            if len(orig_list) != 1:
                continue
            of = orig_list[0]
            o_insns = ctx.disasm_func(of)
            sig = _trap_sig(o_insns)
            if len(sig) < 3:
                continue
            cands = reb_by_sig.get(sig, [])
            if len(cands) != 1:
                continue  # Only accept unique exact trap-sequence matches!
            reb_matched_fns += 1
            _, _, _, r_insns = cands[0]

            # Align every trap index in o_insns and r_insns
            o_trap_idxs = [idx for idx, ins in enumerate(o_insns) if ins.trap is not None]
            r_trap_idxs = [idx for idx, ins in enumerate(r_insns) if ins.trap is not None]
            for oi, ri in zip(o_trap_idxs, r_trap_idxs):
                # Pair single A5 operand immediately before trap (1-3 insns back)
                o_pre = []
                for k in range(max(0, oi - 3), oi):
                    if o_insns[k].trap is not None:
                        o_pre.clear()
                        continue
                    o_pre.extend(extract_a5_offsets_from_insn(o_insns[k], ctx.is_cw68k))
                r_pre = []
                for k in range(max(0, ri - 3), ri):
                    if r_insns[k].trap is not None:
                        r_pre.clear()
                        continue
                    r_pre.extend(extract_a5_offsets_from_insn(r_insns[k], False))
                if len(o_pre) == 1 and len(r_pre) == 1:
                    orig_to_reb[o_pre[0]][r_pre[0]].add(fn_name)
                    reb_to_orig[r_pre[0]][o_pre[0]] += 1

                # Pair single A5 return-store immediately after trap (1-2 insns)
                o_post = []
                for k in range(oi + 1, min(len(o_insns), oi + 3)):
                    if o_insns[k].trap is not None:
                        break
                    offs = extract_a5_offsets_from_insn(o_insns[k], ctx.is_cw68k)
                    if offs:
                        o_post.extend(offs)
                        break
                r_post = []
                for k in range(ri + 1, min(len(r_insns), ri + 3)):
                    if r_insns[k].trap is not None:
                        break
                    offs = extract_a5_offsets_from_insn(r_insns[k], False)
                    if offs:
                        r_post.extend(offs)
                        break
                if len(o_post) == 1 and len(r_post) == 1:
                    orig_to_reb[o_post[0]][r_post[0]].add(fn_name)
                    reb_to_orig[r_post[0]][o_post[0]] += 1

        # Flag any orig_a5_off that maps to >= 2 DISTINCT reb_a5_offs where each reb_a5_off
        # consistently maps back to this orig_a5_off (eliminates register-spill/noise mismatches!)
        for oa5, rdict in sorted(orig_to_reb.items()):
            if len(rdict) < 2:
                continue
            consistent_rebs = []
            for ra5, fns in sorted(rdict.items()):
                # Require this oa5 to be the #1 mapping for ra5
                top_oa5, top_cnt = reb_to_orig[ra5].most_common(1)[0]
                if top_oa5 == oa5 and len(fns) >= 1:
                    consistent_rebs.append((ra5, sorted(fns)))
            if len(consistent_rebs) >= 2:
                # Filter out adjacent 1-byte offsets (struct field / byte-vs-word access)
                ra5_vals = [ra5 for ra5, _ in consistent_rebs]
                if max(ra5_vals) - min(ra5_vals) <= 1:
                    continue
                # Require the split to span at least 2 distinct functions (not a single-function misalignment)
                all_fns = set()
                for _, fns in consistent_rebs:
                    all_fns.update(fns)
                if len(all_fns) >= 2:
                    # Also look up any C global names already attributed to oa5
                    known_c = sorted(a5_to_globals.get(oa5, {}).keys())
                    binary_splits.append({
                        "orig_a5_offset": f"A5{oa5:+#08x}",
                        "orig_vaddr": f"0x{(0x80000000 + oa5) & 0xFFFFFFFF:08X}",
                        "attributed_c_globals": known_c,
                        "rebuilt_a5_slots": [
                            {"rebuilt_a5": f"A5{ra5:+#08x}", "functions": fns[:5]}
                            for ra5, fns in consistent_rebs
                        ],
                    })

    return {
        "matched_functions_for_anchors": matched_fn_count,
        "matched_functions_orig_vs_rebuilt": reb_matched_fns,
        "anchor_collisions": anchor_collisions,
        "binary_split_globals": binary_splits,
    }


# ---------------------------------------------------------------------------
# PILLAR 3: Control-ID & FindControl / SetPort / GlobalToLocal Audit
# ---------------------------------------------------------------------------

def audit_pillar_3_controls_and_ports(ctx: VersionContext) -> dict[str, Any]:
    # --- Sub-check 3A: GetNewControl(id, win) vs Original Binary ---
    ctrl_id_issues: list[dict[str, Any]] = []
    # Track orig_ctrl_a5 -> set of (c_var, func, id) and c_var -> set of (orig_ctrl_a5, func, id)
    orig_ctrl_a5_to_c: dict[int, list[tuple[str, str, int | None]]] = defaultdict(list)
    c_ctrl_to_orig_a5: dict[str, list[tuple[int, str, int | None]]] = defaultdict(list)

    for fn_name, orig_list in ctx.orig_funcs_by_name.items():
        cf_list = ctx.c_funcs.get(fn_name)
        if not cf_list or len(orig_list) != 1 or len(cf_list) != 1:
            continue
        of = orig_list[0]
        cf = cf_list[0]
        o_ctrls = [a for a in _extract_orig_trap_anchors(ctx.disasm_func(of), ctx.is_cw68k) if a["trap"] == "GetNewControl"]
        c_ctrls = [a for a in _extract_c_trap_anchors(cf) if a["trap"] == "GetNewControl"]
        if not o_ctrls and not c_ctrls:
            continue

        o_ids = [a["res_id"] for a in o_ctrls if a.get("res_id") is not None]
        c_ids = [a["res_id"] for a in c_ctrls if a.get("res_id") is not None]

        # Check for IDs in C not present in original binary (or vice versa)
        o_id_set = set(o_ids)
        c_id_set = set(c_ids)
        for ca in c_ctrls:
            cid = ca.get("res_id")
            if cid is not None and o_id_set and cid not in o_id_set:
                ctrl_id_issues.append({
                    "kind": "WRONG_CONTROL_ID",
                    "file": cf.file,
                    "line": ca["line"],
                    "func": fn_name,
                    "c_ctrl": ca.get("ret_var"),
                    "c_id": cid,
                    "orig_ids_in_func": sorted(o_id_set),
                })

        # Pair by exact res_id to check ControlHandle aliasing/swapping
        o_by_id = {a["res_id"]: a for a in o_ctrls if a.get("res_id") is not None}
        for ca in c_ctrls:
            cid = ca.get("res_id")
            cvar = ca.get("ret_var")
            if cid in o_by_id and cvar:
                oa = o_by_id[cid]
                if oa.get("ret_a5") is not None:
                    canon = ctx.uf.find(cvar)
                    orig_ctrl_a5_to_c[oa["ret_a5"]].append((canon, fn_name, cid))
                    c_ctrl_to_orig_a5[canon].append((oa["ret_a5"], fn_name, cid))

    for a5_off, items in sorted(orig_ctrl_a5_to_c.items()):
        distinct_vars = sorted({v for v, _, _ in items})
        if len(distinct_vars) >= 2:
            ctrl_id_issues.append({
                "kind": "UNALIASED_CONTROL_HANDLE",
                "orig_a5_offset": f"A5{a5_off:+#08x}",
                "c_vars": distinct_vars,
                "sites": [f"{fn}(id={cid}->{v})" for v, fn, cid in items[:6]],
            })

    for cvar, items in sorted(c_ctrl_to_orig_a5.items()):
        distinct_a5 = sorted({a for a, _, _ in items})
        if len(distinct_a5) >= 2:
            ctrl_id_issues.append({
                "kind": "SWAPPED_OR_REUSED_CONTROL_HANDLE",
                "c_var": cvar,
                "orig_a5_offsets": [f"A5{a:+#08x}" for a in distinct_a5],
                "sites": [f"{fn}(id={cid}->A5{a:+#x})" for a, fn, cid in items[:6]],
            })

    # --- Sub-check 3B: FindControl / PtInRect / GlobalToLocal / SetPort Audit ---
    port_coord_issues: list[dict[str, Any]] = []

    # First, learn canonical orig_a5_off for WindowPtr globals (mainwin, look, etc.)
    win_a5_votes: dict[str, Counter[int]] = defaultdict(Counter)
    for fn_name, orig_list in ctx.orig_funcs_by_name.items():
        cf_list = ctx.c_funcs.get(fn_name)
        if not cf_list or len(orig_list) != 1 or len(cf_list) != 1:
            continue
        o_wins = [a for a in _extract_orig_trap_anchors(ctx.disasm_func(orig_list[0]), ctx.is_cw68k) if a["trap"] in ("GetNewWindow", "GetNewCWindow")]
        c_wins = [a for a in _extract_c_trap_anchors(cf_list[0]) if a["trap"] in ("GetNewWindow", "GetNewCWindow")]
        o_by_id = {a["res_id"]: a for a in o_wins if a.get("res_id") is not None}
        for ca in c_wins:
            rid = ca.get("res_id")
            rv = ca.get("ret_var")
            if rid in o_by_id and rv and o_by_id[rid].get("ret_a5") is not None:
                win_a5_votes[ctx.uf.find(rv)][o_by_id[rid]["ret_a5"]] += 5
    win_canon_a5: dict[str, int] = {w: c.most_common(1)[0][0] for w, c in win_a5_votes.items() if c}
    a5_to_win: dict[int, str] = {a5: w for w, a5 in win_canon_a5.items()}

    # 3B-1: Compare SetPort(win) in C vs original binary SetPort (0xA873) A5 offset!
    for fn_name, orig_list in ctx.orig_funcs_by_name.items():
        cf_list = ctx.c_funcs.get(fn_name)
        if not cf_list or len(orig_list) != 1 or len(cf_list) != 1:
            continue
        of = orig_list[0]
        cf = cf_list[0]
        o_all = _extract_orig_trap_anchors(ctx.disasm_func(of), ctx.is_cw68k)
        c_all = _extract_c_trap_anchors(cf)
        o_sp = [a for a in o_all if a["trap"] == "SetPort"]
        c_sp = [a for a in c_all if a["trap"] == "SetPort"]
        if len(o_sp) == len(c_sp) and len(o_sp) > 0:
            # Guard against shifted SetPort indices inside huge event loops (>4 SetPorts with different trap counts)
            if len(o_sp) > 4 and abs(len(o_all) - len(c_all)) > 4:
                continue
            for oa, ca in zip(o_sp, c_sp):
                o_a5 = oa.get("arg_a5")
                c_var = ca.get("arg_var")
                if o_a5 is None or c_var is None or c_var in cf.local_vars:
                    continue
                c_canon = ctx.uf.find(c_var)
                expected_win = a5_to_win.get(o_a5)
                if expected_win and c_canon in win_canon_a5 and win_canon_a5[c_canon] != o_a5:
                    port_coord_issues.append({
                        "kind": "WRONG_SETPORT_VS_ORIG",
                        "priority": cf.file in PRIORITY_UI_FILES,
                        "file": cf.file,
                        "line": ca["line"],
                        "func": fn_name,
                        "detail": f"C calls SetPort({c_var}) [A5{win_canon_a5[c_canon]:+#x}], but orig binary passes {expected_win} [A5{o_a5:+#x}]",
                    })

    # 3B-2: Static port/window & coordinate-space audit in event loops
    setport_re = re.compile(r"\bSetPort\s*\(\s*([^)]+)\)")
    findctl_re = re.compile(r"\bFindControl\s*\(\s*([^,]+),\s*([^,]+),\s*([^)]+)\)")
    ptinrect_re = re.compile(r"\bPtInRect\s*\(\s*([^,]+),\s*([^)]+)\)")
    g2l_re = re.compile(r"\bGlobalToLocal\s*\(\s*&\s*([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?)\s*\)")

    for fn_name, cf_list in ctx.c_funcs.items():
        for cf in cf_list:
            cur_port: str | None = None
            cur_port_line: int = 0
            g2l_vars: dict[str, int] = {}  # var -> line where GlobalToLocal was called in this case/loop
            for ln, line in cf.body_lines:
                st = line.strip()
                if not st or st.startswith("#"):
                    continue
                # Reset per-event tracking on event fetch, GetMouse, case label, or else branch
                if (
                    re.search(r"\b(?:WaitNextEvent|GetNextEvent|EventAvail|GetMouse)\s*\(", st)
                    or re.match(r"^(?:case\s+\w+|default)\s*:", st)
                    or re.match(r"^\}?\s*else\b", st)
                ):
                    g2l_vars.clear()
                    if re.search(r"\b(?:WaitNextEvent|GetNextEvent|EventAvail)\s*\(", st) or re.match(r"^(?:case\s+\w+|default)\s*:", st):
                        cur_port = None

                sm = setport_re.search(line)
                if sm:
                    pv = clean_var_expr(sm.group(1))
                    if pv:
                        cur_port = ctx.uf.find(pv)
                        cur_port_line = ln
                        g2l_vars.clear()

                gm = g2l_re.search(line)
                if gm:
                    pvar = gm.group(1)
                    if pvar in g2l_vars and (ln - g2l_vars[pvar]) <= 25:
                        port_coord_issues.append({
                            "kind": "DOUBLE_GLOBALTOLOCAL",
                            "priority": cf.file in PRIORITY_UI_FILES,
                            "file": cf.file,
                            "line": ln,
                            "func": fn_name,
                            "detail": f"GlobalToLocal(&{pvar}) called again (previously at L{g2l_vars[pvar]})",
                        })
                    g2l_vars[pvar] = ln

                fm = findctl_re.search(line)
                if fm:
                    pt_expr = fm.group(1).strip()
                    win_var = clean_var_expr(fm.group(2))
                    if win_var and cur_port:
                        w_canon = ctx.uf.find(win_var)
                        # Only flag if both are known distinct globals (e.g. SetPort(look) then FindControl(..., mainwin, ...))
                        if (
                            w_canon != cur_port
                            and w_canon in ctx.declared_globals
                            and cur_port in ctx.declared_globals
                            and cur_port != "oldport"
                            and cur_port != "saveport"
                        ):
                            port_coord_issues.append({
                                "kind": "SETPORT_FINDCONTROL_WINDOW_MISMATCH",
                                "priority": cf.file in PRIORITY_UI_FILES,
                                "file": cf.file,
                                "line": ln,
                                "func": fn_name,
                                "detail": f"SetPort({cur_port}) at L{cur_port_line} before FindControl({pt_expr}, {win_var}, ...)",
                            })
                    if pt_expr == "gTheEvent.where" and "gTheEvent.where" not in g2l_vars:
                        port_coord_issues.append({
                            "kind": "RAW_EVENT_WHERE_IN_FINDCONTROL",
                            "priority": cf.file in PRIORITY_UI_FILES,
                            "file": cf.file,
                            "line": ln,
                            "func": fn_name,
                            "detail": f"FindControl(gTheEvent.where, ...) without prior GlobalToLocal(&gTheEvent.where) (converted: {sorted(g2l_vars.keys())})",
                        })

                pm = ptinrect_re.search(line)
                if pm:
                    pt_expr = pm.group(1).strip()
                    if pt_expr == "gTheEvent.where" and "gTheEvent.where" not in g2l_vars:
                        port_coord_issues.append({
                            "kind": "RAW_EVENT_WHERE_IN_PTINRECT",
                            "priority": cf.file in PRIORITY_UI_FILES,
                            "file": cf.file,
                            "line": ln,
                            "func": fn_name,
                            "detail": f"PtInRect(gTheEvent.where, ...) without prior GlobalToLocal(&gTheEvent.where) (converted: {sorted(g2l_vars.keys())})",
                        })

    # Sort priority UI issues first
    port_coord_issues.sort(key=lambda x: (0 if x.get("priority") else 1, x["kind"], x["file"], x["line"]))

    return {
        "control_id_issues": ctrl_id_issues,
        "port_coord_issues": port_coord_issues,
    }


# ---------------------------------------------------------------------------
# Report formatting
# ---------------------------------------------------------------------------

def audit_version(ver: str) -> dict[str, Any]:
    ctx = VersionContext(ver)
    p1 = audit_pillar_1_prototypes(ctx)
    p2 = audit_pillar_2_a5_collisions(ctx)
    p3 = audit_pillar_3_controls_and_ports(ctx)
    return {
        "version": ver,
        "orig_funcs_mapped": len(ctx.orig_funcs_by_name),
        "c_funcs_parsed": len(ctx.c_funcs),
        "pillar_1_prototypes": p1,
        "pillar_2_a5_collisions": p2,
        "pillar_3_controls_ports": p3,
    }


def print_report(rep: dict[str, Any], verbose: bool = False) -> None:
    ver = rep["version"]
    print(f"\n{'=' * 78}")
    print(f"REALMZ {ver}  (orig_funcs={rep['orig_funcs_mapped']}, c_funcs={rep['c_funcs_parsed']})")
    print(f"{'=' * 78}")

    # Pillar 1
    p1 = rep["pillar_1_prototypes"]
    f1 = p1.get("findings", [])
    crit1 = [x for x in f1 if x["severity"] == "CRITICAL"]
    high1 = [x for x in f1 if x["severity"] == "HIGH"]
    med1 = [x for x in f1 if x["severity"] == "MEDIUM"]
    print(
        f"\n[1] prototypes.h #define Jump-Table & Arity Audit: "
        f"{p1.get('total_macros', 0)} macros ({p1.get('verified_ok', 0)} ok, {p1.get('unused_macros', 0)} unused) "
        f"| CRITICAL={len(crit1)}, HIGH={len(high1)}, EXTRA_ARG={len(med1)}"
    )
    for x in crit1 + high1:
        print(f"  [{x['severity']}] L{x['proto_line']}: #define {x['fnA']} {x['raw_rhs']}  (calls={x['call_site_count']}, binary_checked={x['callers_calling_b']}/{x['callers_checked']})")
        for iss in x["issues"]:
            print(f"      -> {iss}")
        for mc in x["missing_callers"]:
            unm = ", ".join(mc["orig_unmatched_callees"]) if mc["orig_unmatched_callees"] else "(none)"
            print(f"      -> caller {mc['file']}:{mc['line']} ({mc['caller']}): orig_unmatched_callees=[{unm}]")
    if med1:
        if verbose:
            for x in med1:
                print(f"  [EXTRA_ARG] L{x['proto_line']}: #define {x['fnA']} {x['raw_rhs']}  -> {x['issues'][0]}")
        else:
            names = ", ".join(f"{x['fnA']}->{x['fnB']}" for x in med1[:8])
            more = f" (+{len(med1)-8} more)" if len(med1) > 8 else ""
            print(f"  [EXTRA_ARG (benign cdecl, binary ok)]: {len(med1)} macros: {names}{more}")

    # Pillar 2
    p2 = rep["pillar_2_a5_collisions"]
    ac = p2["anchor_collisions"]
    bs = p2["binary_split_globals"]
    print(
        f"\n[2] True A5-Offset Global Alias Collision Audit: "
        f"(anchor_matched_fns={p2['matched_functions_for_anchors']}, orig_vs_reb_matched_fns={p2['matched_functions_orig_vs_rebuilt']})"
    )
    print(f"  [2A] Trap-Anchored A5 Collisions: {len(ac)}")
    for c in ac:
        gstr = "  VS  ".join(f"{g['name']}({g['type']}, {g['hits']}x: {g['evidence'][0]})" for g in c["globals"])
        print(f"      {c['orig_a5_offset']} ({c['vaddr']}): {gstr}")
    print(f"  [2B] Orig-vs-Rebuilt Binary Split Globals: {len(bs)}")
    for s in bs[: (100 if verbose else 30)]:
        slots = " | ".join(f"{sl['rebuilt_a5']} in {','.join(sl['functions'][:3])}" for sl in s["rebuilt_a5_slots"])
        kc = f" [C: {','.join(s['attributed_c_globals'])}]" if s["attributed_c_globals"] else ""
        print(f"      orig {s['orig_a5_offset']} ({s['orig_vaddr']}){kc}: {slots}")
    if not verbose and len(bs) > 30:
        print(f"      ... (+{len(bs) - 30} more; pass --verbose to show all)")

    # Pillar 3
    p3 = rep["pillar_3_controls_ports"]
    ci = p3["control_id_issues"]
    pi = p3["port_coord_issues"]
    print(f"\n[3] Control-ID & FindControl / SetPort / GlobalToLocal Audit:")
    print(f"  [3A] GetNewControl Binary Ground-Truth Issues: {len(ci)}")
    for x in ci:
        if x["kind"] == "WRONG_CONTROL_ID":
            print(f"      [WRONG_ID] {x['file']}:{x['line']} ({x['func']}): {x['c_ctrl']} = GetNewControl({x['c_id']}, ...) — orig IDs: {x['orig_ids_in_func']}")
        elif x["kind"] == "UNALIASED_CONTROL_HANDLE":
            print(f"      [UNALIASED_CTRL] {x['orig_a5_offset']}: {x['c_vars']}  sites={x['sites']}")
        else:
            print(f"      [SWAPPED_CTRL] {x['c_var']} maps to multiple orig A5: {x['orig_a5_offsets']}  sites={x['sites']}")

    prio_pi = [x for x in pi if x.get("priority")]
    other_pi = [x for x in pi if not x.get("priority")]
    print(f"  [3B] SetPort / FindControl / GlobalToLocal Issues: {len(pi)} total ({len(prio_pi)} in priority UI/combat files)")
    for x in prio_pi:
        print(f"      [{x['kind']}] {x['file']}:{x['line']} ({x['func']}): {x['detail']}")
    for x in other_pi[: (100 if verbose else 20)]:
        print(f"      [{x['kind']}] {x['file']}:{x['line']} ({x['func']}): {x['detail']}")
    if not verbose and len(other_pi) > 20:
        print(f"      ... (+{len(other_pi) - 20} more in non-priority files; pass --verbose to show all)")


def main() -> None:
    ap = argparse.ArgumentParser(description="Binary-ground-truth JT, A5-collision, and UI/Control auditor for Realmz 1.2.2-6.1.2")
    ap.add_argument("versions", nargs="*", help="Versions to audit (e.g. 1.2.2 2.0.4)")
    ap.add_argument("--all", action="store_true", help="Audit all 6 versions")
    ap.add_argument("--json", action="store_true", help="Output JSON report")
    ap.add_argument("--verbose", "-v", action="store_true", help="Show full lists without truncation")
    args = ap.parse_args()

    vers = ALL_VERSIONS if args.all or not args.versions else args.versions
    reports = [audit_version(v) for v in vers]

    if args.json:
        print(json.dumps(reports, indent=2))
    else:
        for rep in reports:
            print_report(rep, verbose=args.verbose)


if __name__ == "__main__":
    main()
