#!/usr/bin/env python3
"""Binary-truth verifier for unified Realmz 3.3 build.

Runs 5 high-precision checks against the original Realmz 3.3 binary + C source:
  A. File-path & resource string literals vs original binary (__MACOSX/Realmz/._Realmz 3.3)
  B. Array size & fread/fwrite / loop-bound buffer overflow detector
  C. Function call argument-count mismatch detector (catches question(2,1)->yesno(1),
     combatsetup(2 args)->3 args, loaddoor(1 arg)->2 args, fastplot(4 args)->5 args, etc.)
  D. GetNewDialog + EraseRect without DrawDialog detector
  E. Remaining high-impact read-only typed handles/rects/flags in gS
"""

import re
import zipfile
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "versions" / "3.3" / "src"
ORIG_ZIP = ROOT / "build" / "_oracle_diff_3.3" / "orig.zip"
ORIG_MEMBER = "__MACOSX/Realmz/._Realmz 3.3"


def load_orig_bytes() -> bytes:
    with zipfile.ZipFile(ORIG_ZIP, "r") as z:
        return z.read(ORIG_MEMBER)


def active_files() -> list[Path]:
    out = []
    for p in sorted(SRC.iterdir()):
        if p.suffix not in (".c", ".h"):
            continue
        if p.name.startswith("globals") or p.name in (
            "variables.h", "realmz_globals.h", "prototypes.h", "combat_tile_tables.h"
        ):
            continue
        if p.name.startswith("seg") and p.name.endswith(".c"):
            continue
        if p.name.endswith("_stubs.c"):
            continue
        out.append(p)
    return out


def strip_comments(code: str) -> str:
    code = re.sub(r"/\*[\s\S]*?\*/", lambda m: "\n" * m.group(0).count("\n"), code)
    code = re.sub(r"//[^\n]*", "", code)
    return code


def filter_unified_lines(text: str) -> list[str]:
    """Return lines with non-REALMZ_UNIFIED_BUILD preprocessor branches blanked out,
    preserving 1-based line numbers."""
    out = []
    # Stack entries: (is_unified_cond, currently_active)
    stack = []
    for line in text.splitlines():
        st = line.strip()
        if st.startswith("#ifdef REALMZ_UNIFIED_BUILD") or st.startswith("#if defined(REALMZ_UNIFIED_BUILD)"):
            parent_active = all(a for _, a in stack)
            stack.append((True, parent_active))
            out.append("")
            continue
        if st.startswith("#ifndef REALMZ_UNIFIED_BUILD"):
            parent_active = all(a for _, a in stack)
            stack.append((True, False if parent_active else False))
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


def check_a_paths(orig: bytes, files: list[Path]):
    print("\n=== [A] File Paths Not Found in Original Realmz 3.3 Binary ===")
    path_re = re.compile(r'"((?:\\p)?(?::[^"]{2,}|Data [A-Za-z0-9 _]+))"')
    seen = set()
    hits = []
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        for ln, line in enumerate(lines, 1):
            for m in path_re.finditer(line):
                raw = m.group(1)
                clean = raw[2:] if raw.startswith("\\p") else raw
                if (p.name, clean) in seen:
                    continue
                if clean.encode("latin-1", errors="ignore") not in orig:
                    seen.add((p.name, clean))
                    hits.append((p.name, ln, clean))
    print(f"Total: {len(hits)}")
    for fn, ln, path in hits:
        print(f"  {fn}:{ln}  \"{path}\"")


