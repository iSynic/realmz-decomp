#!/usr/bin/env python3
"""
pack_release.py -- Package complete standalone Realmz 8.0.7 (68k + Music)
release archives (CC BY-NC-SA 4.0):
  1) Realmz-8.0.7-68k-Music.sit           (Classic StuffIt 1.5.1 archive with full
                                           Mac dual forks & Finder Type/Creator)
  2) Realmz-8.0.7-68k-Music-MacBinary.zip (ZIP of MacBinary II .bin files + Read Me)

Packages the complete standalone Realmz 8.0.7 game folder (application, Data Files
with Realmz Update Gem 8, Realmz Music, PlayerPRO 5 Plugs, Character Files, all 40
bundled Scenarios (13 official + 27 community), Save folder, Read Me, and CC BY-NC-SA 4.0 LICENSE).
"""

from __future__ import annotations

import argparse
import datetime
import struct
import time
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_APP_RSRC = ROOT / "build" / "Realmz_8.0.7_68k_Music.rsrc"
DEFAULT_GEM_RSRC = ROOT / "resources" / "Realmz_Update_Gem_8.rsrc"
DEFAULT_BASE_DIR = ROOT / "base" / "Realmz"
DEFAULT_OUT_DIR = ROOT / "build"

MAC_EPOCH_OFFSET = 2082844800  # seconds between 1904-01-01 and 1970-01-01

README_TEXT = """\
Realmz 8.0.7 (68k + Music)
==========================

A complete, standalone Classic Macintosh 68k reconstruction of
Realmz 8.0.7 with restored PlayerPRO 5 / MADLibrary 5 music playback,
a dual 640x480 / 800x600 viewport toggle, a 22.05 / 44.1 kHz audio
quality toggle with automatic first-launch CPU profiling, and all
three tiers of Realmz Castle bugfixes.

INSTALLATION (Classic Mac OS 7.5-9.2 / Basilisk II / SheepShaver / Systemless)
------------------------------------------------------------------------------
This archive is a complete, ready-to-play Realmz 8.0.7 distribution
including Data Files, Realmz Music, PlayerPRO 5 Plugs, starter
Character Files, and all 40 bundled scenarios (13 official + 27
community scenarios, all pre-registered in the Adventure menu):

1. Expand the archive onto your Macintosh volume.
2. Open the "Realmz 8.0.7" folder and double-click "Realmz 8.0.7"!

NOTES
-----
- On first launch, a brief (~33 ms) CPU and monitor check automatically
  defaults slower 68k Macs (or monitors smaller than 800x580) to
  640x480 + 22.05 kHz music, and fast 68040s / emulators to
  800x600 + 44.1 kHz music.
- You can switch settings anytime under the Preferences menu:
    * "800x600 Screen Size" (relaunch to apply)
    * "44 kHz High-Quality Music" (applies live immediately)
    * "Mono Music" (applies live immediately)
- Save files (Data I1) are 100% binary-compatible between Classic Mac
  68k and the native Windows/Linux SDL3 builds of Realmz 8.0.7.
- License: Creative Commons Attribution-NonCommercial-ShareAlike 4.0
  International (CC BY-NC-SA 4.0). Realmz copyright (c) 1994 Tim Phillips.
- Source code and build tools:
  https://github.com/iSynic/realmz-decomp/tree/realmz-8.0.7-68k
"""


def crc16_arc(data: bytes) -> int:
    """Classic StuffIt 1.5.1 CRC-16 (CRC-16/ARC, reflected poly 0xA001, init 0)."""
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            if crc & 1:
                crc = (crc >> 1) ^ 0xA001
            else:
                crc >>= 1
    return crc & 0xFFFF


def crc16_xmodem(data: bytes) -> int:
    """MacBinary II CRC-16 (CRC-16/XMODEM, poly 0x1021, init 0)."""
    crc = 0
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc & 0xFFFF


