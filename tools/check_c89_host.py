#!/usr/bin/env python3
"""
Fast (<1-2s) host C89 syntax, type, and cross-TU symbol pre-checker for Realmz
(1.2.2, 2.0.4, 3.3) before invoking THINK C 5.0.1.

Usage:
    python tools/check_c89_host.py 1.2.2
    python tools/check_c89_host.py 2.0.4
    python tools/check_c89_host.py 3.3
    python tools/check_c89_host.py --all
"""

from __future__ import annotations

import argparse
import concurrent.futures
import glob
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from collections import defaultdict
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
STUBS_DIR = REPO_ROOT / "tools" / "mac_stubs"
STAGING_ROOT = REPO_ROOT / "build" / "_c89_check"
PREPROC_VERSION = "v6"


# ---------------------------------------------------------------------------
# Compiler detection
# ---------------------------------------------------------------------------

def detect_compiler() -> dict:
    """Detect best available host C compiler (clang, gcc, cl, tcc, zig)."""
    # 1. Prefer clang or gcc in PATH or common Windows install dirs
    search_bins = [
        ("clang", ["clang", "clang.exe"]),
        ("gcc", ["gcc", "gcc.exe"]),
    ]
    extra_dirs = [
        r"C:\Program Files\LLVM\bin",
        r"C:\msys64\ucrt64\bin",
        r"C:\msys64\mingw64\bin",
        r"C:\msys64\clang64\bin",
        r"C:\mingw64\bin",
        r"C:\MinGW\bin",
        r"C:\Strawberry\c\bin",
    ]
    for kind, names in search_bins:
        for name in names:
            p = shutil.which(name)
            if p:
                nm = shutil.which("llvm-nm") or shutil.which("nm")
                return {"kind": kind, "cc": p, "nm": nm, "includes": []}
        for d in extra_dirs:
            for name in names:
                cand = Path(d) / name
                if cand.is_file():
                    nm_cand = Path(d) / ("llvm-nm.exe" if kind == "clang" else "nm.exe")
                    return {
                        "kind": kind,
                        "cc": str(cand),
                        "nm": str(nm_cand) if nm_cand.is_file() else None,
                        "includes": [],
                    }

    # 2. MSVC cl.exe (prefer Hostx64\x86 for 32-bit pointers matching Classic Mac 68k)
    cl_path = shutil.which("cl")
    if not cl_path:
        patterns = [
            r"C:\Program Files\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x86\cl.exe",
            r"C:\Program Files (x86)\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x86\cl.exe",
            r"C:\Program Files\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe",
            r"C:\Program Files (x86)\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe",
        ]
        for pat in patterns:
            matches = sorted(glob.glob(pat), reverse=True)
            if matches:
                cl_path = matches[0]
                break

    if cl_path:
        cl_p = Path(cl_path)
        # Derive MSVC include dir: .../MSVC/<ver>/bin/Host.../arch/cl.exe -> .../MSVC/<ver>/include
        msvc_root = cl_p.parents[3]
        includes = []
        vc_inc = msvc_root / "include"
        if vc_inc.is_dir():
            includes.append(str(vc_inc))
        # Derive Windows Kits UCRT include dir
        kits_base = Path(r"C:\Program Files (x86)\Windows Kits\10\Include")
        if kits_base.is_dir():
            vers = sorted((p for p in kits_base.iterdir() if p.is_dir()), reverse=True)
            if vers:
                for sub in ("ucrt", "shared", "um"):
                    sd = vers[0] / sub
                    if sd.is_dir():
                        includes.append(str(sd))
        is_x86 = "\\x86\\" in str(cl_p).lower()
        return {
            "kind": "msvc",
            "cc": str(cl_p),
            "arch": "x86" if is_x86 else "x64",
            "includes": includes,
        }

    # 3. tcc / zig
    for kind, name in [("tcc", "tcc"), ("zig", "zig")]:
        p = shutil.which(name)
        if p:
            return {"kind": kind, "cc": p, "nm": None, "includes": []}

    raise RuntimeError("No host C compiler found (checked clang, gcc, cl, tcc, zig).")


# ---------------------------------------------------------------------------
# Source preprocessing (line-number preserving)
# ---------------------------------------------------------------------------

