#!/usr/bin/env python3
"""
Split monolithic versions/<ver>/src/codeNN_*_segment.c files into:
  - versions/<ver>/src/<8x_name>.c       (clean community-facing C89 source files)
  - versions/<ver>/harness/codeNN_*      (thin THINK C 5.0.1 harnesses, stubs, specs, canaries)

The thin harness keeps the original top preamble (#include, externs, #defines, prototypes)
followed by `#include "<8x_name>.c"` in exact original function order, so the preprocessed
token stream fed to THINK C 5.0.1 is 100% identical to before (zero byte regressions).

Reusable across Realmz 1.2.2, 2.0.4, and 3.3. Never modifies Ref/.
"""

from __future__ import annotations

import argparse
import re
import shutil
import sys
from pathlib import Path

REF_ORIG_DIR = Path("Ref/realmz-orig-47b4d099/src/realmz_orig")
MAX_THINKC_BYTES = 32768
SAFE_CHUNK_BYTES = 31000

# Explicit 8.x filename mappings for functions whose 1.2.2/2.0.4/3.3 names differ
# from 8.x or were merged/split across files.
EXPLICIT_8X_MAP: dict[str, str] = {
    # Fade routines (CODE 11)
    "setupfade": "fade.c",
    "calcfadestep": "fade.c",
    "fadeout": "fade.c",
    "fadein": "fade.c",
    "fadeblack": "fade.c",
    "cleanupfade": "fade.c",
    "fadescreen": "fade.c",
    # Version / demo / warnings
    "getversion": "GetVersStr.c",
    "checkdemo": "warn.c",
    # Combat / class / race / party / items
    "nexttarget": "centerpict.c",
    "checkmoney": "checkmoneypool.c",
    "checkforitem": "checkrange-checkforitem.c",
    "chooseclass": "class.c",
    "pickclass": "class.c",
    "pickrace": "race.c",
    "combaterror": "combaterrors.c",
    "savedoor2": "flashrange-loaddoor.c",
    "iconselect": "partyselect.c",
    "iteminfo": "items.c",
    "itemcost": "items.c",
    "savelog": "loadsavedgame.c",
    "loadlog": "loadsavedgame.c",
    "loadsavedgame": "loadsavedgame.c",
    "setspellsmenu": "mapstuff.c",
    "addcharlist": "partyselect.c",
    "deletechar": "partyselect.c",
    "selectportrait": "partyselect.c",
    "updatepartyselect": "partyselect.c",
    "poolmoney": "pool.c",
    "pickportrait": "portrait-picklock.c",
    "yesno": "question.c",
    "choice2": "question.c",
    "plotitem": "ploticon.c",
    # Save / scenario / dialogs / shops / results
    "savegame": "save-direction-order.c",
    "saveland": "save-direction-order.c",
    "direction": "save-direction-order.c",
    "order": "save-direction-order.c",
    "save_0b38": "save-direction-order.c",
    "dividemoney": "save-direction-order.c",
    "initscenario": "setupnewgame.c",
    "dialogstr": "share-movecost-dialog.c",
    "dialognum": "share-movecost-dialog.c",
    "dialognumlong": "share-movecost-dialog.c",
    "shareware": "share-movecost-dialog.c",
    "scatter": "share-movecost-dialog.c",
    "showcharge": "showcharge.c",
    "showcharge2": "showcharge.c",
    "showresult": "showresults.c",
    "showresults": "showresults.c",
    "showpartyinfo": "showresults.c",
    "showmoninfo": "showresults.c",
    "openshop": "saveshop.c",
    "drawspellfields": "showitems-showspecial.c",
    "showtargets_10": "showtargets.c",
    # Main / GWorld / Files (CODE 15 / 12)
    "realmz_main": "main.c",
    "mainloop": "main.c",
    "mainloop2": "main.c",
    "handleevent": "main.c",
    "toolboxinit": "main.c",
    "openmain": "main.c",
    "quitgame": "main.c",
    "showgold": "main.c",
    "updatemain": "main.c",
    "drawparty": "main.c",
    "centeronwho": "main.c",
    "loadmonstermenu": "main.c",
    "shopchoice": "main.c",
    "scrollitems": "main.c",
    "gworldinit": "GWorldInit.c",
    "render": "GWorldInit.c",
    "allocbuffers": "GWorldInit.c",
    "initbuffers": "GWorldInit.c",
    "saveback": "GWorldInit.c",
    "restoreback": "GWorldInit.c",
    "drawline": "GWorldInit.c",
    "checksave": "files.c",
    "savechar": "files.c",
    "setfiletype": "files.c",
    "setfilekind": "files.c",
    "makepath": "files.c",
    "openscenario": "files.c",
    "err_2e": "files.c",
    "err_38": "files.c",
}