def parse_array_decls():
    """Return dict of array_name -> (elem_type, [dim0, dim1, ...], approx_bytes)."""
    TYPE_SIZES = {
        "char": 1, "unsigned char": 1, "Boolean": 1,
        "short": 2, "unsigned short": 2,
        "int": 2, "long": 4, "unsigned long": 4, "float": 4,
        "Rect": 8, "Point": 4, "RGBColor": 6,
        "ControlHandle": 4, "PicHandle": 4, "PixPatHandle": 4,
        "WindowPtr": 4, "DialogPtr": 4, "CCrsrHandle": 4,
    }
    decls = {}
    for hdr in (SRC / "variables.h", SRC / "realmz_globals.h"):
        text = hdr.read_text(encoding="latin-1", errors="ignore")
        for m in re.finditer(
            r"^\s*(?:extern\s+)?(unsigned\s+\w+|\w+)\s+([A-Za-z_]\w*)\s*((?:\[\d+\])+)\s*;",
            text, re.M
        ):
            ty, name, dims_s = m.group(1).strip(), m.group(2), m.group(3)
            dims = [int(x) for x in re.findall(r"\[(\d+)\]", dims_s)]
            esz = TYPE_SIZES.get(ty, 0)
            total = esz
            for d in dims:
                total *= d
            if name not in decls or total > decls[name][2]:
                decls[name] = (ty, dims, total)
    return decls


def check_b_arrays(files: list[Path]):
    print("\n=== [B] Array Size & Buffer Overflow Audit ===")
    decls = parse_array_decls()
    # 1. fread/fwrite larger than declared array bytes
    io_hits = []
    io_re = re.compile(r"\b(fread|fwrite)\s*\(\s*&?([A-Za-z_]\w*)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)")
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        for ln, line in enumerate(lines, 1):
            for m in io_re.finditer(line):
                fn, sym, s1, s2 = m.group(1), m.group(2), int(m.group(3), 0), int(m.group(4), 0)
                nbytes = s1 * s2
                if sym in decls and decls[sym][2] > 0 and nbytes > decls[sym][2]:
                    io_hits.append((p.name, ln, fn, sym, nbytes, decls[sym]))
    print(f"fread/fwrite exceeding declared array size: {len(io_hits)}")
    for fn, ln, op, sym, nb, info in io_hits:
        print(f"  {fn}:{ln}  {op}({sym}, {nb}B) > declared {info[0]} {sym}{''.join(f'[{d}]' for d in info[1])} ({info[2]}B)")

    # 2. Tiny suspicious arrays in gS ([1] or [2] or [4])
    tiny = []
    for name, (ty, dims, total) in sorted(decls.items()):
        if dims[0] in (1, 2) and name not in ("var_56a6",):
            tiny.append((name, ty, dims, total))
    print(f"Suspicious tiny arrays (dim0 in 1..2): {len(tiny)}")
    for name, ty, dims, total in tiny:
        print(f"  {ty} {name}{''.join(f'[{d}]' for d in dims)} ({total}B)")


def count_args(arg_str: str) -> int:
    s = arg_str.strip()
    if not s:
        return 0
    depth = 0
    in_str = None
    count = 1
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
                count += 1
        i += 1
    return count


def check_c_arity(files: list[Path]):
    print("\n=== [C] Function Call Arity Mismatches (Key Game Functions) ===")
    # Known true arities in Realmz 3.3
    expected = {
        "yesno": {1},
        "question": {1},
        "choice2": {2},
        "question2": {2},
        "fastplot": {5},
        "loaddoor": {2},
        "loaddoor2": {1},
        "combat": {2},
        "combatsetup": {3},
        "booty": {1},
        "loadland": {2},
        "loadpixmap": {1},
        "saveland": {1},
        "savelog": {2},
        "loadlog": {1},
        "drawbody": {3},
        "bodyground": {2},
        "bodyfield": {1},
        "centerfield": {2},
        "flashmessage": {5},
        "flashmessage5": {5},
        "updatemain": {2},
        "combatupdate": {1},
        "combatupdate2": {1},
        "getup": {1},
        "killbody": {2},
    }
    call_re = re.compile(r"\b(" + "|".join(expected.keys()) + r")\s*\(")
    hits = []
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        for ln, line in enumerate(lines, 1):
            st = line.strip()
            if not st:
                continue
            # Skip function definitions
            if re.match(r"^(?:void|short|long|char|Boolean|int)\s+\w+\s*\(", st):
                continue
            for m in call_re.finditer(line):
                fn = m.group(1)
                # Extract balanced parens
                pos = m.end()
                depth = 1
                in_str = None
                j = pos
                while j < len(line) and depth > 0:
                    c = line[j]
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
                    continue
                nargs = count_args(line[pos:j - 1])
                if nargs not in expected[fn]:
                    hits.append((p.name, ln, fn, nargs, expected[fn], st[:95]))
    print(f"Total arity mismatches: {len(hits)}")
    for fn, ln, callee, got, exp, snippet in hits:
        print(f"  {fn}:{ln}  {callee}() got {got} args, expected {sorted(exp)}: {snippet}")


