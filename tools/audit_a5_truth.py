#!/usr/bin/env python3
"""Binary-truth A5 & systemic porting auditor across all 6 Realmz versions.

Eliminates whack-a-mole porting bugs by checking 4 systemic classes:
  1. Non-zero DATA 0 initialized blocks: Decompresses original DATA 0 + ZERO 0
     (THINK C for 1.2.2-5.1.5, CodeWarrior 68k for 6.1.2) and identifies
     significant non-zero non-string initialized data tables (>=16 bytes) that
     are missing from the rebuilt unified binary's DATA 0.
  2. Contiguous multi-global fread/fwrite blocks: Scans fread(&sym, s1, s2, ...)
     and fwrite(&sym, s1, s2, ...) across versions/*/src/*.c (unified branch)
     where s1 * s2 > sizeof(sym).
  3. Mouse click coordinate-space mismatches: Scans inContent / FindControl /
     PtInRect handlers where GlobalToLocal(&point) is mixed with raw
     gTheEvent.where or where gTheEvent.where is passed to FindControl/PtInRect
     without GlobalToLocal(&gTheEvent.where).
  4. Cross-version variables.h alias parity: Compares #define aliases in
     3.3/4.1.2/5.1.5/6.1.2 variables.h against 1.2.2 and 2.0.4 variables.h to
     flag any global that is aliased in later versions (to a target global that
     also exists in the early version) but left as a separate zeroed global in
     1.2.2/2.0.4 and referenced in src/*.c.

Usage:
  python tools/audit_a5_truth.py --all
  python tools/audit_a5_truth.py 1.2.2 2.0.4
  python tools/audit_a5_truth.py --all --json
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
import zipfile
from collections import defaultdict
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import cw68k_unpack
import thinkc_unpack

ALL_VERSIONS = ["1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"]
EARLY_VERSIONS = ["1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4"]
LATE_VERSIONS = ["2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"]
CW68K_VERSIONS = {"6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"}

# Base C / Mac Toolbox sizes under THINK C 5.0.1 (68k, 16-bit int)
BASE_TYPE_SIZES: dict[str, int] = {
    "char": 1,
    "unsigned char": 1,
    "signed char": 1,
    "Boolean": 1,
    "Byte": 1,
    "SignedByte": 1,
    "short": 2,
    "unsigned short": 2,
    "signed short": 2,
    "int": 2,
    "unsigned int": 2,
    "signed int": 2,
    "Integer": 2,
    "OSErr": 2,
    "long": 4,
    "unsigned long": 4,
    "signed long": 4,
    "LongInt": 4,
    "Fixed": 4,
    "OSType": 4,
    "ResType": 4,
    "Size": 4,
    "float": 4,
    "double": 8,
    "Rect": 8,
    "Point": 4,
    "RGBColor": 6,
    "Pattern": 8,
    "BitMap": 14,
    "EventRecord": 16,
    "Str255": 256,
    "Str63": 64,
    "Str32": 33,
    "Str31": 32,
    "Str15": 16,
    "Ptr": 4,
    "Handle": 4,
    "ControlHandle": 4,
    "PicHandle": 4,
    "PixPatHandle": 4,
    "PixMapHandle": 4,
    "CTabHandle": 4,
    "CIconHandle": 4,
    "WindowPtr": 4,
    "CWindowPtr": 4,
    "GrafPtr": 4,
    "CGrafPtr": 4,
    "DialogPtr": 4,
    "MenuHandle": 4,
    "CCrsrHandle": 4,
    "CursHandle": 4,
    "RgnHandle": 4,
    "SndChannelPtr": 4,
    "SndListHandle": 4,
    "GWorldPtr": 4,
    "FILE": 24,
}

# Known compiler / stdlib runtime tables in DATA 0 (not game data)
RUNTIME_TABLE_PREFIXES: list[tuple[bytes, str]] = [
    (bytes.fromhex("1f001c001f001e001f001e001f001f00"), "THINK C time.h days-in-month"),
    (bytes.fromhex("40004000c90fdaa22168c235"), "THINK C SANE pi constant"),
    (bytes.fromhex("8000007f7fffff3400000000"), "THINK C SANE/IEEE float constants"),
    (bytes.fromhex("5448494e4b2043204c6962726172696573"), "THINK C Libraries banner"),
    (bytes.fromhex("08080808080808400808080808088080"), "CW68k ctype table"),
    (bytes.fromhex("7f8a8c8d8e969a9f8788898a8b8c8d8e"), "CW68k MacRoman tolower/toupper"),
    (bytes.fromhex("7f80818283848586e7cbe580cc818283"), "CW68k MacRoman charset map"),
    (bytes.fromhex("fffffd3cfffffd44fffffd4cfffffd54"), "CW68k runtime pointer table"),
    (bytes.fromhex("fffffd96fffffd9efffffda8fffffdae"), "CW68k runtime pointer table"),
    (bytes.fromhex("252e32640000252e33640000"), "CW68k strftime format strings"),
    (bytes.fromhex("252e3464000025250000"), "CW68k strftime format strings"),
    (bytes.fromhex("ef8100000000638232000000"), "CW68k runtime exception/init table"),
    (bytes.fromhex("01140101010001000004005000180000"), "CW68k SIOUX/console defaults"),
    (bytes.fromhex("4b868000000000004bba80ff00000000"), "CW68k exception/RTTI table"),
    (bytes.fromhex("0b00000000000000000000000000ffff"), "CW68k runtime table"),
    (bytes.fromhex("4180000041c4000041fc0000"), "CW68k float constants"),
]


# ---------------------------------------------------------------------------
# Source preprocessing helpers
# ---------------------------------------------------------------------------

def strip_comments(code: str) -> str:
    code = re.sub(r"/\*[\s\S]*?\*/", lambda m: "\n" * m.group(0).count("\n"), code)
    code = re.sub(r"//[^\n]*", "", code)
    return code


def strip_comments_and_strings(code: str) -> str:
    out: list[str] = []
    i = 0
    n = len(code)
    while i < n:
        c = code[i]
        if c == "/" and i + 1 < n and code[i + 1] == "*":
            i += 2
            while i + 1 < n and not (code[i] == "*" and code[i + 1] == "/"):
                if code[i] == "\n":
                    out.append("\n")
                i += 1
            i += 2
            out.append(" ")
        elif c == "/" and i + 1 < n and code[i + 1] == "/":
            while i < n and code[i] != "\n":
                i += 1
        elif c in ('"', "'"):
            q = c
            out.append(q)
            i += 1
            while i < n and code[i] != q:
                if code[i] == "\\" and i + 1 < n:
                    if code[i + 1] == "\n":
                        out.append("\n")
                    i += 2
                else:
                    if code[i] == "\n":
                        out.append("\n")
                    i += 1
            if i < n:
                out.append(q)
                i += 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def filter_unified_lines(text: str) -> list[str]:
    """Return lines with non-REALMZ_UNIFIED_BUILD branches blanked out (1-based line numbers preserved)."""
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


# ---------------------------------------------------------------------------
# Resource fork & DATA 0 loading
# ---------------------------------------------------------------------------

def _unwrap_appledouble(raw: bytes) -> bytes:
    if len(raw) >= 26:
        magic, ver = struct.unpack(">II", raw[:8])
        if magic == 0x00051607 and ver == 0x00020000:
            num_entries = struct.unpack(">H", raw[24:26])[0]
            for i in range(num_entries):
                eid, off, length = struct.unpack(">III", raw[26 + i * 12 : 38 + i * 12])
                if eid == 2:
                    return raw[off : off + length]
    return raw


def load_rsrc_fork(ver: str, rebuilt: bool = False) -> tuple[bytes | None, str]:
    vshort = ver.replace(".", "").replace("-beta", "b")
    if rebuilt:
        p = ROOT / "build" / f"Realmz_{ver}_rebuilt.rsrc"
        if p.exists():
            return thinkc_unpack.extract_rsrc_fork(p), str(p.relative_to(ROOT))
        return None, ""

    candidates: list[Path] = []
    for base_dir in (ROOT / "build" / f"realmz_{vshort}_stage", ROOT / "build" / f"extracted_{vshort}"):
        if base_dir.exists():
            for pat in (f"Realmz {ver}.rsrc", f"Divine Right {ver}.rsrc", f"Realmz {ver.replace('-beta', '')}.rsrc", "Realmz 8.r1.rsrc"):
                for p in sorted(base_dir.rglob(pat), key=lambda x: -x.stat().st_size):
                    candidates.append(p)
    candidates.extend([
        ROOT / "Ref" / f"Realmz {ver}" / f"Realmz {ver}.rsrc",
        Path(r"F:\Unarchiver") / f"Realmz {ver}" / f"Realmz {ver}.rsrc",
        Path(r"F:\Unarchiver") / f"Realmz™ {ver} ƒ" / f"Realmz {ver}.rsrc",
        ROOT / "build" / f"realmz_{vshort}.rsrc",
    ])
    for cand in candidates:
        if cand.exists() and cand.is_file():
            try:
                lbl = str(cand.relative_to(ROOT))
            except ValueError:
                lbl = str(cand)
            return thinkc_unpack.extract_rsrc_fork(cand), lbl

    orig_zip = ROOT / "build" / f"_oracle_diff_{ver}" / "orig.zip"
    if orig_zip.exists():
        with zipfile.ZipFile(orig_zip, "r") as z:
            exact = f"__MACOSX/Realmz/._Realmz {ver}"
            chosen = exact if exact in z.namelist() else None
            if not chosen:
                for info in z.infolist():
                    base = info.filename.rsplit("/", 1)[-1]
                    low = base.lower()
                    if (
                        info.file_size > 10000
                        and base.startswith("._Realmz")
                        and not any(k in low for k in ("manual", "tips", "editor", "spell", "music"))
                    ):
                        chosen = info.filename
                        break
            if chosen:
                raw = z.read(chosen)
                return _unwrap_appledouble(raw), f"orig.zip:{chosen}"
    return None, ""


def decompress_a5_data(ver: str, rebuilt: bool = False) -> tuple[bytes | None, int, str]:
    """Return (decompressed_a5_bytes, below_a5_offset, source_label)."""
    rsrc, label = load_rsrc_fork(ver, rebuilt=rebuilt)
    if rsrc:
        res = thinkc_unpack.parse_resource_fork(rsrc)
        if (b"CODE", 0) in res and (b"DATA", 0) in res:
            c0 = res[(b"CODE", 0)]["data"]
            above_a5, below_a5, _jt_len, _jt_off = struct.unpack(">IIII", c0[:16])
            d0 = res[(b"DATA", 0)]["data"]
            if (b"ZERO", 0) in res:
                z0 = res[(b"ZERO", 0)]["data"]
                buf = thinkc_unpack.decompress_thinkc_globals(d0, z0, below_a5)
                return bytes(buf), below_a5, label
            else:
                buf, _, _ = cw68k_unpack.decompress_cw_data0(d0, below_a5, above_a5)
                return bytes(buf), below_a5, label

    # Fallback for CW 68k Far or extracted directories
    if not rebuilt:
        vshort = ver.replace(".", "").replace("-beta", "b")
        if ver in CW68K_VERSIONS:
            for edir in (
                ROOT / f"extracted_{vshort}",
                ROOT / "build" / f"extracted_{vshort}" / "extracted",
                ROOT / "build" / f"extracted_{vshort}",
            ):
                p = edir / "relocated" / "a5_data.bin"
                m = edir / "manifest.json"
                if p.exists() and m.exists():
                    meta = json.loads(m.read_text(encoding="utf-8"))
                    ba5 = meta.get("below_a5", 0x1F48)
                    return p.read_bytes(), ba5, str(p.relative_to(ROOT))
        else:
            edir = ROOT / ("extracted" if ver == "1.2.2" else f"extracted_{vshort}")
            p = edir / "relocated" / "globals_below_a5.bin"
            if p.exists():
                data = p.read_bytes()
                return data, len(data), str(p.relative_to(ROOT))

    return None, 0, ""


# ---------------------------------------------------------------------------
# CHECK 1: Non-zero DATA 0 initialized blocks
# ---------------------------------------------------------------------------

def _is_short_string_table(blk: bytes) -> bool:
    """Detect packed short C/Pascal string tables (e.g. 'A:\\0B:\\0C:', 'w+b\\0RLMZ\\0Figh\\0Monk')."""
    if not blk:
        return True
    # Count printable ASCII bytes vs non-zero bytes, allowing Pascal length prefixes
    n = len(blk)
    i = 0
    text_bytes = 0
    nonzero_bytes = sum(1 for b in blk if b != 0)
    if nonzero_bytes == 0:
        return True
    while i < n:
        b = blk[i]
        if b == 0:
            i += 1
            continue
        # Pascal short string: length 1..15 followed by that many printable ASCII chars
        if 1 <= b <= 15 and i + 1 + b <= n and all(0x20 <= blk[i + 1 + k] <= 0x7E or blk[i + 1 + k] == 0xA5 for k in range(b)):
            text_bytes += 1 + b
            i += 1 + b
            continue
        # Printable ASCII run >= 2, or single printable ASCII char bounded by NUL/start/end
        if 0x20 <= b <= 0x7E:
            j = i
            while j < n and 0x20 <= blk[j] <= 0x7E:
                j += 1
            if j - i >= 2 or ((i == 0 or blk[i - 1] == 0) and (j == n or blk[j] == 0)):
                text_bytes += (j - i)
                i = j
                continue
        i += 1
    return (text_bytes / nonzero_bytes) >= 0.65


def _runtime_table_label(blk: bytes) -> str | None:
    for prefix, label in RUNTIME_TABLE_PREFIXES:
        if blk.startswith(prefix) or prefix in blk[:48]:
            return label
    return None


def _summarize_table_values(blk: bytes) -> str:
    """Return a concise heuristic preview of the table's numeric values."""
    # Check if big-endian int32 negative XP-like or int16 table
    if len(blk) >= 16 and len(blk) % 2 == 0:
        s32 = [struct.unpack_from(">i", blk, off)[0] for off in range(0, min(16, len(blk) - 3), 4)]
        if all(-500000 <= v <= 500000 and abs(v) >= 500 for v in s32):
            return f"int32: {s32}"
        s16 = [struct.unpack_from(">h", blk, off)[0] for off in range(0, min(16, len(blk) - 1), 2)]
        if all(-1000 <= v <= 5000 for v in s16):
            return f"int16: {s16}"
    s8 = [struct.unpack_from(">b", blk, off)[0] for off in range(min(12, len(blk)))]
    return f"int8: {s8}"