PLAYERPRO_PREFIXES = (
    "mad",
    "rinit",
    "rplay",
    "rload",
    "rstop",
    "rdispose",
    "rreset",
    "rclear",
    "rtest",
    "rdriver",
    "sounddriver",
    "playmusic",
    "stopmusic",
    "loadmusic",
    "disposemusic",
)

C_KEYWORDS = {
    "if", "else", "while", "for", "switch", "case", "default", "do",
    "return", "sizeof", "typedef", "struct", "union", "enum", "static",
    "extern", "register", "auto", "const", "volatile", "void", "char",
    "short", "int", "long", "float", "double", "signed", "unsigned",
}


def scan_ref_8x_map(ref_dir: Path) -> tuple[dict[str, str], dict[str, str]]:
    """Scan Ref/realmz-orig-47b4d099/src/realmz_orig/*.c (read-only) for func -> 8.x file."""
    func_map: dict[str, str] = {}
    stem_map: dict[str, str] = {}
    if not ref_dir.exists():
        return func_map, stem_map

    func_re = re.compile(
        r"^[ \t]*(?:static[ \t]+)?(?:pascal[ \t]+)?(?:unsigned[ \t]+)?"
        r"(?:[A-Za-z_]\w*[ \t\*]+)?([A-Za-z_]\w*)[ \t]*\([^;\{\}]*\)[ \t]*"
        r"(?:\n[ \t]*[^;\{\}\n]+;[ \t]*)*\n?[ \t]*\{",
        re.MULTILINE,
    )
    for p in sorted(ref_dir.glob("*.c")):
        stem_map[p.stem.lower()] = p.name
        txt = p.read_text(encoding="latin1", errors="replace").replace("\r\n", "\n").replace("\r", "\n")
        for m in func_re.finditer(txt):
            fn = m.group(1)
            fn_low = fn.lower()
            if fn_low not in C_KEYWORDS and fn_low not in func_map:
                func_map[fn_low] = p.name
    return func_map, stem_map


def resolve_8x_filename(
    func_name: str,
    ref_func_map: dict[str, str],
    ref_stem_map: dict[str, str],
    prev_target: str | None,
) -> str:
    """Resolve a decompiled C function name to its canonical 8.x .c filename."""
    low = func_name.lower()
    if low in EXPLICIT_8X_MAP:
        return EXPLICIT_8X_MAP[low]
    if low in ref_func_map:
        return ref_func_map[low]
    if low in ref_stem_map:
        return ref_stem_map[low]
    # Strip trailing _NN disambiguation suffix (e.g. showtargets_10)
    m_suf = re.match(r"^([a-z_][a-z0-9_]*)_\d+$", low)
    if m_suf:
        base = m_suf.group(1)
        if base in EXPLICIT_8X_MAP:
            return EXPLICIT_8X_MAP[base]
        if base in ref_func_map:
            return ref_func_map[base]
        if base in ref_stem_map:
            return ref_stem_map[base]
    # PlayerPRO / MADLibrary helpers
    for pfx in PLAYERPRO_PREFIXES:
        if low.startswith(pfx):
            return "playerpro.c"
    if "fade" in low:
        return "fade.c"
    # Unnamed segment-local helpers inherit preceding function's 8.x file when available
    if re.match(r"^(?:seg\d+_|sub_|fun_)[0-9a-f]+$", low) and prev_target:
        return prev_target
    return f"{func_name}.c"


