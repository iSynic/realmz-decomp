#!/usr/bin/env python3
r"""
Stage Realmz 8.0.7 pure-C89 sources for native SDL3 builds (MSVC / GCC / Clang).

Transformations (line-number preserving):
  1. Convert Classic Mac Pascal string literals "\pFoo" into exact length-prefixed
     C89 string literals "\x03" "Foo" (avoiding \xNN + hex-digit collisions).
  2. Strip any THINK C 68k inline `asm { ... }` blocks or trap initializers.
  3. Generate `_sdl_seg15_game.c` for the 3 game files in seg15_c.c
     (destroymonster.c, emptyque.c, lookupicon.c), excluding 68k *_glue.c files.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

STAGER_VERSION = "v6"


def _unescaped_c_string_byte_len(content: str) -> int:
    """Compute exact byte length of C string literal contents (excluding quotes)."""
    length = 0
    i = 0
    n = len(content)
    while i < n:
        if content[i] == "\\" and i + 1 < n:
            nxt = content[i + 1]
            if nxt == "x":
                i += 2
                while i < n and content[i] in "0123456789abcdefABCDEF":
                    i += 1
                length += 1
            elif nxt in "01234567":
                i += 1
                digits = 0
                while i < n and digits < 3 and content[i] in "01234567":
                    i += 1
                    digits += 1
                length += 1
            else:
                i += 2
                length += 1
        else:
            # Count raw UTF-8/MacRoman byte (source files are single-byte Latin/MacRoman)
            i += 1
            length += 1
    return length


def normalize_c_types_and_pascal_strings(text: str) -> str:
    """
    1. Replace Classic Mac "\\p..." literals with exact "\\xNN" "..." C89 literals.
    2. Normalize 32-bit Classic Mac `unsigned long` / `signed long` / `long` tokens
       (outside comments and string/char literals) to `UInt32` / `SInt32` so Linux/macOS
       LP64 builds have 100% identical 32-bit binary struct layouts to 68k and Windows x64.
    """
    out: list[str] = []
    i = 0
    n = len(text)
    in_blk_cmt = False
    in_line_cmt = False
    in_chr = False

    def is_ident_start(c: str) -> bool:
        return c.isalpha() or c == "_"

    def is_ident_cont(c: str) -> bool:
        return c.isalnum() or c == "_"

    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ""

        if in_blk_cmt:
            if ch == "*" and nxt == "/":
                out.append("*/")
                i += 2
                in_blk_cmt = False
            else:
                out.append(ch)
                i += 1
            continue

        if in_line_cmt:
            out.append(ch)
            if ch == "\n":
                in_line_cmt = False
            i += 1
            continue

        if in_chr:
            if ch == "\\" and nxt:
                out.append(ch)
                out.append(nxt)
                i += 2
            else:
                if ch == "'":
                    in_chr = False
                out.append(ch)
                i += 1
            continue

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

        if ch == "'":
            in_chr = True
            out.append(ch)
            i += 1
            continue

        if ch == '"':
            j = i + 1
            while j < n:
                sc = text[j]
                if sc == "\\" and j + 1 < n:
                    j += 2
                    continue
                if sc == '"':
                    break
                j += 1
            raw_inner = text[i + 1 : j]
            if raw_inner.startswith("\\p"):
                body = raw_inner[2:]
                blen = _unescaped_c_string_byte_len(body)
                if blen > 255:
                    blen = 255
                if body:
                    out.append(f'"\\x{blen:02x}" "{body}"')
                else:
                    out.append('"\\x00"')
            else:
                out.append(text[i : j + 1])
            i = j + 1
            continue

        if is_ident_start(ch):
            j = i + 1
            while j < n and is_ident_cont(text[j]):
                j += 1
            word = text[i:j]
            if word in ("unsigned", "signed"):
                k = j
                while k < n and text[k] in " \t":
                    k += 1
                m = k
                while m < n and is_ident_cont(text[m]):
                    m += 1
                if text[k:m] == "long":
                    # Check it's not `unsigned long long`
                    k2 = m
                    while k2 < n and text[k2] in " \t":
                        k2 += 1
                    m2 = k2
                    while m2 < n and is_ident_cont(text[m2]):
                        m2 += 1
                    if text[k2:m2] != "long":
                        out.append("UInt32" if word == "unsigned" else "SInt32")
                        i = m
                        continue
            elif word == "long":
                # Check it's not `long long` or `long double`
                k = j
                while k < n and text[k] in " \t":
                    k += 1
                m = k
                while m < n and is_ident_cont(text[m]):
                    m += 1
                if text[k:m] not in ("long", "double"):
                    out.append("SInt32")
                    i = j
                    continue
            out.append(word)
            i = j
            continue

        out.append(ch)
        i += 1

    return "".join(out)


def sync_dir(in_dir: Path, out_dir: Path, exts: tuple[str, ...], force: bool) -> set[str]:
    out_dir.mkdir(parents=True, exist_ok=True)
    existing = {p.name for p in out_dir.iterdir() if p.is_file()}
    seen: set[str] = set()
    updated: set[str] = set()
    for p in in_dir.iterdir():
        if not p.is_file() or not p.name.endswith(exts):
            continue
        seen.add(p.name)
        dst = out_dir / p.name
        if not force and dst.is_file() and dst.stat().st_mtime >= p.stat().st_mtime:
            continue
        raw = p.read_bytes().decode("latin-1")
        processed = normalize_c_types_and_pascal_strings(raw)
        dst.write_bytes(processed.encode("latin-1"))
        updated.add(p.name)
    for stale in existing - seen:
        if stale != "_sdl_seg15_game.c":
            (out_dir / stale).unlink(missing_ok=True)
    return updated


_ANSI_FN_DEF_RE = re.compile(
    r"^((?:unsigned\s+|signed\s+|const\s+|struct\s+)?[A-Za-z_][A-Za-z0-9_]*[\s\*]+([A-Za-z_][A-Za-z0-9_]*))\s*"
    r"\(([^;{}#()]*?)\)(\s*(?:(?:/\*.*?\*/\s*)|(?:#(?:if|ifdef|ifndef|else|elif|endif)[^\n]*\n\s*))*\{)",
    re.M | re.S,
)
_IFDEF_FN_SIG_RE = re.compile(
    r"^((?:unsigned\s+|signed\s+|const\s+|struct\s+)?[A-Za-z_][A-Za-z0-9_]*[\s\*]+([A-Za-z_][A-Za-z0-9_]*))\s*"
    r"\(([^;{}#()]*?)\)(\s*\r?\n(?:#else|#endif))",
    re.M,
)
_EMPTY_GLUE_RE = re.compile(
    r"^(extern\s+.+?\b[A-Za-z_][A-Za-z0-9_]*_glue)\s*\(\s*\)\s*;",
    re.M,
)


def _ansi_params_to_kr(params: str) -> tuple[str, str] | None:
    """Convert ANSI param list like 'short a, char *b' to K&R ('a, b', 'short a; char *b;')."""
    p = " ".join(params.split())
    if not p or p == "void" or "..." in p or "(" in p:
        return None
    parts = [x.strip() for x in p.split(",")]
    names: list[str] = []
    decls: list[str] = []
    for part in parts:
        # Already K&R identifier-only (no type)?
        if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", part):
            return None
        # Match identifier name (optionally followed by array brackets)
        m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)(\s*\[[^\]]*\])?\s*$", part)
        if not m:
            return None
        name = m.group(1)
        if name in ("void", "short", "int", "long", "char", "float", "double", "signed", "unsigned", "const", "struct"):
            return None
        names.append(name)
        decls.append(part + ";")
    return ", ".join(names), " ".join(decls)


_ELLIPSIS_PROTO_RE = re.compile(
    r"^(extern\s+.+?\b[A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*\.\.\.\s*\)\s*;",
    re.M,
)


def convert_ansi_defs_to_kr(src_out: Path, strip_glue_protos: bool) -> None:
    """
    Convert ANSI function definitions matching empty-parens declarations in prototypes.h
    into single-line K&R definitions so GCC/Clang -std=gnu89 accept narrow (short/char)
    parameters alongside `extern R foo();` without breaking variadic/optional-arg callers.
    """
    proto_path = src_out / "prototypes.h"
    if not proto_path.is_file():
        return
    orig_proto = proto_path.read_text(encoding="latin-1")
    new_proto = _ELLIPSIS_PROTO_RE.sub(r"\1();", orig_proto)
    if strip_glue_protos:
        new_proto = _EMPTY_GLUE_RE.sub(lambda m: f"/* {m.group(0)} (declared in MacHeaders.h) */", new_proto)
    if new_proto != orig_proto:
        proto_path.write_text(new_proto, encoding="latin-1")
    empty_names = set(re.findall(r"^extern\s+.+?\b([A-Za-z_][A-Za-z0-9_]*)\s*\(\s*\)\s*;", new_proto, re.M))

    def _conv_match(m: re.Match) -> str:
        head, name, params, tail = m.group(1), m.group(2), m.group(3), m.group(4)
        if name not in empty_names:
            return m.group(0)
        kr = _ansi_params_to_kr(params)
        if not kr:
            return m.group(0)
        # Preserve exact newline count from params
        nl = "\n" * params.count("\n")
        return f"{head}({kr[0]}) {kr[1]}{nl}{tail}"

    for p in sorted(list(src_out.glob("*.c")) + list(src_out.glob("*.h"))):
        if p.name in ("prototypes.h", "variables.h", "realmz_globals.h", "realmz_types.h"):
            continue
        txt = p.read_text(encoding="latin-1")
        new_txt = _ANSI_FN_DEF_RE.sub(_conv_match, txt)
        new_txt = _IFDEF_FN_SIG_RE.sub(_conv_match, new_txt)
        if new_txt != txt:
            p.write_text(new_txt, encoding="latin-1")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo-root", required=True)
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--emit-cmake-list", default="")
    args = ap.parse_args()

    repo_root = Path(args.repo_root).resolve()
    out_dir = Path(args.out_dir).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    stamp = out_dir / ".stager_version"
    script_mtime = Path(__file__).stat().st_mtime
    force = (
        not stamp.is_file()
        or stamp.read_text(encoding="utf-8").strip() != STAGER_VERSION
        or stamp.stat().st_mtime < script_mtime
    )

    src_out = out_dir / "src"
    proj_out = out_dir / "project"
    pp5_inc_out = out_dir / "libs" / "playerpro5" / "include"

    updated_src = sync_dir(repo_root / "src", src_out, (".c", ".h"), force)
    if updated_src or force:
        convert_ansi_defs_to_kr(src_out, strip_glue_protos=True)
    sync_dir(repo_root / "project", proj_out, (".c", ".h"), force)
    sync_dir(repo_root / "libs" / "playerpro5" / "include", pp5_inc_out, (".h",), force)

    # Touch any segment wrapper that includes a modified src/ file so Ninja rebuilds it
    if updated_src:
        any_hdr = any(name.endswith(".h") for name in updated_src)
        for wrapper in proj_out.glob("*.c"):
            if any_hdr:
                wrapper.touch()
            else:
                wtext = wrapper.read_text(encoding="latin-1")
                if any(f'"{name}"' in wtext for name in updated_src):
                    wrapper.touch()

    # Create _sdl_seg15_game.c containing only the 3 game files from seg15_c.c
    seg15_game = proj_out / "_sdl_seg15_game.c"
    seg15_content = (
        '/* Native SDL build wrapper for game functions in seg15_c.c */\n'
        '#include "variables.h"\n'
        '#include "prototypes.h"\n'
        '#include "destroymonster.c"\n'
        '#include "emptyque.c"\n'
        '#include "lookupicon.c"\n'
    )
    if not seg15_game.is_file() or seg15_game.read_text(encoding="utf-8") != seg15_content:
        seg15_game.write_text(seg15_content, encoding="utf-8")

    if force:
        stamp.write_text(STAGER_VERSION, encoding="utf-8")

    skip = {"seg15_c.c", "seg16_c.c", "seg16_d.c"}
    tus = [p for p in sorted(proj_out.glob("seg*.c")) if p.name not in skip]
    tus.append(seg15_game)
    tus.extend(sorted(src_out.glob("globals_*.c")))

    if args.emit_cmake_list:
        cmake_list = Path(args.emit_cmake_list)
        cmake_list.parent.mkdir(parents=True, exist_ok=True)
        lines = ["set(REALMZ_STAGED_C_SOURCES"]
        for tu in tus:
            lines.append(f'    "{tu.as_posix()}"')
        lines.append(")\n")
        content = "\n".join(lines)
        if not cmake_list.is_file() or cmake_list.read_text(encoding="utf-8") != content:
            cmake_list.write_text(content, encoding="utf-8")

    return 0


if __name__ == "__main__":
    sys.exit(main())