def check_1_data0_tables(ver: str) -> dict[str, Any]:
    orig, orig_ba5, orig_src = decompress_a5_data(ver, rebuilt=False)
    reb, _reb_ba5, reb_src = decompress_a5_data(ver, rebuilt=True)

    result: dict[str, Any] = {
        "orig_source": orig_src,
        "rebuilt_source": reb_src,
        "total_tables": 0,
        "runtime_skipped": 0,
        "missing": [],
    }
    if orig is None:
        result["error"] = "Original DATA 0 not found"
        return result
    if reb is None:
        result["error"] = "Rebuilt DATA 0 not found"
        return result

    # Mask out zero bytes and printable ASCII strings (>=5 chars + optional Pascal len byte)
    mask = bytearray(1 if b != 0 else 0 for b in orig)
    for m in re.finditer(rb"[\x20-\x7e]{5,}", orig):
        s, e = m.start(), m.end()
        if s > 0 and orig[s - 1] == (e - s):
            s -= 1
        for k in range(s, e):
            mask[k] = 0

    # Extract contiguous non-string binary regions (bridging <=6 zero/masked bytes)
    tables: list[tuple[int, int, bytes]] = []
    i = 0
    n = len(orig)
    while i < n:
        if mask[i]:
            start = i
            while i < n:
                if mask[i]:
                    i += 1
                else:
                    g = i
                    while g < n and not mask[g]:
                        g += 1
                    if g - i <= 6 and g < n:
                        i = g
                    else:
                        break
            end = i
            while end > start and not mask[end - 1]:
                end -= 1
            nz = sum(mask[start:end])
            if end - start >= 16 and nz >= 12:
                blk = orig[start:end]
                if not _is_short_string_table(blk):
                    tables.append((start, end, blk))
        else:
            i += 1

    # Also check if any leading short string got glued to a numeric table (e.g. "w+b\0scen\0\0\0\0" + XP table)
    refined: list[tuple[int, int, bytes]] = []
    for start, end, blk in tables:
        # Trim leading short printable prefix if followed by binary data
        trim = 0
        while trim + 4 < len(blk) and (0x20 <= blk[trim] <= 0x7E or blk[trim] == 0):
            # Stop if we hit a 0x00 followed by non-printable binary or 0x00 0x01..
            if blk[trim] == 0 and trim + 1 < len(blk) and not (0x20 <= blk[trim + 1] <= 0x7E or blk[trim + 1] == 0):
                trim += 1
                break
            trim += 1
        if 4 <= trim <= 24 and len(blk) - trim >= 16:
            # Only trim if the prefix is genuinely text (e.g. "w+b\0scen\0")
            pref = blk[:trim]
            if sum(1 for b in pref if 0x20 <= b <= 0x7E) >= 3:
                start += trim
                blk = blk[trim:]
        refined.append((start, end, blk))

    result["total_tables"] = len(refined)
    for start, end, blk in refined:
        rt_label = _runtime_table_label(blk)
        if rt_label:
            result["runtime_skipped"] += 1
            continue

        # Check presence in rebuilt DATA 0 (exact match or >=50% of 16-byte windows)
        found = blk in reb
        if not found and len(blk) >= 16:
            hits = 0
            total = 0
            for off in range(0, len(blk) - 15, 4):
                total += 1
                if blk[off : off + 16] in reb:
                    hits += 1
            if total > 0 and (hits / total) >= 0.5:
                found = True

        if not found:
            a5_off = start - orig_ba5
            result["missing"].append({
                "a5_offset": f"A5{a5_off:+#08x}",
                "buf_offset": f"0x{start:05x}",
                "length": len(blk),
                "hex_preview": blk[:24].hex(),
                "values_hint": _summarize_table_values(blk),
            })

    return result