def _strip_comments_line(line: str, in_blk: bool) -> tuple[str, bool]:
    """Strip /* ... */ comments from a single line, returning (code_only, new_in_blk)."""
    out: list[str] = []
    i = 0
    n = len(line)
    in_str = False
    str_ch = ""
    while i < n:
        if in_blk:
            if line[i : i + 2] == "*/":
                in_blk = False
                i += 2
            else:
                i += 1
            continue
        if in_str:
            out.append(line[i])
            if line[i] == "\\" and i + 1 < n:
                out.append(line[i + 1])
                i += 2
                continue
            if line[i] == str_ch:
                in_str = False
            i += 1
            continue
        if line[i : i + 2] == "/*":
            in_blk = True
            i += 2
            continue
        if line[i] in ('"', "'"):
            in_str = True
            str_ch = line[i]
            out.append(line[i])
            i += 1
            continue
        out.append(line[i])
        i += 1
    return "".join(out), in_blk


def parse_top_level_functions(lines: list[str]) -> list[tuple[int, int, str]]:
    """Parse top-level C function definitions as (sig_start_line, end_line_excl, func_name).

    Excludes top-level `typedef struct { ... } Name;` and `= { ... };` initializers.
    """
    # Step 1: find all top-level { ... } blocks
    depth = 0
    in_blk = False
    in_str = False
    str_ch = ""
    open_line = -1
    raw_blocks: list[tuple[int, int]] = []  # (open_brace_line, close_brace_line)

    for i, s in enumerate(lines):
        j = 0
        n = len(s)
        while j < n:
            if in_blk:
                if s[j : j + 2] == "*/":
                    in_blk = False
                    j += 2
                else:
                    j += 1
                continue
            if in_str:
                if s[j] == "\\" and j + 1 < n:
                    j += 2
                    continue
                if s[j] == str_ch:
                    in_str = False
                j += 1
                continue
            if s[j : j + 2] == "/*":
                in_blk = True
                j += 2
                continue
            if s[j] in ('"', "'"):
                in_str = True
                str_ch = s[j]
                j += 1
                continue
            if s[j] == "{":
                if depth == 0:
                    open_line = i
                depth += 1
            elif s[j] == "}":
                depth -= 1
                if depth == 0 and open_line != -1:
                    rest = s[j + 1 :]
                    rest_clean, _ = _strip_comments_line(rest, False)
                    rest_clean = rest_clean.strip()
                    # Struct/typedef/array initializer ends with `;` or `Name;`
                    if not (rest_clean.startswith(";") or rest_clean.endswith(";")):
                        raw_blocks.append((open_line, i))
                    open_line = -1
            j += 1

    # Precompute comment-stripped lines for signature scanning
    clean_lines: list[str] = []
    blk = False
    for s in lines:
        c, blk = _strip_comments_line(s, blk)
        clean_lines.append(c)

    funcs: list[tuple[int, int, str]] = []
    prev_end = 0
    for open_ln, close_ln in raw_blocks:
        # Walk backward from open_ln to find the line with the function's `)` and `(`
        sig_ln = open_ln
        # First check if `{` line itself has `)` before `{`
        before_brace = clean_lines[open_ln].split("{", 1)[0]
        found_rparen = ")" in before_brace
        if not found_rparen:
            k = open_ln - 1
            while k >= prev_end:
                if ")" in clean_lines[k]:
                    sig_ln = k
                    found_rparen = True
                    break
                k -= 1
        # Now match parentheses backward to find the line with the opening `(`
        paren_depth = 0
        k = sig_ln
        found_lparen = False
        while k >= prev_end:
            seg = clean_lines[k]
            if k == open_ln:
                seg = seg.split("{", 1)[0]
            for ch in reversed(seg):
                if ch == ")":
                    paren_depth += 1
                elif ch == "(":
                    paren_depth -= 1
                    if paren_depth == 0:
                        found_lparen = True
                        break
            if found_lparen:
                sig_ln = k
                break
            k -= 1

        # Extract function name: identifier immediately before the opening `(`
        sig_text = "\n".join(clean_lines[sig_ln : open_ln + 1])
        sig_text = sig_text.split("{", 1)[0]
        m_name = re.search(r"([A-Za-z_]\w*)\s*\(", sig_text)
        func_name = m_name.group(1) if m_name else f"func_L{sig_ln + 1}"

        # If return type is on the line immediately above sig_ln (no `;`, `#`, `}`), include it
        start_ln = sig_ln
        if start_ln > prev_end:
            above = clean_lines[start_ln - 1].strip()
            if above and not above.endswith(";") and not above.startswith("#") and "}" not in above:
                start_ln -= 1

        # Capture immediately preceding comment lines (docstrings / banners)
        c_ln = start_ln - 1
        while c_ln >= prev_end:
            raw_s = lines[c_ln].strip()
            if not raw_s:
                # Stop at blank line once we've left the comment block
                break
            if clean_lines[c_ln].strip() == "":
                # Pure comment line (part of /* ... */)
                start_ln = c_ln
                c_ln -= 1
            else:
                break

        funcs.append((start_ln, close_ln + 1, func_name))
        prev_end = close_ln + 1

    return funcs