_ASM_RE = re.compile(r"\basm\s*\{")
_INLINE_TRAP_RE = re.compile(r"(\))\s*=\s*(?:\{[^}]*\}|0x[0-9A-Fa-f]+)\s*;")


def preprocess_classic_mac_c(text: str) -> str:
    """
    Rewrite Classic Mac THINK C syntax for host C89 compilers while preserving
    exact line numbers:
      1. Strip \\p prefix inside string literals ("\\pFoo" -> "Foo").
      2. Replace THINK C 68k inline `asm { ... }` blocks with `{ /* asm */ }`
         preserving newlines.
    """
    # 1. Strip \p inside double-quoted strings (fast path if no \p)
    if "\\p" in text:
        out = []
        i = 0
        n = len(text)
        in_str = False
        in_chr = False
        in_blk_cmt = False
        in_line_cmt = False
        while i < n:
            ch = text[i]
            nxt = text[i + 1] if i + 1 < n else ""
            if in_blk_cmt:
                if ch == "*" and nxt == "/":
                    out.append("*/")
                    i += 2
                    in_blk_cmt = False
                    continue
                out.append(ch)
                i += 1
                continue
            if in_line_cmt:
                out.append(ch)
                if ch == "\n":
                    in_line_cmt = False
                i += 1
                continue
            if in_str:
                if ch == "\\":
                    if nxt == "p":
                        # Drop \p (Classic Mac Pascal string length-byte marker)
                        i += 2
                        continue
                    out.append(ch)
                    if nxt:
                        out.append(nxt)
                        i += 2
                    else:
                        i += 1
                    continue
                if ch == '"':
                    in_str = False
                out.append(ch)
                i += 1
                continue
            if in_chr:
                if ch == "\\" and nxt:
                    out.append(ch)
                    out.append(nxt)
                    i += 2
                    continue
                if ch == "'":
                    in_chr = False
                out.append(ch)
                i += 1
                continue
            # Normal code
            if ch == "/" and nxt == "*":
                out.append("/*")
                i += 2
                in_blk_cmt = True
                continue
            if ch == "/" and nxt == "/":
                out.append("//")
                i += 2
                in_line_cmt = True
                continue
            if ch == '"':
                in_str = True
                out.append(ch)
                i += 1
                continue
            if ch == "'":
                in_chr = True
                out.append(ch)
                i += 1
                continue
            out.append(ch)
            i += 1
        text = "".join(out)

    # 2. Strip THINK C `asm { ... }` blocks (preserving line breaks)
    if "asm" in text:
        pieces = []
        pos = 0
        for m in _ASM_RE.finditer(text):
            if m.start() < pos:
                continue
            pieces.append(text[pos : m.start()])
            # Find matching '}'
            depth = 1
            j = m.end()
            n = len(text)
            while j < n and depth > 0:
                if text[j] == "{":
                    depth += 1
                elif text[j] == "}":
                    depth -= 1
                j += 1
            block = text[m.start() : j]
            newlines = "\n" * block.count("\n")
            pieces.append("{ /* asm */" + newlines + " }")
            pos = j
        if pos > 0:
            pieces.append(text[pos:])
            text = "".join(pieces)

    # 3. Strip THINK C / MPW inline 68k trap initializers on prototypes:
    #    pascal void Foo(short x) = { 0x203C, ... };  ->  pascal void Foo(short x);
    if "0x" in text and "=" in text:
        def _strip_trap(m: re.Match) -> str:
            nl = "\n" * m.group(0).count("\n")
            return m.group(1) + ";" + nl
        text = _INLINE_TRAP_RE.sub(_strip_trap, text)

    return text


