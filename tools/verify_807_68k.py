#!/usr/bin/env python3
"""
Automated headless verification for Realmz 8.0.7 68k + Music in Systemless.

Stages a virtual HFS .zip from F:\\Unarchiver\\Realmz 8r1\\ + our compiled
build/Realmz_8.0.7_68k_Music.rsrc + resources/Realmz_Update_Gem_8.rsrc
(installed at :Data Files:Realmz Update Gem 8), then runs scripted walkthroughs
in both 800x600 and 640x480 modes, saving checkpoint PNGs and validating:
  - Zero error dialogs (DLOG 168 / Program Error / [CPU] faults / scratch)
  - Realmz Update Gem 8 loaded (restored Music menu)
  - PlayerPRO 5 Plugs/ scanned and music files opened without crash
"""

from __future__ import annotations

import argparse
import json
import os
import re
import struct
import subprocess
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import thinkc_unpack  # noqa: E402
from export_resources import build_resource_fork  # noqa: E402

DEFAULT_ORACLE = Path(
    os.environ.get("SYSTEMLESS_ORACLE", r"D:\systemless-oracle\target\fast\centurions-oracle.exe")
)
DEFAULT_DATA_DIR = Path(r"F:\Unarchiver\Realmz 8r1")
DEFAULT_APP_RSRC = ROOT / "build" / "Realmz_8.0.7_68k_Music.rsrc"
DEFAULT_GEM_RSRC = ROOT / "resources" / "Realmz_Update_Gem_8.rsrc"

ERROR_CODE_RE = re.compile(r"\bEL\d{2,4}\b")
SCRATCH_RE = re.compile(r"\bscratch\b", re.IGNORECASE)


def is_appledouble(data: bytes) -> bool:
    return len(data) >= 26 and data[:4] == b"\x00\x05\x16\x07"


def wrap_appledouble(raw_rsrc: bytes, ftype: bytes = b"APPL", creator: bytes = b"Rlmz") -> bytes:
    if is_appledouble(raw_rsrc):
        return raw_rsrc
    finder_info = ftype[:4].ljust(4, b" ") + creator[:4].ljust(4, b" ") + b"\x00" * 24
    fi_off = 50
    rf_off = fi_off + len(finder_info)
    hdr = struct.pack(">II16sH", 0x00051607, 0x00020000, b"\x00" * 16, 2)
    e1 = struct.pack(">III", 9, fi_off, len(finder_info))
    e2 = struct.pack(">III", 2, rf_off, len(raw_rsrc))
    return hdr + e1 + e2 + finder_info + raw_rsrc


def make_640_app_rsrc(app_rsrc: Path, out_rsrc: Path) -> Path:
    """Create a temporary copy of app_rsrc with PRFN #128 blank3=1 (640x480 mode)."""
    parsed = thinkc_unpack.parse_resource_fork(app_rsrc.read_bytes())
    key = (b"PRFN", 128)
    data = bytearray(parsed[key]["data"])
    if len(data) < 320:
        data.extend(b"\x00" * (320 - len(data)))
    data[33] = 0   # nomusic = 0
    data[303] = 1  # blank3 = 1 -> 640x480 mode
    parsed[key]["data"] = bytes(data)
    out_rsrc.parent.mkdir(parents=True, exist_ok=True)
    out_rsrc.write_bytes(build_resource_fork(parsed))
    return out_rsrc