# ---------------------------------------------------------------------------
# CHECK 2: Contiguous multi-global fread/fwrite blocks
# ---------------------------------------------------------------------------

def _align2(n: int) -> int:
    return (n + 1) & ~1


def parse_struct_and_global_sizes(src: Path) -> tuple[dict[str, int], dict[str, tuple[str, int]], dict[str, str]]:
    """Parse struct sizes, global variable sizes, and #define alias chains from headers & globals_*.c."""
    type_sizes = dict(BASE_TYPE_SIZES)
    aliases: dict[str, str] = {}
    globals_map: dict[str, tuple[str, int]] = {}  # name -> (type_desc, total_bytes)

    files_to_read = [src / "realmz_globals.h", src / "variables.h"] + sorted(src.glob("globals_*.c"))

    # Pass 1: collect #define aliases and typedef structs (iterative for nested structs)
    raw_texts: list[str] = []
    for f in files_to_read:
        if f.exists():
            raw = strip_comments(f.read_text(encoding="latin-1", errors="ignore"))
            raw_texts.append(raw)
            for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+(.+?)\s*$", raw, re.M):
                name, rhs = m.group(1), m.group(2).strip()
                if name not in ("REALMZ_VARIABLES_H", "REALMZ_UNIFIED_BUILD", "NIL"):
                    aliases[name] = rhs

    # Extract all `typedef struct [tag] { ... } Name;` blocks
    struct_defs: list[tuple[str, str]] = []
    struct_re = re.compile(r"typedef\s+struct\s*(?:[A-Za-z_]\w*\s*)?\{([^{}]*)\}\s*([A-Za-z_]\w*)\s*;", re.S)
    for txt in raw_texts:
        for m in struct_re.finditer(txt):
            struct_defs.append((m.group(2), m.group(1)))

    # Also handle named structs like `struct RealmzState { ... };` (gS)
    gS_fields: dict[str, tuple[str, int]] = {}
    named_struct_re = re.compile(r"struct\s+([A-Za-z_]\w*)\s*\{([^{}]*)\}\s*;", re.S)
    named_structs: list[tuple[str, str]] = []
    for txt in raw_texts:
        for m in named_struct_re.finditer(txt):
            named_structs.append((m.group(1), m.group(2)))

    def _compute_struct_body_size(body: str, record_fields: dict[str, tuple[str, int]] | None = None) -> int:
        offset = 0
        for stmt in body.split(";"):
            stmt = stmt.strip()
            if not stmt or stmt.startswith("#"):
                continue
            # Match type + comma-separated declarators
            m = re.match(r"^(?:struct\s+)?(unsigned\s+\w+|signed\s+\w+|\w+)\s+(.+)$", stmt, re.S)
            if not m:
                continue
            base_ty = re.sub(r"\s+", " ", m.group(1).strip())
            decls_str = m.group(2).strip()
            for decl in decls_str.split(","):
                decl = decl.strip()
                dm = re.match(r"^(\*+)?\s*([A-Za-z_]\w*)\s*((?:\[(?:0x[0-9A-Fa-f]+|\d+)\])*)$", decl)
                if not dm:
                    continue
                is_ptr = bool(dm.group(1))
                fname = dm.group(2)
                dims_s = dm.group(3)
                esz = 4 if is_ptr else type_sizes.get(base_ty, 0)
                if esz == 0:
                    continue
                dims = [int(x, 0) for x in re.findall(r"\[(0x[0-9A-Fa-f]+|\d+)\]", dims_s)]
                count = 1
                for d in dims:
                    count *= d
                if esz >= 2:
                    offset = _align2(offset)
                total = esz * count
                if record_fields is not None:
                    record_fields[fname] = (base_ty + ("*" if is_ptr else "") + dims_s, total)
                offset += total
        return _align2(offset)

    # Iterate 3 passes to resolve nested typedef structs
    for _ in range(3):
        for sname, sbody in struct_defs:
            sz = _compute_struct_body_size(sbody)
            if sz > 0:
                type_sizes[sname] = sz
        for sname, sbody in named_structs:
            rec = gS_fields if "State" in sname or "Globals" in sname or "gS" in sname else None
            sz = _compute_struct_body_size(sbody, record_fields=rec)
            if sz > 0:
                type_sizes[sname] = sz

    # Also parse `typedef struct { ... } RealmzState;` if gS is a typedef
    for sname, sbody in struct_defs:
        if "State" in sname or "Globals" in sname:
            _compute_struct_body_size(sbody, record_fields=gS_fields)

    # Pass 2: parse top-level global declarations (brace depth == 0 only!)
    decl_line_re = re.compile(
        r"^\s*(?:extern\s+)?(?:static\s+)?(?:struct\s+)?(unsigned\s+\w+|signed\s+\w+|\w+)\s+(.+?)\s*;$"
    )
    for txt in raw_texts:
        depth = 0
        for line in txt.splitlines():
            clean = line.strip()
            if not clean or clean.startswith("#"):
                continue
            # Track braces on this line
            open_b = clean.count("{")
            close_b = clean.count("}")
            if depth == 0 and open_b == 0 and close_b == 0:
                if not clean.startswith(("typedef ", "return ", "goto ", "case ")):
                    m = decl_line_re.match(clean)
                    if m:
                        base_ty = re.sub(r"\s+", " ", m.group(1).strip())
                        decls_str = m.group(2).strip()
                        # Skip function prototypes
                        if "(" in decls_str:
                            pass
                        else:
                            for decl in decls_str.split(","):
                                decl = decl.split("=")[0].strip()
                                dm = re.match(r"^(\*+)?\s*([A-Za-z_]\w*)\s*((?:\[(?:0x[0-9A-Fa-f]+|\d+)\])*)$", decl)
                                if not dm:
                                    continue
                                is_ptr = bool(dm.group(1))
                                gname = dm.group(2)
                                dims_s = dm.group(3)
                                esz = 4 if is_ptr else type_sizes.get(base_ty, 0)
                                if esz == 0:
                                    continue
                                dims = [int(x, 0) for x in re.findall(r"\[(0x[0-9A-Fa-f]+|\d+)\]", dims_s)]
                                total = esz
                                for d in dims:
                                    total *= d
                                if gname not in globals_map or total > globals_map[gname][1]:
                                    globals_map[gname] = (base_ty + ("*" if is_ptr else "") + dims_s, total)
            depth += open_b - close_b
            if depth < 0:
                depth = 0

    # Map gS fields via `#define foo (gS.foo)` or `#define foo (gS.bar)`
    for alias, rhs in aliases.items():
        m = re.match(r"^\(?\s*gS\.([A-Za-z_]\w*)\s*\)?$", rhs)
        if m and m.group(1) in gS_fields:
            globals_map[alias] = gS_fields[m.group(1)]

    # Resolve simple alias chains `#define a b`
    for _ in range(3):
        for alias, rhs in aliases.items():
            if alias not in globals_map and rhs in globals_map:
                globals_map[alias] = globals_map[rhs]

    return type_sizes, globals_map, aliases


