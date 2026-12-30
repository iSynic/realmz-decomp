#!/usr/bin/env python3
"""Static auditor for unified Realmz builds (1.2.2, 2.0.4, 3.3).

Catches high-signal decomp/unification bugs in <2 seconds before building:
  1. Read-only / write-only globals (split globals across independently decompiled segments)
  2. Duplicate heap-backed *_ptr allocations in globals_1.c
  3. 2D (*foo_ptr)[i] row-pointer decays (THINK C 5.0.1 codegen hazard)
  4. Missing \\p Pascal-string prefixes in flashmessage*/DialogStr/ParamText/DrawString
  5. File-path string literals not present in the original DATA 0 / resource fork
  6. Suspicious cursor/callee patterns (SetCCursor(mouse) outside wait dialogs, etc.)
"""

import argparse
import os
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# Original binary paths (for DATA 0 / resource fork string validation)
ORIG_RSRC_CANDIDATES = {
    "1.2.2": [
        ROOT / "build" / "Realmz_1.2.2_orig.rsrc",
        ROOT / "build" / "_oracle_diff_1.2.2" / "orig_rsrc.bin",
    ],
    "2.0.4": [
        ROOT / "build" / "Realmz_2.0.4_orig.rsrc",
        ROOT / "build" / "_oracle_diff_2.0.4" / "orig_rsrc.bin",
    ],
    "3.3": [
        ROOT / "build" / "Realmz_3.3_orig.rsrc",
        ROOT / "build" / "_oracle_diff_3.3" / "orig_rsrc.bin",
    ],
}

PASCAL_APIS = {
    "flashmessage", "flashmessage5", "DialogStr", "ParamText", "DrawString",
    "SetIText", "StringWidth", "OpenResFile",
}

MOUSE_CURSOR_ALLOWED = {"flashmessage.c", "textbox-time.c", "warn.c"}

C_KEYWORDS = {
    "if", "else", "for", "while", "do", "switch", "case", "default", "break",
    "continue", "return", "goto", "sizeof", "typedef", "struct", "union",
    "enum", "extern", "static", "register", "auto", "const", "volatile",
    "void", "char", "short", "int", "long", "float", "double", "signed",
    "unsigned", "Boolean", "TRUE", "FALSE", "NULL", "SEEK_SET", "SEEK_CUR",
    "SEEK_END", "everyEvent", "keyDown", "mouseDown", "shiftKey", "cmdKey",
}


def strip_comments_and_strings(code: str) -> str:
    """Remove C comments and string/char literal contents while preserving line count."""
    out = []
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
                    i += 2
                else:
                    i += 1
            if i < n:
                out.append(q)
                i += 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def collect_active_sources(ver: str) -> list[Path]:
    src_dir = ROOT / "versions" / ver / "src"
    files = []
    for p in sorted(src_dir.iterdir()):
        if p.suffix not in (".c", ".h"):
            continue
        name = p.name
        if name.startswith("seg") and name.endswith(".c"):
            continue  # wrapper TUs just #include real .c files
        if name.startswith("globals") or name in ("variables.h", "realmz_globals.h", "prototypes.h", "combat_tile_tables.h"):
            continue
        if name.endswith("_stubs.c"):
            continue
        files.append(p)
    return files


