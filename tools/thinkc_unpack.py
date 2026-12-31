#!/usr/bin/env python3
"""
THINK C / Symantec C Far-Data Resource Fork Unpacker for Realmz 1.2.2.

Parses the AppleDouble-wrapped Classic Mac resource fork (Ref/Realmz 1.2.2/Realmz 1.2.2.rsrc),
exports deterministic raw segment binaries + manifest, and faithfully reproduces
CODE 1's exact DATA 0 / ZERO 0 decompression, DREL 0 data relocation, CREL per-segment
code relocation, and CODE 0 jump-table resolution.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import struct
from pathlib import Path
from typing import Any


A5_BASE = 0x80000000
CODE_BASE_START = 0xA0000000
CODE_SEGMENT_STRIDE = 0x00010000  # 64 KB aligned per CODE resource ID


def sha256_hex(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def extract_rsrc_fork(path: Path) -> bytes:
    """Return raw Classic Mac resource fork bytes from either AppleDouble or raw rsrc."""
    raw = path.read_bytes()
    if len(raw) >= 26:
        magic, ver = struct.unpack(">II", raw[:8])
        if magic == 0x00051607 and ver == 0x00020000:
            num_entries = struct.unpack(">H", raw[24:26])[0]
            for i in range(num_entries):
                eid, off, length = struct.unpack(">III", raw[26 + i * 12 : 38 + i * 12])
                if eid == 2:  # Resource Fork
                    return raw[off : off + length]
            raise ValueError(f"AppleDouble file {path} has no resource fork (entry id=2)")
    return raw


def parse_resource_fork(rsrc: bytes) -> dict[tuple[bytes, int], dict[str, Any]]:
    """Parse Classic Mac resource fork into {(type4, id): {'data': bytes, 'name': str, 'attrs': int}}."""
    data_off, map_off, data_len, map_len = struct.unpack(">IIII", rsrc[:16])
    if map_off + map_len > len(rsrc) or data_off + data_len > len(rsrc):
        raise ValueError("Invalid resource fork header bounds")

    type_list_off, name_list_off = struct.unpack(">HH", rsrc[map_off + 24 : map_off + 28])
    tl = map_off + type_list_off
    num_types = struct.unpack(">H", rsrc[tl : tl + 2])[0] + 1

    resources: dict[tuple[bytes, int], dict[str, Any]] = {}
    for i in range(num_types):
        rtype, count_m1, ref_off = struct.unpack(">4sHH", rsrc[tl + 2 + i * 8 : tl + 10 + i * 8])
        for j in range(count_m1 + 1):
            r = tl + ref_off + j * 12
            rid, name_off, attr_doff, _ = struct.unpack(">HhII", rsrc[r : r + 12])
            attrs = (attr_doff >> 24) & 0xFF
            doff = attr_doff & 0xFFFFFF
            rlen = struct.unpack(">I", rsrc[data_off + doff : data_off + doff + 4])[0]
            rdata = rsrc[data_off + doff + 4 : data_off + doff + 4 + rlen]
            name = ""
            if name_off != -1:
                nl = map_off + name_list_off + name_off
                nlen = rsrc[nl]
                name = rsrc[nl + 1 : nl + 1 + nlen].decode("mac_roman", "replace")
            resources[(rtype, rid)] = {"data": rdata, "name": name, "attrs": attrs}
    return resources


def decompress_thinkc_globals(data0: bytes, zero0: bytes, below_a5: int) -> bytearray:
    """
    Exact reproduction of CODE 1 @ 0x0104..0x013e:
      A0 = DATA 0, A2 = ZERO 0, A1 = A5 - below_a5
      while A1 < A5:
          w = read_u16(A0)
          write_u16(A1, w)
          if w == 0:
              cnt = read_u16(A2)
              write_zeros(A1, cnt)  # cnt bytes (bra before clr.b -> dbra)
    """
    out = bytearray(below_a5)
    a0 = 0
    a2 = 0
    a1 = 0

    while a1 < below_a5:
        if a0 + 2 > len(data0):
            raise ValueError(f"DATA 0 underflow at a0={a0}, a1={a1}/{below_a5}")
        w = struct.unpack_from(">H", data0, a0)[0]
        a0 += 2
        struct.pack_into(">H", out, a1, w)
        a1 += 2
        if w == 0:
            if a2 + 2 > len(zero0):
                raise ValueError(f"ZERO 0 underflow at a2={a2}, a1={a1}/{below_a5}")
            cnt = struct.unpack_from(">H", zero0, a2)[0]
            a2 += 2
            # out is already zero-initialized, just advance and bounds-check
            if a1 + cnt > below_a5:
                raise ValueError(
                    f"ZERO 0 expansion overflow: a1={a1} + cnt={cnt} > below_a5={below_a5}"
                )
            a1 += cnt

    if a0 != len(data0) or a2 != len(zero0):
        # Record any trailing padding (THINK C may pad odd bytes, though usually exact)
        pass
    return out


def apply_drel(globals_buf: bytearray, drel0: bytes, below_a5: int, a5_base: int = A5_BASE, strs_base: int = 0) -> list[dict[str, Any]]:
    """
    Exact reproduction of CODE 1 @ 0x0144..0x017e:
      Reads signed 16-bit offset (or 32-bit negated if >= 0).
      Bit 0 selects STRS base (1) vs A5 base (0); bit 0 is cleared.
      Adds base to u32 at (A5 + signed_offset).
    """
    relocs: list[dict[str, Any]] = []
    pos = 0
    n = len(drel0)
    while pos + 2 <= n:
        w = struct.unpack_from(">h", drel0, pos)[0]
        pos += 2
        if w >= 0:
            if pos + 2 > n:
                raise ValueError("Truncated 32-bit DREL entry")
            lo = struct.unpack_from(">H", drel0, pos)[0]
            pos += 2
            d1 = -((w << 16) | lo)
        else:
            d1 = w

        use_strs = bool(d1 & 1)
        d1 &= ~1
        base = strs_base if use_strs else a5_base
        buf_off = below_a5 + d1
        if not (0 <= buf_off <= below_a5 - 4):
            raise ValueError(f"DREL target out of bounds: a5_off={d1} buf_off={buf_off}")

        old_val = struct.unpack_from(">I", globals_buf, buf_off)[0]
        new_val = (old_val + base) & 0xFFFFFFFF
        struct.pack_into(">I", globals_buf, buf_off, new_val)
        relocs.append({
            "a5_offset": d1,
            "vaddr": a5_base + d1,
            "use_strs": use_strs,
            "old_val": old_val,
            "new_val": new_val,
        })
    return relocs


def apply_crel(code_buf: bytearray, crel: bytes, a5_base: int = A5_BASE, strs_base: int = 0) -> list[dict[str, Any]]:
    """
    Exact reproduction of CODE 1 @ 0x007a + 0x0180..0x01a2:
      Clears bit 7 of byte 0 of CODE header (needs-reloc flag).
      For each u16 word in CREL:
        bit 0 selects STRS (1) vs A5 (0); bit 0 cleared;
        adds base to u32 at (code_buf + signed_16(offset)).
    """
    code_buf[0] &= 0x7F
    relocs: list[dict[str, Any]] = []
    for pos in range(0, len(crel), 2):
        raw_w = struct.unpack_from(">h", crel, pos)[0]
        use_strs = bool(raw_w & 1)
        off = raw_w & ~1
        base = strs_base if use_strs else a5_base
        if not (0 <= off <= len(code_buf) - 4):
            raise ValueError(f"CREL offset out of bounds: off={off:#x} len={len(code_buf):#x}")
        old_val = struct.unpack_from(">I", code_buf, off)[0]
        new_val = (old_val + base) & 0xFFFFFFFF
        struct.pack_into(">I", code_buf, off, new_val)
        relocs.append({
            "code_offset": off,
            "use_strs": use_strs,
            "old_val": old_val,
            "new_val": new_val,
        })
    return relocs


def extract_strings_from_globals(globals_buf: bytes, below_a5: int, a5_base: int = A5_BASE) -> list[dict[str, Any]]:
    """Scan decompressed belowA5 globals for printable ASCII/Pascal strings with A5 offsets."""
    results: list[dict[str, Any]] = []
    for m in re.finditer(rb"[\x20-\x7e]{4,}", globals_buf):
        start = m.start()
        text = m.group(0).decode("ascii")
        # Detect Pascal length prefix byte right before the string
        is_pascal = start > 0 and globals_buf[start - 1] == len(text)
        is_cstr = m.end() < len(globals_buf) and globals_buf[m.end()] == 0
        str_off = start - 1 if is_pascal else start
        a5_off = str_off - below_a5
        results.append({
            "a5_offset": a5_off,
            "vaddr": a5_base + a5_off,
            "buf_offset": str_off,
            "kind": "pascal" if is_pascal else ("cstring" if is_cstr else "raw"),
            "length": len(text),
            "text": text,
        })
    return results


def unpack_realmz(rsrc_path: Path, out_dir: Path) -> dict[str, Any]:
    rsrc = extract_rsrc_fork(rsrc_path)
    resources = parse_resource_fork(rsrc)

    code_dir = out_dir / "code"
    data_dir = out_dir / "data"
    reloc_dir = out_dir / "relocated"
    for d in (code_dir, data_dir, reloc_dir):
        d.mkdir(parents=True, exist_ok=True)

    # Parse CODE 0
    c0 = resources[(b"CODE", 0)]["data"]
    above_a5, below_a5, jt_len, jt_off = struct.unpack(">IIII", c0[:16])

    # Write raw CODE / DATA / ZERO / DREL / CREL resources
    code_ids = sorted(rid for (rtype, rid) in resources if rtype == b"CODE")
    for rid in code_ids:
        (code_dir / f"CODE_{rid:02d}.bin").write_bytes(resources[(b"CODE", rid)]["data"])

    data0 = resources[(b"DATA", 0)]["data"]
    zero0 = resources[(b"ZERO", 0)]["data"]
    drel0 = resources[(b"DREL", 0)]["data"]
    (data_dir / "DATA_0.bin").write_bytes(data0)
    (data_dir / "ZERO_0.bin").write_bytes(zero0)
    (data_dir / "DREL_0.bin").write_bytes(drel0)

    crel_ids = sorted(rid for (rtype, rid) in resources if rtype == b"CREL")
    for rid in crel_ids:
        (data_dir / f"CREL_{rid:02d}.bin").write_bytes(resources[(b"CREL", rid)]["data"])

    # Decompress belowA5 globals and apply DREL 0
    globals_buf = decompress_thinkc_globals(data0, zero0, below_a5)
    drel_entries = apply_drel(globals_buf, drel0, below_a5, A5_BASE)
    (reloc_dir / "globals_below_a5.bin").write_bytes(globals_buf)

    # Relocate each CODE segment (CODE 1..16)
    segments_meta: list[dict[str, Any]] = []
    seg_base_map: dict[int, int] = {}
    seg_hdr_map: dict[int, int] = {}

    for rid in code_ids:
        raw_code = resources[(b"CODE", rid)]["data"]
        if rid == 0:
            continue
        base_addr = CODE_BASE_START + rid * CODE_SEGMENT_STRIDE
        seg_base_map[rid] = base_addr
        relocated = bytearray(raw_code)
        crel_entries: list[dict[str, Any]] = []
        if (b"CREL", rid) in resources:
            crel_entries = apply_crel(relocated, resources[(b"CREL", rid)]["data"], A5_BASE)
        else:
            relocated[0] &= 0x7F

        # Header size: CODE 1 uses a 16-byte THINK C startup header (entry at +0x10 via CODE 0 offset +0x0C after 4-byte std header),
        # standard near CODE segments use a 4-byte header (first_jt_entry, num_jt_entries).
        # Let's record standard 4-byte header size (confirmed by CODE 1 @ 0x01dc..0x01fa!).
        hdr_size = 4
        seg_hdr_map[rid] = hdr_size
        first_jt, num_jt = struct.unpack(">HH", relocated[:4])
        num_jt &= 0x7FFF

        (reloc_dir / f"CODE_{rid:02d}.reloc.bin").write_bytes(relocated)
        segments_meta.append({
            "id": rid,
            "vaddr": base_addr,
            "size": len(raw_code),
            "header_size": hdr_size,
            "first_jt_index": first_jt,
            "num_jt_entries": num_jt,
            "raw_sha256": sha256_hex(raw_code),
            "reloc_sha256": sha256_hex(bytes(relocated)),
            "crel_count": len(crel_entries),
            "crel_min_target": min((e["new_val"] for e in crel_entries), default=None),
            "crel_max_target": max((e["new_val"] for e in crel_entries), default=None),
        })

    # Resolve CODE 0 jump table (starting at offset 16 inside CODE 0 -> A5 + jt_off)
    above_a5_buf = bytearray(above_a5)
    # Place CODE 0 payload starting at A5 + 0x10 (so jt starts at A5 + jt_off = A5 + 0x20)
    # CODE 0 bytes 0..15 are the header; bytes 16.. are the jump table entries.
    above_a5_buf[0x10 : 0x10 + len(c0)] = c0
    jt_entries: list[dict[str, Any]] = []
    num_jt = jt_len // 8
    for idx in range(num_jt):
        a5_off = jt_off + idx * 8
        entry_off = 16 + idx * 8
        seg_off, push_op, seg_id, trap_op = struct.unpack(">HHHH", c0[entry_off : entry_off + 8])
        if push_op != 0x3F3C or trap_op != 0xA9F0:
            raise ValueError(
                f"Unexpected jump table entry {idx} at A5+{a5_off:#x}: {c0[entry_off:entry_off+8].hex()}"
            )
        target = seg_base_map[seg_id] + seg_hdr_map[seg_id] + seg_off
        # Write loaded jump-table format: <seg_id:u16> 4EF9 <target:u32>
        # Matches CODE 1 @ 0x01fe..0x0204 (so call target is A5 + a5_off + 2!)
        struct.pack_into(">HHI", above_a5_buf, a5_off, seg_id, 0x4EF9, target)
        jt_entries.append({
            "index": idx,
            "a5_offset": a5_off,
            "thunk_vaddr": A5_BASE + a5_off + 2,
            "seg_id": seg_id,
            "seg_offset": seg_hdr_map[seg_id] + seg_off,
            "target_vaddr": target,
        })

    (reloc_dir / "above_a5.bin").write_bytes(above_a5_buf)

    # Also locate C main/entry from CODE 1 header offset 0x0C
    c1_raw = resources[(b"CODE", 1)]["data"]
    c_entry_a5_off = struct.unpack(">I", c1_raw[0x0C:0x10])[0]
    c_entry_vaddr = A5_BASE + c_entry_a5_off

    strings = extract_strings_from_globals(globals_buf, below_a5, A5_BASE)

    manifest = {
        "source_rsrc": str(rsrc_path),
        "rsrc_sha256": sha256_hex(rsrc),
        "a5_base": A5_BASE,
        "above_a5_size": above_a5,
        "below_a5_size": below_a5,
        "jt_a5_offset": jt_off,
        "jt_length": jt_len,
        "jt_count": num_jt,
        "startup_entry_vaddr": jt_entries[0]["thunk_vaddr"],
        "c_entry_a5_offset": c_entry_a5_off,
        "c_entry_thunk_vaddr": c_entry_vaddr,
        "data0_size": len(data0),
        "zero0_size": len(zero0),
        "drel0_count": len(drel_entries),
        "drel_entries": drel_entries,
        "segments": segments_meta,
        "jump_table": jt_entries,
        "strings_count": len(strings),
        "strings": strings,
    }
    (out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")
    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description="Unpack and relocate Realmz 1.2.2 THINK C binary")
    parser.add_argument(
        "--rsrc",
        type=Path,
        default=Path("Ref/Realmz 1.2.2/Realmz 1.2.2.rsrc"),
        help="Path to AppleDouble or raw Classic Mac resource fork",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=Path("extracted"),
        help="Output directory for raw & relocated artifacts",
    )
    args = parser.parse_args()
    manifest = unpack_realmz(args.rsrc, args.out)
    print(
        f"Unpacked {len(manifest['segments'])} CODE segments, "
        f"belowA5={manifest['below_a5_size']} bytes, "
        f"{manifest['drel0_count']} DREL fixups, "
        f"{sum(s['crel_count'] for s in manifest['segments'])} CREL fixups, "
        f"{manifest['jt_count']} jump-table entries, "
        f"{manifest['strings_count']} strings -> {args.out}"
    )


if __name__ == "__main__":
    main()
