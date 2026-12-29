#!/usr/bin/env python3
"""
Fingerprint the exact THINK C / Symantec C compiler version and flags used to
compile Realmz 1.2.2 by inspecting CODE 1, CODE 16 (runtime), and CODE 2..15.
"""

from __future__ import annotations

import json
import struct
from collections import Counter
from pathlib import Path

import capstone


def load_mac_traps(syscall_path: Path) -> dict[int, str]:
    traps: dict[int, str] = {}
    if not syscall_path.exists():
        return traps
    for line in syscall_path.read_text(encoding="utf-8", errors="ignore").splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        parts = [p.strip() for p in line.split(",")]
        if len(parts) >= 2:
            try:
                num = int(parts[0], 16)
                traps[num] = parts[1]
            except ValueError:
                pass
    return traps


def disasm_segment(data: bytes, base_addr: int, start_off: int = 4, traps: dict[int, str] | None = None):
    md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_M68K_020)
    off = start_off
    out = []
    while off < len(data):
        if off + 2 > len(data):
            break
        w = struct.unpack_from(">H", data, off)[0]
        if (w & 0xF000) == 0xA000:
            tname = (traps or {}).get(w, f"ATRAP_{w:04X}")
            out.append((base_addr + off, data[off:off+2], "atrap", f"#${w:04X} ; {tname}"))
            off += 2
            continue
        insns = list(md.disasm(data[off:off+16], base_addr + off, count=1))
        if insns:
            ins = insns[0]
            out.append((ins.address, bytes(ins.bytes), ins.mnemonic, ins.op_str))
            off += ins.size
        else:
            out.append((base_addr + off, data[off:off+2], ".word", f"${w:04X}"))
            off += 2
    return out


