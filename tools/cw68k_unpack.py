#!/usr/bin/env python3
"""
Metrowerks CodeWarrior 68k Far-Model Resource Fork Unpacker & ELF Builder for Realmz 6.1.2.

Parses the Classic Mac resource fork (build/realmz_612_stage/Realmz 6.1.2/Realmz 6.1.2.rsrc):
  - Parses CODE 0 (aboveA5=0x3EFE8, belowA5=0x1F48), CODE 1 (469,956 B), DATA 0 (50,881 B)
  - Faithfully reproduces CODE 1's startup DATA 0 decompression (3 chunks, RLE/literal/zero/thunk)
    and all 6 relocation streams (data->A5, data->CODE1, data->self, code1->A5, code1->CODE1, code1->self)
  - Extracts all MacsBug function symbols from CODE 1 with exact start/end/size/vaddr
  - Extracts C and Pascal strings from decompressed DATA 0 into versions/6.1.2/docs/data0_strings_612.txt
  - Builds extracted_612/realmz_612.elf (m68k big-endian ELF for Ghidra 12.x)
  - Exports non-code app resources into versions/6.1.2/resources/Realmz_6.1.2_resources.rsrc + manifest.json
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
import sys
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parent))
import export_resources
import thinkc_unpack

A5_BASE = 0x80000000
CODE1_BASE = 0xA0010000

# ELF constants
ET_EXEC = 2
EM_68K = 4
EV_CURRENT = 1
PT_LOAD = 1
PF_X, PF_W, PF_R = 1, 2, 4
SHT_NULL, SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB = 0, 1, 2, 3
SHF_WRITE, SHF_ALLOC, SHF_EXECINSTR = 1, 2, 4
STB_LOCAL, STB_GLOBAL = 0, 1
STT_NOTYPE, STT_OBJECT, STT_FUNC = 0, 1, 2

SYM_CHARS = set(b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_ .~<>()[]+-*/:=!,")


def sha256_hex(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def align_up(val: int, align: int) -> int:
    return (val + align - 1) & ~(align - 1)


def sanitize_symbol(text: str, max_len: int = 28) -> str:
    s = re.sub(r"[^A-Za-z0-9]+", "_", text).strip("_")
    return s[:max_len] if s else "str"


class StrTab:
    def __init__(self) -> None:
        self.buf = bytearray(b"\x00")
        self.offsets: dict[str, int] = {"": 0}

    def add(self, s: str) -> int:
        if s in self.offsets:
            return self.offsets[s]
        off = len(self.buf)
        self.buf.extend(s.encode("ascii", "replace") + b"\x00")
        self.offsets[s] = off
        return off


def decompress_cw_data0(d0: bytes, below_a5: int, above_a5: int) -> tuple[bytearray, int, list[dict[str, int]]]:
    """
    Exact reproduction of Metrowerks CodeWarrior 68k CODE 1 @ 0x010e..0x0210.
    Decompresses 3 chunks starting at DATA 0 + 4 into a5_buf (size below_a5 + above_a5,
    where index `below_a5` corresponds to A5).
    Returns (a5_buf, reloc_stream_pos, chunk_info).
    """
    a5_buf = bytearray(below_a5 + above_a5)
    pos = 4  # CODE 1 passes DATA 0 + 4
    chunks: list[dict[str, int]] = []

    for chunk_idx in range(3):
        a5_off = struct.unpack_from(">i", d0, pos)[0]
        pos += 4
        dst = below_a5 + a5_off
        start_dst = dst
        while True:
            b = d0[pos]
            pos += 1
            if b & 0x80:
                n = (b & 0x7F) + 1
                a5_buf[dst : dst + n] = d0[pos : pos + n]
                pos += n
                dst += n
            elif b & 0x40:
                n = (b & 0x3F) + 1
                dst += n
            elif b & 0x20:
                n = (b & 0x1F) + 2
                val = d0[pos]
                pos += 1
                a5_buf[dst : dst + n] = bytes([val]) * n
                dst += n
            elif b & 0x10:
                n = (b & 0x0F) + 1
                a5_buf[dst : dst + n] = b"\xff" * n
                dst += n
            elif b == 0:
                break
            elif b == 1:
                dst += 4
                a5_buf[dst : dst + 2] = b"\xff\xff"
                dst += 2
                a5_buf[dst : dst + 2] = d0[pos : pos + 2]
                pos += 2
                dst += 2
            elif b == 2:
                dst += 4
                a5_buf[dst] = 0xFF
                dst += 1
                a5_buf[dst : dst + 3] = d0[pos : pos + 3]
                pos += 3
                dst += 3
            elif b == 3:
                a5_buf[dst : dst + 2] = b"\xa9\xf0"
                dst += 2
                dst += 2
                a5_buf[dst : dst + 2] = d0[pos : pos + 2]
                pos += 2
                dst += 2
                dst += 1
                a5_buf[dst] = d0[pos]
                pos += 1
                dst += 1
            elif b == 4:
                a5_buf[dst : dst + 2] = b"\xa9\xf0"
                dst += 2
                dst += 1
                a5_buf[dst : dst + 3] = d0[pos : pos + 3]
                pos += 3
                dst += 3
                dst += 1
                a5_buf[dst] = d0[pos]
                pos += 1
                dst += 1
            else:
                raise ValueError(f"Unknown CW DATA 0 control byte 0x{b:02X} at pos {pos - 1}")
        chunks.append({
            "chunk": chunk_idx,
            "a5_offset": a5_off,
            "bytes_spanned": dst - start_dst,
            "end_pos": pos,
        })

    return a5_buf, pos, chunks


def apply_cw_reloc_stream(
    d0: bytes,
    pos: int,
    buf: bytearray,
    base_offset: int,
    addend: int,
) -> tuple[int, int]:
    """
    Exact reproduction of Metrowerks CodeWarrior 68k CODE 1 @ 0x0212..0x0284.
    Returns (new_pos, count).
    """
    cnt = struct.unpack_from(">I", d0, pos)[0]
    pos += 4
    d2 = 0
    for _ in range(cnt):
        b0 = d0[pos]
        pos += 1
        if b0 & 0x80:
            v = (b0 << 1) & 0xFF
            if v >= 0x80:
                v -= 0x100
            d2 += v
        elif b0 & 0x40:
            b1 = d0[pos]
            pos += 1
            w = ((b0 << 8) | b1)
            w = (w << 2) & 0xFFFF
            if w >= 0x8000:
                w -= 0x10000
            d2 += (w >> 1)
        else:
            b1, b2, b3 = d0[pos], d0[pos + 1], d0[pos + 2]
            pos += 3
            l = (b0 << 24) | (b1 << 16) | (b2 << 8) | b3
            l = (l << 2) & 0xFFFFFFFF
            if l >= 0x80000000:
                l -= 0x100000000
            d2 = (l >> 1)
        idx = base_offset + d2
        old = struct.unpack_from(">I", buf, idx)[0]
        struct.pack_into(">I", buf, idx, (old + addend) & 0xFFFFFFFF)
    return pos, cnt


def extract_macsbug_symbols(code1: bytes, code1_base: int = CODE1_BASE) -> list[dict[str, Any]]:
    """
    Scan CODE 1 for all MacsBug symbols (0x80 + len, 0x81..0x9F, and fixed 8-byte 0xA0..0xFF)
    following RTS (0x4E75), RTD (0x4E74), or JMP (A0) (0x4ED0).
    """
    raw_hits: list[tuple[int, int, int, str]] = []
    i = 0
    n = len(code1)
    while i < n - 4:
        w = struct.unpack_from(">H", code1, i)[0]
        after = None
        if w == 0x4E75 or w == 0x4ED0:
            after = i + 2
        elif w == 0x4E74:
            after = i + 4
        if after is not None and after + 4 <= n:
            b0 = code1[after]
            name = None
            end_off = None
            if b0 == 0x80:
                slen = code1[after + 1]
                if 1 <= slen <= 128 and after + 2 + slen <= n:
                    raw_name = code1[after + 2 : after + 2 + slen]
                    if all(c in SYM_CHARS for c in raw_name) and any(65 <= c <= 90 or 97 <= c <= 122 for c in raw_name):
                        p = after + 2 + slen
                        if p & 1:
                            p += 1
                        if p + 2 <= n and struct.unpack_from(">H", code1, p)[0] == 0:
                            name = raw_name.decode("ascii")
                            end_off = p + 2
            elif 0x81 <= b0 <= 0x9F:
                slen = b0 & 0x1F
                if after + 1 + slen <= n:
                    raw_name = code1[after + 1 : after + 1 + slen]
                    if all(c in SYM_CHARS for c in raw_name) and any(65 <= c <= 90 or 97 <= c <= 122 for c in raw_name):
                        p = after + 1 + slen
                        if p & 1:
                            p += 1
                        if p + 2 <= n and struct.unpack_from(">H", code1, p)[0] == 0:
                            name = raw_name.decode("ascii")
                            end_off = p + 2
            elif b0 >= 0xA0:
                if after + 10 <= n:
                    raw_name = bytes([b0 & 0x7F]) + code1[after + 1 : after + 8]
                    if all(c in SYM_CHARS for c in raw_name) and any(65 <= c <= 90 or 97 <= c <= 122 for c in raw_name):
                        if struct.unpack_from(">H", code1, after + 8)[0] == 0:
                            name = raw_name.decode("ascii").rstrip()
                            end_off = after + 10
            if name is not None:
                raw_hits.append((i, after, end_off, name))
                i = end_off
                continue
        i += 2

    # Compute exact start offset for each function
    functions: list[dict[str, Any]] = []
    for idx, (rts_off, sym_off, next_off, name) in enumerate(raw_hits):
        if idx == 0:
            # Scan backwards for LINK A6 (0x4E56) or previous RTS (0x4E75)
            start_off = rts_off
            for back in range(rts_off - 2, max(0, rts_off - 0x400), -2):
                w = struct.unpack_from(">H", code1, back)[0]
                if w == 0x4E56:
                    start_off = back
                    break
                if w == 0x4E75:
                    start_off = back + 2
                    break
        else:
            prev_next = raw_hits[idx - 1][2]
            if rts_off - prev_next > 0x4000:
                # Gap between runtime library (e.g. NaN @ 0x815e) and game code (actionpicker @ 0x116e4)
                # Find the LINK A6 that starts this function
                start_off = prev_next
                for back in range(rts_off - 2, prev_next - 2, -2):
                    if struct.unpack_from(">H", code1, back)[0] == 0x4E56:
                        start_off = back
                        # Check if immediately preceded by another function's RTS/padding
                        if back >= 2 and struct.unpack_from(">H", code1, back - 2)[0] in (0x4E75, 0x0000):
                            break
                        # Keep walking back only if we haven't hit a non-code boundary; for actionpicker 0x116e4 is exact
                        break
            else:
                start_off = prev_next

        region = "game" if start_off >= 0x116E4 else "runtime"
        functions.append({
            "index": idx,
            "name": name,
            "region": region,
            "start_off": start_off,
            "rts_off": rts_off,
            "sym_off": sym_off,
            "next_off": next_off,
            "size": sym_off - start_off,
            "total_size": next_off - start_off,
            "vaddr": code1_base + start_off,
            "end_vaddr": code1_base + sym_off,
        })

    return functions


def extract_data0_strings(a5_buf: bytes, below_a5: int, a5_base: int = A5_BASE) -> list[dict[str, Any]]:
    """
    Extract printable C strings and Pascal strings from the decompressed A5 data image.
    """
    strings: list[dict[str, Any]] = []
    n = len(a5_buf)
    seen_spans: set[tuple[int, int]] = set()

    def is_printable_mac(b: int) -> bool:
        return 0x20 <= b <= 0x7E or b in (0x09, 0x0A, 0x0D)

    # 1. Scan for C strings (null-terminated printable ASCII >= 3 chars)
    i = 0
    while i < n:
        if is_printable_mac(a5_buf[i]) and a5_buf[i] != 0x0D:
            j = i
            while j < n and is_printable_mac(a5_buf[j]):
                j += 1
            if j < n and a5_buf[j] == 0 and (j - i) >= 3:
                raw = a5_buf[i:j]
                # Check if byte before i is a Pascal length byte matching j - i
                is_pstr = (i > 0 and a5_buf[i - 1] == (j - i) and (j - i) <= 255)
                if is_pstr:
                    a5_off = (i - 1) - below_a5
                    vaddr = a5_base + a5_off
                    text = raw.decode("mac_roman", "replace")
                    strings.append({
                        "kind": "pascal_nul",
                        "buf_off": i - 1,
                        "a5_offset": a5_off,
                        "vaddr": vaddr,
                        "length": j - i,
                        "text": text,
                    })
                    seen_spans.add((i - 1, j))
                else:
                    a5_off = i - below_a5
                    vaddr = a5_base + a5_off
                    text = raw.decode("mac_roman", "replace")
                    strings.append({
                        "kind": "cstr",
                        "buf_off": i,
                        "a5_offset": a5_off,
                        "vaddr": vaddr,
                        "length": j - i,
                        "text": text,
                    })
                    seen_spans.add((i, j))
                i = j + 1
                continue
        i += 1

    # 2. Also scan for non-null-terminated Pascal strings (length byte 4..120 followed by printable chars)
    # Only where not already covered by seen_spans
    covered = bytearray(n)
    for s, e in seen_spans:
        for k in range(s, min(e + 1, n)):
            covered[k] = 1

    i = 0
    while i < n - 5:
        if covered[i]:
            i += 1
            continue
        plen = a5_buf[i]
        if 4 <= plen <= 120 and i + 1 + plen <= n:
            chunk = a5_buf[i + 1 : i + 1 + plen]
            if all(0x20 <= b <= 0x7E for b in chunk) and any(65 <= b <= 90 or 97 <= b <= 122 for b in chunk):
                # Must not be inside an already covered span and next byte shouldn't continue printable ASCII
                if not any(covered[i : i + 1 + plen]) and (i + 1 + plen == n or not (0x20 <= a5_buf[i + 1 + plen] <= 0x7E)):
                    a5_off = i - below_a5
                    strings.append({
                        "kind": "pstr",
                        "buf_off": i,
                        "a5_offset": a5_off,
                        "vaddr": a5_base + a5_off,
                        "length": plen,
                        "text": chunk.decode("mac_roman", "replace"),
                    })
                    for k in range(i, i + 1 + plen):
                        covered[k] = 1
                    i += 1 + plen
                    continue
        i += 1

    strings.sort(key=lambda s: s["buf_off"])
    return strings


def build_elf(
    a5_buf: bytes,
    below_a5: int,
    code1_reloc: bytes,
    functions: list[dict[str, Any]],
    strings: list[dict[str, Any]],
    out_elf: Path,
) -> dict[str, int]:
    """Emit relocated 32-bit big-endian m68k ELF for Ghidra 12.x."""
    load_sections: list[tuple[str, int, bytes, int, int]] = [
        (
            ".globals",
            A5_BASE - below_a5,
            a5_buf,
            PF_R | PF_W,
            SHF_ALLOC | SHF_WRITE,
        ),
        (
            ".code1",
            CODE1_BASE,
            code1_reloc,
            PF_R | PF_X,
            SHF_ALLOC | SHF_EXECINSTR,
        ),
    ]
    globals_shndx = 1
    code1_shndx = 2

    strtab = StrTab()
    shstrtab = StrTab()

    main_vaddr = CODE1_BASE + 4
    for fn in functions:
        if fn["name"] == "main":
            main_vaddr = fn["vaddr"]
            break

    raw_syms: list[tuple[str, int, int, int, int, int]] = [
        ("", 0, 0, STB_LOCAL, STT_NOTYPE, 0),
        ("A5_BASE", A5_BASE, 0, STB_GLOBAL, STT_OBJECT, globals_shndx),
        ("CW68K_STARTUP", CODE1_BASE + 4, 0x104, STB_GLOBAL, STT_FUNC, code1_shndx),
        ("CW68K_DECOMPRESS_DATA0", CODE1_BASE + 0x10E, 0x104, STB_GLOBAL, STT_FUNC, code1_shndx),
        ("CW68K_RELOC_STREAM", CODE1_BASE + 0x212, 0x74, STB_GLOBAL, STT_FUNC, code1_shndx),
        ("CW68K_RELOC_SEGMENT", CODE1_BASE + 0x286, 0x2C, STB_GLOBAL, STT_FUNC, code1_shndx),
    ]

    # Add ALL MacsBug functions
    seen_names: dict[str, int] = {}
    for fn in functions:
        name = fn["name"]
        if name in seen_names:
            seen_names[name] += 1
            sym_name = f"{name}_{seen_names[name]}"
        else:
            seen_names[name] = 1
            sym_name = name
        raw_syms.append((
            sym_name,
            fn["vaddr"],
            fn["size"],
            STB_GLOBAL,
            STT_FUNC,
            code1_shndx,
        ))

    # Add DATA 0 string symbols
    seen_str_addrs: set[int] = set()
    for s in strings:
        vaddr = s["vaddr"]
        if vaddr in seen_str_addrs:
            continue
        seen_str_addrs.add(vaddr)
        sign = "n" if s["a5_offset"] < 0 else "p"
        slug = sanitize_symbol(s["text"])
        label = f"g_str_{sign}{abs(s['a5_offset']):05x}_{slug}"
        raw_syms.append((
            label,
            vaddr,
            s["length"] + 1,
            STB_GLOBAL,
            STT_OBJECT,
            globals_shndx,
        ))

    local_syms = [s for s in raw_syms if s[3] == STB_LOCAL]
    global_syms = [s for s in raw_syms if s[3] != STB_LOCAL]
    all_syms = local_syms + global_syms
    first_global_idx = len(local_syms)

    symtab_bytes = bytearray()
    for name, val, sz, bind, stype, shndx in all_syms:
        st_name = strtab.add(name)
        st_info = (bind << 4) | (stype & 0xF)
        symtab_bytes.extend(struct.pack(">IIIBBH", st_name, val, sz, st_info, 0, shndx))

    ehdr_size = 52
    phdr_size = 32
    shdr_size = 40
    num_phdrs = len(load_sections)

    symtab_shndx = 1 + len(load_sections)
    strtab_shndx = symtab_shndx + 1
    shstrtab_shndx = strtab_shndx + 1
    num_shdrs = shstrtab_shndx + 1

    sh_names: list[int] = [shstrtab.add("")]
    for name, *_ in load_sections:
        sh_names.append(shstrtab.add(name))
    sh_names.append(shstrtab.add(".symtab"))
    sh_names.append(shstrtab.add(".strtab"))
    sh_names.append(shstrtab.add(".shstrtab"))

    cur_off = align_up(ehdr_size + num_phdrs * phdr_size, 0x20)
    section_offsets: list[int] = []
    body = bytearray(cur_off)

    for _, _, data, _, _ in load_sections:
        cur_off = align_up(cur_off, 0x20)
        if len(body) < cur_off:
            body.extend(b"\x00" * (cur_off - len(body)))
        section_offsets.append(cur_off)
        body.extend(data)
        cur_off += len(data)

    cur_off = align_up(cur_off, 4)
    body.extend(b"\x00" * (cur_off - len(body)))
    symtab_off = cur_off
    body.extend(symtab_bytes)
    cur_off += len(symtab_bytes)

    strtab_off = cur_off
    body.extend(strtab.buf)
    cur_off += len(strtab.buf)

    shstrtab_off = cur_off
    body.extend(shstrtab.buf)
    cur_off += len(shstrtab.buf)

    cur_off = align_up(cur_off, 4)
    body.extend(b"\x00" * (cur_off - len(body)))
    shoff = cur_off

    e_ident = struct.pack("4sBBBBB7s", b"\x7fELF", 1, 2, EV_CURRENT, 0, 0, b"\x00" * 7)
    ehdr = e_ident + struct.pack(
        ">HHIIIIIHHHHHH",
        ET_EXEC,
        EM_68K,
        EV_CURRENT,
        main_vaddr,
        ehdr_size,
        shoff,
        0,
        ehdr_size,
        phdr_size,
        num_phdrs,
        shdr_size,
        num_shdrs,
        shstrtab_shndx,
    )
    body[0:ehdr_size] = ehdr

    ph_off = ehdr_size
    for idx, (_, vaddr, data, p_flags, _) in enumerate(load_sections):
        foff = section_offsets[idx]
        phdr = struct.pack(
            ">IIIIIIII",
            PT_LOAD,
            foff,
            vaddr,
            vaddr,
            len(data),
            len(data),
            p_flags,
            0x20,
        )
        body[ph_off : ph_off + phdr_size] = phdr
        ph_off += phdr_size

    # Section headers
    body.extend(b"\x00" * shdr_size)
    for idx, (_, vaddr, data, _, sh_flags) in enumerate(load_sections):
        body.extend(
            struct.pack(
                ">IIIIIIIIII",
                sh_names[1 + idx],
                SHT_PROGBITS,
                sh_flags,
                vaddr,
                section_offsets[idx],
                len(data),
                0,
                0,
                0x20,
                0,
            )
        )
    body.extend(
        struct.pack(
            ">IIIIIIIIII",
            sh_names[symtab_shndx],
            SHT_SYMTAB,
            0,
            0,
            symtab_off,
            len(symtab_bytes),
            strtab_shndx,
            first_global_idx,
            4,
            16,
        )
    )
    body.extend(
        struct.pack(
            ">IIIIIIIIII",
            sh_names[strtab_shndx],
            SHT_STRTAB,
            0,
            0,
            strtab_off,
            len(strtab.buf),
            0,
            0,
            1,
            0,
        )
    )
    body.extend(
        struct.pack(
            ">IIIIIIIIII",
            sh_names[shstrtab_shndx],
            SHT_STRTAB,
            0,
            0,
            shstrtab_off,
            len(shstrtab.buf),
            0,
            0,
            1,
            0,
        )
    )

    out_elf.parent.mkdir(parents=True, exist_ok=True)
    out_elf.write_bytes(body)
    return {
        "elf_size": len(body),
        "load_sections": len(load_sections),
        "symbols": len(all_syms),
        "entry_vaddr": main_vaddr,
    }


def unpack_612(
    rsrc_path: Path,
    out_dir: Path,
    docs_dir: Path,
    resources_dir: Path,
) -> dict[str, Any]:
    raw_rsrc = thinkc_unpack.extract_rsrc_fork(rsrc_path)
    resources = thinkc_unpack.parse_resource_fork(raw_rsrc)

    code0 = resources[(b"CODE", 0)]["data"]
    code1_raw = resources[(b"CODE", 1)]["data"]
    data0_raw = resources[(b"DATA", 0)]["data"]

    above_a5, below_a5, jt_size, jt_off = struct.unpack(">IIII", code0[:16])

    # Decompress DATA 0
    a5_buf, pos, chunks = decompress_cw_data0(data0_raw, below_a5, above_a5)

    # Apply all 6 relocation streams (exact match to CODE 1 @ 0x0066..0x0078)
    code1_reloc = bytearray(code1_raw)
    reloc_counts: dict[str, int] = {}
    pos, reloc_counts["data_to_a5"] = apply_cw_reloc_stream(data0_raw, pos, a5_buf, below_a5, A5_BASE)
    pos, reloc_counts["data_to_code1"] = apply_cw_reloc_stream(data0_raw, pos, a5_buf, below_a5, CODE1_BASE)
    pos, reloc_counts["data_to_self"] = apply_cw_reloc_stream(data0_raw, pos, a5_buf, below_a5, A5_BASE)
    pos, reloc_counts["code1_to_a5"] = apply_cw_reloc_stream(data0_raw, pos, code1_reloc, 0, A5_BASE)
    pos, reloc_counts["code1_to_code1"] = apply_cw_reloc_stream(data0_raw, pos, code1_reloc, 0, CODE1_BASE)
    pos, reloc_counts["code1_to_self"] = apply_cw_reloc_stream(data0_raw, pos, code1_reloc, 0, CODE1_BASE)

    if pos != len(data0_raw):
        raise ValueError(f"DATA 0 relocation stream ended at {pos}, expected {len(data0_raw)}")

    # Extract MacsBug symbols and DATA 0 strings
    functions = extract_macsbug_symbols(code1_raw, CODE1_BASE)
    strings = extract_data0_strings(bytes(a5_buf), below_a5, A5_BASE)

    # Write raw & relocated binaries
    raw_dir = out_dir / "raw"
    reloc_dir = out_dir / "relocated"
    raw_dir.mkdir(parents=True, exist_ok=True)
    reloc_dir.mkdir(parents=True, exist_ok=True)

    (raw_dir / "CODE_00.bin").write_bytes(code0)
    (raw_dir / "CODE_01.bin").write_bytes(code1_raw)
    (raw_dir / "DATA_00.bin").write_bytes(data0_raw)

    (reloc_dir / "a5_data.bin").write_bytes(a5_buf)
    (reloc_dir / "globals_below_a5.bin").write_bytes(a5_buf[:below_a5])
    (reloc_dir / "globals_above_a5.bin").write_bytes(a5_buf[below_a5:])
    (reloc_dir / "CODE_01.reloc.bin").write_bytes(code1_reloc)

    # Build ELF
    elf_path = out_dir / "realmz_612.elf"
    elf_stats = build_elf(bytes(a5_buf), below_a5, bytes(code1_reloc), functions, strings, elf_path)

    # Write DATA 0 strings dump
    docs_dir.mkdir(parents=True, exist_ok=True)
    str_lines = [
        f"# Realmz 6.1.2 Decompressed DATA 0 Strings ({len(strings)} strings)",
        f"# A5_BASE=0x{A5_BASE:08X}  belowA5=0x{below_a5:X}  aboveA5=0x{above_a5:X}",
        "# Format: vaddr  a5_offset  kind  len  text",
        "",
    ]
    for s in strings:
        sign = "-" if s["a5_offset"] < 0 else "+"
        str_lines.append(
            f"0x{s['vaddr']:08X}  A5{sign}0x{abs(s['a5_offset']):05X}  {s['kind']:10s}  {s['length']:3d}  {s['text']!r}"
        )
    (docs_dir / "data0_strings_612.txt").write_text("\n".join(str_lines) + "\n", encoding="utf-8")

    # Export non-code app resources
    out_rsrc = resources_dir / "Realmz_6.1.2_resources.rsrc"
    out_res_manifest = resources_dir / "manifest.json"
    res_manifest = export_resources.export_version_resources(rsrc_path, out_rsrc, out_res_manifest, "6.1.2")

    # Write unpack manifest
    game_funcs = [f for f in functions if f["region"] == "game"]
    runtime_funcs = [f for f in functions if f["region"] != "game"]
    manifest = {
        "version": "6.1.2",
        "compiler": "Metrowerks CodeWarrior 68k Far-Model",
        "source_rsrc": str(rsrc_path),
        "source_sha256": sha256_hex(raw_rsrc),
        "a5_base": A5_BASE,
        "code1_base": CODE1_BASE,
        "below_a5_size": below_a5,
        "above_a5_size": above_a5,
        "jt_size": jt_size,
        "jt_offset": jt_off,
        "code1_size": len(code1_raw),
        "data0_size": len(data0_raw),
        "data0_chunks": chunks,
        "reloc_counts": reloc_counts,
        "elf": elf_stats,
        "macsbug_total": len(functions),
        "macsbug_game": len(game_funcs),
        "macsbug_runtime": len(runtime_funcs),
        "strings_count": len(strings),
        "exported_resources": res_manifest["total_resources"],
        "functions": functions,
    }
    (out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description="Unpack Realmz 6.1.2 (Metrowerks CW 68k Far-Model)")
    parser.add_argument(
        "--rsrc",
        type=Path,
        default=Path(r"build\realmz_612_stage\Realmz 6.1.2\Realmz 6.1.2.rsrc"),
    )
    parser.add_argument("--out", type=Path, default=Path("extracted_612"))
    parser.add_argument("--docs", type=Path, default=Path("versions/6.1.2/docs"))
    parser.add_argument("--resources", type=Path, default=Path("versions/6.1.2/resources"))
    args = parser.parse_args()

    manifest = unpack_612(args.rsrc, args.out, args.docs, args.resources)
    print(
        f"Unpacked Realmz 6.1.2: CODE 1={manifest['code1_size']} B, "
        f"belowA5=0x{manifest['below_a5_size']:X}, aboveA5=0x{manifest['above_a5_size']:X}, "
        f"MacsBug={manifest['macsbug_total']} ({manifest['macsbug_game']} game, {manifest['macsbug_runtime']} runtime), "
        f"strings={manifest['strings_count']}, ELF={manifest['elf']['elf_size']} B "
        f"({manifest['elf']['symbols']} symbols), resources={manifest['exported_resources']}"
    )


if __name__ == "__main__":
    main()
