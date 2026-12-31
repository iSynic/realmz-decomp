#!/usr/bin/env python3
"""
Boot-test a Classic Mac Realmz executable (.rsrc) inside Systemless oracle.

Packages the target Realmz application resource fork alongside a runtime data
directory (e.g. Ref/Realmz 1.2.2/) into a clean .zip archive with AppleDouble
resource forks (__MACOSX/._*), launches it headlessly in Systemless, and
captures a PNG screenshot.

Never modifies any file under Ref/.
"""

from __future__ import annotations

import argparse
import os
import struct
import subprocess
import sys
import zipfile
from pathlib import Path

DEFAULT_ORACLE = Path(
    os.environ.get("SYSTEMLESS_ORACLE", r"D:\systemless-oracle\target\fast\centurions-oracle.exe")
)


def is_appledouble(data: bytes) -> bool:
    return len(data) >= 26 and data[:4] == b"\x00\x05\x16\x07"


def wrap_appledouble(raw_rsrc: bytes, ftype: bytes = b"APPL", creator: bytes = b"Rlmz") -> bytes:
    """Wrap a raw Classic Mac resource fork in an AppleDouble header (FinderInfo + ResourceFork)."""
    if is_appledouble(raw_rsrc):
        return raw_rsrc
    finder_info = ftype[:4].ljust(4, b" ") + creator[:4].ljust(4, b" ") + b"\x00" * 24
    # Header: magic(4) + version(4) + filler(16) + count(2) = 26 bytes
    # 2 entries * 12 bytes = 24 bytes -> data starts at offset 50
    fi_off = 50
    rf_off = fi_off + len(finder_info)
    hdr = struct.pack(">II16sH", 0x00051607, 0x00020000, b"\x00" * 16, 2)
    e1 = struct.pack(">III", 9, fi_off, len(finder_info))
    e2 = struct.pack(">III", 2, rf_off, len(raw_rsrc))
    return hdr + e1 + e2 + finder_info + raw_rsrc


def package_realmz_zip(
    app_rsrc: Path,
    data_dir: Path,
    out_zip: Path,
    app_name: str = "Realmz 1.2.2",
) -> None:
    out_zip.parent.mkdir(parents=True, exist_ok=True)
    app_ad = wrap_appledouble(app_rsrc.read_bytes())

    skip_names = {
        "Realmz 1.2.2.rsrc",
        "Realmz 1.2.2",
        "Realmz 2.0.4.rsrc",
        "Realmz 2.0.4",
        "Realmz 3.3.rsrc",
        "Realmz 3.3",
        "Realmz 4.1.2.rsrc",
        "Realmz 4.1.2",
        "Realmz 5.1.5.rsrc",
        "Realmz 5.1.5",
        "Realmz 6.1.2.rsrc",
        "Realmz 6.1.2",
        app_name,
        f"{app_name}.rsrc",
        ".DS_Store",
    }

    with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_STORED) as zf:
        # Add the application (empty data fork + AppleDouble resource fork)
        zf.writestr(f"Realmz/{app_name}", b"")
        zf.writestr(f"__MACOSX/Realmz/._{app_name}", app_ad)

        # Add runtime data files from data_dir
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
            posix = rel.as_posix()
            raw = p.read_bytes()
            if p.suffix.lower() == ".rsrc":
                stem_posix = posix[:-5]
                parent = str(Path(stem_posix).parent).replace("\\", "/")
                base = Path(stem_posix).name
                ad = wrap_appledouble(raw, ftype=b"RSRC", creator=b"Rlmz")
                if stem_posix not in data_files_present:
                    zf.writestr(f"Realmz/{stem_posix}", b"")
                if parent and parent != ".":
                    zf.writestr(f"__MACOSX/Realmz/{parent}/._{base}", ad)
                else:
                    zf.writestr(f"__MACOSX/Realmz/._{base}", ad)
            else:
                zf.writestr(f"Realmz/{posix}", raw)


def main() -> int:
    ap = argparse.ArgumentParser(description="Boot-test a Realmz .rsrc inside Systemless oracle")
    ap.add_argument("app_rsrc", type=Path, help="Path to Realmz .rsrc (raw or AppleDouble)")
    ap.add_argument(
        "--data-dir",
        type=Path,
        default=Path("Ref/Realmz 1.2.2"),
        help="Runtime data directory (Data Files/, Scenarios/, etc.)",
    )
    ap.add_argument("--work-dir", type=Path, default=Path("build/_boot_test"), help="Working directory")
    ap.add_argument("--ticks", type=int, default=240, help="Ticks to simulate")
    ap.add_argument("--screenshot", type=Path, default=None, help="Output PNG path")
    ap.add_argument("--oracle", type=Path, default=DEFAULT_ORACLE, help="Path to centurions-oracle.exe")
    ap.add_argument("--app-name", default="Realmz 1.2.2", help="App filename inside virtual volume")
    args = ap.parse_args()

    work_zip = args.work_dir / "realmz_boot.zip"
    png_path = args.screenshot or (args.work_dir / "boot.png")
    png_path.parent.mkdir(parents=True, exist_ok=True)

    package_realmz_zip(args.app_rsrc, args.data_dir, work_zip, app_name=args.app_name)
    cmd = [
        str(args.oracle),
        "--image",
        str(work_zip),
        "--executable",
        f"Realmz/{args.app_name}",
        "--ticks",
        str(args.ticks),
        "--screenshot",
        str(png_path),
    ]
    print(f"Launching: {' '.join(cmd)}")
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.stdout:
        print(proc.stdout)
    if proc.stderr:
        print(proc.stderr, file=sys.stderr)
    print(f"Exit code: {proc.returncode}, Screenshot: {png_path} (exists={png_path.exists()})")
    return proc.returncode


if __name__ == "__main__":
    raise SystemExit(main())