def _eval_size_expr(expr: str, type_sizes: dict[str, int], globals_map: dict[str, tuple[str, int]]) -> int | None:
    expr = expr.strip().rstrip("LlUu")
    if re.match(r"^(?:0x[0-9A-Fa-f]+|\d+)$", expr):
        return int(expr, 0)
    m = re.match(r"^sizeof\s*\(\s*([A-Za-z_]\w*)\s*\)$", expr)
    if m:
        tok = m.group(1)
        if tok in type_sizes:
            return type_sizes[tok]
        if tok in globals_map:
            return globals_map[tok][1]
    return None


def check_2_contiguous_io(ver: str) -> list[dict[str, Any]]:
    src = ROOT / "versions" / ver / "src"
    type_sizes, globals_map, _aliases = parse_struct_and_global_sizes(src)
    hits: list[dict[str, Any]] = []

    io_re = re.compile(
        r"\b(fread|fwrite)\s*\(\s*(?:\([^)]*\)\s*)?&\s*([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?)\s*,\s*([^,]+?)\s*,\s*([^,]+?)\s*,"
    )

    for p in active_c_files(src):
        raw = p.read_text(encoding="latin-1", errors="ignore")
        lines = filter_unified_lines(strip_comments(raw))
        # Track local variable names in current function to avoid misattributing locals
        local_vars: set[str] = set()
        brace_depth = 0
        for ln, line in enumerate(lines, 1):
            if brace_depth == 0:
                local_vars.clear()
            else:
                # Simple local decl check
                lm = re.match(
                    r"^\s*(?:static\s+)?(?:register\s+)?(?:struct\s+)?(?:unsigned\s+|signed\s+)?([A-Za-z_]\w*)\s+(.+);",
                    line,
                )
                if lm and lm.group(1) in type_sizes:
                    for d in lm.group(2).split(","):
                        dm = re.match(r"^\s*\*?\s*([A-Za-z_]\w*)", d)
                        if dm:
                            local_vars.add(dm.group(1))
            brace_depth += line.count("{") - line.count("}")
            if brace_depth < 0:
                brace_depth = 0

            for m in io_re.finditer(line):
                op, sym, s1_s, s2_s = m.group(1), m.group(2), m.group(3), m.group(4)
                base_sym = sym.split(".")[0]
                if base_sym in local_vars:
                    continue
                if sym not in globals_map:
                    continue
                s1 = _eval_size_expr(s1_s, type_sizes, globals_map)
                s2 = _eval_size_expr(s2_s, type_sizes, globals_map)
                if s1 is None or s2 is None:
                    continue
                nbytes = s1 * s2
                ty_desc, gsize = globals_map[sym]
                if gsize > 0 and nbytes > gsize:
                    hits.append({
                        "file": p.name,
                        "line": ln,
                        "op": op,
                        "symbol": sym,
                        "io_bytes": nbytes,
                        "sym_bytes": gsize,
                        "sym_type": ty_desc,
                        "snippet": line.strip()[:100],
                    })
    return hits


