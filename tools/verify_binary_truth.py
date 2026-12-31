#!/usr/bin/env python3
"""Binary-truth verifier across all 6 Realmz versions (1.2.2, 2.0.4, 3.3, 4.1.2, 5.1.5, 6.1.2).

Runs 8 high-precision checks against each version's original binary + C source:
  A. File-path & resource string literals not found in original binary
  B. Array size & fread/fwrite buffer overflow audit
  C. Key game function call arity mismatch detector (unified-branch-aware)
  D. GetNewDialog + EraseRect without DrawDialog detector
  E. Read-only typed handles & rects in gS / globals (with #define alias chain resolution)
  F. Split heap buffers (*_ptr read-only / write-only)
  G. All-function arity mismatch audit (unified-branch-aware)
  H. Same-A5-offset duplicate globals (unaliased 0x7FFFxxxx / var_xxxx / ctrl_xxxx / btn_xxxx)
"""

import argparse
import io
import re
import sys
import zipfile
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ALL_VERSIONS = ["1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"]


def load_orig_bytes(version: str) -> tuple[bytes, list[str]]:
    """Load original binary bytes for `version`, falling back cleanly across known paths.

    Combines the primary resource fork (from orig.zip, stage dir, Ref, or build/*.rsrc)
    with decompressed extracted ELF / A5 data when available (important for 6.1.2 where
    DATA 0 in the resource fork is compressed).
    """
    vshort = version.replace(".", "").replace("-beta", "b")
    chunks: list[bytes] = []
    sources: list[str] = []

    # 1. Primary resource fork (first match wins)
    rsrc_loaded = False
    orig_zip = ROOT / "build" / f"_oracle_diff_{version}" / "orig.zip"
    if orig_zip.exists():
        try:
            with zipfile.ZipFile(orig_zip, "r") as z:
                exact = f"__MACOSX/Realmz/._Realmz {version}"
                chosen = None
                if exact in z.namelist():
                    chosen = exact
                else:
                    for info in z.infolist():
                        base = info.filename.rsplit("/", 1)[-1]
                        low = base.lower()
                        if (
                            info.file_size > 10000
                            and (base.startswith("._Realmz") or base.startswith("._Divine Right"))
                            and not any(k in low for k in ("manual", "tips", "editor", "spell", "music"))
                        ):
                            chosen = info.filename
                            break
                if chosen:
                    data = z.read(chosen)
                    chunks.append(data)
                    sources.append(f"orig.zip:{chosen} ({len(data):,}B)")
                    rsrc_loaded = True
        except Exception:
            pass

    if not rsrc_loaded:
        rsrc_candidates = [
            ROOT / "Ref" / f"Realmz {version}" / f"Realmz {version}.rsrc",
            Path(r"F:\Unarchiver") / f"Realmz {version}" / f"Realmz {version}.rsrc",
            Path(r"F:\Unarchiver") / f"Realmz™ {version} ƒ" / f"Realmz {version}.rsrc",
            ROOT / "build" / f"realmz_{vshort}.rsrc",
        ]
        for base_dir in (ROOT / "build" / f"realmz_{vshort}_stage", ROOT / "build" / f"extracted_{vshort}"):
            if base_dir.exists():
                for pat in (f"Realmz {version}.rsrc", f"Divine Right {version}.rsrc", f"Realmz {version.replace('-beta', '')}.rsrc", "Realmz 8.r1.rsrc"):
                    for p in sorted(base_dir.rglob(pat)):
                        rsrc_candidates.insert(0, p)
        for cand in rsrc_candidates:
            if cand.exists() and cand.is_file():
                data = cand.read_bytes()
                chunks.append(data)
                try:
                    lbl = str(cand.relative_to(ROOT))
                except ValueError:
                    lbl = str(cand)
                sources.append(f"{lbl} ({len(data):,}B)")
                rsrc_loaded = True
                break

    # 2. Supplementary decompressed binary/A5 data (catches compressed DATA 0 in 6.1.2,
    #    and serves as fallback if no .rsrc was found)
    supp_candidates = [
        ROOT / f"extracted_{vshort}" / f"realmz_{vshort}.elf",
        ROOT / "build" / f"extracted_{vshort}" / f"realmz_{vshort}.elf",
        ROOT / "build" / f"extracted_{vshort}" / "extracted" / f"realmz_{vshort}.elf",
        ROOT / "build" / f"realmz_{vshort}.elf",
        ROOT / f"extracted_{vshort}" / "relocated" / "a5_data.bin",
        ROOT / "build" / f"extracted_{vshort}" / "extracted" / "relocated" / "a5_data.bin",
        ROOT / f"extracted_{vshort}" / "relocated" / "globals_below_a5.bin",
        ROOT / "build" / f"extracted_{vshort}" / "extracted" / "relocated" / "globals_below_a5.bin",
    ]
    if version == "1.2.2":
        supp_candidates.append(ROOT / "extracted" / "relocated" / "globals_below_a5.bin")

    seen_supp = set()
    for cand in supp_candidates:
        if cand.exists() and cand.is_file() and cand not in seen_supp:
            seen_supp.add(cand)
            data = cand.read_bytes()
            chunks.append(data)
            sources.append(f"{cand.relative_to(ROOT)} ({len(data):,}B)")

    return b"\n".join(chunks), sources


