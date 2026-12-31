#!/usr/bin/env python3
"""
Differential Systemless oracle runner for Realmz (1.2.2, 2.0.4, 3.3, 4.1.2, 5.1.5, 6.1.2).

Runs an identical deterministic input script against both the original Classic Mac
Realmz binary and our rebuilt THINK C 5.0.1 binary via centurions-oracle.exe, then
compares:
  1. Hard error-dialog gate: Program Error / Error Code (e.g. EL112, EL101), DLOG 168,
     [CPU] exceptions, and scratch halts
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
    "1.5.4": {
        "orig_rsrc": Path(r"F:\Unarchiver\Realmz 1.5.4\Realmz 1.5.4.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_1.5.4_rebuilt.rsrc"),
        "data_dir": Path(r"F:\Unarchiver\Realmz 1.5.4"),
        "app_name": "Realmz 1.5.4",
        "scenario": Path(r"tools\oracle_scenarios\realmz_154_boot.json"),
    },
    "1.6.2": {
        "orig_rsrc": Path(r"build\realmz_162_stage\Realmz 1.6.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_1.6.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\realmz_162_stage"),
        "app_name": "Realmz 1.6.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_162_boot.json"),
    },
    "2.0.4": {
        "orig_zip": Path(r"build\_boot_test_204_orig\realmz_boot.zip"),
        "rebuilt_rsrc": Path(r"build\Realmz_2.0.4_rebuilt.rsrc"),
        "app_name": "Realmz 2.0.4",
        "scenario": Path(r"tools\oracle_scenarios\realmz_204_boot.json"),
    },
    "2.2": {
        "orig_rsrc": Path(r"build\realmz_22_stage\Realmz 2.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_2.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\realmz_22_stage"),
        "app_name": "Realmz 2.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_22_boot.json"),
    },
    "2.2.2": {
        "orig_rsrc": Path(r"build\realmz_222_stage\Realmz 2.2.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_2.2.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\realmz_222_stage"),
        "app_name": "Realmz 2.2.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_222_boot.json"),
    },
    "2.4": {
        "orig_rsrc": Path(r"build\realmz_24_stage\Realmz 2.4\Realmz 2.4\Realmz 2.4.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_2.4_rebuilt.rsrc"),
        "data_dir": Path(r"build\realmz_24_stage\Realmz 2.4\Realmz 2.4"),
        "app_name": "Realmz 2.4",
        "scenario": Path(r"tools\oracle_scenarios\realmz_24_boot.json"),
    },
    "2.5": {
        "orig_rsrc": Path(r"F:\Unarchiver\Realmz™ 2.5 ƒ\Realmz 2.5.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_2.5_rebuilt.rsrc"),
        "data_dir": Path(r"F:\Unarchiver\Realmz™ 2.5 ƒ"),
        "app_name": "Realmz 2.5",
        "scenario": Path(r"tools\oracle_scenarios\realmz_25_boot.json"),
    },
    "3.0": {
        "orig_rsrc": Path(r"build\extracted_30\Realmz™ 3.0 ƒ\Realmz 3.0.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_3.0_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_30\Realmz™ 3.0 ƒ"),
        "app_name": "Realmz 3.0",
        "scenario": Path(r"tools\oracle_scenarios\realmz_30_boot.json"),
    },
    "3.1": {
        "orig_rsrc": Path(r"build\extracted_31\Realmz™ 3.1\Realmz 3.1.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_3.1_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_31\Realmz™ 3.1"),
        "app_name": "Realmz 3.1",
        "scenario": Path(r"tools\oracle_scenarios\realmz_31_boot.json"),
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
    "4.2": {
        "orig_rsrc": Path(r"build\extracted_42\unpacked\Realmz™ 4.2\Realmz 4.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_4.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_42\unpacked\Realmz™ 4.2"),
        "app_name": "Realmz 4.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_42_boot.json"),
    },
    "4.3.4": {
        "orig_rsrc": Path(r"build\extracted_434\Realmz™ 4.3.4\Realmz 4.3.4.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_4.3.4_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_434\Realmz™ 4.3.4"),
        "app_name": "Realmz 4.3.4",
        "scenario": Path(r"tools\oracle_scenarios\realmz_434_boot.json"),
    },
    "5.1": {
        "orig_rsrc": Path(r"build\extracted_51\unpacked\Realmz 5.1\Realmz 5.1.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_5.1_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_51\unpacked\Realmz 5.1"),
        "app_name": "Realmz 5.1",
        "scenario": Path(r"tools\oracle_scenarios\realmz_51_boot.json"),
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
    "6.2": {
        "orig_rsrc": Path(r"build\extracted_62\unpacked\Realmz 6.2\Realmz 6.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_6.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_62\unpacked\Realmz 6.2"),
        "app_name": "Realmz 6.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_62_boot.json"),
    },
    "7.0.4": {
        "orig_rsrc": Path(r"build\extracted_704\Realmz 7.0.4\Realmz 7.0.4.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_7.0.4_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_704\Realmz 7.0.4"),
        "app_name": "Realmz 7.0.4",
        "scenario": Path(r"tools\oracle_scenarios\realmz_704_boot.json"),
    },
    "7.0.9": {
        "orig_rsrc": Path(r"build\extracted_709\Realmz 7.0.9\Divine Right 7.0.9.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_7.0.9_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_709\Realmz 7.0.9"),
        "app_name": "Divine Right 7.0.9",
        "scenario": Path(r"tools\oracle_scenarios\realmz_709_boot.json"),
    },
    "7.1.2": {
        "orig_rsrc": Path(r"build\extracted_712\Realmz 7.1.2\Realmz 7.1.2.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_7.1.2_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_712\Realmz 7.1.2"),
        "app_name": "Realmz 7.1.2",
        "scenario": Path(r"tools\oracle_scenarios\realmz_712_boot.json"),
    },
    "8.0.7-beta": {
        "orig_rsrc": Path(r"build\extracted_807b\Realmz 8.0.7 Beta\Realmz 8.0.7.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_8.0.7-beta_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_807b\Realmz 8.0.7 Beta"),
        "app_name": "Realmz 8.0.7",
        "scenario": Path(r"tools\oracle_scenarios\realmz_807b_boot.json"),
    },
    "8r1": {
        "orig_rsrc": Path(r"build\extracted_8r1\Realmz 8r1\Realmz 8.r1.rsrc"),
        "rebuilt_rsrc": Path(r"build\Realmz_8r1_rebuilt.rsrc"),
        "data_dir": Path(r"build\extracted_8r1\Realmz 8r1"),
        "app_name": "Realmz 8.r1",
        "scenario": Path(r"tools\oracle_scenarios\realmz_8r1_boot.json"),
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
ERROR_CODE_RE = re.compile(r"\bEL\d{2,4}\b")
SCRATCH_RE = re.compile(r"\bscratch\b", re.IGNORECASE)

VERSION_ORDER = ["1.2.2", "1.5.4", "1.6.2", "2.0.4", "2.2", "2.2.2", "2.4", "2.5", "3.0", "3.1", "3.3", "4.1.2", "4.2", "4.3.4", "5.1", "5.1.5", "6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1"]


def extract_error_dialogs(stdout_text: str, stderr_text: str, state: dict) -> list[str]:
    """Scan Systemless stdout/stderr and state for Program Error dialogs, Error Codes, CPU faults, or scratch halts."""
    errors: list[str] = []
    combined = (stdout_text or "") + "\n" + (stderr_text or "")
    for raw in combined.splitlines():
        s = raw.strip()
        if not s:
            continue
        low = s.lower()
        is_err = False
        if "GetNewDialog(168)" in s:
            is_err = True
        elif "Program Error:" in s or "Error Code:" in s or "Sorry, disk error" in s:
            is_err = True
        elif "ParamText" in s and ERROR_CODE_RE.search(s):
            is_err = True
        elif "[CPU]" in s:
            is_err = True
        elif SCRATCH_RE.search(s) and (
            "halt" in low or "[cpu]" in low or "[run_steps]" in low or "[oracle]" in low or "pc=" in low
        ):
            is_err = True
        if is_err:
            errors.append(s)

    halt_reason = str(state.get("halt_reason", "") or "")
    if halt_reason and SCRATCH_RE.search(halt_reason):
        errors.append(f"[STATE] halt_reason={halt_reason}")
    return errors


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


def ensure_save_folders_in_zip(zip_path: Path) -> None:
    """Ensure Realmz/Current and Realmz/Save/Game A..Game J exist in the boot ZIP."""
    import zipfile
    with zipfile.ZipFile(zip_path, "r") as zf:
        names = set(zf.namelist())
    need_current = not any(n.startswith("Realmz/Current/") for n in names)
    needed = []
    for letter in "ABCDEFGHIJ":
        prefix = f"Realmz/Save/Game {letter}/"
        if not any(n.startswith(prefix) for n in names):
            needed.append(prefix)
    if not need_current and not needed:
        return
    with zipfile.ZipFile(zip_path, "a", compression=zipfile.ZIP_STORED) as zf:
        if need_current:
            zf.writestr("Realmz/Current/Icon_", b"")
        if needed and not any(n.startswith("Realmz/Save/") for n in names):
            zf.writestr("Realmz/Save/Icon_", b"")
        for prefix in needed:
            zf.writestr(f"{prefix}Icon_", b"")


def ensure_zip(rsrc_path: Path, data_dir: Path, zip_path: Path, app_name: str, force: bool) -> None:
    if force or not zip_path.exists() or zip_path.stat().st_mtime < rsrc_path.stat().st_mtime:
        package_realmz_zip(rsrc_path, data_dir, zip_path, app_name=app_name)
    ensure_save_folders_in_zip(zip_path)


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
    error_dialogs = extract_error_dialogs(proc.stdout, proc.stderr, state)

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


def run_version(
    version: str,
    oracle_exe: Path,
    start_time: int,
    repackage: bool,
    orig_only: bool = False,
    scenario_override: Path | None = None,
    orig_rsrc_override: Path | None = None,
    rebuilt_rsrc_override: Path | None = None,
    data_dir_override: Path | None = None,
    work_dir_override: Path | None = None,
) -> dict:
    cfg = VERSION_DEFAULTS[version]
    rebuilt_rsrc = rebuilt_rsrc_override or (REPO_ROOT / cfg["rebuilt_rsrc"])
    scenario_path = scenario_override or (REPO_ROOT / cfg["scenario"])
    work_dir = work_dir_override or (REPO_ROOT / "build" / f"_oracle_diff_{version}")
    app_name = cfg["app_name"]

    orig_dir = work_dir / "orig"
    reb_dir = work_dir / "rebuilt"
    diff_dir = work_dir / "diffs"

    if "orig_zip" in cfg and not orig_rsrc_override:
        orig_zip = REPO_ROOT / cfg["orig_zip"]
        required = [(orig_zip, "original .zip"), (scenario_path, "scenario JSON")]
        if not orig_only:
            required.append((rebuilt_rsrc, "rebuilt .rsrc"))
        for p, desc in required:
            if not p.exists():
                msg = f"ERROR: missing {desc}: {p}"
                print(msg, file=sys.stderr)
                return {
                    "version": version,
                    "scenario": scenario_path.name,
                    "passed": False,
                    "exit_code": 2,
                    "fail_reasons": [msg],
                }
        reb_zip = work_dir / "rebuilt.zip"
        if not orig_only:
            swap_rsrc_in_zip(orig_zip, rebuilt_rsrc, reb_zip, app_name, repackage)
    else:
        orig_rsrc = orig_rsrc_override or (
            REPO_ROOT / cfg["orig_rsrc"] if not cfg["orig_rsrc"].is_absolute() else cfg["orig_rsrc"]
        )
        data_dir = data_dir_override or (
            REPO_ROOT / cfg["data_dir"] if not cfg["data_dir"].is_absolute() else cfg["data_dir"]
        )
        required = [(orig_rsrc, "original .rsrc"), (scenario_path, "scenario JSON")]
        if not orig_only:
            required.append((rebuilt_rsrc, "rebuilt .rsrc"))
        for p, desc in required:
            if not p.exists():
                msg = f"ERROR: missing {desc}: {p}"
                print(msg, file=sys.stderr)
                return {
                    "version": version,
                    "scenario": scenario_path.name,
                    "passed": False,
                    "exit_code": 2,
                    "fail_reasons": [msg],
                }
        orig_zip = work_dir / "orig.zip"
        reb_zip = work_dir / "rebuilt.zip"
        ensure_zip(orig_rsrc, data_dir, orig_zip, app_name, repackage)
        if not orig_only:
            ensure_zip(rebuilt_rsrc, data_dir, reb_zip, app_name, repackage)

    scenario = json.loads(scenario_path.read_text(encoding="utf-8"))
    raw_steps = scenario["steps"]

    orig_steps, checkpoints = expand_scenario(raw_steps, orig_dir)
    reb_steps, _ = expand_scenario(raw_steps, reb_dir)

    mode_tag = " [ORIG-ONLY]" if orig_only else ""
    print(f"=== Oracle Diff: Realmz {version}{mode_tag} ({scenario_path.name}, {len(checkpoints)} checkpoints) ===")

    if orig_only:
        r_orig = run_side("orig", oracle_exe, orig_zip, app_name, orig_steps, orig_dir, start_time)
        print(
            f"  ORIG   : rc={r_orig['rc']} halted={r_orig['halted']} sounds={r_orig['sounds']} "
            f"rng={r_orig['rng_draws']} insns={r_orig['total_instructions']:,} errs={len(r_orig['error_dialogs'])}"
        )
        if r_orig["error_dialogs"]:
            print("\n[!] ORIG ERRORS / CRASHES:")
            for e in r_orig["error_dialogs"][:10]:
                print(f"    {e}")
        missing_shots = [name for name in checkpoints + ["final"] if not (orig_dir / f"{name}.png").exists()]
        fail_reasons: list[str] = []
        if r_orig["rc"] != 0:
            fail_reasons.append(f"orig rc={r_orig['rc']}")
        if r_orig["halted"]:
            fail_reasons.append("orig halted")
        if r_orig["error_dialogs"]:
            fail_reasons.append(f"orig hit {len(r_orig['error_dialogs'])} error dialog(s)")
        if missing_shots:
            fail_reasons.append(f"missing orig screenshots: {missing_shots}")
        passed = len(fail_reasons) == 0
        print(f"  STATUS : {'PASS' if passed else 'FAIL'} ({'; '.join(fail_reasons) if fail_reasons else 'clean orig run'})")
        return {
            "version": version,
            "scenario": scenario_path.name,
            "passed": passed,
            "exit_code": 0 if passed else 1,
            "fail_reasons": fail_reasons,
            "orig": {k: v for k, v in r_orig.items() if k != "trace"},
            "rebuilt": None,
            "checkpoints": {n: {"orig_exists": (orig_dir / f"{n}.png").exists()} for n in checkpoints + ["final"]},
            "exact_shots": len(checkpoints) + 1 - len(missing_shots),
            "total_shots": len(checkpoints) + 1,
            "max_diff_pct": 0.0,
            "trace_match": None,
        }

    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        f_orig = pool.submit(run_side, "orig", oracle_exe, orig_zip, app_name, orig_steps, orig_dir, start_time)
        f_reb = pool.submit(run_side, "rebuilt", oracle_exe, reb_zip, app_name, reb_steps, reb_dir, start_time)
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

    if r_orig["error_dialogs"]:
        print("\n[!] ORIG ERRORS / CRASHES:")
        for e in r_orig["error_dialogs"][:10]:
            print(f"    {e}")

    if r_reb["error_dialogs"]:
        print("\n[!] REBUILT ERRORS / CRASHES:")
        for e in r_reb["error_dialogs"][:10]:
            print(f"    {e}")

    print("\n--- Checkpoint Screenshots ---")
    shot_reports = {}
    exact_shots = 0
    max_diff_pct = 0.0
    all_shot_names = checkpoints + ["final"]
    for name in all_shot_names:
        p1 = orig_dir / f"{name}.png"
        p2 = reb_dir / f"{name}.png"
        rep = diff_screenshots(p1, p2, diff_dir / f"diff_{name}.png")
        shot_reports[name] = rep
        if rep.get("missing"):
            print(f"  {name:24s}: MISSING (orig={rep['orig_exists']} reb={rep['reb_exists']})")
        elif rep.get("size_mismatch"):
            print(f"  {name:24s}: SIZE MISMATCH (orig={rep['orig_size']} reb={rep['reb_size']})")
        elif rep["diff_pixels"] == 0:
            exact_shots += 1
            print(f"  {name:24s}: EXACT PIXEL MATCH (0.000%)")
        else:
            if rep["diff_pct"] > max_diff_pct:
                max_diff_pct = rep["diff_pct"]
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

    # Hard error-dialog & halt gate
    orig_err_norm = {HEX_PTR_RE.sub("$PTR", e) for e in r_orig["error_dialogs"]}
    new_reb_errors = [e for e in r_reb["error_dialogs"] if HEX_PTR_RE.sub("$PTR", e) not in orig_err_norm]

    fail_reasons = []
    if r_reb["rc"] != 0 and r_orig["rc"] == 0:
        fail_reasons.append(f"rebuilt exited rc={r_reb['rc']} while orig rc=0")
    if r_reb["halted"] and not r_orig["halted"]:
        fail_reasons.append("rebuilt halted while orig did not")
    if new_reb_errors:
        fail_reasons.append(
            f"rebuilt hit {len(new_reb_errors)} error dialog(s)/halt(s) not in orig: {new_reb_errors[0]}"
        )
    # Visual regression gate on core overland/movement checkpoints so blank canvases,
    # broken movement, or missing tileset/APs never slip past the oracle.
    OVERLAND_GATE_MAX_PCT = 2.0
    COMBAT_GATE_MAX_PCT = 15.0
    for sname, sr in shot_reports.items():
        if sname in ("05_overland", "05_bywater_overland", "06_walked", "07_bywater_after_intro"):
            if isinstance(sr, dict) and sr.get("diff_pct", 0.0) > OVERLAND_GATE_MAX_PCT:
                fail_reasons.append(
                    f"visual regression on {sname}: {sr['diff_pct']:.3f}% > {OVERLAND_GATE_MAX_PCT:.1f}%"
                )
        elif "combat_started" in sname:
            if isinstance(sr, dict) and sr.get("diff_pct", 0.0) > COMBAT_GATE_MAX_PCT:
                fail_reasons.append(
                    f"combat visual regression on {sname}: {sr['diff_pct']:.3f}% > {COMBAT_GATE_MAX_PCT:.1f}%"
                )

    passed = len(fail_reasons) == 0
    if not passed:
        print(f"\n[FAIL] GATE FAILED (PASS=False): {'; '.join(fail_reasons)}")
    else:
        print("\n[PASS] GATE PASSED (PASS=True)")

    summary = {
        "version": version,
        "scenario": str(scenario_path),
        "passed": passed,
        "fail_reasons": fail_reasons,
        "new_rebuilt_errors": new_reb_errors,
        "orig": {k: v for k, v in r_orig.items() if k != "trace"},
        "rebuilt": {k: v for k, v in r_reb.items() if k != "trace"},
        "checkpoints": shot_reports,
        "trace_match": t1 == t2,
    }
    (work_dir / "report.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(f"Full report written to: {work_dir / 'report.json'}")

    return {
        "version": version,
        "scenario": scenario_path.name,
        "passed": passed,
        "exit_code": 0 if passed else 1,
        "fail_reasons": fail_reasons,
        "orig": summary["orig"],
        "rebuilt": summary["rebuilt"],
        "checkpoints": shot_reports,
        "exact_shots": exact_shots,
        "total_shots": len(all_shot_names),
        "max_diff_pct": max_diff_pct,
        "trace_match": t1 == t2,
    }


def print_summary_table(results: list[dict], orig_only: bool) -> None:
    print("\n" + "=" * 102)
    print("ORACLE MATRIX SUMMARY" + (" (ORIG-ONLY)" if orig_only else ""))
    print("=" * 102)
    if orig_only:
        header = f"{'Version':<8} {'Scenario':<28} {'Status':<6} {'Errs':>5} {'Halted':>7} {'Shots':>8} {'Notes'}"
        print(header)
        print("-" * 102)
        for r in results:
            status = "PASS" if r["passed"] else "FAIL"
            orig = r.get("orig") or {}
            errs = len(orig.get("error_dialogs", [])) if orig else -1
            halted = str(orig.get("halted", "?")) if orig else "?"
            shots = f"{r.get('exact_shots', 0)}/{r.get('total_shots', 0)}"
            notes = "; ".join(r.get("fail_reasons", []))[:42]
            print(f"{r['version']:<8} {r['scenario']:<28} {status:<6} {errs:>5} {halted:>7} {shots:>8} {notes}")
    else:
        header = (
            f"{'Version':<8} {'Scenario':<26} {'Status':<6} {'Errs(O/R)':>9} "
            f"{'Halt(O/R)':>9} {'Exact':>7} {'MaxDiff':>8} {'Trace':<6} {'Notes'}"
        )
        print(header)
        print("-" * 102)
        for r in results:
            status = "PASS" if r["passed"] else "FAIL"
            orig = r.get("orig") or {}
            reb = r.get("rebuilt") or {}
            o_err = len(orig.get("error_dialogs", [])) if orig else -1
            r_err = len(reb.get("error_dialogs", [])) if reb else -1
            o_hlt = "Y" if orig.get("halted") else "N"
            r_hlt = "Y" if reb.get("halted") else "N"
            shots = f"{r.get('exact_shots', 0)}/{r.get('total_shots', 0)}"
            mdiff = f"{r.get('max_diff_pct', 0.0):6.3f}%"
            trace = "EXACT" if r.get("trace_match") else "DIFF"
            notes = "; ".join(r.get("fail_reasons", []))[:30]
            print(
                f"{r['version']:<8} {r['scenario']:<26} {status:<6} {f'{o_err}/{r_err}':>9} "
                f"{f'{o_hlt}/{r_hlt}':>9} {shots:>7} {mdiff:>8} {trace:<6} {notes}"
            )
    print("=" * 102)


def main() -> int:
    ap = argparse.ArgumentParser(description="Differential Systemless oracle for Realmz")
    ap.add_argument("version", nargs="?", choices=sorted(VERSION_DEFAULTS.keys()), help="Realmz version")
    ap.add_argument("--all", action="store_true", help="Run all 6 Realmz versions and print a summary table")
    ap.add_argument("--orig-only", action="store_true", help="Run only the original binary (verify scenario checkpoints)")
    ap.add_argument("--scenario", type=Path, default=None, help="Scenario JSON path")
    ap.add_argument("--orig-rsrc", type=Path, default=None, help="Override original .rsrc")
    ap.add_argument("--rebuilt-rsrc", type=Path, default=None, help="Override rebuilt .rsrc")
    ap.add_argument("--data-dir", type=Path, default=None, help="Override data directory")
    ap.add_argument("--work-dir", type=Path, default=None, help="Output work directory")
    ap.add_argument("--oracle", type=Path, default=DEFAULT_ORACLE, help="centurions-oracle.exe path")
    ap.add_argument("--start-time", type=int, default=3871497600, help="Deterministic Mac-epoch time")
    ap.add_argument("--repackage", action="store_true", help="Force repackaging boot ZIPs")
    args = ap.parse_args()

    if not args.all and not args.version:
        ap.error("Specify a version or pass --all")

    if args.all:
        results = []
        for ver in VERSION_ORDER:
            res = run_version(
                ver,
                oracle_exe=args.oracle,
                start_time=args.start_time,
                repackage=args.repackage,
                orig_only=args.orig_only,
            )
            results.append(res)
            print()
        print_summary_table(results, orig_only=args.orig_only)
        return 0 if all(r["passed"] for r in results) else 1

    res = run_version(
        args.version,
        oracle_exe=args.oracle,
        start_time=args.start_time,
        repackage=args.repackage,
        orig_only=args.orig_only,
        scenario_override=args.scenario,
        orig_rsrc_override=args.orig_rsrc,
        rebuilt_rsrc_override=args.rebuilt_rsrc,
        data_dir_override=args.data_dir,
        work_dir_override=args.work_dir,
    )
    return res["exit_code"]


if __name__ == "__main__":
    raise SystemExit(main())