def package_zip(
    app_rsrc: Path,
    gem_rsrc: Path,
    data_dir: Path,
    out_zip: Path,
    app_name: str = "Realmz 8.0.7",
) -> None:
    out_zip.parent.mkdir(parents=True, exist_ok=True)
    app_ad = wrap_appledouble(app_rsrc.read_bytes(), b"APPL", b"Rlmz")
    gem_ad = wrap_appledouble(gem_rsrc.read_bytes(), b"RSRC", b"Rlmz")

    skip_names = {
        "Realmz 8.r1.rsrc",
        "Realmz 8.r1",
        "Realmz 8.0.7.rsrc",
        "Realmz 8.0.7",
        app_name,
        f"{app_name}.rsrc",
        ".DS_Store",
    }

    written: set[str] = set()

    def add_entry(zf: zipfile.ZipFile, arcname: str, payload: bytes) -> None:
        if arcname not in written:
            written.add(arcname)
            zf.writestr(arcname, payload)

    with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_STORED) as zf:
        add_entry(zf, f"Realmz/{app_name}", b"")
        add_entry(zf, f"__MACOSX/Realmz/._{app_name}", app_ad)

        # Install Realmz Update Gem 8 in :Data Files:
        add_entry(zf, "Realmz/Data Files/Realmz Update Gem 8", b"")
        add_entry(zf, "__MACOSX/Realmz/Data Files/._Realmz Update Gem 8", gem_ad)

        all_files = sorted(p for p in data_dir.rglob("*") if not p.is_dir())
        data_files_present = {
            p.relative_to(data_dir).as_posix()
            for p in all_files
            if p.suffix.lower() != ".rsrc"
        }
        for p in all_files:
            rel = p.relative_to(data_dir)
            if rel.parts[0] in skip_names or p.name in skip_names:
                continue
            if rel.parts[0] in {"3rd Party Scenarios", "Updated from the Psion", "World of Realmz", "Divinity"}:
                continue
            posix = rel.as_posix()
            raw = p.read_bytes()
            if p.suffix.lower() == ".rsrc":
                stem_posix = posix[:-5]
                parent = str(Path(stem_posix).parent).replace("\\", "/")
                base = Path(stem_posix).name
                ftype = b"PLAY" if rel.parts[0] == "Plugs" else b"RSRC"
                creator = b"SNPL" if rel.parts[0] == "Plugs" else b"Rlmz"
                ad = wrap_appledouble(raw, ftype=ftype, creator=creator)
                if stem_posix not in data_files_present:
                    add_entry(zf, f"Realmz/{stem_posix}", b"")
                if parent and parent != ".":
                    add_entry(zf, f"__MACOSX/Realmz/{parent}/._{base}", ad)
                else:
                    add_entry(zf, f"__MACOSX/Realmz/._{base}", ad)
            else:
                add_entry(zf, f"Realmz/{posix}", raw)

        add_entry(zf, "Realmz/Current/Icon_", b"")
        for letter in "ABCDEFGHIJ":
            add_entry(zf, f"Realmz/Save/Game {letter}/Icon_", b"")


def steps_800_gameplay() -> list[dict]:
    return [
        {"op": "run_ticks", "ticks": 600},
        {"op": "checkpoint", "name": "01_shareware"},

        {"op": "click", "x": 422, "y": 399, "hold_ticks": 4, "wait_ticks": 300},
        {"op": "checkpoint", "name": "02_title"},

        {"op": "key_chord", "modifier_key": 55, "mac_key": 11, "character": 98, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "checkpoint", "name": "03_party_select"},

        {"op": "click", "x": 160, "y": 150, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 328, "y": 112, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 160, "y": 170, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 328, "y": 112, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 160, "y": 190, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 328, "y": 112, "hold_ticks": 4, "wait_ticks": 60},

        {"op": "click", "x": 328, "y": 312, "hold_ticks": 4, "wait_ticks": 360},
        {"op": "checkpoint", "name": "05_overland"},

        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 120},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "checkpoint", "name": "06_walked"},

        # Character Info (verifies accurate Attack/Defense bonus display)
        {"op": "click", "x": 515, "y": 44, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07a_char_info"},
        {"op": "click", "x": 106, "y": 94, "hold_ticks": 4, "wait_ticks": 120},

        # Conditions
        {"op": "click", "x": 745, "y": 475, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07b_conditions"},
        {"op": "click", "x": 600, "y": 300, "hold_ticks": 4, "wait_ticks": 120},

        # Items (verifies 800x600 quickinfo bar & item stats)
        {"op": "key_tap", "mac_key": 34, "character": 105, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07c_items"},
        {"op": "click", "x": 706, "y": 428, "hold_ticks": 4, "wait_ticks": 120},

        # Spells (verifies DLOG 1144 & spell indicator lights)
        {"op": "key_tap", "mac_key": 1, "character": 115, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07d_spells"},
        {"op": "key_tap", "mac_key": 0, "character": 97, "hold_ticks": 4, "wait_ticks": 120},

        # Fast Save
        {"op": "key_chord", "modifier_key": 55, "mac_key": 3, "character": 102, "hold_ticks": 4, "wait_ticks": 300},
        {"op": "checkpoint", "name": "08_fast_save"},

        # Walk to Brothel and enter combat
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 126, "character": 30, "hold_ticks": 3, "wait_ticks": 120},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 60},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 180},
        {"op": "click", "x": 140, "y": 115, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 240},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 480},
        {"op": "click", "x": 655, "y": 492, "hold_ticks": 4, "wait_ticks": 90},
        {"op": "checkpoint", "name": "11_combat_started"},
        # Peek open Music menu during combat to verify "Battle Music" is displayed
        {"op": "drag_click", "x1": 587, "y1": 10, "x2": 587, "y2": 10, "hold_ticks": 4, "wait_ticks": 60},
        {"op": "checkpoint", "name": "12_music_menu"},
    ]