def stage_version(ver: str) -> tuple[Path, Path, list[Path]]:
    """Stage preprocessed src/, project/, and libs/playerpro5/ files into build/_c89_check/<ver>/."""
    if (REPO_ROOT / "src").is_dir() and (REPO_ROOT / "project").is_dir():
        ver_dir = REPO_ROOT
    else:
        ver_dir = REPO_ROOT / "versions" / ver
    src_in = ver_dir / "src"
    proj_in = ver_dir / "project"
    if not src_in.is_dir() or not proj_in.is_dir():
        raise FileNotFoundError(f"Version directory not found: {ver_dir}")

    stage_ver = STAGING_ROOT / ver
    src_out = stage_ver / "src"
    proj_out = stage_ver / "project"
    pp5_inc_out = stage_ver / "libs" / "playerpro5" / "include"
    pp5_src_out = stage_ver / "libs" / "playerpro5" / "src"
    src_out.mkdir(parents=True, exist_ok=True)
    proj_out.mkdir(parents=True, exist_ok=True)

    stamp_file = stage_ver / ".preproc_ver"
    force = not (stamp_file.is_file() and stamp_file.read_text(encoding="utf-8").strip() == PREPROC_VERSION)

    def _sync_dir(in_dir: Path, out_dir: Path, exts: tuple[str, ...]) -> None:
        out_dir.mkdir(parents=True, exist_ok=True)
        existing = {p.name for p in out_dir.iterdir() if p.is_file()}
        seen = set()
        for p in in_dir.iterdir():
            if not p.is_file() or not p.name.endswith(exts):
                continue
            seen.add(p.name)
            dst = out_dir / p.name
            if not force and dst.is_file() and dst.stat().st_mtime >= p.stat().st_mtime:
                continue
            raw = p.read_text(encoding="utf-8", errors="replace")
            processed = preprocess_classic_mac_c(raw)
            dst.write_text(processed, encoding="utf-8")
        for stale in existing - seen:
            (out_dir / stale).unlink(missing_ok=True)

    _sync_dir(src_in, src_out, (".c", ".h"))
    # Convert ANSI function definitions matching empty-parens prototypes.h declarations
    # into single-line K&R definitions so GCC/Clang -std=gnu89 accept narrow (short/char) params.
    proto_staged = src_out / "prototypes.h"
    if proto_staged.is_file():
        orig_proto = proto_staged.read_text(encoding="utf-8", errors="replace")
        new_proto = re.sub(
            r"^(extern\s+.+?\b[A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*\.\.\.\s*\)\s*;",
            r"\1();",
            orig_proto,
            flags=re.M,
        )
        if new_proto != orig_proto:
            proto_staged.write_text(new_proto, encoding="utf-8")
        empty_names = set(
            re.findall(
                r"^extern\s+.+?\b([A-Za-z_][A-Za-z0-9_]*)\s*\(\s*\)\s*;",
                new_proto,
                re.M,
            )
        )
        ansi_fn_re = re.compile(
            r"^((?:unsigned\s+|signed\s+|const\s+|struct\s+)?[A-Za-z_][A-Za-z0-9_]*[\s\*]+([A-Za-z_][A-Za-z0-9_]*))\s*"
            r"\(([^;{}#()]*?)\)(\s*(?:(?:/\*.*?\*/\s*)|(?:#(?:if|ifdef|ifndef|else|elif|endif)[^\n]*\n\s*))*\{)",
            re.M | re.S,
        )
        ifdef_fn_re = re.compile(
            r"^((?:unsigned\s+|signed\s+|const\s+|struct\s+)?[A-Za-z_][A-Za-z0-9_]*[\s\*]+([A-Za-z_][A-Za-z0-9_]*))\s*"
            r"\(([^;{}#()]*?)\)(\s*\r?\n(?:#else|#endif))",
            re.M,
        )

        def _conv_kr(m: re.Match) -> str:
            head, nm, params, tail = m.group(1), m.group(2), m.group(3), m.group(4)
            if nm not in empty_names:
                return m.group(0)
            p = " ".join(params.split())
            if not p or p == "void" or "..." in p or "(" in p:
                return m.group(0)
            names, decls = [], []
            for part in (x.strip() for x in p.split(",")):
                if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", part):
                    return m.group(0)
                pm = re.search(r"([A-Za-z_][A-Za-z0-9_]*)(\s*\[[^\]]*\])?\s*$", part)
                if not pm or pm.group(1) in ("void", "short", "int", "long", "char", "float", "double", "signed", "unsigned", "const", "struct"):
                    return m.group(0)
                names.append(pm.group(1))
                decls.append(part + ";")
            nl = "\n" * params.count("\n")
            return f"{head}({', '.join(names)}) {' '.join(decls)}{nl}{tail}"

        for p in sorted(list(src_out.glob("*.c")) + list(src_out.glob("*.h"))):
            if p.name in ("prototypes.h", "variables.h", "realmz_globals.h", "realmz_types.h"):
                continue
            txt = p.read_text(encoding="utf-8", errors="replace")
            ntxt = ifdef_fn_re.sub(_conv_kr, ansi_fn_re.sub(_conv_kr, txt))
            if ntxt != txt:
                p.write_text(ntxt, encoding="utf-8")
    _sync_dir(proj_in, proj_out, (".c", ".h"))
    pp5_root = ver_dir / "libs" / "playerpro5"
    if pp5_root.is_dir():
        _sync_dir(pp5_root / "include", pp5_inc_out, (".h",))
        _sync_dir(pp5_root / "src", pp5_src_out, (".c", ".h"))
    if force:
        stamp_file.write_text(PREPROC_VERSION, encoding="utf-8")

    # Collect TUs: project/seg*.c + src/globals_*.c + src/mactraps_glue.c (if present)
    tus: list[Path] = sorted(proj_out.glob("seg*.c"))
    tus.extend(sorted(src_out.glob("globals_*.c")))
    mactraps = src_out / "mactraps_glue.c"
    if mactraps.is_file():
        tus.append(mactraps)

    return src_out, proj_out, tus