# ---------------------------------------------------------------------------
# CHECK 3: Mouse click coordinate-space mismatches
# ---------------------------------------------------------------------------

def check_3_coord_mismatches(ver: str) -> list[dict[str, Any]]:
    src = ROOT / "versions" / ver / "src"
    hits: list[dict[str, Any]] = []
    seen: set[tuple[str, int]] = set()

    g2l_re = re.compile(r"GlobalToLocal\s*\(\s*&\s*([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?)\s*\)")
    where_use_re = re.compile(r"\b(FindControl|PtInRect)\s*\(\s*gTheEvent\.where\b")

    for p in active_c_files(src):
        raw = p.read_text(encoding="latin-1", errors="ignore")
        lines = filter_unified_lines(strip_comments(raw))
        n = len(lines)

        for i, line in enumerate(lines):
            # Case A: GlobalToLocal(&pvar) where pvar != gTheEvent.where, followed by FindControl/PtInRect(gTheEvent.where, ...)
            m = g2l_re.search(line)
            if m:
                pvar = m.group(1)
                if pvar != "gTheEvent.where":
                    # Scan forward until next `case ` / `break;` / `}` closing the handler (up to 65 lines)
                    win_lines: list[tuple[int, str]] = []
                    for j in range(i + 1, min(n, i + 65)):
                        lj = lines[j]
                        if re.match(r"^\s*(?:case\s+\w+|default)\s*:", lj):
                            break
                        win_lines.append((j + 1, lj))
                        if re.match(r"^\s*GlobalToLocal\s*\(\s*&\s*gTheEvent\.where\s*\)", lj):
                            # gTheEvent.where itself was converted later, stop scanning
                            win_lines.clear()
                            break

                    where_hits = [(ln, wm.group(1)) for ln, lj in win_lines for wm in where_use_re.finditer(lj)]
                    pvar_re = re.compile(r"\b(FindControl|PtInRect)\s*\(\s*" + re.escape(pvar) + r"\b")
                    pvar_hits = [(ln, pm.group(1)) for ln, lj in win_lines for pm in pvar_re.finditer(lj)]

                    if where_hits:
                        key = (p.name, i + 1)
                        if key not in seen:
                            seen.add(key)
                            kind = (
                                f"mixed GlobalToLocal(&{pvar}) with raw gTheEvent.where in {where_hits[0][1]} (L{where_hits[0][0]}) and {pvar} in {pvar_hits[0][1]} (L{pvar_hits[0][0]})"
                                if pvar_hits
                                else f"GlobalToLocal(&{pvar}) unused; raw gTheEvent.where passed to {where_hits[0][1]} (L{where_hits[0][0]})"
                            )
                            hits.append({
                                "file": p.name,
                                "line": i + 1,
                                "local_var": pvar,
                                "where_line": where_hits[0][0],
                                "kind": kind,
                            })

            # Case B: FindControl/PtInRect(gTheEvent.where, ...) without any GlobalToLocal(&gTheEvent.where)
            # earlier in the same case/handler (scan back up to 120 lines, stopping at enclosing case/function start)
            wm = where_use_re.search(line)
            if wm:
                lb_lines: list[str] = []
                for k in range(i, max(-1, i - 120), -1):
                    lk = lines[k]
                    lb_lines.append(lk)
                    if k < i and (re.match(r"^\s*(?:case\s+\w+|default)\s*:", lk) or re.match(r"^\{", lk)):
                        break
                lookback = "\n".join(lb_lines)
                if not re.search(r"GlobalToLocal\s*\(\s*&\s*gTheEvent\.where\s*\)", lookback):
                    # Avoid duplicating if Case A already flagged a GlobalToLocal(&point) in this handler
                    if not re.search(r"GlobalToLocal\s*\(\s*&\s*[A-Za-z_]\w*\s*\)", lookback):
                        key = (p.name, i + 1)
                        if key not in seen:
                            seen.add(key)
                            hits.append({
                                "file": p.name,
                                "line": i + 1,
                                "local_var": None,
                                "where_line": i + 1,
                                "kind": f"{wm.group(1)}(gTheEvent.where, ...) without prior GlobalToLocal(&gTheEvent.where)",
                            })

    return hits