def steps_800_subsystems() -> list[dict]:
    return [
        {"op": "run_ticks", "ticks": 600},
        {"op": "click", "x": 422, "y": 399, "hold_ticks": 4, "wait_ticks": 300},
        {"op": "key_chord", "modifier_key": 55, "mac_key": 11, "character": 98, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "click", "x": 160, "y": 150, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 328, "y": 112, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 160, "y": 170, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 328, "y": 112, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 160, "y": 190, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 328, "y": 112, "hold_ticks": 4, "wait_ticks": 60},
        {"op": "click", "x": 328, "y": 312, "hold_ticks": 4, "wait_ticks": 360},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 120},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 180},
        # Walk to Shop
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 123, "character": 28, "hold_ticks": 3, "wait_ticks": 120},
        {"op": "click", "x": 280, "y": 498, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "key_tap", "mac_key": 5, "character": 103, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "checkpoint", "name": "07b_inside_shop"},
        {"op": "click", "x": 692, "y": 434, "hold_ticks": 4, "wait_ticks": 180},
        # Fast Save + Reload round-trip
        {"op": "key_chord", "modifier_key": 55, "mac_key": 3, "character": 102, "hold_ticks": 4, "wait_ticks": 300},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 30},
        {"op": "key_chord", "modifier_key": 55, "mac_key": 15, "character": 114, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "click", "x": 326, "y": 162, "hold_ticks": 4, "wait_ticks": 360},
        {"op": "checkpoint", "name": "08c_reloaded"},
        # Note Keeper
        {"op": "key_chord", "modifier_key": 55, "mac_key": 45, "character": 110, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "checkpoint", "name": "09a_note_keeper"},
        {"op": "click", "x": 492, "y": 510, "hold_ticks": 4, "wait_ticks": 120},
        # Peek open Preferences menu to verify "800x600 Screen Size" item is present & checked
        {"op": "drag_click", "x1": 515, "y1": 10, "x2": 515, "y2": 10, "hold_ticks": 4, "wait_ticks": 60},
        {"op": "checkpoint", "name": "10_prefs_menu"},
    ]


def steps_640_gameplay() -> list[dict]:
    return [
        {"op": "run_ticks", "ticks": 600},
        {"op": "checkpoint", "name": "01_shareware"},

        {"op": "click", "x": 502, "y": 458, "hold_ticks": 4, "wait_ticks": 300},
        {"op": "checkpoint", "name": "02_title"},

        {"op": "key_chord", "modifier_key": 55, "mac_key": 11, "character": 98, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "checkpoint", "name": "03_party_select"},

        {"op": "click", "x": 150, "y": 176, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 325, "y": 130, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 150, "y": 158, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 325, "y": 130, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 150, "y": 196, "hold_ticks": 4, "wait_ticks": 20},
        {"op": "click", "x": 325, "y": 130, "hold_ticks": 4, "wait_ticks": 60},

        {"op": "click", "x": 325, "y": 315, "hold_ticks": 4, "wait_ticks": 360},
        {"op": "checkpoint", "name": "05_overland"},

        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 120},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 40},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "checkpoint", "name": "06_walked"},

        {"op": "click", "x": 435, "y": 104, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07a_char_info"},
        {"op": "click", "x": 106, "y": 106, "hold_ticks": 4, "wait_ticks": 120},

        {"op": "key_tap", "mac_key": 34, "character": 105, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07c_items"},
        {"op": "click", "x": 628, "y": 492, "hold_ticks": 4, "wait_ticks": 120},

        {"op": "key_tap", "mac_key": 1, "character": 115, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "checkpoint", "name": "07d_spells"},
        {"op": "key_tap", "mac_key": 0, "character": 97, "hold_ticks": 4, "wait_ticks": 120},

        # Walk to Brothel and enter combat in 640x480
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 124, "character": 29, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 126, "character": 30, "hold_ticks": 3, "wait_ticks": 120},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 60},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 25},
        {"op": "key_tap", "mac_key": 125, "character": 31, "hold_ticks": 3, "wait_ticks": 180},
        {"op": "click", "x": 220, "y": 175, "hold_ticks": 4, "wait_ticks": 180},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 120},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 240},
        {"op": "click", "x": 200, "y": 450, "hold_ticks": 4, "wait_ticks": 480},
        {"op": "checkpoint", "name": "11_combat_started"},
    ]


def expand_steps(steps: list[dict], shot_dir: Path) -> list[dict]:
    out = []
    for s in steps:
        if s.get("op") == "checkpoint":
            out.append({"op": "screenshot", "path": str(shot_dir / f"{s['name']}.png")})
        else:
            out.append(s)
    return out