# ---------------------------------------------------------------------------
# COFF .obj symbol parser (instant, zero subprocess overhead)
# ---------------------------------------------------------------------------

def parse_coff_obj(obj_path: Path, is_x86: bool) -> tuple[set[str], set[str]]:
    """
    Parse a COFF .obj file and return (defined_globals, undefined_externals).
    Strips leading '_' on x86 cdecl names for clean cross-platform display.
    """
    data = obj_path.read_bytes()
    if len(data) < 20:
        return set(), set()

    machine, num_sections, _ts, sym_offset, num_syms, _opt_sz, _chars = struct.unpack_from(
        "<HHIIIHH", data, 0
    )
    if sym_offset == 0 or num_syms == 0 or sym_offset + num_syms * 18 > len(data):
        return set(), set()

    strtab_offset = sym_offset + num_syms * 18
    defined: set[str] = set()
    undefined: set[str] = set()

    i = 0
    while i < num_syms:
        off = sym_offset + i * 18
        raw_name = data[off : off + 8]
        val, sec_num, sym_type, storage_class, num_aux = struct.unpack_from("<IhHBB", data, off + 8)
        i += 1 + num_aux

        # IMAGE_SYM_CLASS_EXTERNAL == 2
        if storage_class != 2:
            continue

        z0, str_off = struct.unpack_from("<II", raw_name, 0)
        if z0 == 0:
            end = data.find(b"\x00", strtab_offset + str_off)
            if end == -1:
                continue
            name = data[strtab_offset + str_off : end].decode("ascii", errors="replace")
        else:
            name = raw_name.split(b"\x00", 1)[0].decode("ascii", errors="replace")

        # Skip MSVC internal/literal/COMDAT symbols
        if (
            name.startswith("??_C@")
            or name.startswith("__real@")
            or name.startswith("__xmm@")
            or name.startswith("$SG")
            or name.startswith("__imp_")
            or name.startswith("@")
        ):
            continue

        if is_x86 and name.startswith("_"):
            name = name[1:]

        if sec_num > 0:
            defined.add(name)
        elif sec_num == 0:
            if val > 0:
                # Tentative / COMMON definition (uninitialized global in C89)
                defined.add(name)
            else:
                undefined.add(name)

    return defined, undefined


def parse_nm_obj(nm_path: str, obj_path: Path) -> tuple[set[str], set[str]]:
    """Fallback symbol extraction via nm/llvm-nm for ELF/Mach-O."""
    res = subprocess.run(
        [nm_path, "--defined-only", "-g", str(obj_path)],
        capture_output=True,
        text=True,
    )
    defined = set()
    for ln in res.stdout.splitlines():
        parts = ln.split()
        if len(parts) >= 3:
            defined.add(parts[-1].lstrip("_"))
    res2 = subprocess.run(
        [nm_path, "-u", str(obj_path)],
        capture_output=True,
        text=True,
    )
    undefined = set()
    for ln in res2.stdout.splitlines():
        parts = ln.split()
        if parts:
            undefined.add(parts[-1].lstrip("_"))
    return defined, undefined