def parse_globals(ver: str):
    """Return (gS_fields, aliased_macros, direct_globals, ptr_allocs, hb_2d_macros)."""
    src_dir = ROOT / "versions" / ver / "src"
    gS_fields = set()
    aliased_macros = {}
    direct_globals = set()
    ptr_allocs = []
    hb_2d_macros = {}

    vh = src_dir / "variables.h"
    if vh.exists():
        text = vh.read_text(encoding="latin-1", errors="ignore")
        # Macro aliases: #define foo (gS.foo) vs #define foo bar
        for m in re.finditer(r"^\s*#define\s+([A-Za-z_]\w*)\s+(.+?)\s*$", text, re.M):
            name, rhs = m.group(1), m.group(2).strip()
            if rhs == f"(gS.{name})":
                gS_fields.add(name)
            elif not rhs.startswith("(") or "gS." not in rhs:
                aliased_macros[name] = rhs
        # Heap-backed 2D typedefs: typedef TYPE HB_foo_T[M][N];
        for m in re.finditer(r"typedef\s+[\w\s\*]+?\s+HB_([A-Za-z_]\w*)_T\s*\[(\d+)\]\s*\[(\d+)\]\s*;", text):
            hb_2d_macros[m.group(1)] = (int(m.group(2)), int(m.group(3)))

    rg = src_dir / "realmz_globals.h"
    if rg.exists():
        text = rg.read_text(encoding="latin-1", errors="ignore")
        for m in re.finditer(r"typedef\s+[\w\s\*]+?\s+HB_([A-Za-z_]\w*)_T\s*\[(\d+)\]\s*\[(\d+)\]\s*;", text):
            hb_2d_macros[m.group(1)] = (int(m.group(2)), int(m.group(3)))
        for m in re.finditer(r"^\s*extern\s+[\w\s\*]+?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*;", text, re.M):
            direct_globals.add(m.group(1))

    g1 = src_dir / "globals_1.c"
    if g1.exists():
        text = g1.read_text(encoding="latin-1", errors="ignore")
        for m in re.finditer(r"^\s*([A-Za-z_]\w*_ptr)\s*=\s*\([^)]+\)\s*NewPtrClear\s*\(", text, re.M):
            ptr_allocs.append(m.group(1))

    return gS_fields, aliased_macros, direct_globals, ptr_allocs, hb_2d_macros


def analyze_rw(ver: str, files: list[Path], candidates: set[str]):
    """Classify each candidate global by files where it is read vs written."""
    reads = defaultdict(set)
    writes = defaultdict(set)

    # Pre-compile fast token scanner
    tok_re = re.compile(r"\b([A-Za-z_]\w*)\b")

    for p in files:
        raw = p.read_text(encoding="latin-1", errors="ignore")
        clean = strip_comments_and_strings(raw)
        fname = p.name

        for m in tok_re.finditer(clean):
            sym = m.group(1)
            if sym not in candidates:
                continue
            start, end = m.start(), m.end()
            # Skip struct member accesses (.sym or ->sym)
            pre = clean[max(0, start - 3):start].rstrip()
            if pre.endswith(".") or pre.endswith("->"):
                continue
            # Check what follows (after optional array/member indexing)
            after = clean[end:min(len(clean), end + 60)]
            # Skip past [..], .field, ->field
            j = 0
            while j < len(after):
                if after[j] in " \t":
                    j += 1
                elif after[j] == "[":
                    depth = 1
                    j += 1
                    while j < len(after) and depth > 0:
                        if after[j] == "[":
                            depth += 1
                        elif after[j] == "]":
                            depth -= 1
                        j += 1
                elif after[j] == ".":
                    j += 1
                    while j < len(after) and (after[j].isalnum() or after[j] == "_"):
                        j += 1
                elif after[j:j + 2] == "->":
                    j += 2
                    while j < len(after) and (after[j].isalnum() or after[j] == "_"):
                        j += 1
                else:
                    break
            rest = after[j:].lstrip()
            before = clean[max(0, start - 20):start].rstrip()

            is_write = False
            # Direct assignment (=, +=, -=, *=, /=, |=, &=, ++, --)
            if re.match(r"^(?:[+\-*/%&|^]?=(?!=)|\+\+|--)", rest):
                is_write = True
            elif before.endswith("++") or before.endswith("--"):
                is_write = True
            elif before.endswith("&"):
                # Address-of passed to fread/GetDItem/GetMouse/etc. -> treat as both R and W
                writes[sym].add(fname)
                reads[sym].add(fname)
                continue
            elif re.search(r"\b(?:fread|strcpy|strncpy|strcat|strncat|sprintf|memcpy|memset|BlockMove|GetIndString|GetItem|NumToString|GetIText|PtoCstr|CtoPstr)\s*\(\s*(?:\([^)]*\)\s*)?$", before):
                is_write = True

            if is_write:
                writes[sym].add(fname)
            else:
                reads[sym].add(fname)

    return reads, writes