def active_files(src: Path) -> list[Path]:
    out = []
    if not src.exists():
        return out
    for p in sorted(src.iterdir()):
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


def check_a_paths(version: str, orig: bytes, files: list[Path]) -> list[tuple[str, int, str]]:
    print(f"\n=== [A] File Paths Not Found in Original Realmz {version} Binary ===")
    if not orig:
        print("SKIPPED: No original binary bytes found.")
        return []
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
    return hits


def parse_array_decls(src: Path):
    """Return dict of array_name -> (elem_type, [dim0, dim1, ...], approx_bytes)."""
    TYPE_SIZES = {
        "char": 1, "unsigned char": 1, "signed char": 1, "Boolean": 1,
        "short": 2, "unsigned short": 2,
        "int": 2, "long": 4, "unsigned long": 4, "float": 4,
        "Rect": 8, "Point": 4, "RGBColor": 6,
        "ControlHandle": 4, "PicHandle": 4, "PixPatHandle": 4,
        "WindowPtr": 4, "DialogPtr": 4, "CCrsrHandle": 4,
    }
    decls = {}
    hdrs = [src / "variables.h", src / "realmz_globals.h"]
    for g in sorted(src.glob("globals_*.c")):
        hdrs.append(g)
    dim_pat = re.compile(r"\[(0x[0-9A-Fa-f]+|\d+)\]")
    decl_pat = re.compile(
        r"^\s*(?:extern\s+)?(unsigned\s+\w+|signed\s+\w+|\w+)\s+([A-Za-z_]\w*)\s*((?:\[(?:0x[0-9A-Fa-f]+|\d+)\])+)\s*;",
        re.M
    )
    for hdr in hdrs:
        if not hdr.exists():
            continue
        text = hdr.read_text(encoding="latin-1", errors="ignore")
        for m in decl_pat.finditer(text):
            ty, name, dims_s = m.group(1).strip(), m.group(2), m.group(3)
            dims = [int(x, 0) for x in dim_pat.findall(dims_s)]
            esz = TYPE_SIZES.get(ty, 0)
            total = esz
            for d in dims:
                total *= d
            if name not in decls or total > decls[name][2]:
                decls[name] = (ty, dims, total)
    return decls


def check_b_arrays(src: Path, files: list[Path]) -> tuple[list, list]:
    print("\n=== [B] Array Size & Buffer Overflow Audit ===")
    decls = parse_array_decls(src)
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

    # 2. Tiny suspicious arrays (dim0 in 1..2)
    tiny = []
    for name, (ty, dims, total) in sorted(decls.items()):
        if dims[0] in (1, 2) and name not in ("var_56a6",):
            tiny.append((name, ty, dims, total))
    print(f"Suspicious tiny arrays (dim0 in 1..2): {len(tiny)}")
    for name, ty, dims, total in tiny:
        print(f"  {ty} {name}{''.join(f'[{d}]' for d in dims)} ({total}B)")
    return io_hits, tiny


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