# Standard C runtime & MSVC helper symbols (not project bugs)
CRT_SYMBOLS = {
    "printf", "fprintf", "sprintf", "vsprintf", "snprintf", "sscanf", "scanf",
    "fopen", "fclose", "fread", "fwrite", "fseek", "ftell", "fflush", "fgets", "fputs",
    "feof", "ferror", "clearerr", "remove", "rename", "rewind", "ungetc", "getc", "putc",
    "putchar", "puts", "getchar", "fgetc", "fputc", "perror",
    "malloc", "calloc", "realloc", "free", "exit", "abort", "atoi", "atol", "atof",
    "strtol", "strtoul", "strtod", "rand", "srand", "abs", "labs", "qsort", "bsearch",
    "memcpy", "memmove", "memset", "memcmp", "memchr",
    "strcpy", "strncpy", "strcat", "strncat", "strcmp", "strncmp", "strlen", "strchr",
    "strrchr", "strstr", "strtok", "strerror",
    "isalpha", "isdigit", "isalnum", "isspace", "isupper", "islower", "toupper", "tolower",
    "sin", "cos", "tan", "asin", "acos", "atan", "atan2", "sqrt", "pow", "fabs", "floor", "ceil",
    "time", "localtime", "gmtime", "mktime", "clock", "difftime", "strftime",
    "__stdio_common_vsprintf", "__stdio_common_vfprintf", "__stdio_common_vsscanf",
    "__acrt_iob_func", "_fltused", "_ftol", "_ftol2", "_ftol2_sse", "_allmul", "_alldiv",
    "_allrem", "_aulldiv", "_aullrem", "_allshl", "_allshr", "_aullshr",
    "_chkstk", "alloca_probe", "__security_cookie", "__security_check_cookie",
    "__local_stdio_printf_options", "__local_stdio_scanf_options",
}


