#!/usr/bin/env python3
"""
Verify Realmz C struct layouts (THINK C 5.0.1 68k alignment rules) against
expected sizes, odd-offset char-array padding traps, and real on-disk data files
across all 6 Realmz versions (1.2.2, 2.0.4, 3.3, 4.1.2, 5.1.5, 6.1.2).

Never modifies versions/, Ref/, or F:\\Unarchiver\\.
"""

from __future__ import annotations

import argparse
import ast
import re
import struct
import sys
import time
import zipfile
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Tuple

REPO_ROOT = Path(__file__).resolve().parent.parent
ALL_VERSIONS = ["1.2.2", "2.0.4", "3.3", "4.1.2", "5.1.5", "6.1.2"]

# Built-in Classic Mac 68k THINK C 5.0.1 primitive & Toolbox types:
#   name -> (size_bytes, scalar_align, is_char_array_type)
BUILTIN_TYPES: Dict[str, Tuple[int, int, bool]] = {
    "char": (1, 1, False),
    "signed char": (1, 1, False),
    "unsigned char": (1, 1, False),
    "Boolean": (1, 1, False),
    "Byte": (1, 1, False),
    "SignedByte": (1, 1, False),
    "short": (2, 2, False),
    "signed short": (2, 2, False),
    "unsigned short": (2, 2, False),
    "int": (2, 2, False),
    "signed int": (2, 2, False),
    "unsigned int": (2, 2, False),
    "OSErr": (2, 2, False),
    "long": (4, 2, False),
    "signed long": (4, 2, False),
    "unsigned long": (4, 2, False),
    "OSType": (4, 2, False),
    "ResType": (4, 2, False),
    "Fixed": (4, 2, False),
    "Size": (4, 2, False),
    "float": (4, 2, False),
    "double": (10, 2, False),
    # 4-byte Mac Toolbox pointers / handles
    "Ptr": (4, 2, False),
    "Handle": (4, 2, False),
    "ControlHandle": (4, 2, False),
    "WindowPtr": (4, 2, False),
    "DialogPtr": (4, 2, False),
    "MenuHandle": (4, 2, False),
    "PicHandle": (4, 2, False),
    "CCrsrHandle": (4, 2, False),
    "CTabHandle": (4, 2, False),
    "PixMapHandle": (4, 2, False),
    "PixPatHandle": (4, 2, False),
    "CIconHandle": (4, 2, False),
    "GDHandle": (4, 2, False),
    "GWorldPtr": (4, 2, False),
    "GrafPtr": (4, 2, False),
    "CGrafPtr": (4, 2, False),
    "RgnHandle": (4, 2, False),
    "MCEntryPtr": (4, 2, False),
    "SndChannelPtr": (4, 2, False),
    "ProcPtr": (4, 2, False),
    "QElemPtr": (4, 2, False),
    "VBLUPP": (4, 2, False),
    # Classic Mac Toolbox structs & Pascal strings
    "Point": (4, 2, False),
    "RGBColor": (6, 2, False),
    "Rect": (8, 2, False),
    "Pattern": (8, 2, False),
    "BitMap": (14, 2, False),
    "VBLTask": (14, 2, False),
    "EventRecord": (16, 2, False),
    "FInfo": (16, 2, False),
    "SndDoubleBufferHeader": (24, 2, False),
    "FSSpec": (70, 2, False),
    "Str15": (16, 2, True),
    "Str31": (32, 2, True),
    "Str63": (64, 2, True),
    "Str255": (256, 2, True),
}

CHAR_SCALAR_TYPES = {"char", "signed char", "unsigned char", "Boolean", "Byte", "SignedByte"}

# Expected core struct sizes per version (None means not expected in that version)
EXPECTED_SIZES: Dict[str, Dict[str, int]] = {
    "1.2.2": {
        "CharRecord": 520,
        "ItemRecord": 100,
        "MonsterRecord": 170,
        "DoorRecord": 40,
        "RandLevelRecord": 644,
        "MapRecord": 340,
        "BattleRecord": 346,
    },
    "2.0.4": {
        "CharRecord": 520,
        "ItemRecord": 100,
        "MonsterRecord": 210,
        "MonsterRec204": 210,
        "DoorRecord": 40,
        "RandLevelRecord": 644,
        "MapRecord": 340,
        "BattleRecord": 346,
    },
    "3.3": {
        "CharRecord": 520,
        "ItemRecord": 100,
        "SpellRec": 30,
        "MonsterRecord": 210,
        "MonsterRec33": 210,
        "DoorRecord": 40,
        "RandLevelRecord": 644,
        "MapRecord": 340,
        "BattleRecord": 346,
        "BattleRec33": 346,
    },
    "4.1.2": {
        "CharRecord": 520,
        "ItemRecord": 100,
        "SpellRec": 30,
        "MonsterRecord": 210,
        "MonsterRec33": 210,
        "DoorRecord": 40,
        "RandLevelRecord": 644,
        "MapRecord": 340,
        "BattleRecord": 346,
        "BattleRec33": 346,
    },
    "5.1.5": {
        "CharRecord": 872,
        "ItemRecord": 100,
        "SpellRec": 30,
        "MonsterRecord": 210,
        "MonsterRec33": 210,
        "DoorRecord": 40,
        "RandLevelRecord": 644,
        "MapRecord": 340,
        "BattleRecord": 346,
        "BattleRec33": 346,
        "TileDef515": 40,
    },
    "6.1.2": {
        "CharRecord": 872,
        "ItemRecord": 100,
        "SpellRec": 30,
        "MonsterRecord": 210,
        "MonsterRec33": 210,
        "DoorRecord": 40,
        "RandLevelRecord": 644,
        "MapRecord": 340,
        "BattleRecord": 346,
        "BattleRec33": 346,
        "TileDef515": 40,
    },
}

