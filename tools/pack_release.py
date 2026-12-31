#!/usr/bin/env python3
"""
pack_release.py -- Package Realmz 8.0.7 (68k + Music) release archives:
  1) Realmz-8.0.7-68k-Music.sit           (Classic StuffIt 1.5.1 archive with full
                                           Mac resource forks & Finder Type/Creator)
  2) Realmz-8.0.7-68k-Music-MacBinary.zip (ZIP of MacBinary II .bin files + Read Me)

Only packages cleanly reconstructed files (Realmz 8.0.7 app, Realmz Update Gem 8,
and Read Me) -- never includes copyrighted Fantasoft game data.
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
DEFAULT_OUT_DIR = ROOT / "build"

MAC_EPOCH_OFFSET = 2082844800  # seconds between 1904-01-01 and 1970-01-01

README_TEXT = """\
Realmz 8.0.7 (68k + Music)
==========================

A standalone Classic Macintosh 68k reconstruction of Realmz 8.0.7 (8r1)
with restored PlayerPRO 5 / MADLibrary 5 music playback, a dual
640x480 / 800x600 viewport toggle, a 22.05 / 44.1 kHz audio quality
toggle with automatic first-launch CPU profiling, and all three tiers
of Realmz Castle bugfixes.

INSTALLATION (Classic Mac OS 7.5-9.2 / Basilisk II / SheepShaver / Systemless)
------------------------------------------------------------------------------
Start with an existing Realmz 8r1 folder containing The Family Jewels,
Data Files/, Scenarios/, Plugs/, and Realmz Music/:

1. Copy "Realmz 8.0.7" into your root Realmz folder (next to The Family
   Jewels, Data Files, Scenarios, Plugs, and Realmz Music).
2. Copy "Data Files/Realmz Update Gem 8" into your "Data Files" folder.
   (This restores the Music menu and default music-enabled preferences
   without modifying The Family Jewels.)
3. Make sure your "Plugs" folder (the 8 PlayerPRO 5 format plug-ins from
   Realmz 7.1.2 / 8r1) and "Realmz Music" folder are present in the root
   Realmz folder.
4. Double-click "Realmz 8.0.7"!

NOTES
-----
- On first launch, a brief (~33 ms) CPU and monitor check automatically
  defaults slower 68k Macs (or monitors smaller than 800x580) to
  640x480 + 22.05 kHz music, and fast 68040s / emulators to
  800x600 + 44.1 kHz music.
- You can switch either setting anytime under the Preferences menu:
    * "800x600 Screen Size" (relaunch to apply)
    * "44 kHz High-Quality Music" (relaunch to apply)
- Save files (Data I1) are 100% binary-compatible with retail Classic
  Mac Realmz 8r1.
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


def build_sit_archive(app_rsrc: bytes, gem_rsrc: bytes, readme_mac: bytes, ts: int) -> bytes:
    """Build a StuffIt 1.5.1 ('SIT!') archive with a top-level folder containing the release."""
    body = bytearray()
    # Top-level folder: "Realmz 8.0.7 (68k + Music)"
    top_name = "Realmz 8.0.7 (68k + Music)"
    body += sit_header(32, 32, top_name, b"\x00\x00\x00\x00", b"\x00\x00\x00\x00", 0, ts, ts, b"", b"")
    # Application binary: APPL / RLMZ, kHasBundle (0x2000)
    body += sit_header(0, 0, "Realmz 8.0.7", b"APPL", b"RLMZ", 0x2000, ts, ts, app_rsrc, b"")
    # Nested "Data Files" folder with "Realmz Update Gem 8"
    body += sit_header(32, 32, "Data Files", b"\x00\x00\x00\x00", b"\x00\x00\x00\x00", 0, ts, ts, b"", b"")
    body += sit_header(0, 0, "Realmz Update Gem 8", b"rsrc", b"RLMZ", 0x0000, ts, ts, gem_rsrc, b"")
    body += sit_header(33, 33, "Data Files", b"\x00\x00\x00\x00", b"\x00\x00\x00\x00", 0, ts, ts, b"", b"")
    # Classic Mac Read Me (TEXT / ttxt, CR line endings)
    body += sit_header(0, 0, "Read Me", b"TEXT", b"ttxt", 0x0000, ts, ts, b"", readme_mac)
    # Close top-level folder
    body += sit_header(33, 33, top_name, b"\x00\x00\x00\x00", b"\x00\x00\x00\x00", 0, ts, ts, b"", b"")

    total_len = 22 + len(body)
    arc_hdr = struct.pack(">4sHI4sB7s", b"SIT!", 1, total_len, b"rLau", 1, b"\x00" * 7)
    assert len(arc_hdr) == 22
    return arc_hdr + bytes(body)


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


def main() -> int:
    ap = argparse.ArgumentParser(description="Pack Realmz 8.0.7 68k release archives (.sit and MacBinary .zip).")
    ap.add_argument("--app", type=Path, default=DEFAULT_APP_RSRC)
    ap.add_argument("--gem", type=Path, default=DEFAULT_GEM_RSRC)
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    args = ap.parse_args()

    app_rsrc = args.app.read_bytes()
    gem_rsrc = args.gem.read_bytes()
    readme_utf8 = README_TEXT.encode("utf-8")
    readme_mac = README_TEXT.replace("\r\n", "\n").replace("\n", "\r").encode("mac_roman")
    ts = mac_timestamp()

    args.out_dir.mkdir(parents=True, exist_ok=True)
    sit_path = args.out_dir / "Realmz-8.0.7-68k-Music.sit"
    zip_path = args.out_dir / "Realmz-8.0.7-68k-Music-MacBinary.zip"

    sit_bytes = build_sit_archive(app_rsrc, gem_rsrc, readme_mac, ts)
    sit_path.write_bytes(sit_bytes)

    app_bin = build_macbinary2("Realmz 8.0.7", b"APPL", b"RLMZ", 0x2000, ts, ts, b"", app_rsrc)
    gem_bin = build_macbinary2("Realmz Update Gem 8", b"rsrc", b"RLMZ", 0x0000, ts, ts, b"", gem_rsrc)

    dt = datetime.datetime.now()
    zdt = (dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second)
    with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        for arcname, payload in [
            ("Realmz 8.0.7 (68k + Music)/Realmz 8.0.7.bin", app_bin),
            ("Realmz 8.0.7 (68k + Music)/Data Files/Realmz Update Gem 8.bin", gem_bin),
            ("Realmz 8.0.7 (68k + Music)/Read Me.txt", readme_utf8),
        ]:
            zi = zipfile.ZipInfo(arcname, date_time=zdt)
            zi.compress_type = zipfile.ZIP_DEFLATED
            zf.writestr(zi, payload)

    print(f"Wrote {sit_path} ({len(sit_bytes):,} B)")
    print(f"Wrote {zip_path} ({zip_path.stat().st_size:,} B)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