def check_pascal_strings(files: list[Path]):
    findings = []
    call_re = re.compile(
        r"\b(" + "|".join(sorted(PASCAL_APIS)) + r")\s*\(([^;\n]{1,200})\)"
    )
    for p in files:
        text = p.read_text(encoding="latin-1", errors="ignore")
        for lineno, line in enumerate(text.splitlines(), 1):
            for m in call_re.finditer(line):
                api, args = m.group(1), m.group(2)
                for sm in re.finditer(r'"([^"\\]*(?:\\.[^"\\]*)*)"', args):
                    lit = sm.group(1)
                    if lit == "":
                        # Empty "" passed to flashmessage("", ...) is a known clear sentinel
                        continue
                    if not lit.startswith("\\p"):
                        findings.append((p.name, lineno, api, lit[:60]))
    return findings


def check_2d_row_decays(files: list[Path], hb_2d_macros: dict):
    findings = []
    if not hb_2d_macros:
        return findings
    pat = re.compile(r"\b(" + "|".join(sorted(hb_2d_macros.keys())) + r")\[([^\]]+)\](?!\s*\[)")
    for p in files:
        clean = strip_comments_and_strings(p.read_text(encoding="latin-1", errors="ignore"))
        for lineno, line in enumerate(clean.splitlines(), 1):
            for m in pat.finditer(line):
                findings.append((p.name, lineno, m.group(1), line.strip()[:90]))
    return findings


def check_file_paths(ver: str, files: list[Path]):
    findings = []
    orig_blob = None
    for cand in ORIG_RSRC_CANDIDATES.get(ver, []):
        if cand.exists():
            orig_blob = cand.read_bytes()
            break
    # Also check elf if present
    elf_map = {"1.2.2": "realmz_122.elf", "2.0.4": "realmz_204.elf", "3.3": "realmz_33.elf"}
    elf_path = ROOT / "build" / "ghidra_projects" / elf_map.get(ver, "")
    if orig_blob is None and elf_path.exists():
        orig_blob = elf_path.read_bytes()

    if orig_blob is None:
        return findings, False

    path_re = re.compile(r'"((?:\\p)?(?::[^"]{2,}|Data [A-Za-z0-9 _]+))"')
    seen = set()
    for p in files:
        text = p.read_text(encoding="latin-1", errors="ignore")
        for lineno, line in enumerate(text.splitlines(), 1):
            for m in path_re.finditer(line):
                raw_lit = m.group(1)
                clean_lit = raw_lit[2:] if raw_lit.startswith("\\p") else raw_lit
                key = (p.name, clean_lit)
                if key in seen:
                    continue
                if clean_lit.encode("latin-1", errors="ignore") not in orig_blob:
                    seen.add(key)
                    findings.append((p.name, lineno, clean_lit))
    return findings, True


def check_suspicious_calls(files: list[Path]):
    findings = []
    for p in files:
        text = p.read_text(encoding="latin-1", errors="ignore")
        for lineno, line in enumerate(text.splitlines(), 1):
            if "SetCCursor(mouse)" in line and p.name not in MOUSE_CURSOR_ALLOWED:
                findings.append((p.name, lineno, "SetCCursor(mouse) outside wait dialog", line.strip()[:80]))
            if re.search(r"\bcombatsetup\s*\(", line) and p.name not in ("combat.c", "combatsetup.c", "spellselect.c"):
                findings.append((p.name, lineno, "combatsetup() called outside combat.c", line.strip()[:80]))
            if re.search(r"\bloaddoor\s*\(", line) and p.name not in ("loaddoor.c",):
                findings.append((p.name, lineno, "1-arg loaddoor() call (check vs loaddoor2)", line.strip()[:80]))
    return findings