def mac_timestamp(unix_ts: int | None = None) -> int:
    if unix_ts is None:
        unix_ts = int(time.time())
    return (unix_ts + MAC_EPOCH_OFFSET) & 0xFFFFFFFF


def sit_header(
    comp_r: int,
    comp_d: int,
    name: str,
    ftype: bytes,
    fcreator: bytes,
    fndr_flags: int,
    ctime: int,
    mtime: int,
    rsrc_data: bytes,
    data_fork: bytes,
) -> bytes:
    """Build a 112-byte StuffIt 1.5.1 entry header + forks (method 0 stored, 32/33 folder)."""
    name_bytes = name.encode("mac_roman")
    if len(name_bytes) > 63:
        raise ValueError(f"Mac filename too long (>63 bytes): {name!r}")
    name_padded = name_bytes + b"\x00" * (63 - len(name_bytes))
    rlen = len(rsrc_data)
    dlen = len(data_fork)
    rcrc = crc16_arc(rsrc_data) if rlen else 0
    dcrc = crc16_arc(data_fork) if dlen else 0

    hdr_110 = struct.pack(
        ">BBB63s4s4sHIIIIIIHH6s",
        comp_r,
        comp_d,
        len(name_bytes),
        name_padded,
        ftype,
        fcreator,
        fndr_flags,
        ctime,
        mtime,
        rlen,
        dlen,
        rlen,
        dlen,
        rcrc,
        dcrc,
        b"\x00" * 6,
    )
    assert len(hdr_110) == 110
    hcrc = crc16_arc(hdr_110)
    return hdr_110 + struct.pack(">H", hcrc) + rsrc_data + data_fork


def build_macbinary2(
    name: str,
    ftype: bytes,
    fcreator: bytes,
    fndr_flags: int,
    ctime: int,
    mtime: int,
    data_fork: bytes,
    rsrc_fork: bytes,
) -> bytes:
    """Build a MacBinary II (.bin) file with exact CRC-16/XMODEM header."""
    name_bytes = name.encode("mac_roman")
    if len(name_bytes) > 63:
        raise ValueError(f"Mac filename too long (>63 bytes): {name!r}")
    hdr = bytearray(128)
    hdr[0] = 0  # old version number
    hdr[1] = len(name_bytes)
    hdr[2 : 2 + len(name_bytes)] = name_bytes
    hdr[65:69] = ftype
    hdr[69:73] = fcreator
    hdr[73] = (fndr_flags >> 8) & 0xFF  # Finder flags high byte
    hdr[74] = 0
    struct.pack_into(">II", hdr, 83, len(data_fork), len(rsrc_fork))
    struct.pack_into(">II", hdr, 91, ctime, mtime)
    hdr[101] = fndr_flags & 0xFF  # Finder flags low byte
    hdr[122] = 129  # MacBinary II version
    hdr[123] = 129  # minimum version needed to read
    struct.pack_into(">H", hdr, 124, crc16_xmodem(bytes(hdr[:124])))

    def pad128(b: bytes) -> bytes:
        rem = len(b) % 128
        return b if rem == 0 else b + b"\x00" * (128 - rem)

    return bytes(hdr) + pad128(data_fork) + pad128(rsrc_fork)


def infer_mac_meta(rel_parts: tuple[str, ...], has_data: bool, has_rsrc: bool) -> tuple[bytes, bytes, int]:
    """Return authentic Classic Mac (fdType, fdCreator, fdFlags) for a bundled game file."""
    top = rel_parts[0] if len(rel_parts) > 1 else ""
    name = rel_parts[-1]
    if top == "Plugs":
        return b"IMPL", b"SNPL", 0
    if top == "Realmz Music":
        if "Where to find" in name:
            return b"TEXT", b"ttxt", 0
        return b"STrk", b"SNPL", 0
    if top == "Character Files":
        if name == "Data CD":
            return b"CDat", b"RLMZ", 0
        return b"Warr", b"RLMZ", 0
    if top == "Scenarios":
        if name == "Scenario":
            return b"scen", b"RLMZ", 0
        return b"data", b"RLMZ", 0
    if top == "Data Files":
        if not has_data and has_rsrc:
            return b"rsrc", b"RSED", 0
        return b"data", b"RLMZ", 0
    if name == "Realmz Manual":
        return b"rsrc", b"RLMZ", 0
    return b"data", b"RLMZ", 0