# ---------------------------------------------------------------------------
# CHECK 4: Cross-version variables.h alias parity
# ---------------------------------------------------------------------------

def _parse_version_globals_and_aliases(ver: str) -> tuple[dict[str, str], set[str]]:
    src = ROOT / "versions" / ver / "src"
    aliases: dict[str, str] = {}
    globals_set: set[str] = set()

    vh = src / "variables.h"
    if vh.exists():
        txt = strip_comments(vh.read_text(encoding="latin-1", errors="ignore"))
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+(.+?)\s*$", txt, re.M):
            name, rhs = m.group(1), m.group(2).strip()
            if name in ("REALMZ_VARIABLES_H", "REALMZ_UNIFIED_BUILD", "NIL"):
                continue
            # Self-mapping to gS or heap pointer is a storage decl, not a cross-symbol alias
            if rhs in (f"(gS.{name})", f"gS.{name}", f"(*{name}_ptr)"):
                globals_set.add(name)
                continue
            # Ignore pure integer/string constants
            if re.match(r"^(?:0x[0-9A-Fa-f]+|\d+)[LlUu]?$", rhs) or rhs.startswith('"'):
                continue
            aliases[name] = rhs
        # Top-level extern declarations
        depth = 0
        for line in txt.splitlines():
            st = line.strip()
            if depth == 0 and st.startswith("extern "):
                for dm in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?:,|;)", st):
                    globals_set.add(dm.group(1))
            depth += st.count("{") - st.count("}")
            if depth < 0:
                depth = 0

    rg = src / "realmz_globals.h"
    if rg.exists():
        txt = strip_comments(rg.read_text(encoding="latin-1", errors="ignore"))
        depth = 0
        for line in txt.splitlines():
            st = line.strip()
            if depth == 0 and st.startswith("extern "):
                for dm in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?:,|;)", st):
                    globals_set.add(dm.group(1))
            depth += st.count("{") - st.count("}")
            if depth < 0:
                depth = 0

    return aliases, globals_set


