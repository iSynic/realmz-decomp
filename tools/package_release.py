#!/usr/bin/env python3
"""
Package complete, ready-to-play Classic Mac 68k Realmz releases from our rebuilt
68k binaries and the deduplicated in-repo runtime support pool (assets/).

Usage:
  python tools/package_release.py 6.1.2                  # materialize build/packages/Realmz 6.1.2/
  python tools/package_release.py 6.1.2 --zip            # also create build/releases/Realmz_6.1.2_rebuilt.zip
  python tools/package_release.py --all --zip            # package all 23 versions into zip bundles
  python tools/package_release.py --all --zip --publish  # also upload GitHub Releases to iSynic/realmz-decomp
"""

import argparse
import json
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
ASSETS_DIR = REPO_ROOT / "assets"
BLOBS_DIR = ASSETS_DIR / "blobs"
MANIFESTS_DIR = ASSETS_DIR / "manifests"
BUILD_DIR = REPO_ROOT / "build"

ALL_VERSIONS = [
    "1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4",
    "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4",
    "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2",
    "8.0.7-beta", "8r1",
]


def load_manifest(ver: str) -> dict:
    p = MANIFESTS_DIR / f"{ver}.json"
    if not p.exists():
        raise FileNotFoundError(f"Missing asset manifest: {p}. Run tools/build_assets_pool.py first.")
    return json.loads(p.read_text(encoding="utf-8"))


def package_readme(ver: str, app_name: str, file_count: int) -> str:
    return f"""Realmz {ver} — Complete Reconstructed Classic Mac 68k Release
=============================================================

This folder contains the reconstructed 68k Classic Mac binary (`{app_name}.rsrc`)
compiled from C89 source via THINK C 5.0.1, bundled with the matching runtime
support files ({file_count} files: Data Files, Character Files, starter scenario,
and music).

How to Run
----------
- **Systemless (Windows/Linux/macOS)**: Point Systemless at `{app_name}.rsrc`
  inside this folder (it reads `.rsrc` sidecar resource forks natively).
- **Classic Mac / Basilisk II / SheepShaver**: Import the folder preserving
  `.rsrc` resource forks (e.g. via MacBinary / AppleDouble conversion).

Source & Verification
---------------------
- Decompilation & build pipeline: https://github.com/iSynic/realmz-decomp
- Chronological source lineage:   https://github.com/iSynic/Realmz-Source-Reconstruction

License
-------
Non-commercial historical preservation under CC BY-NC-SA 4.0.
Original Realmz game, art, and scenarios (c) Tim Phillips / Fantasoft.
PlayerPRO audio engine (c) Antoine Rosset (LGPL).
"""


def materialize_package(ver: str, app_rsrc: Path, out_dir: Path | None = None) -> Path:
    """Materialize a complete, playable Realmz <ver> folder from assets/ + app_rsrc."""
    manifest = load_manifest(ver)
    app_name = manifest["app_name"]
    pkg_dir = out_dir or (BUILD_DIR / "packages" / f"Realmz {ver}")
    if pkg_dir.exists():
        shutil.rmtree(pkg_dir)
    pkg_dir.mkdir(parents=True, exist_ok=True)

    # Copy rebuilt 68k application binary
    shutil.copy2(app_rsrc, pkg_dir / f"{app_name}.rsrc")

    # Materialize empty directories (e.g. Save/)
    for d in manifest.get("empty_dirs", []):
        (pkg_dir / d).mkdir(parents=True, exist_ok=True)

    # Materialize all runtime support files from deduplicated blobs
    files = manifest["files"]
    for rel_posix, meta in files.items():
        h = meta["sha256"]
        blob = BLOBS_DIR / h[:2] / h
        if not blob.exists():
            raise FileNotFoundError(f"Missing asset blob {blob} for {ver}:{rel_posix}")
        dst = pkg_dir / rel_posix
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(blob, dst)

    (pkg_dir / "README.txt").write_text(
        package_readme(ver, app_name, len(files)), encoding="utf-8", newline="\n"
    )
    return pkg_dir