def check_duplicate_ptrs(ptr_allocs: list[str]):
    groups = defaultdict(list)
    for name in ptr_allocs:
        stem = re.sub(r"(?:33|204|122|_33|_204|_2|2)?_ptr$", "", name)
        groups[stem].append(name)
    return {k: v for k, v in sorted(groups.items()) if len(v) > 1}


def audit_version(ver: str, verbose: bool = False):
    print(f"\n================ AUDIT: Realmz {ver} ================")
    files = collect_active_sources(ver)
    gS_fields, aliased_macros, direct_globals, ptr_allocs, hb_2d = parse_globals(ver)
    candidates = (gS_fields | direct_globals) - C_KEYWORDS

    reads, writes = analyze_rw(ver, files, candidates)

    read_only = sorted(
        [(sym, sorted(reads[sym])) for sym in candidates if reads[sym] and not writes[sym]],
        key=lambda x: (-len(x[1]), x[0]),
    )
    write_only = sorted(
        [(sym, sorted(writes[sym])) for sym in candidates if writes[sym] and not reads[sym]],
        key=lambda x: (-len(x[1]), x[0]),
    )
    dup_ptrs = check_duplicate_ptrs(ptr_allocs)
    row_decays = check_2d_row_decays(files, hb_2d)
    bad_pascal = check_pascal_strings(files)
    bad_paths, has_orig = check_file_paths(ver, files)
    susp_calls = check_suspicious_calls(files)

    print(f"Scanned {len(files)} source files, {len(candidates)} globals ({len(gS_fields)} gS, {len(direct_globals)} direct).")

    print(f"\n[1] Duplicate *_ptr heap allocations ({len(dup_ptrs)} groups):")
    for stem, names in dup_ptrs.items():
        print(f"  {stem}: {', '.join(names)}")

    print(f"\n[2] 2D (*foo_ptr)[i] row-pointer decays ({len(row_decays)} hits):")
    for fn, ln, sym, snippet in row_decays[:25]:
        print(f"  {fn}:{ln} ({sym}): {snippet}")

    print(f"\n[3] Missing \\p Pascal-string prefixes ({len(bad_pascal)} hits):")
    for fn, ln, api, lit in bad_pascal[:30]:
        print(f"  {fn}:{ln} {api}(\"{lit}\")")

    print(f"\n[4] File paths not found in original binary ({len(bad_paths)} hits, orig_loaded={has_orig}):")
    for fn, ln, path in bad_paths[:30]:
        print(f"  {fn}:{ln} \"{path}\"")

    print(f"\n[5] Suspicious calls ({len(susp_calls)} hits):")
    for fn, ln, desc, snippet in susp_calls[:25]:
        print(f"  {fn}:{ln} [{desc}] {snippet}")

    limit = 200 if verbose else 40
    print(f"\n[6] Read-only globals (read >=1, written 0): {len(read_only)} total (showing top {min(limit, len(read_only))}):")
    for sym, flist in read_only[:limit]:
        tag = "gS" if sym in gS_fields else "dir"
        print(f"  [{tag}] {sym:24s} ({len(flist)} files): {', '.join(flist[:5])}")

    print(f"\n[7] Write-only globals (written >=1, read 0): {len(write_only)} total (showing top {min(limit, len(write_only))}):")
    for sym, flist in write_only[:limit]:
        tag = "gS" if sym in gS_fields else "dir"
        print(f"  [{tag}] {sym:24s} ({len(flist)} files): {', '.join(flist[:5])}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("versions", nargs="*", default=["3.3"])
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--verbose", "-v", action="store_true")
    args = ap.parse_args()
    vers = ["3.3", "2.0.4", "1.2.2"] if args.all else args.versions
    for v in vers:
        audit_version(v, verbose=args.verbose)


if __name__ == "__main__":
    main()