def _extract_target_idents(rhs: str) -> list[str]:
    """Extract candidate target global identifiers from a #define RHS like '(*((DoorRec *)&infodoor))'."""
    skip = {
        "gS", "char", "short", "int", "long", "unsigned", "signed", "void", "struct",
        "DoorRec", "DoorRecord", "EncRec", "Enc1Rec", "Enc2Rec", "BitMap", "Rect",
        "Point", "ControlHandle", "PicHandle", "PixMapHandle", "WindowPtr",
    }
    toks = re.findall(r"\b([A-Za-z_]\w*)\b", rhs)
    return [t for t in toks if t not in skip and not t.startswith("HB_")]


def check_4_alias_parity() -> dict[str, list[dict[str, Any]]]:
    late_aliases: dict[str, dict[str, str]] = {}
    for v in LATE_VERSIONS:
        al, _ = _parse_version_globals_and_aliases(v)
        for sym, rhs in al.items():
            late_aliases.setdefault(sym, {})[v] = rhs

    results: dict[str, list[dict[str, Any]]] = {}
    for early in EARLY_VERSIONS:
        al, globs = _parse_version_globals_and_aliases(early)
        src = ROOT / "versions" / early / "src"

        # Collect identifiers referenced in active unified src/*.c
        ref_files: dict[str, list[str]] = defaultdict(list)
        tok_re = re.compile(r"\b([A-Za-z_]\w*)\b")
        for p in active_c_files(src):
            clean = strip_comments_and_strings(p.read_text(encoding="latin-1", errors="ignore"))
            u_text = "\n".join(filter_unified_lines(clean))
            for tok in set(tok_re.findall(u_text)):
                ref_files[tok].append(p.name)

        flagged: list[dict[str, Any]] = []
        for sym, vmap in sorted(late_aliases.items()):
            if sym in al:
                continue
            if sym not in globs:
                continue
            if sym not in ref_files:
                continue
            # Require at least one target global from the late alias RHS to exist in early's globals/aliases
            sample_v = next(iter(vmap))
            rhs = vmap[sample_v]
            target_idents = _extract_target_idents(rhs)
            if not any(t in globs or t in al for t in target_idents):
                continue
            flagged.append({
                "symbol": sym,
                "late_alias": rhs,
                "late_versions": list(vmap.keys()),
                "ref_files": sorted(ref_files[sym]),
            })
        results[early] = flagged
    return results