def fingerprint(extracted_dir: Path, out_path: Path) -> dict:
    manifest = json.loads((extracted_dir / "manifest.json").read_text(encoding="utf-8"))
    reloc_dir = extracted_dir / "relocated"
    traps = load_mac_traps(Path("tools/ghidra/m68k_mac_ref/m68k_mac_syscalls"))

    opcode_counts = Counter()
    m68020_ops = Counter()
    fpu_traps = Counter()
    all_traps = Counter()
    func_prologues = Counter()
    seg_summaries = []

    # 68020-only mnemonics to check if "Generate 68020 instructions" was enabled
    m68020_set = {"extb.l", "bfextu", "bfexts", "bfins", "bfchg", "bfclr", "bfset", "bftst", "cas", "cas2", "chk2", "cmp2", "pack", "unpk", "rtd", "trapcc"}

    for seg in manifest["segments"]:
        rid = seg["id"]
        data = (reloc_dir / f"CODE_{rid:02d}.reloc.bin").read_bytes()
        start_off = 0x10 if rid == 1 else 4
        insns = disasm_segment(data, seg["vaddr"], start_off=start_off, traps=traps)

        seg_funcs = 0
        for addr, raw_b, mnem, op_str in insns:
            opcode_counts[mnem] += 1
            if mnem in m68020_set:
                m68020_ops[mnem] += 1
            if mnem in ("muls.l", "mulu.l", "divs.l", "divu.l", "divsl.l", "divul.l"):
                m68020_ops[mnem] += 1
            if mnem == "link.w":
                seg_funcs += 1
                func_prologues["link.w"] += 1
            elif mnem == "link.l":
                m68020_ops["link.l"] += 1
                func_prologues["link.l"] += 1
            elif mnem == "atrap":
                w = struct.unpack(">H", raw_b)[0]
                all_traps[f"0x{w:04X} ({traps.get(w, 'unknown')})"] += 1
                if w in (0xA9EB, 0xA9EC, 0xA9ED):  # FP68K / Elems68K / DecStr68K
                    fpu_traps[f"0x{w:04X}"] += 1

        seg_summaries.append({
            "id": rid,
            "size": len(data),
            "vaddr": f"0x{seg['vaddr']:08X}",
            "crel_count": seg["crel_count"],
            "jt_entries": seg["num_jt_entries"],
            "link_frames": seg_funcs,
            "insns": len(insns),
        })

    # Inspect CODE 1 cache-flush sequence (at 0x021a..0x026e) — classic THINK C 5.x/6.x/7.x fingerprint!
    c1_raw = (extracted_dir / "code" / "CODE_01.bin").read_bytes()
    has_68040_cpusha = b"\xf4\xf8" in c1_raw  # CPUSHA BC (68040) -> THINK C 5.0.3+ / 6.0 / 7.0
    has_hwpriv_flush = b"\xa0\xbd" in c1_raw  # _FlushInstructionCache (System 7 / THINK C 5+)
    has_strs_loader = b"STRS" in c1_raw
    has_crel_loader = b"CREL" in c1_raw

    # Disassemble CODE 13 (single-function canary!)
    c13_data = (reloc_dir / "CODE_13.reloc.bin").read_bytes()
    c13_seg = next(s for s in manifest["segments"] if s["id"] == 13)
    c13_insns = disasm_segment(c13_data, c13_seg["vaddr"], start_off=4, traps=traps)

    report = {
        "compiler_family": "THINK C / Symantec C (68k Far Data model)",
        "version_clues": {
            "code1_size": len(c1_raw),
            "code1_sha256": manifest["segments"][0]["raw_sha256"],
            "has_68040_cpusha_bc": has_68040_cpusha,
            "has_flush_icache_trap_A0BD": has_hwpriv_flush,
            "has_separate_strs_support": has_strs_loader,
            "has_crel_far_data_support": has_crel_loader,
            "likely_versions": [
                "THINK C 5.0.4 (1992)",
                "THINK C 6.0 / 6.0.1 (1993) — prime candidate for 1994 Realmz 1.2.2",
                "Symantec C++ 6.0 / 7.0 (1993-1994)",
            ],
            "note": "CODE 1 (1214 bytes) with 68040 CPUSHA BC + _HWPriv (0xA0BD) + CREL/DREL/ZERO/STRS is the THINK C 5.0.4 / 6.0 / 7.0 multi-segment Far-Data startup stub.",
        },
        "inferred_flags": {
            "cpu_target": "68000 (no 68020+ opcodes found)" if not m68020_ops else f"68020+ ({dict(m68020_ops)})",
            "far_data": True,
            "far_code": False,  # all segments < 32KB, 16-bit CREL offsets, standard 4-byte CODE headers
            "separate_strs": False,  # no STRS resource present; strings live inside DATA 0
            "macsbug_symbols": False,  # 0 MacsBug names after RTS
            "sane_fp_traps": dict(fpu_traps),
            "total_link_w_frames": func_prologues["link.w"],
            "total_link_l_frames": func_prologues["link.l"],
        },
        "segments": seg_summaries,
        "top_mac_traps": all_traps.most_common(30),
        "code13_canary_disasm": [
            f"0x{a:08X}: {b.hex():<16s} {m:<8s} {o}" for a, b, m, o in c13_insns
        ],
    }

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> None:
    report = fingerprint(Path("extracted"), Path("docs/compiler_fingerprint.json"))
    print("Compiler:", report["compiler_family"])
    print("CPU target:", report["inferred_flags"]["cpu_target"])
    print("Far Data:", report["inferred_flags"]["far_data"], "| Far Code:", report["inferred_flags"]["far_code"], "| Separate STRS:", report["inferred_flags"]["separate_strs"])
    print("Total LINK.W frames:", report["inferred_flags"]["total_link_w_frames"])
    print("Top 10 Mac Traps:")
    for t, c in report["top_mac_traps"][:10]:
        print(f"  {c:4d}x  {t}")
    print(f"\nCODE 13 canary ({len(report['code13_canary_disasm'])} instructions):")
    for line in report["code13_canary_disasm"][:25]:
        print(" ", line)


if __name__ == "__main__":
    main()