def build_zip(ver: str, pkg_dir: Path, zip_path: Path | None = None) -> Path:
    """Zip a materialized package directory into build/releases/Realmz_<ver>_rebuilt.zip."""
    out_zip = zip_path or (BUILD_DIR / "releases" / f"Realmz_{ver}_rebuilt.zip")
    out_zip.parent.mkdir(parents=True, exist_ok=True)
    root_name = f"Realmz {ver}"
    with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for p in sorted(pkg_dir.rglob("*")):
            rel = p.relative_to(pkg_dir).as_posix()
            arc = f"{root_name}/{rel}"
            if p.is_dir():
                if not any(p.iterdir()):
                    zf.writestr(arc + "/", b"")
            else:
                zf.write(p, arc)
    return out_zip


def publish_release(ver: str, zip_path: Path, repo: str = "iSynic/realmz-decomp") -> None:
    """Create or update a GitHub Release for version `ver` with the playable zip attached."""
    tag = f"v{ver}"
    title = f"Realmz {ver} (Reconstructed 68k Mac Release)"
    notes = (
        f"Complete, ready-to-play Classic Mac 68k release of **Realmz {ver}**, "
        f"compiled from our reconstructed C89 source via THINK C 5.0.1 and bundled with "
        f"its matching runtime support files (`Data Files/`, `Character Files/`, starter scenario, "
        f"`Save/`, and music).\n\n"
        f"- **Binary-truth verified** against the original Fantasoft `{ver}` 68k binary.\n"
        f"- **Non-commercial license**: CC BY-NC-SA 4.0 (original Realmz © Tim Phillips / Fantasoft)."
    )
    check = subprocess.run(
        ["gh", "release", "view", tag, "--repo", repo],
        capture_output=True, text=True,
    )
    if check.returncode == 0:
        subprocess.run(
            ["gh", "release", "upload", tag, str(zip_path), "--clobber", "--repo", repo],
            check=True,
        )
    else:
        subprocess.run(
            [
                "gh", "release", "create", tag, str(zip_path),
                "--repo", repo,
                "--title", title,
                "--notes", notes,
            ],
            check=True,
        )


def main() -> int:
    ap = argparse.ArgumentParser(description="Package complete playable Realmz 68k releases.")
    ap.add_argument("versions", nargs="*", help="Version(s) to package (e.g. 6.1.2 8r1)")
    ap.add_argument("--all", action="store_true", help="Package all 23 versions")
    ap.add_argument("--rebuild", action="store_true", help="Force recompile 68k binary before packaging")
    ap.add_argument("--zip", action="store_true", help="Create build/releases/Realmz_<ver>_rebuilt.zip")
    ap.add_argument("--publish", action="store_true", help="Upload zip bundle(s) to GitHub Releases")
    ap.add_argument("--repo", default="iSynic/realmz-decomp", help="GitHub repo for --publish")
    args = ap.parse_args()

    targets = ALL_VERSIONS if args.all else args.versions
    if not targets:
        ap.error("Specify one or more versions or --all")

    for ver in targets:
        app_rsrc = BUILD_DIR / f"Realmz_{ver}_rebuilt.rsrc"
        if args.rebuild or not app_rsrc.exists():
            print(f"[{ver}] Building 68k binary via build_unified_app.py ...")
            subprocess.run(
                [sys.executable, str(REPO_ROOT / "tools" / "build_unified_app.py"), ver],
                check=True,
            )
        pkg_dir = materialize_package(ver, app_rsrc)
        msg = f"[{ver}] Packaged -> {pkg_dir}"
        if args.zip or args.publish:
            zp = build_zip(ver, pkg_dir)
            msg += f" | zip -> {zp} ({zp.stat().st_size / 1048576.0:.2f} MB)"
            print(msg)
            if args.publish:
                publish_release(ver, zp, repo=args.repo)
                print(f"[{ver}] Published GitHub Release v{ver} on {args.repo}")
        else:
            print(msg)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
