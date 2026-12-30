#!/usr/bin/env python3
"""
Differential Systemless oracle runner for Realmz (1.2.2, 2.0.4, 3.3).

Runs an identical deterministic input script against both the original Classic Mac
Realmz binary and our rebuilt THINK C 5.0.1 binary via centurions-oracle.exe, then
compares:
  1. Halt / ExitToShell / Program Error dialog (DLOG 168) status
  2. Normalized trap & file-I/O traces (PBOpen, GetNewDialog, ParamText, GetPicture, etc.)
  3. Per-checkpoint screenshots (exact pixel diff %, diff bbox, and visual diff PNG)
  4. Sound counts, RNG draws, and instruction counts

Never modifies any file under Ref/ or F:\\Unarchiver\\.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import difflib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageChops

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from boot_realmz import DEFAULT_ORACLE, package_realmz_zip, wrap_appledouble  # noqa: E402

VERSION_DEFAULTS = {
    "1.2.2": {
        "orig_rsrc": Path(r"Ref\Realmz 1.2.2\Realmz 1.2.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_1.2.2_rebuilt.rsrc"),
        "data_dir": Path(r"Ref\Realmz 1.2.2"),
        "app_name": "Realmz 1.2.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_122_boot.json"),
    },
    "2.0.4": {
        "orig_zip": Path(r"build\_boot_test_204_orig\realmz_boot.zip"),
        "rebuilt_rsrc": Path(r"build\Realmz_2.0.4_rebuilt.rsrc"),
        "app_name": "Realmz 2.0.4",
        "scenario": Path(r"tools\oracle_scenarios\realmz_204_boot.json"),
    },
    "3.3": {
        "orig_rsrc": Path(r"F:\Unarchiver\Realmz 3.3\Realmz 3.3.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_3.3_rebuilt.rsrc"),
        "data_dir": Path(r"F:\Unarchiver\Realmz 3.3"),
        "app_name": "Realmz 3.3",
        "scenario": Path(r"tools\oracle_scenarios\realmz_33_bywater.json"),
    },
    "4.1.2": {
        "orig_rsrc": Path(r"F:\Unarchiver\Realmz 4.1.2\Realmz 4.1.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_4.1.2_rebuilt.rsrc"),
        "data_dir": Path(r"F:\Unarchiver\Realmz 4.1.2"),
        "app_name": "Realmz 4.1.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_412_boot.json"),
    },
    "5.1.5": {
        "orig_rsrc": Path(r"build\realmz_515_stage\Realmz 5.1.5ƒ\Realmz 5.1.5.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_5.1.5_rebuilt.rsrc"),
        "data_dir": Path(r"build\realmz_515_stage\Realmz 5.1.5ƒ"),
        "app_name": "Realmz 5.1.5",
        "scenario": Path(r"tools\oracle_scenarios\realmz_515_boot.json"),
    },
    "6.1.2": {
        "orig_rsrc": Path(r"build\realmz_612_stage\Realmz 6.1.2\Realmz 6.1.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_6.1.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\realmz_612_stage\Realmz 6.1.2"),
        "app_name": "Realmz 6.1.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_612_boot.json"),
    },
}

TRAP_KEEP_RE = re.compile(
    r"^(\[TRAP\] (?:PBOpen|GetNewDialog|DisposDialog|ParamText|GetPicture|FSpOpenDF|PBDelete)|"
    r"\[WINDOW\] GetNewCWindow|"
    r"\[ALIAS\] FindFolder|"
    r"\[FSSPEC\] FSMakeFSSpec|"
    r"\[CPU\]|\[RUN_STEPS\]|\[ORACLE\])"
)
HEX_PTR_RE = re.compile(r"\$[0-9A-Fa-f]{6,8}")
REFNUM_RE = re.compile(r"refnum=\d+")


def normalize_trace(stderr_text: str) -> list[str]:
    lines: list[str] = []
    for raw in stderr_text.splitlines():
        s = raw.strip()
        if not TRAP_KEEP_RE.match(s):
            continue
        if s.startswith("[ORACLE]"):
            continue
        s = HEX_PTR_RE.sub("$PTR", s)
        s = REFNUM_RE.sub("refnum=N", s)
        # Skip noisy individual DLOG item lines (keep GetNewDialog header + ParamText)
        if s.startswith("[TRAP]   item "):
            continue
        lines.append(s)
    return lines


def expand_scenario(scenario_steps: list[dict], shot_dir: Path) -> tuple[list[dict], list[str]]:
    expanded: list[dict] = []
    checkpoints: list[str] = []
    for step in scenario_steps:
        if step.get("op") == "checkpoint":
            name = step["name"]
            checkpoints.append(name)
            expanded.append({"op": "screenshot", "path": str(shot_dir / f"{name}.png")})
        else:
            expanded.append(step)
    return expanded, checkpoints


def ensure_zip(rsrc_path: Path, data_dir: Path, zip_path: Path, app_name: str, force: bool) -> None:
    if not force and zip_path.exists() and zip_path.stat().st_mtime >= rsrc_path.stat().st_mtime:
        return
    package_realmz_zip(rsrc_path, data_dir, zip_path, app_name=app_name)


def run_side(
    label: str,
    oracle_exe: Path,
    zip_path: Path,
    app_name: str,
    steps: list[dict],
    out_dir: Path,
    start_time: int,
) -> dict:
    out_dir.mkdir(parents=True, exist_ok=True)
    script_path = out_dir / "script.json"
    out_json = out_dir / "state.json"
    final_png = out_dir / "final.png"
    script_path.write_text(json.dumps({"steps": steps}, indent=2), encoding="utf-8")

    cmd = [
        str(oracle_exe),
        "--image",
        str(zip_path),
        "--executable",
        f"Realmz/{app_name}",
        "--script",
        str(script_path),
        "--start-time",
        str(start_time),
        "--screenshot",
        str(final_png),
        "--out",
        str(out_json),
    ]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    (out_dir / "stderr.log").write_text(proc.stderr, encoding="utf-8")
    (out_dir / "stdout.log").write_text(proc.stdout, encoding="utf-8")

    state = {}
    if out_json.exists():
        state = json.loads(out_json.read_text(encoding="utf-8"))

    oracle_line = ""
    for line in proc.stderr.splitlines():
        if line.startswith("[ORACLE]"):
            oracle_line = line

    sounds_m = re.search(r"sounds=(\d+)", oracle_line)
    rng_m = re.search(r"rng_draws=(\d+)", oracle_line)
    error_dialogs = [
        l.strip()
        for l in proc.stderr.splitlines()
        if "GetNewDialog(168)" in l or "Error Code:" in l or "[CPU]" in l
    ]

    return {
        "label": label,
        "rc": proc.returncode,
        "halted": state.get("halted", False),
        "pc": state.get("pc"),
        "a5": state.get("a5"),
        "total_instructions": state.get("total_instructions", 0),
        "sounds": int(sounds_m.group(1)) if sounds_m else 0,
        "rng_draws": int(rng_m.group(1)) if rng_m else 0,
        "error_dialogs": error_dialogs,
        "trace": normalize_trace(proc.stderr),
        "oracle_line": oracle_line,
    }


def diff_screenshots(orig_png: Path, reb_png: Path, diff_out: Path) -> dict:
    if not orig_png.exists() or not reb_png.exists():
        return {"missing": True, "orig_exists": orig_png.exists(), "reb_exists": reb_png.exists()}

    im1 = Image.open(orig_png).convert("RGB")
    im2 = Image.open(reb_png).convert("RGB")
    if im1.size != im2.size:
        return {"size_mismatch": True, "orig_size": im1.size, "reb_size": im2.size}

    diff = ImageChops.difference(im1, im2)
    bbox = diff.getbbox()
    w, h = im1.size
    total_px = w * h
    if bbox is None:
        return {"diff_pixels": 0, "diff_pct": 0.0, "bbox": None, "diff_png": None}

    # Count non-zero pixels via grayscale mask
    mask = diff.convert("L").point(lambda p: 255 if p > 0 else 0)
    hist = mask.histogram()
    diff_px = hist[255]
    diff_pct = (diff_px * 100.0) / total_px

    # Build side-by-side comparison: [Original | Rebuilt | Diff Highlight]
    highlight = im2.copy()
    red_overlay = Image.new("RGB", (w, h), (255, 40, 40))
    highlight.paste(red_overlay, (0, 0), mask)
    panel = Image.new("RGB", (w * 3, h))
    panel.paste(im1, (0, 0))
    panel.paste(im2, (w, 0))
    panel.paste(highlight, (w * 2, 0))
    diff_out.parent.mkdir(parents=True, exist_ok=True)
    panel.save(diff_out)

    return {
        "diff_pixels": diff_px,
        "diff_pct": round(diff_pct, 3),
        "bbox": bbox,
        "diff_png": str(diff_out),
    }


def swap_rsrc_in_zip(base_zip: Path, rsrc_path: Path, out_zip: Path, app_name: str, force: bool) -> None:
    if not force and out_zip.exists() and out_zip.stat().st_mtime >= rsrc_path.stat().st_mtime:
        return
    out_zip.parent.mkdir(parents=True, exist_ok=True)
    app_ad = wrap_appledouble(rsrc_path.read_bytes())
    target_entry = f"__MACOSX/Realmz/._{app_name}"
    import zipfile
    with zipfile.ZipFile(base_zip, "r") as zin, zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_STORED) as zout:
        for item in zin.infolist():
            if item.filename == target_entry:
                zout.writestr(target_entry, app_ad)
            else:
                zout.writestr(item, zin.read(item.filename))


def main() -> int:
    ap = argparse.ArgumentParser(description="Differential Systemless oracle for Realmz")
    ap.add_argument("version", choices=sorted(VERSION_DEFAULTS.keys()), help="Realmz version")
    ap.add_argument("--scenario", type=Path, default=None, help="Scenario JSON path")
    ap.add_argument("--orig-rsrc", type=Path, default=None, help="Override original .rsrc")
    ap.add_argument("--rebuilt-rsrc", type=Path, default=None, help="Override rebuilt .rsrc")
    ap.add_argument("--data-dir", type=Path, default=None, help="Override data directory")
    ap.add_argument("--work-dir", type=Path, default=None, help="Output work directory")
    ap.add_argument("--oracle", type=Path, default=DEFAULT_ORACLE, help="centurions-oracle.exe path")
    ap.add_argument("--start-time", type=int, default=3871497600, help="Deterministic Mac-epoch time")
    ap.add_argument("--repackage", action="store_true", help="Force repackaging boot ZIPs")
    args = ap.parse_args()

    cfg = VERSION_DEFAULTS[args.version]
    rebuilt_rsrc = args.rebuilt_rsrc or (REPO_ROOT / cfg["rebuilt_rsrc"])
    scenario_path = args.scenario or (REPO_ROOT / cfg["scenario"])
    work_dir = args.work_dir or (REPO_ROOT / "build" / f"_oracle_diff_{args.version}")
    app_name = cfg["app_name"]

    orig_dir = work_dir / "orig"
    reb_dir = work_dir / "rebuilt"
    diff_dir = work_dir / "diffs"

    if "orig_zip" in cfg and not args.orig_rsrc:
        orig_zip = REPO_ROOT / cfg["orig_zip"]
        for p, desc in [(orig_zip, "original .zip"), (rebuilt_rsrc, "rebuilt .rsrc"), (scenario_path, "scenario JSON")]:
            if not p.exists():
                print(f"ERROR: missing {desc}: {p}", file=sys.stderr)
                return 2
        reb_zip = work_dir / "rebuilt.zip"
        swap_rsrc_in_zip(orig_zip, rebuilt_rsrc, reb_zip, app_name, args.repackage)
    else:
        orig_rsrc = args.orig_rsrc or (REPO_ROOT / cfg["orig_rsrc"] if not cfg["orig_rsrc"].is_absolute() else cfg["orig_rsrc"])
        data_dir = args.data_dir or (REPO_ROOT / cfg["data_dir"] if not cfg["data_dir"].is_absolute() else cfg["data_dir"])
        for p, desc in [(orig_rsrc, "original .rsrc"), (rebuilt_rsrc, "rebuilt .rsrc"), (scenario_path, "scenario JSON")]:
            if not p.exists():
                print(f"ERROR: missing {desc}: {p}", file=sys.stderr)
                return 2
        orig_zip = work_dir / "orig.zip"
        reb_zip = work_dir / "rebuilt.zip"
        ensure_zip(orig_rsrc, data_dir, orig_zip, app_name, args.repackage)
        ensure_zip(rebuilt_rsrc, data_dir, reb_zip, app_name, args.repackage)

    scenario = json.loads(scenario_path.read_text(encoding="utf-8"))
    raw_steps = scenario["steps"]

    orig_steps, checkpoints = expand_scenario(raw_steps, orig_dir)
    reb_steps, _ = expand_scenario(raw_steps, reb_dir)

    print(f"=== Oracle Diff: Realmz {args.version} ({scenario_path.name}, {len(checkpoints)} checkpoints) ===")
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        f_orig = pool.submit(run_side, "orig", args.oracle, orig_zip, app_name, orig_steps, orig_dir, args.start_time)
        f_reb = pool.submit(run_side, "rebuilt", args.oracle, reb_zip, app_name, reb_steps, reb_dir, args.start_time)
        r_orig = f_orig.result()
        r_reb = f_reb.result()

    print(
        f"  ORIG   : rc={r_orig['rc']} halted={r_orig['halted']} sounds={r_orig['sounds']} "
        f"rng={r_orig['rng_draws']} insns={r_orig['total_instructions']:,} errs={len(r_orig['error_dialogs'])}"
    )
    print(
        f"  REBUILT: rc={r_reb['rc']} halted={r_reb['halted']} sounds={r_reb['sounds']} "
        f"rng={r_reb['rng_draws']} insns={r_reb['total_instructions']:,} errs={len(r_reb['error_dialogs'])}"
    )

    if r_reb["error_dialogs"]:
        print("\n[!] REBUILT ERRORS / CRASHES:")
        for e in r_reb["error_dialogs"][:10]:
            print(f"    {e}")

    print("\n--- Checkpoint Screenshots ---")
    shot_reports = {}
    for name in checkpoints + ["final"]:
        p1 = orig_dir / f"{name}.png"
        p2 = reb_dir / f"{name}.png"
        rep = diff_screenshots(p1, p2, diff_dir / f"diff_{name}.png")
        shot_reports[name] = rep
        if rep.get("missing"):
            print(f"  {name:24s}: MISSING (orig={rep['orig_exists']} reb={rep['reb_exists']})")
        elif rep["diff_pixels"] == 0:
            print(f"  {name:24s}: EXACT PIXEL MATCH (0.000%)")
        else:
            print(
                f"  {name:24s}: DIFF {rep['diff_pct']:6.3f}% ({rep['diff_pixels']:,} px) "
                f"bbox={rep['bbox']} -> {rep['diff_png']}"
            )

    print("\n--- Trap / I/O Trace Diff ---")
    t1, t2 = r_orig["trace"], r_reb["trace"]
    if t1 == t2:
        print(f"  EXACT TRACE MATCH ({len(t1)} trap events)")
    else:
        sm = difflib.SequenceMatcher(None, t1, t2)
        shown = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            print(f"  [{tag.upper()}] orig[{i1}:{i2}] vs rebuilt[{j1}:{j2}]:")
            for l in t1[i1:min(i2, i1 + 6)]:
                print(f"    - ORIG: {l}")
            for l in t2[j1:min(j2, j1 + 6)]:
                print(f"    + REB : {l}")
            shown += 1
            if shown >= 12:
                print("  ... (more trace diffs truncated; see orig/stderr.log & rebuilt/stderr.log)")
                break

    summary = {
        "version": args.version,
        "scenario": str(scenario_path),
        "orig": {k: v for k, v in r_orig.items() if k != "trace"},
        "rebuilt": {k: v for k, v in r_reb.items() if k != "trace"},
        "checkpoints": shot_reports,
        "trace_match": t1 == t2,
    }
    (work_dir / "report.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(f"\nFull report written to: {work_dir / 'report.json'}")

    if r_reb["halted"] and not r_orig["halted"]:
        return 1
    if r_reb["error_dialogs"] and not r_orig["error_dialogs"]:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