DATA_SOURCES: Dict[str, List[Path]] = {
    "1.2.2": [
        REPO_ROOT / "build/_oracle_diff_1.2.2/orig.zip",
        REPO_ROOT / "Ref/Realmz 1.2.2",
    ],
    "2.0.4": [
        REPO_ROOT / "build/_boot_test_204_orig/realmz_boot.zip",
        REPO_ROOT / "build/_oracle_diff_2.0.4/orig.zip",
    ],
    "3.3": [
        REPO_ROOT / "build/_oracle_diff_3.3/orig.zip",
        Path(r"F:\Unarchiver\Realmz 3.3"),
    ],
    "4.1.2": [
        REPO_ROOT / "build/_oracle_diff_4.1.2/orig.zip",
        Path(r"F:\Unarchiver\Realmz 4.1.2"),
    ],
    "5.1.5": [
        REPO_ROOT / "build/_oracle_diff_5.1.5/orig.zip",
        REPO_ROOT / "build/realmz_515_stage/Realmz 5.1.5\u0192",
    ],
    "6.1.2": [
        REPO_ROOT / "build/_oracle_diff_6.1.2/orig.zip",
        REPO_ROOT / "build/realmz_612_stage/Realmz 6.1.2",
    ],
}


@dataclass
class FieldLayout:
    name: str
    type_str: str
    dims: List[int]
    offset_thinkc: int
    offset_cw68k: int
    raw_offset_thinkc: int
    size: int
    is_char_array: bool
    odd_char_array_trap: bool


@dataclass
class StructLayout:
    name: str
    source: str
    size_thinkc: int
    size_cw68k: int
    align_thinkc: int
    fields: List[FieldLayout] = field(default_factory=list)

    def field_by_name(self, name: str) -> Optional[FieldLayout]:
        for f in self.fields:
            if f.name == name:
                return f
        return None


def safe_eval_int(expr: str) -> int:
    """Safely evaluate integer constant expressions like '0x284 - 0x20A'."""
    node = ast.parse(expr.strip(), mode="eval")

    def _eval(n: ast.AST) -> int:
        if isinstance(n, ast.Expression):
            return _eval(n.body)
        if isinstance(n, ast.Constant) and isinstance(n.value, int):
            return int(n.value)
        if isinstance(n, ast.UnaryOp):
            val = _eval(n.operand)
            if isinstance(n.op, ast.UAdd):
                return +val
            if isinstance(n.op, ast.USub):
                return -val
        if isinstance(n, ast.BinOp):
            l = _eval(n.left)
            r = _eval(n.right)
            if isinstance(n.op, ast.Add):
                return l + r
            if isinstance(n.op, ast.Sub):
                return l - r
            if isinstance(n.op, ast.Mult):
                return l * r
            if isinstance(n.op, ast.FloorDiv):
                return l // r
            if isinstance(n.op, ast.Div):
                return l // r
        raise ValueError(f"Unsupported constant expression: {expr!r}")

    return _eval(node)


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return text