# ---------------------------------------------------------------------------
# Main runner & reporting
# ---------------------------------------------------------------------------

def run_audit(versions: list[str], as_json: bool = False) -> int:
    alias_parity_all = check_4_alias_parity()
    report: dict[str, Any] = {}
    total_issues = 0

    for ver in versions:
        c1 = check_1_data0_tables(ver)
        c2 = check_2_contiguous_io(ver)
        c3 = check_3_coord_mismatches(ver)
        c4 = alias_parity_all.get(ver, [])

        v_issues = len(c1.get("missing", [])) + len(c2) + len(c3) + len(c4)
        total_issues += v_issues
        report[ver] = {
            "check1_data0_tables": c1,
            "check2_contiguous_io": c2,
            "check3_coord_mismatches": c3,
            "check4_alias_parity": c4,
            "total_issues": v_issues,
        }

    if as_json:
        print(json.dumps(report, indent=2))
        return 1 if total_issues > 0 else 0

    print("=" * 78)
    print("REALMZ A5 BINARY-TRUTH AUDITOR (4 Systemic Classes)")
    print("=" * 78)

    for ver in versions:
        r = report[ver]
        c1 = r["check1_data0_tables"]
        c2 = r["check2_contiguous_io"]
        c3 = r["check3_coord_mismatches"]
        c4 = r["check4_alias_parity"]
        print(f"\n{'=' * 78}")
        print(f"VERSION {ver}  |  Issues: C1(DATA0)={len(c1.get('missing', []))}  C2(IO)={len(c2)}  C3(Coord)={len(c3)}  C4(Alias)={len(c4)}")
        print(f"{'=' * 78}")

        # Check 1
        print(f"\n[1] Non-zero DATA 0 Initialized Tables (>=16B): {len(c1.get('missing', []))} missing (of {c1['total_tables']} tables, {c1['runtime_skipped']} runtime skipped)")
        if "error" in c1:
            print(f"  ERROR: {c1['error']}")
        else:
            print(f"  orig: {c1['orig_source']}  |  rebuilt: {c1['rebuilt_source']}")
            for item in c1["missing"]:
                print(f"  MISSING {item['a5_offset']} (buf {item['buf_offset']}, {item['length']:4d}B)  {item['values_hint']}  hex={item['hex_preview']}")

        # Check 2
        print(f"\n[2] Contiguous Multi-Global fread/fwrite (> sizeof(sym)): {len(c2)}")
        for item in c2:
            print(f"  {item['file']}:{item['line']}  {item['op']}(&{item['symbol']}, ...) = {item['io_bytes']}B > sizeof({item['symbol']})={item['sym_bytes']}B ({item['sym_type']})")

        # Check 3
        print(f"\n[3] Mouse Click Coordinate-Space Mismatches: {len(c3)}")
        for item in c3:
            print(f"  {item['file']}:{item['line']}  {item['kind']}")

        # Check 4
        if ver in EARLY_VERSIONS:
            print(f"\n[4] Cross-Version variables.h Alias Parity (vs 3.3-6.1.2): {len(c4)}")
            for item in c4:
                f_str = ", ".join(item["ref_files"][:4])
                if len(item["ref_files"]) > 4:
                    f_str += f" (+{len(item['ref_files']) - 4} more)"
                print(f"  {item['symbol']:22s} -> {item['late_alias']:28s} (in {','.join(item['late_versions'])})  refs: {f_str}")

    print("\n" + "=" * 78)
    print("SUMMARY TABLE")
    print("=" * 78)
    print(f"{'Version':<10} {'C1(DATA0)':>10} {'C2(IO)':>8} {'C3(Coord)':>10} {'C4(Alias)':>10} {'Total':>8}")
    print("-" * 60)
    for ver in versions:
        r = report[ver]
        m1 = len(r["check1_data0_tables"].get("missing", []))
        m2 = len(r["check2_contiguous_io"])
        m3 = len(r["check3_coord_mismatches"])
        m4 = len(r["check4_alias_parity"])
        print(f"{ver:<10} {m1:>10} {m2:>8} {m3:>10} {m4:>10} {r['total_issues']:>8}")
    print("-" * 60)
    print(f"TOTAL ISSUES: {total_issues}")
    return 1 if total_issues > 0 else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="Realmz A5 binary-truth auditor (4 systemic classes)")
    ap.add_argument("versions", nargs="*", help="Versions to audit (e.g. 1.2.2 2.0.4)")
    ap.add_argument("--all", action="store_true", help="Audit all 6 versions")
    ap.add_argument("--json", action="store_true", help="Emit JSON report")
    args = ap.parse_args()

    versions = ALL_VERSIONS if args.all or not args.versions else args.versions
    return run_audit(versions, as_json=args.json)


if __name__ == "__main__":
    sys.exit(main())