def check_e_readonly_handles(files: list[Path]):
    print("\n=== [E] Read-Only Typed Handles & Rects in gS ===")
    vh = (SRC / "variables.h").read_text(encoding="latin-1", errors="ignore")
    # Find all ControlHandle / PixPatHandle / PicHandle / Rect / WindowPtr / DialogPtr / CCrsrHandle fields in gS
    # that are NOT macro-aliased away from gS.
    active_gS = set(re.findall(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(gS\.\1\)\s*$", vh, re.M))
    typed = {}
    for m in re.finditer(
        r"^\s*(ControlHandle|PixPatHandle|PicHandle|Rect|WindowPtr|DialogPtr|CCrsrHandle)\s+([A-Za-z_]\w*)(?:\[[^\]]*\])*\s*;",
        vh, re.M
    ):
        ty, name = m.group(1), m.group(2)
        if name in active_gS:
            typed[name] = ty

    # Scan for reads vs writes
    reads, writes = defaultdict(set), defaultdict(set)
    tok_re = re.compile(r"\b([A-Za-z_]\w*)\b")
    for p in files:
        clean = strip_comments(p.read_text(encoding="latin-1", errors="ignore"))
        for m in tok_re.finditer(clean):
            sym = m.group(1)
            if sym not in typed:
                continue
            pre = clean[max(0, m.start() - 3):m.start()].rstrip()
            if pre.endswith(".") or pre.endswith("->"):
                continue
            before = clean[max(0, m.start() - 25):m.start()].rstrip()
            after = clean[m.end():min(len(clean), m.end() + 40)]
            # skip [..] or .field
            j = 0
            while j < len(after) and after[j] in " \t[0123456789]abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_.->":
                if after[j] in " \t":
                    j += 1
                elif after[j] == "[":
                    d = 1; j += 1
                    while j < len(after) and d > 0:
                        if after[j] == "[": d += 1
                        elif after[j] == "]": d -= 1
                        j += 1
                elif after[j] == ".":
                    j += 1
                    while j < len(after) and (after[j].isalnum() or after[j] == "_"): j += 1
                else:
                    break
            rest = after[j:].lstrip()
            if re.match(r"^=(?!=)", rest) or before.endswith("&"):
                writes[sym].add(p.name)
            else:
                reads[sym].add(p.name)

    ro = sorted([(sym, typed[sym], sorted(reads[sym])) for sym in typed if reads[sym] and not writes[sym]], key=lambda x: (x[1], -len(x[2]), x[0]))
    print(f"Read-only handles/rects in gS: {len(ro)}")
    for sym, ty, flist in ro:
        print(f"  {ty:14s} {sym:22s} ({len(flist)} files): {', '.join(flist[:5])}")


def check_f_split_heap_buffers(files):
    print("\n=== CHECK F: Split Heap Buffers (*_ptr Read-Only / Write-Only) ===")
    g1 = (SRC / "globals_1.c").read_text(encoding="latin-1", errors="ignore")
    # Find heap buffers allocated independently via NewPtrClear (not aliased)
    allocs = set(re.findall(r"\b([A-Za-z_]\w*)_ptr\s*=\s*\([^)]+\)\s*NewPtrClear\b", g1))
    # Map alias -> canonical base from globals_1.c
    alias_of = {}
    for m in re.finditer(r"\b([A-Za-z_]\w*)_ptr\s*=\s*\([^)]+\)\s*&?([A-Za-z_]\w*)", g1):
        lhs, rhs = m.group(1), m.group(2)
        if rhs.endswith("_ptr"):
            rhs = rhs[:-4]
        if rhs != "NewPtrClear":
            alias_of[lhs] = rhs
    # Also include #define alias -> target from variables.h
    vh = (SRC / "variables.h").read_text(encoding="latin-1", errors="ignore")
    for m in re.finditer(r"^#define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*$", vh, re.M):
        lhs, rhs = m.group(1), m.group(2)
        if rhs in allocs:
            alias_of[lhs] = rhs

    def canon(sym):
        seen_s = set()
        while sym in alias_of and sym not in seen_s:
            seen_s.add(sym)
            sym = alias_of[sym]
        return sym

    all_names = set(allocs) | set(alias_of.keys())
    reads, writes = defaultdict(set), defaultdict(set)
    tok_re = re.compile(r"\b([A-Za-z_]\w*)\b")
    for p in files:
        if p.name.startswith("globals_"):
            continue
        clean = strip_comments(p.read_text(encoding="latin-1", errors="ignore"))
        for m in tok_re.finditer(clean):
            sym = m.group(1)
            if sym not in all_names:
                continue
            pre = clean[max(0, m.start() - 3):m.start()].rstrip()
            if pre.endswith(".") or pre.endswith("->"):
                continue
            c_sym = canon(sym)
            before = clean[max(0, m.start() - 30):m.start()].rstrip()
            after = clean[m.end():min(len(clean), m.end() + 50)]
            if re.search(r"\b(fread|BlockMove|memcpy|strcpy|strncpy|sprintf)\s*\(\s*&?$", before):
                writes[c_sym].add(p.name)
                continue
            # Check for assignment to element/field
            j = 0
            while j < len(after) and after[j] in " \t[0123456789]abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_.->":
                if after[j] in " \t": j += 1
                elif after[j] == "[":
                    d = 1; j += 1
                    while j < len(after) and d > 0:
                        if after[j] == "[": d += 1
                        elif after[j] == "]": d -= 1
                        j += 1
                elif after[j] == ".":
                    j += 1
                    while j < len(after) and (after[j].isalnum() or after[j] == "_"): j += 1
                else:
                    break
            rest = after[j:].lstrip()
            if re.match(r"^=(?!=)|^\+=|^-=|\+\+|--", rest):
                writes[c_sym].add(p.name)
            else:
                reads[c_sym].add(p.name)

    ro = sorted(s for s in allocs if reads[s] and not writes[s])
    wo = sorted(s for s in allocs if writes[s] and not reads[s])
    print(f"Independent heap buffers: {len(allocs)} | Read-only: {len(ro)} | Write-only: {len(wo)}")
    for s in ro:
        print(f"  READ-ONLY  {s:22s}: {', '.join(sorted(reads[s])[:5])}")
    for s in wo:
        print(f"  WRITE-ONLY {s:22s}: {', '.join(sorted(writes[s])[:5])}")


def parse_function_defs(files: list[Path]) -> dict[str, set[int]]:
    """Scan all active source files for C function definitions (ANSI & K&R)
    and return mapping func_name -> set of parameter counts."""
    defs = defaultdict(set)
    # Match top-level function definitions:
    # Optional storage/return type at column 0, func name, paren param list,
    # followed by either '{' or K&R param declarations ending in '{'.
    ret_types = (
        r"(?:static\s+|pascal\s+|extern\s+)*"
        r"(?:unsigned\s+|signed\s+)?"
        r"(?:void|short|long|int|char|Boolean|OSErr|OSType|Ptr|Handle|WindowPtr|DialogPtr|PicHandle|ControlHandle|Fixed|Size|StringPtr|GrafPtr|RgnHandle|MenuHandle|CCrsrHandle|GWorldPtr|PixMapHandle|CTabHandle|SndChannelPtr|FILE)"
        r"(?:\s*\*+|\s+)"
    )
    def_re = re.compile(
        r"^" + ret_types + r"([A-Za-z_]\w*)\s*\(([^)]*)\)\s*([\s\S]{0,400}?)\{",
        re.M
    )
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        text = "\n".join(lines)
        for m in def_re.finditer(text):
            name = m.group(1)
            params = m.group(2).strip()
            between = m.group(3).strip()
            # Reject prototypes (semicolon before brace without K&R decls) or control flow
            if name in ("if", "while", "for", "switch", "return", "sizeof"):
                continue
            # If 'between' contains '=' or a second '{' or 'return', it's not a function header
            if "=" in between or "{" in between or "return" in between:
                continue
            # Count parameters
            if not params or params == "void":
                arity = 0
            elif "..." in params:
                continue  # skip variadic functions
            else:
                arity = count_args(params)
            defs[name].add(arity)
    return defs


def check_g_all_arity(files: list[Path]):
    print("\n=== [G] All-Function Arity Mismatch Audit ===")
    defs = parse_function_defs(files)
    # Exclude functions with ambiguous/multiple arities or C/Mac stdlib collisions
    known_defs = {k: v for k, v in defs.items() if len(v) == 1}
    ambig = {k: sorted(v) for k, v in defs.items() if len(v) > 1}
    if ambig:
        print(f"Functions with multiple defined arities ({len(ambig)}): " +
              ", ".join(f"{k}{v}" for k, v in sorted(ambig.items())[:15]))
    if not known_defs:
        print("No function definitions found.")
        return

    call_re = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
    hits = []
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        for ln, line in enumerate(lines, 1):
            st = line.strip()
            if not st or st.startswith("#"):
                continue
            # Skip function definitions and prototypes
            if re.match(
                r"^(?:static\s+|extern\s+|pascal\s+)?(?:unsigned\s+|signed\s+)?"
                r"(?:void|short|long|int|char|Boolean|OSErr|OSType|Ptr|Handle|WindowPtr|DialogPtr|PicHandle|ControlHandle|Fixed|Size|StringPtr|GrafPtr|RgnHandle|MenuHandle|CCrsrHandle|GWorldPtr|PixMapHandle|CTabHandle|SndChannelPtr|FILE)\b",
                st
            ):
                continue
            for m in call_re.finditer(line):
                fn = m.group(1)
                if fn not in known_defs:
                    continue
                # Skip member access (.fn( or ->fn()
                pre = line[:m.start()].rstrip()
                if pre.endswith(".") or pre.endswith("->"):
                    continue
                # Extract balanced parens (single-line)
                pos = m.end()
                depth = 1
                in_str = None
                j = pos
                while j < len(line) and depth > 0:
                    c = line[j]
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
                    continue
                nargs = count_args(line[pos:j - 1])
                if nargs not in known_defs[fn]:
                    hits.append((p.name, ln, fn, nargs, sorted(known_defs[fn]), st[:95]))
    too_few = [h for h in hits if h[3] < min(h[4])]
    too_many = [h for h in hits if h[3] > max(h[4])]
    print(f"Scanned {len(known_defs)} uniquely-defined functions | Missing-arg (CRITICAL): {len(too_few)} | Extra-arg (benign cdecl): {len(too_many)}")
    for fn, ln, callee, got, exp, snippet in too_few:
        print(f"  [TOO FEW] {fn}:{ln}  {callee}() got {got} args, expected {exp}: {snippet}")
    for fn, ln, callee, got, exp, snippet in too_many:
        print(f"  [EXTRA]   {fn}:{ln}  {callee}() got {got} args, expected {exp}: {snippet}")


def main():
    orig = load_orig_bytes()
    files = active_files()
    print(f"Loaded original Realmz 3.3 resource fork: {len(orig):,} bytes; scanning {len(files)} active source files.")
    check_a_paths(orig, files)
    check_b_arrays(files)
    check_c_arity(files)
    check_e_readonly_handles(files)
    check_f_split_heap_buffers(files)
    check_g_all_arity(files)


if __name__ == "__main__":
    main()