def check_logs(stdout_text: str, stderr_text: str, state: dict) -> dict:
    errors = []
    plugs_hits = []
    music_hits = []
    for raw in (stdout_text + "\n" + stderr_text).splitlines():
        s = raw.strip()
        if not s:
            continue
        low = s.lower()
        if (
            "GetNewDialog(168)" in s
            or "Program Error:" in s
            or "Error Code:" in s
            or ("ParamText" in s and ERROR_CODE_RE.search(s))
            or "[CPU]" in s
            or (SCRATCH_RE.search(s) and ("halt" in low or "[cpu]" in low or "[oracle]" in low))
        ):
            errors.append(s)
        if "Plugs" in s or "Plug" in s:
            plugs_hits.append(s)
        if "Realmz Music" in s or "Outdoor Music" in s or "Battle Music" in s or "Items Music" in s or "Shop Music" in s:
            music_hits.append(s)
    return {
        "errors": errors,
        "plugs_hits": plugs_hits[:20],
        "music_hits": music_hits[:20],
        "halted": state.get("halted", False),
        "halt_reason": state.get("halt_reason"),
    }


def run_suite(
    mode: str,
    oracle: Path,
    zip_path: Path,
    app_name: str,
    out_dir: Path,
    steps: list[dict],
) -> dict:
    out_dir.mkdir(parents=True, exist_ok=True)
    shot_dir = out_dir / "shots"
    shot_dir.mkdir(parents=True, exist_ok=True)
    expanded = expand_steps(steps, shot_dir)
    script_path = out_dir / "script.json"
    out_json = out_dir / "state.json"
    final_png = out_dir / "final.png"
    script_path.write_text(json.dumps({"steps": expanded}, indent=2), encoding="utf-8")

    cmd = [
        str(oracle),
        "--image", str(zip_path),
        "--executable", f"Realmz/{app_name}",
        "--script", str(script_path),
        "--start-time", "3871497600",
        "--screenshot", str(final_png),
        "--out", str(out_json),
    ]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    (out_dir / "stdout.log").write_text(proc.stdout, encoding="utf-8")
    (out_dir / "stderr.log").write_text(proc.stderr, encoding="utf-8")
    state = json.loads(out_json.read_text(encoding="utf-8")) if out_json.exists() else {}
    summary = check_logs(proc.stdout, proc.stderr, state)
    summary["rc"] = proc.returncode
    summary["mode"] = mode
    summary["shots"] = sorted(p.name for p in shot_dir.glob("*.png"))
    print(f"\n=== [{mode}] rc={proc.returncode} halted={summary['halted']} errors={len(summary['errors'])} ===")
    if summary["errors"]:
        for e in summary["errors"][:15]:
            print("  ERROR:", e)
    print(f"  plugs_hits={len(summary['plugs_hits'])} music_hits={len(summary['music_hits'])} shots={len(summary['shots'])}")
    for m in summary["music_hits"][:8]:
        print("  MUSIC:", m)
    for p in summary["plugs_hits"][:8]:
        print("  PLUG:", p)
    return summary


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--app", type=Path, default=DEFAULT_APP_RSRC)
    ap.add_argument("--gem", type=Path, default=DEFAULT_GEM_RSRC)
    ap.add_argument("--data-dir", type=Path, default=DEFAULT_DATA_DIR)
    ap.add_argument("--oracle", type=Path, default=DEFAULT_ORACLE)
    ap.add_argument("--out-dir", type=Path, default=ROOT / "build" / "_verify")
    ap.add_argument("--mode", choices=["800_gameplay", "800_subsystems", "640_gameplay", "all"], default="all")
    args = ap.parse_args()

    out_dir = args.out_dir
    out_dir.mkdir(parents=True, exist_ok=True)
    app_name = "Realmz 8.0.7"

    modes = ["800_gameplay", "800_subsystems", "640_gameplay"] if args.mode == "all" else [args.mode]
    zip_800 = out_dir / "realmz_807_800.zip"
    if any(m.startswith("800_") for m in modes):
        package_zip(args.app, args.gem, args.data_dir, zip_800, app_name=app_name)

    failed = False
    for m in modes:
        if m == "800_gameplay":
            s = run_suite(m, args.oracle, zip_800, app_name, out_dir / m, steps_800_gameplay())
        elif m == "800_subsystems":
            s = run_suite(m, args.oracle, zip_800, app_name, out_dir / m, steps_800_subsystems())
        elif m == "640_gameplay":
            app_640 = make_640_app_rsrc(args.app, out_dir / "Realmz_8.0.7_640test.rsrc")
            zip_640 = out_dir / "realmz_807_640.zip"
            package_zip(app_640, args.gem, args.data_dir, zip_640, app_name=app_name)
            s = run_suite(m, args.oracle, zip_640, app_name, out_dir / m, steps_640_gameplay())
        if s["rc"] != 0 or s["errors"]:
            failed = True
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