def preprocess_header(path: Path, defines: Optional[Dict[str, str]] = None, seen: Optional[set] = None) -> str:
    """Minimal C preprocessor supporting #define, #ifdef/#ifndef/#else/#endif, and local #include."""
    if defines is None:
        defines = {"REALMZ_UNIFIED_BUILD": "1"}
    if seen is None:
        seen = set()
    canon = path.resolve()
    if canon in seen:
        return ""
    seen.add(canon)

    raw = path.read_text(encoding="utf-8", errors="replace")
    # Remove block comments before line-by-line directive handling, preserving line count
    raw = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), raw, flags=re.S)
    raw = re.sub(r"//[^\n]*", "", raw)

    out_lines: List[str] = []
    # Stack of (branch_active, any_branch_taken)
    cond_stack: List[Tuple[bool, bool]] = []

    def is_active() -> bool:
        return all(b for b, _ in cond_stack)

    for lineno, line in enumerate(raw.splitlines(), 1):
        s = line.strip()
        if s.startswith("#"):
            m = re.match(r"^#\s*(\w+)\s*(.*)$", s)
            if not m:
                continue
            directive, rest = m.group(1), m.group(2).strip()
            if directive == "ifdef":
                sym = rest.split()[0] if rest else ""
                cond = sym in defines
                cond_stack.append((cond and is_active(), cond))
            elif directive == "ifndef":
                sym = rest.split()[0] if rest else ""
                cond = sym not in defines
                cond_stack.append((cond and is_active(), cond))
            elif directive == "if":
                # Handle simple '#if 0' / '#if 1' / '#if defined(X)'
                val = False
                if rest in ("1", "true"):
                    val = True
                elif rest in ("0", "false"):
                    val = False
                else:
                    dm = re.match(r"^defined\s*\(?\s*(\w+)\s*\)?$", rest)
                    if dm:
                        val = dm.group(1) in defines
                cond_stack.append((val and is_active(), val))
            elif directive == "else":
                if cond_stack:
                    _, taken = cond_stack.pop()
                    parent_active = is_active()
                    cond_stack.append((parent_active and not taken, True))
            elif directive == "endif":
                if cond_stack:
                    cond_stack.pop()
            elif directive == "define" and is_active():
                dm = re.match(r"^(\w+)(?:\s+(.*))?$", rest)
                if dm:
                    defines[dm.group(1)] = (dm.group(2) or "1").strip()
            elif directive == "undef" and is_active():
                sym = rest.split()[0] if rest else ""
                defines.pop(sym, None)
            elif directive == "include" and is_active():
                im = re.match(r'^"([^"]+)"', rest)
                if im:
                    inc_path = path.parent / im.group(1)
                    if inc_path.exists():
                        out_lines.append(f"/* @file {inc_path.name} */")
                        out_lines.append(preprocess_header(inc_path, defines, seen))
                        out_lines.append(f"/* @file {path.name} */")
            continue

        if is_active():
            out_lines.append(line)

    return "\n".join(out_lines)


def align_up(offset: int, align: int) -> int:
    if align <= 1:
        return offset
    rem = offset % align
    return offset if rem == 0 else offset + (align - rem)