def allocate_unique_name(
    desired: str,
    seg_tag: str,
    first_func: str,
    used_names_lower: set[str],
) -> str:
    """Return a case-insensitively unique HFS-safe (<=31 char) filename in src/."""
    def _fit(stem: str, suffix: str) -> str:
        max_stem = 31 - len(suffix)
        return f"{stem[:max_stem]}{suffix}"

    cand0 = _fit(Path(desired).stem, ".c")
    if cand0.lower() not in used_names_lower:
        used_names_lower.add(cand0.lower())
        return cand0

    stem = Path(desired).stem
    cand = _fit(stem, f"_{seg_tag}.c")
    if cand.lower() not in used_names_lower:
        used_names_lower.add(cand.lower())
        return cand

    cand2 = _fit(first_func, ".c")
    if cand2.lower() not in used_names_lower:
        used_names_lower.add(cand2.lower())
        return cand2

    idx = 2
    while True:
        cand_k = _fit(stem, f"_{seg_tag}_{idx}.c")
        if cand_k.lower() not in used_names_lower:
            used_names_lower.add(cand_k.lower())
            return cand_k
        idx += 1


def split_unit_file(
    unit_path: Path,
    src_dir: Path,
    harness_dir: Path,
    version: str,
    ref_func_map: dict[str, str],
    ref_stem_map: dict[str, str],
    used_names: set[str],
    dry_run: bool = False,
) -> list[str]:
    """Split one codeNN_*_segment.c or codeNN_*_part2.c into src/*.c + harness/codeNN_*.c."""
    raw = unit_path.read_text(encoding="utf-8", errors="replace")
    norm = raw.replace("\r\n", "\n").replace("\r", "\n")
    lines = norm.splitlines(keepends=True)

    funcs = parse_top_level_functions(lines)
    if not funcs:
        # No top-level functions — just move verbatim to harness
        if not dry_run:
            shutil.move(str(unit_path), str(harness_dir / unit_path.name))
        return []

    m_seg = re.match(r"^(code\d+)", unit_path.name, re.IGNORECASE)
    seg_tag = m_seg.group(1).lower() if m_seg else "seg"
    seg_tag = seg_tag.replace("code", "seg")

    first_start = funcs[0][0]
    last_end = funcs[-1][1]
    preamble_lines = lines[:first_start]
    trailing_lines = lines[last_end:]

    # Build contiguous function slices so ZERO lines between first_start and last_end are dropped
    func_slices: list[tuple[str, str, str]] = []  # (func_name, target_8x, text)
    prev_target: str | None = None
    for idx, (f_start, f_end, f_name) in enumerate(funcs):
        slice_start = f_start if idx == 0 else funcs[idx - 1][1]
        slice_end = f_end
        slice_text = "".join(lines[slice_start:slice_end])
        target = resolve_8x_filename(f_name, ref_func_map, ref_stem_map, prev_target)
        prev_target = target
        func_slices.append((f_name, target, slice_text))

    # Group contiguous functions targeting the same 8.x file, respecting SAFE_CHUNK_BYTES
    chunks: list[tuple[str, str, str]] = []  # (desired_8x, first_func, combined_text)
    for f_name, target, text in func_slices:
        if chunks and chunks[-1][0] == target:
            prev_target_name, prev_first, prev_text = chunks[-1]
            if len(prev_text.encode("utf-8")) + len(text.encode("utf-8")) < SAFE_CHUNK_BYTES:
                chunks[-1] = (prev_target_name, prev_first, prev_text + text)
                continue
        chunks.append((target, f_name, text))

    # Emit src/<name>.c files and build thin harness
    included_files: list[str] = []
    for desired, first_func, body in chunks:
        out_name = allocate_unique_name(desired, seg_tag, first_func, used_names)
        header = f"/* Realmz {version} -- {out_name} */\n"
        out_content = header + body
        if not out_content.endswith("\n"):
            out_content += "\n"
        if not dry_run:
            (src_dir / out_name).write_text(out_content, encoding="utf-8", newline="\n")
        included_files.append(out_name)

    harness_parts = ["".join(preamble_lines)]
    if harness_parts[0] and not harness_parts[0].endswith("\n"):
        harness_parts.append("\n")
    for inc in included_files:
        harness_parts.append(f'#include "{inc}"\n')
    if trailing_lines:
        harness_parts.append("".join(trailing_lines))

    harness_content = "".join(harness_parts)
    if not dry_run:
        (harness_dir / unit_path.name).write_text(harness_content, encoding="utf-8", newline="\n")
        unit_path.unlink()

    return included_files


