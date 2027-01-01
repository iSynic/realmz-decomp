#!/usr/bin/env python3
"""
Build the deduplicated in-repo runtime support asset pool (assets/blobs + assets/manifests)
from the local unarchived Realmz release directories referenced by tools/oracle_diff.py.

Includes per-version core runtime files required to play each version:
  - Data Files/ (including The Family Jewels, Data *, Plugs/, etc.)
  - Character Files/
  - Current/ (1.2.2 - 1.5.4)
  - Save/ (empty dir or starter saves)
  - Plugs/ (if top-level)
  - The Family Jewels (if top-level)
  - Scenarios/City of Bywater (and Tutorial / New Scenario starter scenarios)
  - Realmz Music/

Excludes:
  - Original Realmz app binaries (replaced by our rebuilt 68k binary at package time)
  - Divinity DEMO / Character Editor DEMO / non-starter commercial scenarios
  - OS junk (.DS_Store, Thumbs.db, Icon_.rsrc)
"""

import hashlib
import json
import os
import struct
import sys
import zipfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
import oracle_diff

ASSETS_DIR = REPO_ROOT / "assets"
BLOBS_DIR = ASSETS_DIR / "blobs"
MANIFESTS_DIR = ASSETS_DIR / "manifests"

CORE_DIRS = {"data files", "character files", "current", "save", "plugs", "realmz music", "music"}
JUNK_NAMES = {".ds_store", "thumbs.db", "icon_.rsrc", "icon_", "icon\r"}


def extract_appledouble_rsrc(ad_bytes: bytes) -> bytes | None:
    """Extract entry ID 2 (resource fork) from an AppleDouble '._*' blob."""
    if len(ad_bytes) < 26:
        return None
    magic, _ver = struct.unpack(">II", ad_bytes[:8])
    if magic != 0x00051607:
        return None
    num_entries = struct.unpack(">H", ad_bytes[24:26])[0]
    for i in range(num_entries):
        off = 26 + i * 12
        if off + 12 > len(ad_bytes):
            break
        eid, eoff, elen = struct.unpack(">III", ad_bytes[off : off + 12])
        if eid == 2 and elen > 0 and eoff + elen <= len(ad_bytes):
            return ad_bytes[eoff : eoff + elen]
    return None


def is_runtime_asset(rel_posix: str) -> bool:
    parts = [p for p in rel_posix.split("/") if p]
    if not parts:
        return False
    fname = parts[-1].lower()
    if fname in JUNK_NAMES or fname.startswith("._"):
        return False
    top = parts[0].lower()
    # Skip original Realmz application binaries at top level
    if len(parts) == 1:
        if "family jewels" in top:
            return True
        if top == "prefs" or top.startswith("realmz prefs"):
            return True
        return False
    if top in CORE_DIRS:
        return True
    if top == "scenarios":
        if len(parts) >= 2:
            scen = parts[1].lower()
            if any(k in scen for k in ("bywater", "city of", "tutorial", "new scenario")):
                return True
        return False
    return False


def store_blob(data: bytes) -> str:
    h = hashlib.sha256(data).hexdigest()
    dst = BLOBS_DIR / h[:2] / h
    if not dst.exists():
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(data)
    return h


def main() -> None:
    BLOBS_DIR.mkdir(parents=True, exist_ok=True)
    MANIFESTS_DIR.mkdir(parents=True, exist_ok=True)

    unique_blobs = {}
    summary = []

    for ver, cfg in oracle_diff.VERSION_DEFAULTS.items():
        dd = cfg.get("data_dir")
        orig = cfg.get("orig_rsrc")
        app_name = cfg.get("app_name", f"Realmz {ver}")
        files_map = {}
        empty_dirs = {"Save"}

        if dd and dd.exists():
            for dp, dn, fn in os.walk(dd):
                for f in sorted(fn):
                    fp = Path(dp) / f
                    if orig and os.path.normcase(str(fp)) == os.path.normcase(str(orig)):
                        continue
                    rel = fp.relative_to(dd).as_posix()
                    if not is_runtime_asset(rel):
                        continue
                    data = fp.read_bytes()
                    h = store_blob(data)
                    files_map[rel] = {"sha256": h, "size": len(data)}
                    unique_blobs[h] = len(data)
        else:
            oz = cfg.get("orig_zip")
            if not oz or not oz.exists():
                raise SystemExit(f"No data_dir or orig_zip for {ver}")
            with zipfile.ZipFile(oz) as zf:
                # Detect common leading folder inside zip (ignoring __MACOSX/)
                names = [n for n in zf.namelist() if not n.endswith("/") and not n.startswith("__MACOSX/")]
                prefix = ""
                if names and all("/" in n for n in names):
                    firsts = {n.split("/", 1)[0] for n in names}
                    if len(firsts) == 1:
                        prefix = next(iter(firsts)) + "/"
                for info in sorted(zf.infolist(), key=lambda x: x.filename):
                    if info.is_dir():
                        continue
                    fname = info.filename
                    if fname.startswith("__MACOSX/"):
                        rel = fname[len("__MACOSX/"):]
                        if prefix and rel.startswith(prefix):
                            rel = rel[len(prefix):]
                        parts = rel.rsplit("/", 1)
                        if len(parts) == 2 and parts[1].startswith("._"):
                            target_rel = parts[0] + "/" + parts[1][2:] + ".rsrc"
                        elif len(parts) == 1 and parts[0].startswith("._"):
                            target_rel = parts[0][2:] + ".rsrc"
                        else:
                            continue
                        if not is_runtime_asset(target_rel):
                            continue
                        rsrc = extract_appledouble_rsrc(zf.read(fname))
                        if rsrc:
                            h = store_blob(rsrc)
                            files_map[target_rel] = {"sha256": h, "size": len(rsrc)}
                            unique_blobs[h] = len(rsrc)
                        continue
                    rel = fname
                    if prefix and rel.startswith(prefix):
                        rel = rel[len(prefix):]
                    if not is_runtime_asset(rel):
                        continue
                    data = zf.read(fname)
                    h = store_blob(data)
                    files_map[rel] = {"sha256": h, "size": len(data)}
                    unique_blobs[h] = len(data)

        manifest = {
            "version": ver,
            "app_name": app_name,
            "empty_dirs": sorted(empty_dirs),
            "files": dict(sorted(files_map.items())),
        }
        (MANIFESTS_DIR / f"{ver}.json").write_text(
            json.dumps(manifest, indent=2) + "\n", encoding="utf-8", newline="\n"
        )
        ver_bytes = sum(v["size"] for v in files_map.values())
        summary.append((ver, len(files_map), ver_bytes))
        print(f"  {ver:10s}: {len(files_map):3d} files ({ver_bytes / 1048576.0:5.2f} MB)")

    total_dedup = sum(unique_blobs.values())
    print(f"\nDone: {len(summary)} manifests, {len(unique_blobs)} unique blobs, {total_dedup / 1048576.0:.2f} MB deduplicated.")


if __name__ == "__main__":
    main()
