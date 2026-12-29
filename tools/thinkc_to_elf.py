#!/usr/bin/env python3
"""
Emit a relocated 32-bit big-endian m68k ELF (build/realmz_122.elf) from the
THINK C unpacked/relocated artifacts produced by tools/thinkc_unpack.py.

Ghidra 12.x (and REA MCP) ingest this ELF natively with exact virtual addresses,
fully decompressed & DREL-relocated .globals, CREL-relocated .code1..code16,
resolved .jumptable thunks, and ELF symbols for A5, jump-table entries, and strings.
"""

from __future__ import annotations

import argparse
import json
import re
import struct
from pathlib import Path


# ELF constants
ET_EXEC = 2
EM_68K = 4
EV_CURRENT = 1
PT_LOAD = 1
PF_X, PF_W, PF_R = 1, 2, 4
SHT_NULL, SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB = 0, 1, 2, 3
SHF_WRITE, SHF_ALLOC, SHF_EXECINSTR = 1, 2, 4
STB_LOCAL, STB_GLOBAL = 0, 1
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION = 0, 1, 2, 3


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


def build_elf(extracted_dir: Path, out_elf: Path) -> dict[str, int]:
    manifest = json.loads((extracted_dir / "manifest.json").read_text(encoding="utf-8"))
    reloc_dir = extracted_dir / "relocated"

    a5_base = manifest["a5_base"]
    below_a5 = manifest["below_a5_size"]
    above_a5 = manifest["above_a5_size"]

    globals_data = (reloc_dir / "globals_below_a5.bin").read_bytes()
    above_a5_data = (reloc_dir / "above_a5.bin").read_bytes()

    # Loadable sections list: (name, vaddr, data, p_flags, sh_flags)
    load_sections: list[tuple[str, int, bytes, int, int]] = [
        (
            ".globals",
            a5_base - below_a5,
            globals_data + above_a5_data[:0x10],  # includes A5..A5+0x0F QuickDraw pointer slot
            PF_R | PF_W,
            SHF_ALLOC | SHF_WRITE,
        ),
        (
            ".jumptable",
            a5_base + 0x10,
            above_a5_data[0x10:],
            PF_R | PF_X,
            SHF_ALLOC | SHF_EXECINSTR,
        ),
    ]

    seg_shndx: dict[int, int] = {}
    for seg in manifest["segments"]:
        rid = seg["id"]
        data = (reloc_dir / f"CODE_{rid:02d}.reloc.bin").read_bytes()
        shndx = 1 + len(load_sections)  # 0 is SHT_NULL
        seg_shndx[rid] = shndx
        load_sections.append((
            f".code{rid}",
            seg["vaddr"],
            data,
            PF_R | PF_X,
            SHF_ALLOC | SHF_EXECINSTR,
        ))

    globals_shndx = 1
    jt_shndx = 2

    # Build symbols (all STB_GLOBAL so they appear cleanly in Ghidra symbol tree)
    strtab = StrTab()
    shstrtab = StrTab()

    # Tuple: (name, value, size, bind, stype, shndx)
    raw_syms: list[tuple[str, int, int, int, int, int]] = [
        ("", 0, 0, STB_LOCAL, STT_NOTYPE, 0),
        ("A5_BASE", a5_base, 0, STB_GLOBAL, STT_OBJECT, globals_shndx),
        ("THINKC_STARTUP", manifest["startup_entry_vaddr"], 8, STB_GLOBAL, STT_FUNC, jt_shndx),
        ("REALMZ_C_ENTRY_THUNK", manifest["c_entry_thunk_vaddr"], 8, STB_GLOBAL, STT_FUNC, jt_shndx),
    ]

    # Jump table thunks & target function entrypoints
    seen_targets: set[int] = set()
    for jt in manifest["jump_table"]:
        idx = jt["index"]
        seg_id = jt["seg_id"]
        target = jt["target_vaddr"]
        raw_syms.append((
            f"jt_{idx:03d}_seg{seg_id:02d}",
            jt["thunk_vaddr"],
            6,
            STB_GLOBAL,
            STT_FUNC,
            jt_shndx,
        ))
        if target not in seen_targets:
            seen_targets.add(target)
            raw_syms.append((
                f"seg{seg_id:02d}_entry_{jt['seg_offset']:04x}",
                target,
                0,
                STB_GLOBAL,
                STT_FUNC,
                seg_shndx[seg_id],
            ))

    # Label discovered DATA 0 strings
    seen_str_addrs: set[int] = set()
    for s in manifest["strings"]:
        vaddr = s["vaddr"]
        if vaddr in seen_str_addrs:
            continue
        seen_str_addrs.add(vaddr)
        slug = sanitize_symbol(s["text"])
        label = f"g_str_{abs(s['a5_offset']):05x}_{slug}"
        raw_syms.append((
            label,
            vaddr,
            s["length"] + 1,
            STB_GLOBAL,
            STT_OBJECT,
            globals_shndx,
        ))

    # Encode symtab (16 bytes per Elf32_Sym)
    # Sort so all STB_LOCAL come before STB_GLOBAL (ELF spec requirement)
    local_syms = [s for s in raw_syms if s[3] == STB_LOCAL]
    global_syms = [s for s in raw_syms if s[3] != STB_LOCAL]
    all_syms = local_syms + global_syms
    first_global_idx = len(local_syms)

    symtab_bytes = bytearray()
    for name, val, sz, bind, stype, shndx in all_syms:
        st_name = strtab.add(name)
        st_info = (bind << 4) | (stype & 0xF)
        symtab_bytes.extend(struct.pack(">IIIBBH", st_name, val, sz, st_info, 0, shndx))

    # Layout file
    ehdr_size = 52
    phdr_size = 32
    shdr_size = 40
    num_phdrs = len(load_sections)

    # Sections: NULL + load_sections + .symtab + .strtab + .shstrtab
    symtab_shndx = 1 + len(load_sections)
    strtab_shndx = symtab_shndx + 1
    shstrtab_shndx = strtab_shndx + 1
    num_shdrs = shstrtab_shndx + 1

    # Pre-populate shstrtab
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

    # Append .symtab, .strtab, .shstrtab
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

    # Build ELF header
    e_ident = struct.pack("4sBBBBB7s", b"\x7fELF", 1, 2, EV_CURRENT, 0, 0, b"\x00" * 7)
    ehdr = e_ident + struct.pack(
        ">HHIIIIIHHHHHH",
        ET_EXEC,
        EM_68K,
        EV_CURRENT,
        manifest["c_entry_thunk_vaddr"],  # Entry at C entry thunk (CODE 1 already executed!)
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

    # Build program headers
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

    # Build section headers
    # 0: SHT_NULL
    body.extend(b"\x00" * shdr_size)
    # 1..N: loadable sections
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
    # .symtab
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
    # .strtab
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
    # .shstrtab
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
    }


def main() -> None:
    parser = argparse.ArgumentParser(description="Build relocated m68k ELF for Realmz 1.2.2")
    parser.add_argument("--extracted", type=Path, default=Path("extracted"))
    parser.add_argument("--out", type=Path, default=Path("build/realmz_122.elf"))
    args = parser.parse_args()
    stats = build_elf(args.extracted, args.out)
    print(
        f"Wrote {args.out} ({stats['elf_size']} bytes, "
        f"{stats['load_sections']} load sections, {stats['symbols']} symbols)"
    )


if __name__ == "__main__":
    main()