def load_mac_stub_symbols() -> set[str]:
    """Extract all identifiers declared in tools/mac_stubs/MacHeaders.h."""
    txt = (STUBS_DIR / "MacHeaders.h").read_text(encoding="utf-8", errors="replace")
    syms = set(re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", txt))
    syms.update(["qd", "thePort", "screenBits", "arrow", "dkGray", "ltGray", "gray", "black", "white", "randSeed"])
    return syms


# ---------------------------------------------------------------------------
# Compilation drivers
# ---------------------------------------------------------------------------

def clean_diag_path(line: str, ver: str) -> str:
    """Replace staged build/_c89_check/<ver>/ paths with versions/<ver>/."""
    stage_prefix = str(STAGING_ROOT / ver)
    ver_prefix = str(REPO_ROOT / "versions" / ver)
    line = line.replace(stage_prefix, ver_prefix)
    # Also handle case-insensitive Windows paths
    low_stage = stage_prefix.lower()
    if low_stage in line.lower():
        idx = line.lower().find(low_stage)
        line = line[:idx] + ver_prefix + line[idx + len(stage_prefix) :]
    return line


def compile_msvc(comp: dict, ver: str, src_dir: Path, obj_dir: Path, tus: list[Path]) -> tuple[list[str], list[Path]]:
    """Compile all TUs in parallel using a single MSVC cl.exe /MP invocation."""
    obj_dir.mkdir(parents=True, exist_ok=True)
    for old in obj_dir.glob("*.obj"):
        old.unlink(missing_ok=True)

    mac_hdr = str(STUBS_DIR / "MacHeaders.h")
    pp5_inc = src_dir.parent / "libs" / "playerpro5" / "include"
    cmd = [
        comp["cc"],
        "/nologo",
        "/c",
        "/TC",          # Compile as C
        "/MP",          # Parallel multi-process compilation
        "/W0",          # Suppress warnings; report real compile errors cleanly
        "/Od",          # Fastest compile
        "/Dpascal=",
        "/D_CRT_SECURE_NO_WARNINGS",
        f"/FI{mac_hdr}",
        f"/I{STUBS_DIR}",
        f"/I{src_dir}",
        f"/I{pp5_inc}",
        f"/Fo{obj_dir}\\",
    ]
    for inc in comp["includes"]:
        cmd.append(f"/I{inc}")
    cmd.extend(str(tu) for tu in tus)

    res = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    errors = []
    combined = (res.stdout or "") + "\n" + (res.stderr or "")
    for ln in combined.splitlines():
        s = ln.strip()
        if not s:
            continue
        # Skip bare TU filename echoes printed by cl.exe /MP
        if s.endswith(".c") and "error" not in s.lower() and ":" not in s:
            continue
        if "error " in s.lower() or "fatal error" in s.lower():
            errors.append(clean_diag_path(ln, ver))

    objs = sorted(obj_dir.glob("*.obj"))
    return errors, objs


def compile_gnu_clang(comp: dict, ver: str, src_dir: Path, obj_dir: Path, tus: list[Path]) -> tuple[list[str], list[Path]]:
    """Compile all TUs in parallel using clang or gcc with -std=gnu89."""
    obj_dir.mkdir(parents=True, exist_ok=True)
    for old in obj_dir.glob("*.o"):
        old.unlink(missing_ok=True)

    mac_hdr = str(STUBS_DIR / "MacHeaders.h")
    pp5_inc = src_dir.parent / "libs" / "playerpro5" / "include"
    base_cmd = [
        comp["cc"],
        "-std=gnu89",
        "-c",
        "-O0",
        "-w",
        "-Wno-error=incompatible-pointer-types",
        "-Wno-error=int-conversion",
        "-Wno-error=implicit-function-declaration",
        "-Wno-error=implicit-int",
        "-Wno-error=return-type",
        "-Dpascal=",
        "-include", mac_hdr,
        f"-I{STUBS_DIR}",
        f"-I{src_dir}",
        f"-I{pp5_inc}",
    ]
    if comp["kind"] == "clang":
        base_cmd.append("-Wno-error=return-mismatch")

    def _compile_one(tu: Path) -> tuple[list[str], Path | None]:
        out_obj = obj_dir / (tu.stem + ".o")
        res = subprocess.run(
            base_cmd + [str(tu), "-o", str(out_obj)],
            capture_output=True,
            text=True,
            errors="replace",
        )
        errs = []
        if res.returncode != 0:
            for ln in ((res.stderr or "") + "\n" + (res.stdout or "")).splitlines():
                if ln.strip():
                    errs.append(clean_diag_path(ln, ver))
            return errs, None
        return errs, out_obj

    all_errors: list[str] = []
    objs: list[Path] = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as pool:
        for errs, obj in pool.map(_compile_one, tus):
            all_errors.extend(errs)
            if obj is not None:
                objs.append(obj)
    return all_errors, objs


# ---------------------------------------------------------------------------
# Cross-TU symbol analysis
# ---------------------------------------------------------------------------

def check_symbols(comp: dict, objs: list[Path]) -> tuple[dict[str, list[str]], dict[str, list[str]], dict[str, list[str]]]:
    """
    Return:
      - duplicates: sym -> [tu1, tu2, ...]
      - undef_project: sym -> [referencing TUs] (not in CRT or Mac Toolbox)
      - undef_toolbox: sym -> [referencing TUs] (likely Mac Toolbox traps not yet in MacHeaders.h)
    """
    is_coff = comp["kind"] == "msvc" or (objs and objs[0].suffix == ".obj")
    is_x86 = comp.get("arch") == "x86"

    defs: dict[str, list[str]] = defaultdict(list)
    undefs: dict[str, list[str]] = defaultdict(list)

    for obj in objs:
        tu_name = obj.stem + ".c"
        if is_coff:
            d, u = parse_coff_obj(obj, is_x86)
        elif comp.get("nm"):
            d, u = parse_nm_obj(comp["nm"], obj)
        else:
            continue
        for sym in d:
            defs[sym].append(tu_name)
        for sym in u:
            undefs[sym].append(tu_name)

    duplicates = {s: sorted(tus) for s, tus in defs.items() if len(tus) > 1}
    mac_stubs = load_mac_stub_symbols()

    undef_project: dict[str, list[str]] = {}
    undef_toolbox: dict[str, list[str]] = {}
    for sym, refs in sorted(undefs.items()):
        if sym in defs:
            continue
        if sym in CRT_SYMBOLS or sym.startswith("__") or sym.startswith("_RTC_"):
            continue
        if sym in mac_stubs:
            undef_toolbox[sym] = sorted(refs)
        else:
            undef_project[sym] = sorted(refs)

    return duplicates, undef_project, undef_toolbox


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def run_version(comp: dict, ver: str, show_toolbox: bool = False, raw: bool = False) -> int:
    t0 = time.perf_counter()
    src_dir, _proj_dir, tus = stage_version(ver)
    t_stage = time.perf_counter()

    obj_dir = STAGING_ROOT / ver / "obj"
    if comp["kind"] == "msvc":
        errors, objs = compile_msvc(comp, ver, src_dir, obj_dir, tus)
    else:
        errors, objs = compile_gnu_clang(comp, ver, src_dir, obj_dir, tus)
    t_compile = time.perf_counter()

    duplicates, undef_project, undef_toolbox = check_symbols(comp, objs)
    t_end = time.perf_counter()

    print(
        f"=== Realmz {ver} | {len(tus)} TUs | {len(objs)} objs | "
        f"total {t_end - t0:.2f}s (stage {t_stage - t0:.2f}s, compile {t_compile - t_stage:.2f}s, sym {t_end - t_compile:.2f}s) ==="
    )

    if errors:
        if raw:
            print(f"COMPILE ERRORS ({len(errors)}):")
            for e in errors:
                print("  " + e)
        else:
            # Deduplicate identical header/source errors emitted across multiple TUs
            counts: dict[str, int] = defaultdict(int)
            order: list[str] = []
            for e in errors:
                base = e.split(" (compiling source file ")[0].strip()
                if base not in counts:
                    order.append(base)
                counts[base] += 1
            print(f"COMPILE ERRORS ({len(order)} unique, {len(errors)} total across TUs):")
            for base in order:
                c = counts[base]
                suffix = f"  [x{c} TUs]" if c > 1 else ""
                print(f"  {base}{suffix}")
    else:
        print("COMPILE ERRORS: 0")

    if duplicates:
        print(f"DUPLICATE SYMBOLS ({len(duplicates)}):")
        for sym, refs in sorted(duplicates.items()):
            print(f"  {sym}: {', '.join(refs)}")
    else:
        print("DUPLICATE SYMBOLS: 0")

    if undef_project:
        print(f"UNRESOLVED NON-STUB SYMBOLS ({len(undef_project)}):")
        for sym, refs in sorted(undef_project.items()):
            sample = ", ".join(refs[:5]) + (f" (+{len(refs)-5} more)" if len(refs) > 5 else "")
            print(f"  {sym} <- {sample}")
    else:
        print("UNRESOLVED NON-STUB SYMBOLS: 0")

    if show_toolbox:
        print(f"MAC TOOLBOX EXTERNALS ({len(undef_toolbox)}): {', '.join(sorted(undef_toolbox))}")

    return 1 if (errors or duplicates) else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="Fast host C89 syntax, type, and cross-TU symbol pre-checker")
    ap.add_argument("versions", nargs="*", help="Version(s) to check (e.g. 1.2.2 2.0.4 3.3)")
    ap.add_argument("--all", action="store_true", help="Check 1.2.2, 1.5.4, 1.6.2, 2.0.4, 2.2, 2.2.2, 2.4, 2.5, 3.0, 3.1, 3.3, 4.1.2, 4.2, 4.3.4, 5.1, 5.1.5, and 6.1.2")
    ap.add_argument("--show-toolbox", action="store_true", help="Also list resolved Mac Toolbox externals")
    ap.add_argument("--raw", action="store_true", help="Print un-deduplicated compiler error lines")
    args = ap.parse_args()

    versions = ["1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"] if args.all else args.versions
    if not versions:
        ap.error("Specify one or more versions (e.g. 1.2.2) or --all")

    comp = detect_compiler()
    arch_str = f" ({comp['arch']})" if comp.get("arch") else ""
    print(f"Host compiler: {comp['kind']}{arch_str} -> {comp['cc']}")

    rc = 0
    for v in versions:
        rc |= run_version(comp, v, show_toolbox=args.show_toolbox, raw=args.raw)
    return rc


if __name__ == "__main__":
    sys.exit(main())