def validate_c89_and_limits(dirs: list[Path]) -> list[str]:
    """Verify every .c file in dirs is < 32,768 B and has zero C++ // comments."""
    errors: list[str] = []
    for d in dirs:
        if not d.exists():
            continue
        for p in sorted(d.glob("*.c")):
            sz = p.stat().st_size
            if sz >= MAX_THINKC_BYTES:
                errors.append(f"{p} exceeds THINK C 5.0.1 32 KB limit ({sz} B)")
            txt = p.read_text(encoding="utf-8", errors="replace")
            for lineno, ln in enumerate(txt.splitlines(), 1):
                if "//" in ln and "://" not in ln:
                    errors.append(f"{p}:{lineno} contains C++ // comment")
    return errors


def split_version(version: str, *, dry_run: bool = False) -> dict:
    ver_dir = Path("versions") / version
    src_dir = ver_dir / "src"
    harness_dir = ver_dir / "harness"
    if not src_dir.exists():
        raise FileNotFoundError(f"Source directory not found: {src_dir}")

    if not dry_run:
        harness_dir.mkdir(parents=True, exist_ok=True)

    ref_func_map, ref_stem_map = scan_ref_8x_map(REF_ORIG_DIR)

    # 1. Move harness-only files (stubs, specs, canaries, code*_part*.h)
    moved_harness: list[str] = []
    move_patterns = ("code*_stubs.c", "code*_spec.json", "canary_*", "code*_part*.h")
    for pat in move_patterns:
        for p in sorted(src_dir.glob(pat)):
            if not dry_run:
                shutil.move(str(p), str(harness_dir / p.name))
            moved_harness.append(p.name)

    # 2. Split each code*_segment.c and code*_part2.c
    unit_files = sorted(
        list(src_dir.glob("code*_segment.c")) + list(src_dir.glob("code*_part2.c"))
    )
    used_names: set[str] = {
        p.name.lower() for p in src_dir.glob("*.c")
        if p not in unit_files
    }
    created_src: list[str] = []
    harness_units: list[str] = []

    for uf in unit_files:
        emitted = split_unit_file(
            uf,
            src_dir,
            harness_dir,
            version,
            ref_func_map,
            ref_stem_map,
            used_names,
            dry_run=dry_run,
        )
        created_src.extend(emitted)
        harness_units.append(uf.name)

    errors = [] if dry_run else validate_c89_and_limits([src_dir, harness_dir])
    return {
        "version": version,
        "moved_harness": moved_harness,
        "harness_units": harness_units,
        "created_src": created_src,
        "errors": errors,
    }


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Split versions/<ver>/src/codeNN_* into clean 8.x src/ + harness/ layout"
    )
    parser.add_argument("--version", required=True, help="Version directory under versions/ (e.g. 1.2.2, 2.0.4, 3.3)")
    parser.add_argument("--dry-run", action="store_true", help="Preview split without modifying files")
    args = parser.parse_args()

    res = split_version(args.version, dry_run=args.dry_run)
    prefix = "[DRY-RUN] " if args.dry_run else ""
    print(f"{prefix}Realmz {res['version']} layout split:")
    print(f"  Moved to harness/: {len(res['moved_harness'])} support files + {len(res['harness_units'])} thin harnesses")
    print(f"  Created in src/:   {len(res['created_src'])} clean 8.x .c files")
    if res["created_src"]:
        sample = ", ".join(sorted(res["created_src"])[:15])
        print(f"  Sample src/ files: {sample}")
    if res["errors"]:
        print("VALIDATION ERRORS:")
        for e in res["errors"]:
            print("  ERROR:", e)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