def parse_function_defs(files: list[Path]) -> dict[str, set[int]]:
    """Scan all active source files for C function definitions (ANSI & K&R)
    and return mapping func_name -> set of parameter counts."""
    defs = defaultdict(set)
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
            if name in ("if", "while", "for", "switch", "return", "sizeof"):
                continue
            if "=" in between or "{" in between or "return" in between:
                continue
            if not params or params == "void":
                arity = 0
            elif "..." in params:
                continue
            else:
                arity = count_args(params)
            defs[name].add(arity)
    return defs


def check_c_arity(files: list[Path], parsed_defs: dict[str, set[int]]) -> list:
    print("\n=== [C] Function Call Arity Mismatches (Key Game Functions) ===")
    key_defaults = {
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
    # Use the version's own parsed definition arities when available so version-specific
    # signatures (e.g. 1.2.2 vs 3.3+) are checked against that version's true signature.
    expected = {}
    for fn, default_arities in key_defaults.items():
        if fn in parsed_defs and parsed_defs[fn]:
            expected[fn] = parsed_defs[fn]
        else:
            expected[fn] = default_arities

    call_re = re.compile(r"\b(" + "|".join(expected.keys()) + r")\s*\(")
    hits = []
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        for ln, line in enumerate(lines, 1):
            st = line.strip()
            if not st or st.startswith("#"):
                continue
            if re.match(r"^(?:static\s+|extern\s+|pascal\s+)?(?:unsigned\s+|signed\s+)?(?:void|short|long|char|Boolean|int)\s+\w+\s*\(", st):
                continue
            for m in call_re.finditer(line):
                fn = m.group(1)
                pre = line[:m.start()].rstrip()
                if pre.endswith(".") or pre.endswith("->"):
                    continue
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
    return hits


def check_d_dialog_erase(files: list[Path]) -> list[tuple[str, int, bool]]:
    print("\n=== [D] GetNewDialog + EraseRect Without DrawDialog ===")
    hits = []
    get_re = re.compile(r"\bGetNewDialog\s*\(")
    erase_re = re.compile(r"\bEraseRect\s*\(")
    draw_re = re.compile(r"\bDrawDialog\s*\(")
    disp_re = re.compile(r"\bDispos(?:e)?Dialog\s*\(")
    flush_re = re.compile(r"\bFlushEvents\s*\(")
    for p in files:
        if p.suffix != ".c":
            continue
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        text = "\n".join(lines)
        for m in get_re.finditer(text):
            start = m.start()
            # Scan to Dispos[e]Dialog or end of enclosing function (column-0 '}')
            rest = text[start:]
            end_idx = len(rest)
            dm = disp_re.search(rest)
            if dm:
                end_idx = min(end_idx, dm.end())
            fn_end = re.search(r"\n\}", rest)
            if fn_end:
                end_idx = min(end_idx, fn_end.start())
            chunk = rest[:end_idx]
            em = erase_re.search(chunk)
            if not em:
                continue
            after_erase = chunk[em.end():]
            if not draw_re.search(after_erase):
                ln = text[:start].count("\n") + 1
                has_flush = bool(flush_re.search(after_erase))
                hits.append((p.name, ln, has_flush))
    print(f"Total GetNewDialog+EraseRect without DrawDialog: {len(hits)}")
    for fn, ln, has_flush in hits:
        tag = " [FlushEvents!]" if has_flush else ""
        print(f"  {fn}:{ln}{tag}")
    return hits


def build_define_alias_map(src: Path) -> dict[str, str]:
    """Extract #define alias -> target chains from variables.h and realmz_globals.h."""
    alias_map: dict[str, str] = {}
    skip_rhs = {"0", "1", "0L", "NULL", "NIL", "TRUE", "FALSE"}
    for hname in ("variables.h", "realmz_globals.h"):
        hp = src / hname
        if not hp.exists():
            continue
        txt = strip_comments(hp.read_text(encoding="latin-1", errors="ignore"))
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(gS\.([A-Za-z_]\w*)\)\s*$", txt, re.M):
            lhs, rhs = m.group(1), m.group(2)
            if lhs != rhs:
                alias_map[lhs] = rhs
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(?([A-Za-z_]\w*)\)?\s*$", txt, re.M):
            lhs, rhs = m.group(1), m.group(2)
            if lhs != rhs and rhs not in skip_rhs and not rhs[0].isdigit():
                alias_map[lhs] = rhs
        # Cast/deref/offset aliases like ((BitMap **)gbuff2pm), (*(Enc1Rec *)enc_buf), (((unsigned char *)&mapstats)[0])
        for m in re.finditer(
            r"^\s*#define\s+([A-Za-z_]\w*)\s+\(+\s*\*?\s*\([^)]+\)\s*&?\s*([A-Za-z_]\w*)\s*\)+(?:\[[^\]]*\])*\s*$",
            txt, re.M
        ):
            lhs, rhs = m.group(1), m.group(2)
            if lhs != rhs and rhs not in skip_rhs and not rhs[0].isdigit():
                alias_map[lhs] = rhs
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(\*([A-Za-z_]\w*)_ptr\)\s*$", txt, re.M):
            lhs, rhs = m.group(1), m.group(2)
            if lhs != rhs:
                alias_map[lhs] = rhs
    return alias_map


def resolve_alias(sym: str, alias_map: dict[str, str]) -> str:
    seen = set()
    cur = sym
    while cur in alias_map and cur not in seen:
        seen.add(cur)
        cur = alias_map[cur]
    return cur


def check_e_readonly_handles(src: Path, files: list[Path]) -> list[tuple[str, str, list[str]]]:
    print("\n=== [E] Read-Only Globals (All Types: gS + Top-Level Extern, Alias-Resolved) ===")
    vh_path = src / "variables.h"
    if not vh_path.exists():
        print("SKIPPED: variables.h not found.")
        return []
    vh_raw = "\n".join(filter_unified_lines(strip_comments(vh_path.read_text(encoding="latin-1", errors="ignore"))))
    rg_path = src / "realmz_globals.h"
    rg_raw = (
        "\n".join(filter_unified_lines(strip_comments(rg_path.read_text(encoding="latin-1", errors="ignore"))))
        if rg_path.exists() else ""
    )
    alias_map = build_define_alias_map(src)

    # Collect initialized globals from globals_*.c (read-only is legitimate if initialized at compile time!)
    init_globals: set[str] = set()
    for gp in sorted(src.glob("globals_*.c")):
        gtxt = "\n".join(filter_unified_lines(strip_comments(gp.read_text(encoding="latin-1", errors="ignore"))))
        for m in re.finditer(r"^(?:static\s+|const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+)?\s+([A-Za-z_]\w*)(?:\[[^\]]*\])*\s*=", gtxt, re.M):
            init_globals.add(resolve_alias(m.group(1), alias_map))

    # Collect ALL active declared globals: both gS fields (3.3+) and top-level externs (all versions)
    active_gS = set(re.findall(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(gS\.\1\)\s*$", vh_raw, re.M))
    typed: dict[str, str] = {}
    if active_gS:
        for m in re.finditer(
            r"^\s*((?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)(?:\[[^\]]*\])*\s*;",
            vh_raw, re.M
        ):
            ty, name = m.group(1).strip(), m.group(2)
            if name in active_gS:
                canon_name = resolve_alias(name, alias_map)
                if canon_name not in init_globals:
                    typed[canon_name] = ty
    for hdr_txt in (vh_raw, rg_raw):
        for m in re.finditer(
            r"^\s*extern\s+((?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)(?:\[[^\]]*\])*\s*;",
            hdr_txt, re.M
        ):
            ty, name = m.group(1).strip(), m.group(2)
            if ty in ("void",):
                continue
            canon_name = resolve_alias(name, alias_map)
            if canon_name not in init_globals and canon_name not in typed:
                typed[canon_name] = ty

    # All identifiers (canonical or aliases) that resolve to a watched global
    watched: dict[str, str] = {}
    for tname in typed:
        watched[tname] = tname
    for alias in alias_map:
        c = resolve_alias(alias, alias_map)
        if c in typed:
            watched[alias] = c

    reads, writes = defaultdict(set), defaultdict(set)
    tok_re = re.compile(r"\b([A-Za-z_]\w*)\b")
    write_fn_re = re.compile(
        r"\b(fread|FSRead|BlockMove|memcpy|memset|strcpy|strncpy|strcat|sprintf|"
        r"CtoPstr|PtoCstr|GetIText|GetDItem|GetIndString|GetItem|NumToString|SetRect|OffsetRect|InsetRect|SectRect)\s*\([^;\n]*$"
    )
    for p in files:
        if p.name.startswith("globals_"):
            continue
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        clean = "\n".join(lines)
        for m in tok_re.finditer(clean):
            sym = m.group(1)
            if sym not in watched:
                continue
            pre = clean[max(0, m.start() - 3):m.start()].rstrip()
            if pre.endswith(".") or pre.endswith("->"):
                continue
            c_sym = watched[sym]
            before = clean[max(0, m.start() - 40):m.start()].rstrip()
            after = clean[m.end():min(len(clean), m.end() + 45)]
            if before.endswith(("&", "++", "--")) or write_fn_re.search(before):
                writes[c_sym].add(p.name)
                continue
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
            if re.match(r"^(?:[+\-*/%&|^]?=(?!=)|\+\+|--)", rest):
                writes[c_sym].add(p.name)
            else:
                reads[c_sym].add(p.name)

    ro = sorted(
        [(sym, typed[sym], sorted(reads[sym])) for sym in typed if reads[sym] and not writes[sym]],
        key=lambda x: (-len(x[2]), x[1], x[0])
    )
    print(f"Read-only globals (all types, alias-resolved): {len(ro)}")
    for sym, ty, flist in ro[:40]:
        print(f"  {ty:16s} {sym:24s} ({len(flist):2d} files): {', '.join(flist[:4])}")
    if len(ro) > 40:
        print(f"  ... (+{len(ro) - 40} more)")
    return ro


def check_f_split_heap_buffers(src: Path, files: list[Path]) -> tuple[int, list[str], list[str]]:
    print("\n=== [F] Split Heap Buffers (*_ptr Read-Only / Write-Only) ===")
    g_text = ""
    for gp in sorted(src.glob("globals_*.c")):
        g_text += "\n" + gp.read_text(encoding="latin-1", errors="ignore")
    if not g_text:
        print("SKIPPED: globals_*.c not found.")
        return 0, [], []

    allocs = set(re.findall(r"\b([A-Za-z_]\w*)_ptr\s*=\s*\([^)]+\)\s*NewPtrClear\b", g_text))
    alias_of = build_define_alias_map(src)
    for m in re.finditer(r"\b([A-Za-z_]\w*)_ptr\s*=\s*\([^)]+\)\s*&?([A-Za-z_]\w*)", g_text):
        lhs, rhs = m.group(1), m.group(2)
        if rhs.endswith("_ptr"):
            rhs = rhs[:-4]
        if rhs != "NewPtrClear" and lhs != rhs:
            alias_of[lhs] = rhs

    def canon(sym: str) -> str:
        return resolve_alias(sym, alias_of)

    all_names = set(allocs) | {a for a in alias_of if canon(a) in allocs}
    reads, writes = defaultdict(set), defaultdict(set)
    tok_re = re.compile(r"\b([A-Za-z_]\w*)\b")
    for p in files:
        if p.name.startswith("globals_"):
            continue
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        clean = "\n".join(lines)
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
    return len(allocs), ro, wo


def check_g_all_arity(files: list[Path], defs: dict[str, set[int]]) -> tuple[list, list]:
    print("\n=== [G] All-Function Arity Mismatch Audit ===")
    known_defs = {k: v for k, v in defs.items() if len(v) == 1}
    ambig = {k: sorted(v) for k, v in defs.items() if len(v) > 1}
    if ambig:
        print(f"Functions with multiple defined arities ({len(ambig)}): " +
              ", ".join(f"{k}{v}" for k, v in sorted(ambig.items())[:15]))
    if not known_defs:
        print("No function definitions found.")
        return [], []

    call_re = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
    hits = []
    for p in files:
        lines = filter_unified_lines(strip_comments(p.read_text(encoding="latin-1", errors="ignore")))
        for ln, line in enumerate(lines, 1):
            st = line.strip()
            if not st or st.startswith("#"):
                continue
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
                pre = line[:m.start()].rstrip()
                if pre.endswith(".") or pre.endswith("->"):
                    continue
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
    return too_few, too_many


def check_h_duplicate_globals(src: Path) -> list[tuple[str, list[list[str]]]]:
    print("\n=== [H] Same-A5-Offset Duplicate Globals (Unaliased) ===")
    scan_files = [
        p for p in [src / "variables.h", src / "realmz_globals.h"] + sorted(src.glob("globals_*.c"))
        if p.exists()
    ]
    if not scan_files:
        print("SKIPPED: No globals headers/sources found.")
        return []

    # Union-Find for all aliased symbols (#define or pointer aliasing in globals_*.c)
    parent: dict[str, str] = {}

    def find(x: str) -> str:
        parent.setdefault(x, x)
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    def union(a: str, b: str):
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[ra] = rb

    skip_rhs = {"0", "1", "0L", "NULL", "NIL", "TRUE", "FALSE"}
    for p in scan_files:
        txt = p.read_text(encoding="latin-1", errors="ignore")
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(?gS\.([A-Za-z_]\w*)\)?\s*$", txt, re.M):
            union(m.group(1), m.group(2))
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(?([A-Za-z_]\w*)\)?\s*$", txt, re.M):
            if m.group(2) not in skip_rhs and not m.group(2)[0].isdigit():
                union(m.group(1), m.group(2))
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+\(\*([A-Za-z_]\w*)_ptr\)\s*$", txt, re.M):
            union(m.group(1), m.group(2))
        for m in re.finditer(r"\b([A-Za-z_]\w*)_ptr\s*=\s*\([^)]+\)\s*&?([A-Za-z_]\w*)", txt):
            rhs = m.group(2)
            if rhs.endswith("_ptr"):
                rhs = rhs[:-4]
            if rhs != "NewPtrClear":
                union(m.group(1), rhs)

    # Map offset key -> set of symbols sharing that A5 offset
    # Keyed by "0x7fff<xxxx>" for 0x7FFFxxxx comments & var_/ctrl_/btn_/flag_/etc. hex suffixes,
    # and "0x7ffe<xxxx>" for 0x7FFExxxx comments.
    by_offset: dict[str, set[str]] = defaultdict(set)
    hex_sym_re = re.compile(
        r"\b((?:var|ctrl|btn|flag|win|dlg|buf|map|shopctl|otherwin|rect|pic|g|unk|dat|str)_([0-9a-fA-F]{4}))\b"
    )
    addr_comment_re = re.compile(r"0x(7ff[ef][0-9a-fA-F]{4})", re.I)
    decl_sym_re = re.compile(
        r"^(?:extern\s+)?(?:unsigned\s+|signed\s+|struct\s+)?\w+(?:\s*\*+|\s+)([A-Za-z_]\w*)"
    )

    for p in scan_files:
        txt = p.read_text(encoding="latin-1", errors="ignore")
        for line in txt.splitlines():
            code_part = line.split("/*")[0].split("//")[0].strip()
            for m in hex_sym_re.finditer(code_part):
                sym, hx = m.group(1), m.group(2).lower()
                by_offset[f"0x7fff{hx}"].add(sym)
            am = addr_comment_re.search(line)
            if am and code_part:
                addr = am.group(1).lower()
                dm = decl_sym_re.match(code_part)
                if dm:
                    sym = dm.group(1)
                    by_offset[f"0x{addr}"].add(sym)

    dups = []
    for off, syms in sorted(by_offset.items()):
        groups = defaultdict(list)
        for s in sorted(syms):
            groups[find(s)].append(s)
        if len(groups) > 1:
            dups.append((off, [sorted(g) for g in groups.values()]))

    print(f"Unaliased same-A5-offset duplicate global groups: {len(dups)}")
    for off, grps in dups:
        desc = " vs ".join("/".join(g) for g in grps)
        print(f"  {off}: {desc}")
    return dups


def audit_version(version: str) -> dict:
    src = ROOT / "versions" / version / "src"
    print("=" * 78)
    print(f"REALMZ {version} BINARY-TRUTH AUDIT")
    print("=" * 78)
    orig, orig_sources = load_orig_bytes(version)
    files = active_files(src)
    src_desc = ", ".join(orig_sources) if orig_sources else "NONE"
    print(f"Original binary sources: {src_desc}")
    print(f"Loaded {len(orig):,} bytes; scanning {len(files)} active source files in {src.relative_to(ROOT)}.")

    a_hits = check_a_paths(version, orig, files)
    b_io, b_tiny = check_b_arrays(src, files)
    parsed_defs = parse_function_defs(files)
    c_hits = check_c_arity(files, parsed_defs)
    d_hits = check_d_dialog_erase(files)
    e_ro = check_e_readonly_handles(src, files)
    f_total, f_ro, f_wo = check_f_split_heap_buffers(src, files)
    g_few, g_extra = check_g_all_arity(files, parsed_defs)
    h_dups = check_h_duplicate_globals(src)

    return {
        "version": version,
        "files": len(files),
        "A_paths": len(a_hits),
        "B_io": len(b_io),
        "B_tiny": len(b_tiny),
        "C_arity": len(c_hits),
        "D_dialog": len(d_hits),
        "E_ro_handles": len(e_ro),
        "F_ro": len(f_ro),
        "F_wo": len(f_wo),
        "G_too_few": len(g_few),
        "G_extra": len(g_extra),
        "H_dups": len(h_dups),
    }


def print_summary_table(results: list[dict]):
    print("\n" + "=" * 78)
    print("CROSS-VERSION SUMMARY")
    print("=" * 78)
    hdr = f"{'Ver':6s} {'Files':>5s} {'A:Path':>6s} {'B:IO':>5s} {'B:Tiny':>6s} {'C:KeyA':>6s} {'D:Dlg':>5s} {'E:ROH':>5s} {'F:RO/WO':>7s} {'G:Few/Ext':>9s} {'H:Dup':>5s}"
    print(hdr)
    print("-" * len(hdr))
    for r in results:
        f_col = f"{r['F_ro']}/{r['F_wo']}"
        g_col = f"{r['G_too_few']}/{r['G_extra']}"
        print(
            f"{r['version']:6s} {r['files']:5d} {r['A_paths']:6d} {r['B_io']:5d} "
            f"{r['B_tiny']:6d} {r['C_arity']:6d} {r['D_dialog']:5d} {r['E_ro_handles']:5d} "
            f"{f_col:>7s} {g_col:>9s} {r['H_dups']:5d}"
        )


def main():
    parser = argparse.ArgumentParser(description="Binary-truth verifier for Realmz 1.2.2..6.1.2.")
    parser.add_argument("versions", nargs="*", help="Version(s) to audit (e.g. 1.5.4 1.6.2)")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--version", choices=ALL_VERSIONS, help="Audit a single Realmz version.")
    group.add_argument("--all", action="store_true", help="Audit all registered Realmz versions.")
    parser.add_argument("-o", "--output", type=Path, help="Optional path to also write the full report.")
    args = parser.parse_args()

    if args.all:
        versions = ALL_VERSIONS
    elif args.versions:
        versions = args.versions
    else:
        versions = [args.version or "3.3"]

    buf = io.StringIO()
    orig_stdout = sys.stdout

    class Tee:
        def write(self, s):
            orig_stdout.write(s)
            buf.write(s)

        def flush(self):
            orig_stdout.flush()

    if args.output:
        sys.stdout = Tee()

    try:
        results = [audit_version(v) for v in versions]
        if len(results) > 1:
            print_summary_table(results)
    finally:
        sys.stdout = orig_stdout

    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(buf.getvalue(), encoding="utf-8")


if __name__ == "__main__":
    main()