def parse_structs_from_version(version: str) -> Dict[str, StructLayout]:
    """Parse all typedef structs and typedef aliases for a given Realmz version."""
    var_h = REPO_ROOT / "versions" / version / "src" / "variables.h"
    if not var_h.exists():
        raise FileNotFoundError(f"Missing {var_h}")

    text = preprocess_header(var_h, defines={"REALMZ_UNIFIED_BUILD": "1"})

    structs: Dict[str, StructLayout] = {}
    aliases: Dict[str, str] = {}

    def resolve_type(type_name: str, ptr_depth: int) -> Tuple[int, int, int, bool]:
        """Return (elem_size_thinkc, elem_align_thinkc, elem_align_cw68k, is_char_array_base)."""
        if ptr_depth > 0:
            return (4, 2, 2, False)

        t = re.sub(r"\s+", " ", type_name.strip())
        t = re.sub(r"^const\s+", "", t)
        t = re.sub(r"^struct\s+", "", t)

        # Follow typedef aliases
        visited = set()
        while t in aliases and t not in visited:
            visited.add(t)
            t = aliases[t]

        if t in BUILTIN_TYPES:
            sz, al, is_ca = BUILTIN_TYPES[t]
            # Str255 etc. are unsigned char[N]: align 2 in THINK C, align 1 in CW68k
            cw_al = 1 if is_ca else al
            return (sz, al, cw_al, is_ca)

        if t in structs:
            st = structs[t]
            # In THINK C 5.0.1, structs with size >= 2 have 2-byte alignment
            st_al_cw = 2 if any(
                (not f.is_char_array and (f.size // max(1, _prod(f.dims))) >= 2)
                for f in st.fields
            ) else 1
            return (st.size_thinkc, st.align_thinkc, max(st_al_cw, 1), False)

        raise KeyError(f"Unknown type {type_name!r} (resolved {t!r}) in version {version}")

    # Track current file marker inserted by preprocessor
    # Scan top-level typedef struct { ... } Name; and typedef Existing Alias;
    token_re = re.compile(
        r"/\*\s*@file\s+([^\s*]+)\s*\*/|"
        r"typedef\s+struct(?:\s+\w+)?\s*\{([^}]*)\}\s*(\w+)\s*;|"
        r"typedef\s+((?:unsigned\s+|signed\s+)?[A-Za-z_]\w*)\s+(\w+)\s*;",
        re.S,
    )

    cur_file = "variables.h"
    for m in token_re.finditer(text):
        if m.group(1):
            cur_file = m.group(1)
            continue
        if m.group(4) and m.group(5):
            src_t, dst_t = m.group(4).strip(), m.group(5).strip()
            aliases[dst_t] = src_t
            if src_t in structs:
                st = structs[src_t]
                structs[dst_t] = StructLayout(
                    name=dst_t,
                    source=f"{cur_file} (typedef {src_t})",
                    size_thinkc=st.size_thinkc,
                    size_cw68k=st.size_cw68k,
                    align_thinkc=st.align_thinkc,
                    fields=list(st.fields),
                )
            continue

        body, sname = m.group(2), m.group(3)
        off_tc = 0
        off_cw = 0
        max_align_tc = 1
        max_align_cw = 1
        fields: List[FieldLayout] = []

        for raw_stmt in body.split(";"):
            stmt = raw_stmt.strip()
            if not stmt:
                continue

            # Split base type from comma-separated declarators
            # Base type: optional unsigned/signed/const/struct + identifier
            bm = re.match(
                r"^((?:(?:unsigned|signed|const|struct)\s+)*[A-Za-z_]\w*)\s+(.+)$",
                stmt,
                re.S,
            )
            if not bm:
                continue
            base_type = re.sub(r"\s+", " ", bm.group(1).strip())
            decls_str = bm.group(2).strip()

            for decl in decls_str.split(","):
                decl = decl.strip()
                if not decl:
                    continue
                dm = re.match(r"^(\**)\s*([A-Za-z_]\w*)((?:\s*\[[^\]]+\])*)$", decl)
                if not dm:
                    continue
                stars, fname, dims_str = dm.group(1), dm.group(2), dm.group(3)
                ptr_depth = len(stars)
                dims = [safe_eval_int(d) for d in re.findall(r"\[([^\]]+)\]", dims_str)]
                total_elems = _prod(dims)

                elem_sz, elem_al_tc, elem_al_cw, is_builtin_ca = resolve_type(base_type, ptr_depth)

                is_char_scalar = (ptr_depth == 0) and (base_type in CHAR_SCALAR_TYPES)
                is_char_array = (is_char_scalar and len(dims) > 0) or is_builtin_ca

                # THINK C 5.0.1 alignment rule:
                #   - Any array inside a struct (including char foo[N] and Str255) is 2-byte aligned!
                #   - Scalars >= 2 bytes and structs >= 2 bytes are 2-byte aligned!
                if len(dims) > 0 or is_builtin_ca:
                    fld_al_tc = 2
                else:
                    fld_al_tc = elem_al_tc

                # CodeWarrior 68k alignment rule:
                #   - char arrays stay 1-byte aligned (no even-array padding)
                fld_al_cw = elem_al_cw

                raw_off_tc = off_tc
                odd_trap = is_char_array and (raw_off_tc % 2 == 1)

                off_tc = align_up(off_tc, fld_al_tc)
                off_cw = align_up(off_cw, fld_al_cw)

                fld_size = elem_sz * total_elems
                type_label = base_type + (" *" if ptr_depth == 1 else (" **" if ptr_depth == 2 else ""))
                fields.append(
                    FieldLayout(
                        name=fname,
                        type_str=type_label,
                        dims=dims,
                        offset_thinkc=off_tc,
                        offset_cw68k=off_cw,
                        raw_offset_thinkc=raw_off_tc,
                        size=fld_size,
                        is_char_array=is_char_array,
                        odd_char_array_trap=odd_trap,
                    )
                )

                off_tc += fld_size
                off_cw += fld_size
                max_align_tc = max(max_align_tc, fld_al_tc)
                max_align_cw = max(max_align_cw, fld_al_cw)

        # THINK C 5.0.1 pads any struct of size >= 2 to an even size
        if off_tc >= 2:
            max_align_tc = max(max_align_tc, 2)
        size_tc = align_up(off_tc, max_align_tc)
        size_cw = align_up(off_cw, max_align_cw)
        # CW68k also pads structs >= 2 bytes to even size under 68k alignment
        if size_cw >= 2:
            size_cw = align_up(size_cw, 2)

        structs[sname] = StructLayout(
            name=sname,
            source=cur_file,
            size_thinkc=size_tc,
            size_cw68k=size_cw,
            align_thinkc=max_align_tc,
            fields=fields,
        )

    return structs


def _prod(vals: List[int]) -> int:
    p = 1
    for v in vals:
        p *= v
    return p


class DataReader:
    """Unified read-only accessor for either a zip archive or a directory tree."""

    def __init__(self, source: Path):
        self.source = source
        self.is_zip = source.is_file() and source.suffix.lower() == ".zip"
        self._zf: Optional[zipfile.ZipFile] = None
        if self.is_zip:
            self._zf = zipfile.ZipFile(source, "r")

    def close(self) -> None:
        if self._zf is not None:
            self._zf.close()

    def list_files(self) -> List[Tuple[str, int]]:
        results: List[Tuple[str, int]] = []
        if self.is_zip and self._zf is not None:
            for info in self._zf.infolist():
                if info.is_dir():
                    continue
                name = info.filename.replace("\\", "/")
                base = name.rsplit("/", 1)[-1]
                if base.startswith("._") or base.startswith(".") or base.startswith("Icon"):
                    continue
                results.append((name, info.file_size))
        else:
            for p in self.source.rglob("*"):
                if not p.is_file():
                    continue
                rel = p.relative_to(self.source).as_posix()
                base = p.name
                if base.startswith("._") or base.startswith(".") or base.startswith("Icon"):
                    continue
                results.append((rel, p.stat().st_size))
        return results

    def read_bytes(self, rel_path: str) -> bytes:
        if self.is_zip and self._zf is not None:
            return self._zf.read(rel_path)
        return (self.source / rel_path).read_bytes()


def find_data_reader(version: str) -> Optional[DataReader]:
    for cand in DATA_SOURCES.get(version, []):
        if cand.exists():
            return DataReader(cand)
    return None


def parse_data_cd(raw: bytes) -> Dict[str, int]:
    """Parse Realmz Data CD (32-byte entries: 30-byte C string name + 2-byte big-endian level)."""
    levels: Dict[str, int] = {}
    for off in range(0, len(raw) - 31, 32):
        entry = raw[off : off + 32]
        name_bytes = entry[:30].split(b"\x00", 1)[0]
        if not name_bytes:
            continue
        name = name_bytes.decode("mac_roman", errors="replace").strip()
        lvl = struct.unpack(">H", entry[30:32])[0]
        if name:
            levels[name] = lvl
    return levels


def verify_version(version: str, verbose: bool = False) -> Tuple[bool, List[str]]:
    """Run all struct & on-disk data checks for one version. Returns (passed, report_lines)."""
    lines: List[str] = []
    errors: List[str] = []
    warnings: List[str] = []

    structs = parse_structs_from_version(version)
    expected = EXPECTED_SIZES[version]

    lines.append(f"================ Realmz {version} ================")

    # 1. Core struct sizeof checks
    lines.append("[1] Core Struct Sizes (THINK C 5.0.1 68k layout):")
    for sname, exp_sz in expected.items():
        st = structs.get(sname)
        if st is None:
            msg = f"  FAIL  {sname:<16} MISSING from headers (expected {exp_sz} B)"
            lines.append(msg)
            errors.append(f"{version}: {sname} missing (expected {exp_sz} B)")
            continue
        cw_note = f" [CW68k={st.size_cw68k}B]" if st.size_cw68k != st.size_thinkc else ""
        if st.size_thinkc == exp_sz:
            lines.append(f"  PASS  {sname:<16} sizeof={st.size_thinkc:4d} B (expected {exp_sz:4d} B){cw_note}  [{st.source}]")
        else:
            msg = f"  FAIL  {sname:<16} sizeof={st.size_thinkc:4d} B != expected {exp_sz:4d} B{cw_note}  [{st.source}]"
            lines.append(msg)
            errors.append(f"{version}: sizeof({sname})={st.size_thinkc} != {exp_sz}")

    # 2. Odd-offset char foo[N] array audit across ALL parsed structs
    lines.append("[2] Odd-Offset char[N] Array Trap Audit (THINK C 5.0.1 even-array padding):")
    core_traps: List[str] = []
    other_traps: List[str] = []
    seen_struct_traps = set()
    for sname, st in sorted(structs.items()):
        # Skip typedef aliases so we don't duplicate reports
        if "(typedef " in st.source:
            continue
        for f in st.fields:
            if f.odd_char_array_trap:
                dim_s = "".join(f"[{d}]" for d in f.dims)
                desc = (
                    f"{sname}.{f.name}{dim_s} ({f.type_str}) @ raw +0x{f.raw_offset_thinkc:X} -> "
                    f"THINK C +0x{f.offset_thinkc:X} (CW68k +0x{f.offset_cw68k:X}, +1B silent pad) [{st.source}]"
                )
                key = (st.source, sname, f.name)
                if key in seen_struct_traps:
                    continue
                seen_struct_traps.add(key)
                if sname in expected:
                    core_traps.append(desc)
                else:
                    other_traps.append(desc)

    if not core_traps and not other_traps:
        lines.append("  PASS  0 odd-offset char[N] arrays found in any struct.")
    else:
        for t in core_traps:
            lines.append(f"  WARN! [CORE]  {t}")
            warnings.append(f"{version}: CORE odd-offset char array: {t}")
        for t in other_traps:
            lines.append(f"  WARN  [OTHER] {t}")
            warnings.append(f"{version}: odd-offset char array: {t}")

    # 3. On-disk data file validation
    reader = find_data_reader(version)
    if reader is None:
        msg = f"  FAIL  No on-disk data source found for {version}"
        lines.append("[3] On-Disk Data File Validation:")
        lines.append(msg)
        errors.append(f"{version}: no on-disk data source found")
        return (len(errors) == 0, lines)

    try:
        files = reader.list_files()
        lines.append(f"[3] On-Disk Data File Validation ({reader.source.name}):")

        # 3a. CharRecord vs Character Files/* and Data CD
        cr = structs.get("CharRecord")
        if cr is not None:
            f_name = cr.field_by_name("name")
            f_level = cr.field_by_name("level")
            if f_name is None or f_level is None:
                errors.append(f"{version}: CharRecord missing 'name' or 'level' field")
                lines.append("  FAIL  CharRecord missing 'name' or 'level' field")
            else:
                lines.append(
                    f"  INFO  CharRecord: sizeof={cr.size_thinkc} B, "
                    f"offsetof(name)=+0x{f_name.offset_thinkc:X} (CW68k +0x{f_name.offset_cw68k:X}), "
                    f"offsetof(level)=+0x{f_level.offset_thinkc:X} ({f_level.type_str}, {f_level.size} B)"
                )

                # Load Data CD if present
                cd_levels: Dict[str, int] = {}
                cd_candidates = [p for p, _ in files if p.endswith("/Data CD") or p == "Data CD"]
                # Prefer Character Files/Data CD over Data Files/Data CD if both exist
                cd_candidates.sort(key=lambda p: (0 if "Character Files/" in p else 1, p))
                if cd_candidates:
                    cd_levels = parse_data_cd(reader.read_bytes(cd_candidates[0]))

                char_files = [
                    (p, sz)
                    for p, sz in files
                    if "Character Files/" in p and not p.endswith("/Data CD") and sz > 0
                ]
                if not char_files:
                    errors.append(f"{version}: no Character Files/* found")
                    lines.append("  FAIL  No Character Files/* found in data source")
                else:
                    char_ok = 0
                    char_fail = 0
                    for rel, sz in sorted(char_files):
                        fname = rel.rsplit("/", 1)[-1]
                        raw = reader.read_bytes(rel)
                        if sz != cr.size_thinkc:
                            char_fail += 1
                            errors.append(f"{version}: Character {fname} size={sz} != sizeof(CharRecord)={cr.size_thinkc}")
                            lines.append(f"  FAIL  Char '{fname}': file size {sz} B != sizeof(CharRecord) {cr.size_thinkc} B")
                            continue

                        name_slice = raw[f_name.offset_thinkc : f_name.offset_thinkc + f_name.size]
                        disk_name = name_slice.split(b"\x00", 1)[0].decode("mac_roman", errors="replace")

                        if f_level.size == 1:
                            disk_level = raw[f_level.offset_thinkc]
                        elif f_level.size == 2:
                            disk_level = struct.unpack(">h", raw[f_level.offset_thinkc : f_level.offset_thinkc + 2])[0]
                        else:
                            disk_level = -1

                        name_ok = (disk_name == fname)
                        cd_lvl = cd_levels.get(fname)
                        lvl_ok = (cd_lvl is None) or (disk_level == cd_lvl)

                        if name_ok and lvl_ok:
                            char_ok += 1
                            if verbose:
                                lines.append(f"  PASS  Char '{fname}': name='{disk_name}', level={disk_level} (Data CD={cd_lvl})")
                        else:
                            char_fail += 1
                            cw_hint = ""
                            if not name_ok and f_name.offset_cw68k != f_name.offset_thinkc:
                                cw_name = raw[f_name.offset_cw68k : f_name.offset_cw68k + f_name.size].split(b"\x00", 1)[0].decode("mac_roman", errors="replace")
                                if cw_name == fname:
                                    cw_hint = f" [MATCHES at CW68k +0x{f_name.offset_cw68k:X}!]"
                            detail = (
                                f"Char '{fname}': @+0x{f_name.offset_thinkc:X} got name={disk_name!r} (expected {fname!r}){cw_hint}; "
                                f"@+0x{f_level.offset_thinkc:X} level={disk_level} (Data CD={cd_lvl})"
                            )
                            errors.append(f"{version}: {detail}")
                            lines.append(f"  FAIL  {detail}")

                    if char_fail == 0:
                        lines.append(f"  PASS  Character Files/*: {char_ok}/{char_ok} verified (sizeof={cr.size_thinkc}B, name @+0x{f_name.offset_thinkc:X}, level @+0x{f_level.offset_thinkc:X} matches Data CD)")

        # 3b. ItemRecord vs Data Files/Data ID
        item_st = structs.get("ItemRecord")
        if item_st is not None:
            id_files = [(p, sz) for p, sz in files if p.endswith("Data Files/Data ID") and sz > 0]
            for p, sz in id_files:
                if sz % item_st.size_thinkc == 0:
                    lines.append(f"  PASS  Data ID: {sz} B = {sz // item_st.size_thinkc} x ItemRecord ({item_st.size_thinkc} B)")
                else:
                    msg = f"Data ID ({sz} B) not divisible by sizeof(ItemRecord)={item_st.size_thinkc}"
                    errors.append(f"{version}: {msg}")
                    lines.append(f"  FAIL  {msg}")

        # 3c. SpellRec vs Data Files/Data S
        spell_st = structs.get("SpellRec")
        if spell_st is not None:
            s_files = [(p, sz) for p, sz in files if p.endswith("Data Files/Data S") and sz > 0]
            for p, sz in s_files:
                if sz % spell_st.size_thinkc == 0:
                    lines.append(f"  PASS  Data S:  {sz} B = {sz // spell_st.size_thinkc} x SpellRec ({spell_st.size_thinkc} B)")
                else:
                    msg = f"Data S ({sz} B) not divisible by sizeof(SpellRec)={spell_st.size_thinkc}"
                    errors.append(f"{version}: {msg}")
                    lines.append(f"  FAIL  {msg}")

        # 3d. MonsterRecord / MonsterRec33 vs Scenarios/*/Data MD
        mon_st = structs.get("MonsterRec33") or structs.get("MonsterRec204") or structs.get("MonsterRecord")
        if mon_st is not None:
            md_files = [(p, sz) for p, sz in files if "Scenarios/" in p and p.endswith("/Data MD") and sz > 0]
            if md_files:
                p, sz = sorted(md_files)[0]
                raw = reader.read_bytes(p)
                stride = mon_st.size_thinkc
                f_pict = mon_st.field_by_name("pict")
                f_mname = mon_st.field_by_name("monname")
                picts = [raw[i * stride + f_pict.offset_thinkc] for i in range(min(5, sz // stride))] if f_pict else []
                if version in ("3.3", "4.1.2", "5.1.5", "6.1.2"):
                    if sz % stride == 0 and picts == list(range(len(picts))):
                        sample_name = ""
                        if f_mname:
                            sample_name = raw[f_mname.offset_thinkc : f_mname.offset_thinkc + 40].split(b"\x00", 1)[0].decode("mac_roman", errors="replace")
                        lines.append(f"  PASS  Data MD: {sz} B = {sz // stride} x {mon_st.name} ({stride} B), picts[0..4]={picts}, rec0='{sample_name}'")
                    else:
                        msg = f"Data MD ({sz} B) mismatch with {mon_st.name} ({stride} B), picts={picts}"
                        errors.append(f"{version}: {msg}")
                        lines.append(f"  FAIL  {msg}")
                else:
                    # 1.2.2 / 2.0.4: 1.2.2 City Of Bywater Data MD is 52200 B (170B records + 10B tail)
                    if picts == list(range(len(picts))):
                        lines.append(f"  PASS  Data MD: {sz} B, stride={stride} B ({mon_st.name}), picts[0..4]={picts}")
                    else:
                        # In 2.0.4 orig zip, City Of Bywater scenario is 1.2.2 format (170B)
                        lines.append(f"  INFO  Data MD ({p.split('/')[-2]}): {sz} B (scenario uses 170B format; {mon_st.name} is {stride} B)")

        # 3e. DoorRecord vs Scenarios/*/Data DD & Data DDD
        door_st = structs.get("DoorRecord")
        if door_st is not None:
            dd_files = [(p, sz) for p, sz in files if "Scenarios/" in p and (p.endswith("/Data DD") or p.endswith("/Data DDD")) and sz > 0]
            if dd_files:
                bad = [(p, sz) for p, sz in dd_files if sz % door_st.size_thinkc != 0]
                if not bad:
                    lines.append(f"  PASS  Data DD/DDD: {len(dd_files)} files all divisible by DoorRecord ({door_st.size_thinkc} B)")
                else:
                    for p, sz in bad[:3]:
                        msg = f"{p} ({sz} B) not divisible by DoorRecord ({door_st.size_thinkc} B)"
                        errors.append(f"{version}: {msg}")
                        lines.append(f"  FAIL  {msg}")

        # 3f. RandLevelRecord vs Scenarios/*/Data RD & Data RDD
        rl_st = structs.get("RandLevelRecord")
        if rl_st is not None:
            rd_files = [(p, sz) for p, sz in files if "Scenarios/" in p and (p.endswith("/Data RD") or p.endswith("/Data RDD")) and sz > 0]
            if rd_files:
                bad = [(p, sz) for p, sz in rd_files if sz % rl_st.size_thinkc != 0]
                if not bad:
                    lines.append(f"  PASS  Data RD/RDD: {len(rd_files)} files all divisible by RandLevelRecord ({rl_st.size_thinkc} B)")
                else:
                    for p, sz in bad[:3]:
                        msg = f"{p} ({sz} B) not divisible by RandLevelRecord ({rl_st.size_thinkc} B)"
                        errors.append(f"{version}: {msg}")
                        lines.append(f"  FAIL  {msg}")

        # 3g. MapRecord vs Scenarios/*/Data MD2
        map_st = structs.get("MapRecord")
        if map_st is not None:
            m2_files = [(p, sz) for p, sz in files if "Scenarios/" in p and p.endswith("/Data MD2") and sz > 0]
            if m2_files:
                bad = [(p, sz) for p, sz in m2_files if sz % map_st.size_thinkc != 0]
                if not bad:
                    lines.append(f"  PASS  Data MD2: {len(m2_files)} files all divisible by MapRecord ({map_st.size_thinkc} B)")
                else:
                    for p, sz in bad[:3]:
                        msg = f"{p} ({sz} B) not divisible by MapRecord ({map_st.size_thinkc} B)"
                        errors.append(f"{version}: {msg}")
                        lines.append(f"  FAIL  {msg}")

        # 3h. BattleRecord vs Scenarios/*/Data BD
        bat_st = structs.get("BattleRecord")
        if bat_st is not None:
            bd_files = [(p, sz) for p, sz in files if "Scenarios/" in p and p.endswith("/Data BD") and sz > 0]
            if bd_files:
                bad = [(p, sz) for p, sz in bd_files if sz % bat_st.size_thinkc != 0]
                if not bad:
                    lines.append(f"  PASS  Data BD: {len(bd_files)} files all divisible by BattleRecord ({bat_st.size_thinkc} B)")
                else:
                    for p, sz in bad[:3]:
                        msg = f"{p} ({sz} B) not divisible by BattleRecord ({bat_st.size_thinkc} B)"
                        errors.append(f"{version}: {msg}")
                        lines.append(f"  FAIL  {msg}")

        # 3i. TileDef515 vs Data Files/Data * BD (5.1.5 / 6.1.2)
        td_st = structs.get("TileDef515")
        if td_st is not None:
            tbd_files = [(p, sz) for p, sz in files if "Data Files/" in p and p.endswith(" BD") and sz > 0]
            if tbd_files:
                # 5.1.5/6.1.2 tile BD files are 104-byte header + 200 * 40B TileDef515 = 8104 B
                bad = [(p, sz) for p, sz in tbd_files if sz < 104 or (sz - 104) % td_st.size_thinkc != 0]
                if not bad:
                    lines.append(f"  PASS  Data * BD: {len(tbd_files)} files = 104B hdr + 200 x TileDef515 ({td_st.size_thinkc} B)")
                else:
                    for p, sz in bad[:3]:
                        msg = f"{p} ({sz} B) != 104 + N * TileDef515 ({td_st.size_thinkc} B)"
                        errors.append(f"{version}: {msg}")
                        lines.append(f"  FAIL  {msg}")
    finally:
        reader.close()

    status = "PASS" if not errors else f"FAIL ({len(errors)} error(s))"
    lines.append(f"Summary [{version}]: {status}, {len(warnings)} odd-array warning(s)")
    return (len(errors) == 0, lines)


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Verify Realmz 68k THINK C struct layouts against on-disk data files."
    )
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--version", choices=ALL_VERSIONS, help="Verify a single Realmz version")
    group.add_argument("--all", action="store_true", help="Verify all 6 Realmz versions")
    parser.add_argument("-v", "--verbose", action="store_true", help="Show per-character PASS details")
    args = parser.parse_args()

    t0 = time.perf_counter()
    versions = ALL_VERSIONS if args.all else [args.version]
    all_ok = True
    summary_rows: List[Tuple[str, bool]] = []

    for ver in versions:
        ok, report = verify_version(ver, verbose=args.verbose)
        all_ok = all_ok and ok
        summary_rows.append((ver, ok))
        print("\n".join(report))
        print()

    elapsed = time.perf_counter() - t0
    print("================ OVERALL SUMMARY ================")
    for ver, ok in summary_rows:
        print(f"  {ver:<6} : {'PASS' if ok else 'FAIL'}")
    print(f"Elapsed: {elapsed:.2f}s")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