def collect_dual_fork_entries(dir_path: Path) -> tuple[list[tuple[str, bytes, bytes]], list[Path]]:
    """Pair `<name>` + `<name>.rsrc` files in dir_path into Classic Mac dual-fork entries."""
    files: dict[str, dict[str, bytes]] = {}
    subdirs: list[Path] = []
    for p in sorted(dir_path.iterdir(), key=lambda x: x.name.lower()):
        if p.name.startswith(".") or p.name == "Icon_.rsrc":
            continue
        if p.is_dir():
            subdirs.append(p)
            continue
        if p.name.endswith(".rsrc"):
            base = p.name[:-5]
            files.setdefault(base, {})["rsrc"] = p.read_bytes()
        else:
            files.setdefault(p.name, {})["data"] = p.read_bytes()
    out = [(nm, info.get("data", b""), info.get("rsrc", b"")) for nm, info in sorted(files.items())]
    return out, subdirs


def build_archives(app_rsrc: bytes, gem_rsrc: bytes, base_dir: Path, readme_utf8: bytes,
                   readme_mac: bytes, license_utf8: bytes, license_mac: bytes, ts: int,
                   sit_path: Path, zip_path: Path) -> None:
    top_name = "Realmz 8.0.7"
    sit_body = bytearray()

    dt = datetime.datetime.now()
    zdt = (dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second)

    def add_sit_folder_open(name: str) -> None:
        sit_body.extend(sit_header(32, 32, name, b"\x00\x00\x00\x00", b"\x00\x00\x00\x00", 0, ts, ts, b"", b""))

    def add_sit_folder_close(name: str) -> None:
        sit_body.extend(sit_header(33, 33, name, b"\x00\x00\x00\x00", b"\x00\x00\x00\x00", 0, ts, ts, b"", b""))

    def add_sit_file(name: str, ft: bytes, fc: bytes, flags: int, df: bytes, rf: bytes) -> None:
        sit_body.extend(sit_header(0, 0, name, ft, fc, flags, ts, ts, rf, df))

    with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        def add_zip_blob(arcname: str, payload: bytes) -> None:
            zi = zipfile.ZipInfo(arcname, date_time=zdt)
            zi.compress_type = zipfile.ZIP_DEFLATED
            zf.writestr(zi, payload)

        def emit_file(rel_dir: tuple[str, ...], name: str, ft: bytes, fc: bytes, flags: int,
                      df: bytes, rf: bytes, plain_text_utf8: bytes | None = None) -> None:
            add_sit_file(name, ft, fc, flags, df, rf)
            prefix = "/".join((top_name,) + rel_dir)
            if plain_text_utf8 is not None:
                add_zip_blob(f"{prefix}/{name}.txt", plain_text_utf8)
            else:
                mb = build_macbinary2(name, ft, fc, flags, ts, ts, df, rf)
                add_zip_blob(f"{prefix}/{name}.bin", mb)

        def walk_dir(src_dir: Path, rel_dir: tuple[str, ...], extra_files: list[tuple[str, bytes, bytes, bytes, bytes]] | None = None) -> None:
            entries, subdirs = collect_dual_fork_entries(src_dir)
            for nm, df, rf in entries:
                ft, fc, fl = infer_mac_meta(rel_dir + (nm,), bool(df), bool(rf))
                emit_file(rel_dir, nm, ft, fc, fl, df, rf)
            if extra_files:
                for nm, ft, fc, df, rf in extra_files:
                    emit_file(rel_dir, nm, ft, fc, 0, df, rf)
            for sd in subdirs:
                add_sit_folder_open(sd.name)
                walk_dir(sd, rel_dir + (sd.name,))
                add_sit_folder_close(sd.name)

        # Top-level folder
        add_sit_folder_open(top_name)
        # Application binary: APPL / RLMZ, kHasBundle (0x2000)
        emit_file((), "Realmz 8.0.7", b"APPL", b"RLMZ", 0x2000, b"", app_rsrc)
        # Read Me & LICENSE
        emit_file((), "Read Me", b"TEXT", b"ttxt", 0, readme_mac, b"", plain_text_utf8=readme_utf8)
        emit_file((), "LICENSE", b"TEXT", b"ttxt", 0, license_mac, b"", plain_text_utf8=license_utf8)

        # Realmz Manual (if present)
        man_d = (base_dir / "Realmz Manual").read_bytes() if (base_dir / "Realmz Manual").is_file() else b""
        man_r = (base_dir / "Realmz Manual.rsrc").read_bytes() if (base_dir / "Realmz Manual.rsrc").is_file() else b""
        if man_d or man_r:
            emit_file((), "Realmz Manual", b"rsrc", b"RLMZ", 0, man_d, man_r)

        # Data Files (+ Realmz Update Gem 8)
        add_sit_folder_open("Data Files")
        walk_dir(
            base_dir / "Data Files",
            ("Data Files",),
            extra_files=[("Realmz Update Gem 8", b"rsrc", b"RLMZ", b"", gem_rsrc)],
        )
        add_sit_folder_close("Data Files")

        # Realmz Music, Plugs, Character Files, Scenarios
        for sub in ("Realmz Music", "Plugs", "Character Files", "Scenarios"):
            sub_path = base_dir / sub
            if sub_path.is_dir():
                add_sit_folder_open(sub)
                walk_dir(sub_path, (sub,))
                add_sit_folder_close(sub)

        # Empty Save folder
        add_sit_folder_open("Save")
        add_sit_folder_close("Save")

        add_sit_folder_close(top_name)

    total_len = 22 + len(sit_body)
    arc_hdr = struct.pack(">4sHI4sB7s", b"SIT!", 1, total_len, b"rLau", 1, b"\x00" * 7)
    assert len(arc_hdr) == 22
    sit_path.write_bytes(arc_hdr + bytes(sit_body))


