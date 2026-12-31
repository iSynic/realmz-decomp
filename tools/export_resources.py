#!/usr/bin/env python3
"""
Export build-ready Classic Mac non-code resource forks (.rsrc) and JSON manifests
for each decompiled Realmz version.

Strips compiler-generated CODE, CREL, DATA, and DREL resources so the resulting
.rsrc file can be used directly as a THINK C / CodeWarrior / Retro68 project
resource file when building from source, while preserving all UI, dialog, menu,
string, icon, picture, cursor, sound, and Finder resources byte-for-byte.
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import thinkc_unpack

STRIP_TYPES = {b"CODE", b"CREL", b"DATA", b"DREL"}


def build_resource_fork(resources: dict[tuple[bytes, int], dict]) -> bytes:
    """Serialize parsed resource entries back into a valid Classic Mac resource fork."""
    by_type: dict[bytes, list[tuple[int, dict]]] = defaultdict(list)
    for (rtype, rid), entry in resources.items():
        by_type[rtype].append((rid, entry))

    sorted_types = sorted(by_type.keys())
    for rtype in sorted_types:
        by_type[rtype].sort(key=lambda x: x[0])

    # Build resource data section (starts at offset 256)
    data_buf = bytearray()
    name_buf = bytearray()
    ref_offsets: dict[tuple[bytes, int], tuple[int, int]] = {}

    for rtype in sorted_types:
        for rid, entry in by_type[rtype]:
            doff = len(data_buf)
            payload = entry["data"]
            data_buf.extend(struct.pack(">I", len(payload)))
            data_buf.extend(payload)

            name_bytes = entry.get("name", b"")
            if isinstance(name_bytes, str):
                name_bytes = name_bytes.encode("mac_roman", "replace")
            if name_bytes:
                noff = len(name_buf)
                name_buf.append(len(name_bytes) & 0xFF)
                name_buf.extend(name_bytes[:255])
            else:
                noff = 0xFFFF
            ref_offsets[(rtype, rid)] = (doff, noff)

    # Build resource map:
    #   0..15:  16 bytes reserved (zeros)
    #   16..19: next map handle (0)
    #   20..21: file refnum (0)
    #   22..23: resource fork attributes (0)
    #   24..25: offset from map start to type list (28)
    #   26..27: offset from map start to name list
    #   28..:   type list: 2B (num_types - 1), then 8B per type
    type_list_off = 28
    num_types = len(sorted_types)
    type_list_len = 2 + num_types * 8

    ref_list_buf = bytearray()
    type_list_buf = bytearray(struct.pack(">H", (num_types - 1) & 0xFFFF))

    for rtype in sorted_types:
        items = by_type[rtype]
        ref_off_from_type_list = type_list_len + len(ref_list_buf)
        type_list_buf.extend(struct.pack(">4sHH", rtype, len(items) - 1, ref_off_from_type_list))
        for rid, entry in items:
            doff, noff = ref_offsets[(rtype, rid)]
            attrs = entry.get("attrs", 0) & 0xFF
            attr_and_off = (attrs << 24) | (doff & 0x00FFFFFF)
            ref_list_buf.extend(struct.pack(">HHII", rid & 0xFFFF, noff, attr_and_off, 0))

    name_list_off = type_list_off + len(type_list_buf) + len(ref_list_buf)
    map_header = bytearray(28)
    struct.pack_into(">HH", map_header, 24, type_list_off, name_list_off)
    map_buf = bytes(map_header) + bytes(type_list_buf) + bytes(ref_list_buf) + bytes(name_buf)

    data_off = 256
    data_len = len(data_buf)
    map_off = data_off + data_len
    map_len = len(map_buf)

    fork_header = bytearray(256)
    struct.pack_into(">IIII", fork_header, 0, data_off, map_off, data_len, map_len)
    return bytes(fork_header) + bytes(data_buf) + map_buf


def unwrap_appledouble(raw: bytes) -> bytes:
    if len(raw) >= 26 and raw[:4] == b"\x00\x05\x16\x07":
        nentries = struct.unpack(">H", raw[24:26])[0]
        for i in range(nentries):
            eid, off, elen = struct.unpack(">III", raw[26 + i * 12 : 38 + i * 12])
            if eid == 2:
                return raw[off : off + elen]
    return raw


def export_version_resources(src_rsrc: Path, out_rsrc: Path, out_manifest: Path, version: str) -> dict:
    raw = unwrap_appledouble(src_rsrc.read_bytes())
    parsed = thinkc_unpack.parse_resource_fork(raw)

    kept = {k: v for k, v in parsed.items() if k[0] not in STRIP_TYPES}
    stripped_counts = defaultdict(int)
    for (rt, _rid) in parsed:
        if rt in STRIP_TYPES:
            stripped_counts[rt.decode("mac_roman", "replace")] += 1

    rebuilt = build_resource_fork(kept)

    # Round-trip verify every single kept resource byte-for-byte
    verify = thinkc_unpack.parse_resource_fork(rebuilt)
    if len(verify) != len(kept):
        raise RuntimeError(f"Round-trip resource count mismatch: {len(verify)} != {len(kept)}")
    for k, orig_v in kept.items():
        if k not in verify:
            raise RuntimeError(f"Missing resource after round-trip: {k}")
        if verify[k]["data"] != orig_v["data"]:
            raise RuntimeError(f"Payload mismatch after round-trip for {k}")
        if verify[k].get("name", b"") != orig_v.get("name", b""):
            raise RuntimeError(f"Name mismatch after round-trip for {k}")

    out_rsrc.parent.mkdir(parents=True, exist_ok=True)
    out_rsrc.write_bytes(rebuilt)

    summary_by_type = {}
    for (rt, rid), v in sorted(kept.items(), key=lambda x: (x[0][0], x[0][1])):
        tname = rt.decode("mac_roman", "replace")
        rec = summary_by_type.setdefault(tname, {"count": 0, "bytes": 0, "ids": []})
        rec["count"] += 1
        rec["bytes"] += len(v["data"])
        rec["ids"].append(rid)

    manifest = {
        "version": version,
        "license": "CC-BY-NC-SA-4.0",
        "resource_file": out_rsrc.name,
        "resource_file_bytes": len(rebuilt),
        "total_resources": len(kept),
        "stripped_code_types": dict(sorted(stripped_counts.items())),
        "types": summary_by_type,
    }
    out_manifest.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return manifest


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True, type=Path)
    ap.add_argument("--out-rsrc", required=True, type=Path)
    ap.add_argument("--out-manifest", required=True, type=Path)
    ap.add_argument("--version", required=True)
    args = ap.parse_args()

    m = export_version_resources(args.src, args.out_rsrc, args.out_manifest, args.version)
    print(
        f"Realmz {args.version}: exported {m['total_resources']} resources "
        f"({m['resource_file_bytes']:,} B) across {len(m['types'])} types -> {args.out_rsrc} "
        f"(stripped: {m['stripped_code_types']})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