def main() -> int:
    ap = argparse.ArgumentParser(description="Pack complete standalone Realmz 8.0.7 68k release archives.")
    ap.add_argument("--app", type=Path, default=DEFAULT_APP_RSRC)
    ap.add_argument("--gem", type=Path, default=DEFAULT_GEM_RSRC)
    ap.add_argument("--base-dir", type=Path, default=DEFAULT_BASE_DIR)
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    args = ap.parse_args()

    app_rsrc = args.app.read_bytes()
    gem_rsrc = args.gem.read_bytes()
    readme_utf8 = README_TEXT.encode("utf-8")
    readme_mac = README_TEXT.replace("\r\n", "\n").replace("\n", "\r").encode("mac_roman")
    license_text = (ROOT / "LICENSE").read_text(encoding="utf-8", errors="replace")
    license_utf8 = license_text.encode("utf-8")
    license_mac = license_text.replace("\r\n", "\n").replace("\n", "\r").encode("mac_roman", errors="replace")
    ts = mac_timestamp()

    args.out_dir.mkdir(parents=True, exist_ok=True)
    sit_path = args.out_dir / "Realmz-8.0.7-68k-Music.sit"
    zip_path = args.out_dir / "Realmz-8.0.7-68k-Music-MacBinary.zip"

    build_archives(app_rsrc, gem_rsrc, args.base_dir, readme_utf8, readme_mac,
                   license_utf8, license_mac, ts, sit_path, zip_path)

    print(f"Wrote {sit_path} ({sit_path.stat().st_size:,} B)")
    print(f"Wrote {zip_path} ({zip_path.stat().st_size:,} B)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
