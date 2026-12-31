#!/usr/bin/env python3
"""Export all 23 verified Realmz reconstructions (1.2.2 -> 8r1) as a clean,
chronological Git repository under src/realmz_orig/ matching Realmz-Castle's
canonical file layout (47b4d09), with zero decomp/harness/PlayerPRO clutter.

Usage:
    python tools/export_lineage_repo.py [--out build/Realmz-Source-Reconstruction]
                                        [--remote https://github.com/iSynic/Realmz-Source-Reconstruction.git]
                                        [--push]
"""

import argparse
import os
import re
import shutil
import subprocess
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

# Chronological release table:
# (version, tag, approx_release_date, compiler, ppro_lib, headline, bullets)
RELEASES = [
    ("1.2.2", "v1.2.2", "1994-11-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", None,
     "Realmz 1.2.2",
     ["Initial Classic Mac 68k C89 baseline (THINK C 5.0.1, Sound Manager SFX)."]),
    ("1.5.4", "v1.5.4", "1994-12-20T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", None,
     "Realmz 1.5.4",
     ["Compressed resource support and early gameplay/UI fixes."]),
    ("1.6.2", "v1.6.2", "1995-02-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", None,
     "Realmz 1.6.2",
     ["Desktop backdrop preference handling and scenario polish."]),
    ("2.0.4", "v2.0.4", "1995-05-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", None,
     "Realmz 2.0.4",
     ["Expanded 2.x engine mechanics, preferences, and scenario support."]),
    ("2.2", "v2.2", "1995-07-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", "playerpro4",
     "Realmz 2.2",
     ["Added background MOD/MAD music support via PlayerPRO 4."]),
    ("2.2.2", "v2.2.2", "1995-08-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", "playerpro4",
     "Realmz 2.2.2",
     ["2.2.x maintenance updates and music segment adjustments."]),
    ("2.4", "v2.4", "1995-11-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot segmented)", "playerpro4",
     "Realmz 2.4",
     ["Support for Destroy the Necronomicon and Data S spell loading."]),
    ("2.5", "v2.5", "1996-02-15T12:00:00-0600",
     "THINK C 6 (68k, 15-slot segmented)", "playerpro4",
     "Realmz 2.5",
     ["Major engine transition (expanded map/scenario structures and THINK C 6 layout)."]),
    ("3.0", "v3.0", "1996-05-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68k, 15-slot segmented)", "playerpro4",
     "Realmz 3.0",
     ["3.x map architecture (0x7110 stride), expanded menus, and full PlayerPRO 4 ('BGGB') audio."]),
    ("3.1", "v3.1", "1996-07-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68k, 15-slot segmented)", "playerpro4",
     "Realmz 3.1",
     ["3.1 engine refinements across combat, spells, and scenario handling."]),
    ("3.3", "v3.3", "1996-11-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68k, 15-slot segmented)", "playerpro4",
     "Realmz 3.3",
     ["Alternate Realmz Interface (PixPat), Bag of Holding, Data I2, and PC Editor 3.2 support."]),
    ("4.1.2", "v4.1.2", "1997-04-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68020+, 15-slot segmented)", "playerpro4",
     "Realmz 4.1.2",
     ["Character conversion utilities, 68020+ build target, and 4.x scenario expansions."]),
    ("4.2", "v4.2", "1997-07-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68020+, 15-slot segmented)", "playerpro4",
     "Realmz 4.2",
     ["Combat Haste/possession fixes and Divinity Bag of Holding path support."]),
    ("4.3.4", "v4.3.4", "1997-11-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68k, 15-slot segmented, separate STRS 0)", "playerpro4",
     "Realmz 4.3.4",
     ["64-byte preferences (Finder tags), Desert tileset, Portraits/Tacticals folders, and Data Solids."]),
    ("5.1", "v5.1", "1998-06-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68k, 15-slot segmented, separate STRS 0)", "playerpro4",
     "Realmz 5.1",
     ["Custom race/caste loading (Data Race / Data Caste) and 5.x gameplay updates."]),
    ("5.1.5", "v5.1.5", "1998-10-15T12:00:00-0600",
     "THINK C 6 / Symantec C 7 (68k, 15-slot segmented, separate STRS 0)", "playerpro4",
     "Realmz 5.1.5",
     ["Snow tileset, per-scenario Data Spell/Race/Caste overrides, and final THINK C release."]),
    ("6.1.2", "v6.1.2", "1999-04-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1)", "playerpro5",
     "Realmz 6.1.2",
     ["CodeWarrior 68k Far-Model port, The Family Jewels resource split, and PlayerPRO 5 (MADH)."]),
    ("6.2", "v6.2", "1999-08-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1)", "playerpro5",
     "Realmz 6.2",
     ["20-deep AP subroutine call stack, new AP opcodes (76-78, 105, 111-112), and new spell animations."]),
    ("7.0.4", "v7.0.4", "2000-03-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1)", "playerpro5",
     "Realmz 7.0.4",
     ["Myriad Myr* portability wrappers, stat cap raised to 30, and extended attacks/round."]),
    ("7.0.9", "v7.0.9", "2000-06-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1, Divine Right DVRT)", "playerpro5",
     "Realmz 7.0.9 (Divine Right)",
     ["Divine Right 7.0.9 scenario-testing and developer engine extensions."]),
    ("7.1.2", "v7.1.2", "2000-10-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1)", "playerpro5",
     "Realmz 7.1.2",
     ["Realmz Update Gems 1-7 support, 6000-entry journal, and final 640x480 release."]),
    ("8.0.7-beta", "v8.0.7-beta", "2002-04-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1 + CODE 2 ANSI, 800x600)", None,
     "Realmz 8.0.7 Beta",
     ["800x600 widescreen UI overhaul (15x13 viewport), QuickInfo bar, and PlayerPRO music removal."]),
    ("8r1", "v8r1", "2002-06-15T12:00:00-0600",
     "Metrowerks CodeWarrior 68k Far-Model (CODE 1 + CODE 2 ANSI, 800x600)", None,
     "Realmz 8r1 (v8.0.7)",
     ["Final Classic Mac 68k release (800x600 engine, 16-byte death queue, opcode 105)."]),
]

# Decomp-only / third-party library / runtime glue files to exclude completely
EXCLUDE_EXACT = {
    "globals_1.c", "globals_2.c", "globals_3.c", "realmz_globals.h",
    "mactraps_glue.c", "playerpro.c", "playerpro_seg16.c",
    "mad1_tables.h", "madh_tables.h",
}

PLAYERPRO_PREFIXES = (
    "ASCSound", "AWAC", "CheckPeriod", "CleanDriver", "ClearSoundVector",
    "CloseMixBuf", "CloseSndChannel", "CompressMAD", "ConvertMAD", "ConvertMOD",
    "CopyASC", "CreateSndChannel", "DecompressMAD", "DirectSaveStereo",
    "DoEffect", "DoVolSlide", "FindNoteFromPeriod", "GetMADCommand",
    "GetMODCommand", "GetSoundHeaderLen", "InitFreqTable", "InitMixBuf",
    "InitVBLTask", "InitVolTable", "InstallVBLTask", "Interpolate",
    "KillFreqTable", "KillVBLTask", "KillVolTable", "LoadMODFile",
    "LoadPeriodTable", "MACEExpand", "MAD", "MIDINote", "MyDoubleBackProc",
    "NoteTickUpdate", "OpenSndChannel", "PauseMusic", "PlayMusic", "PlayNote",
    "PlaySound", "ProcessEffect", "ProcessNote", "RChange", "RCheck", "RClean",
    "RClear", "RClose", "RContinue", "RDispose", "RGet", "RInit", "RInstall",
    "RIs", "RLoad", "RPlay", "RQuit", "RRelease", "RReset", "RSet", "RStart",
    "RStop", "RTest", "ReadMAD", "ReadMOD", "ResetDriver", "Sampler",
    "SendMIDI", "SetASC", "SetUpEffect", "StartDoubleBuffer", "StopDoubleBuffer",
    "TestMAD", "TestMOD", "VBLSoundProc",
)

# Explicit canonical remappings for version-specific filenames
EXPLICIT_MAP = {
    "myr.c": "MyrRealmz.c",
    "new_8r1.c": "quickinfo.c",
    "spellanim.c": "cast.c",
    "updatemain.c": "main.c",
    "updatepartyselect.c": "partyselect.c",
    "savechar_1a44.c": "save-direction-order.c",
    "loadmonstermenu.c": "beast.c",
    "ap_stack_62.c": "stack.c",
    "charconvert_412.c": "charconvert.c",
}

SEG_SPLIT_RE = re.compile(r"^(.+?)_seg\d+(?:_\d+)?\.c$")
NEW_515_RE = re.compile(r"^new_515_seg\d+\.c$")
UNIFIED_IFDEF_RE = re.compile(r"^\s*#\s*ifdef\s+REALMZ_UNIFIED_BUILD\b")
UNIFIED_IFNDEF_RE = re.compile(r"^\s*#\s*ifndef\s+REALMZ_UNIFIED_BUILD\b")
IF_ANY_RE = re.compile(r"^\s*#\s*if(?:def|ndef)?\b")
ELSE_RE = re.compile(r"^\s*#\s*else\b")
ENDIF_RE = re.compile(r"^\s*#\s*endif\b")


def run_git(cwd: Path, args: list[str], env: dict | None = None) -> str:
    merged_env = os.environ.copy()
    if env:
        merged_env.update(env)
    res = subprocess.run(
        ["git"] + args,
        cwd=str(cwd),
        env=merged_env,
        capture_output=True,
        text=True,
        check=True,
    )
    return res.stdout.strip()


def is_excluded(name: str) -> bool:
    if name in EXCLUDE_EXACT:
        return True
    if name.endswith("_glue.c"):
        return True
    if name.startswith(PLAYERPRO_PREFIXES):
        return True
    return False


def strip_unified_ifdefs(text: str) -> str:
    """Remove #ifdef REALMZ_UNIFIED_BUILD blocks (keeping #else branches) and
    keep #ifndef REALMZ_UNIFIED_BUILD bodies."""
    lines = text.splitlines()
    out: list[str] = []
    # stack entries: ("normal",) | ("ifdef_unified", in_else) | ("ifndef_unified", in_else)
    stack: list[tuple[str, bool]] = []

    def skipping() -> bool:
        for kind, in_else in stack:
            if kind == "ifdef_unified" and not in_else:
                return True
            if kind == "ifndef_unified" and in_else:
                return True
        return False

    for line in lines:
        if UNIFIED_IFDEF_RE.match(line):
            stack.append(("ifdef_unified", False))
            continue
        if UNIFIED_IFNDEF_RE.match(line):
            stack.append(("ifndef_unified", False))
            continue
        if IF_ANY_RE.match(line):
            stack.append(("normal", False))
            if not skipping():
                out.append(line)
            continue
        if ELSE_RE.match(line) and stack:
            kind, _ = stack[-1]
            stack[-1] = (kind, True)
            if kind == "normal" and not skipping():
                out.append(line)
            continue
        if ENDIF_RE.match(line) and stack:
            kind, _ = stack.pop()
            if kind == "normal" and not skipping():
                out.append(line)
            continue
        if not skipping():
            out.append(line)

    return "\n".join(out).rstrip() + "\n"


def strip_leading_includes(text: str) -> str:
    """Strip duplicate #include lines when folding a *_segXX.c file into its parent."""
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        s = lines[i].strip()
        if not s or s.startswith("#include") or s.startswith("/*") or s.startswith("*") or s.endswith("*/"):
            if s.startswith("#include"):
                i += 1
                continue
            if not s:
                i += 1
                continue
        break
    return "\n".join(lines[i:]).strip()


def canonical_target(filename: str) -> str:
    if filename in EXPLICIT_MAP:
        return EXPLICIT_MAP[filename]
    if NEW_515_RE.match(filename):
        return "new_515.c"
    m = SEG_SPLIT_RE.match(filename)
    if m:
        return f"{m.group(1)}.c"
    return filename


def clear_working_tree(repo_dir: Path) -> None:
    for child in list(repo_dir.iterdir()):
        if child.name == ".git":
            continue
        if child.is_dir():
            shutil.rmtree(child)
        else:
            child.unlink()


def export_version_src(ver_src: Path, dst_src: Path) -> int:
    dst_src.mkdir(parents=True, exist_ok=True)
    grouped: dict[str, list[Path]] = {}
    for item in sorted(ver_src.iterdir()):
        if not item.is_file():
            continue
        if is_excluded(item.name):
            continue
        target = canonical_target(item.name)
        grouped.setdefault(target, []).append(item)

    written = 0
    for target, sources in sorted(grouped.items()):
        # Put exact-name parent file first, then any folded splits sorted by name
        sources.sort(key=lambda p: (0 if p.name == target else 1, p.name))
        parts: list[str] = []
        for idx, src in enumerate(sources):
            raw = src.read_bytes().replace(b"\r\n", b"\n").replace(b"\r", b"\n").decode("utf-8", errors="replace")
            cleaned = strip_unified_ifdefs(raw)
            if idx == 0:
                parts.append(cleaned.rstrip())
            else:
                body = strip_leading_includes(cleaned)
                if body:
                    parts.append(body)
        final_text = "\n\n".join(p for p in parts if p) + "\n"
        (dst_src / target).write_bytes(final_text.encode("utf-8"))
        written += 1
    return written


def copy_tree_normalized(src: Path, dst: Path) -> None:
    if not src.exists():
        return
    for item in sorted(src.rglob("*")):
        if item.is_file():
            rel = item.relative_to(src)
            out = dst / rel
            out.parent.mkdir(parents=True, exist_ok=True)
            if item.suffix.lower() in {".c", ".h", ".md", ".txt", ".json"}:
                data = item.read_bytes().replace(b"\r\n", b"\n").replace(b"\r", b"\n")
                out.write_bytes(data)
            else:
                shutil.copy2(item, out)


def build_classic_notes(ver: str, compiler: str, ppro_lib: str | None) -> str:
    is_cw = ver in ("6.1.2", "6.2", "7.0.4", "7.0.9", "7.1.2", "8.0.7-beta", "8r1")
    audio_section = (
        f"- **PlayerPRO Audio (`libs/{ppro_lib}/`)**: Compile and link all C89 sources under `libs/{ppro_lib}/src/` "
        f"with `libs/{ppro_lib}/include/` on the include path (provides `RInitMusic`, `RLoadMusic`, `RPlayMusic`, etc.).\n"
        if ppro_lib
        else "- **Audio**: Sound Manager SFX only (no PlayerPRO music library required in this version).\n"
    )
    res_section = (
        "- **Runtime Assets**: Merge `resources/Realmz_resources.rsrc` into the application's resource fork. "
        "At runtime, place the app alongside Realmz's `Data Files/` (including `Data Files/The Family Jewels`) and `Scenarios/`.\n"
        if is_cw
        else "- **Runtime Assets**: Merge `resources/Realmz_resources.rsrc` into the application's resource fork "
        "(in THINK C, name it `<Project>.π.rsrc`). At runtime, place the app alongside Realmz's `Data Files/` and `Scenarios/`.\n"
    )
    seg_note = (
        "- **Code Model**: Original binary was built with Metrowerks CodeWarrior 68k Far-Model (32-bit code & far data; "
        "link against MacOS Toolbox + MSL/ANSI 68k Far libraries).\n"
        if is_cw
        else "- **Code Model**: Original binary was built with THINK C / Symantec C 68k segmented model "
        "(split `.c` files across segments `< 32 KB` each, enable Far Data / Separate `STRS`, link against `MacTraps` and `ANSI`).\n"
    )
    return f"""# Building Realmz `{ver}` (Classic Mac 68k)

## Target Environment
- **Original Compiler / ABI**: {compiler}
- **Game Sources**: `src/realmz_orig/*.c` and `src/realmz_orig/*.h` (strict C89)
- **Resources**: `resources/Realmz_resources.rsrc` (Classic Mac resource fork, non-CODE resources)

## Dependencies & Linking
{seg_note}{audio_section}{res_section}
## Automated Build & Verification
For an automated, one-command Classic Mac 68k build (via THINK C 5.0.1 in Systemless) and differential verification against the original `{ver}` binary, see [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp):

```bash
python tools/build_unified_app.py {ver}
```
"""


def build_readme(ver: str, idx: int, total: int, compiler: str, ppro_lib: str | None) -> str:
    rows = []
    for r_ver, r_tag, r_date, _c, _p, _h, r_bullets in RELEASES[: idx + 1]:
        rows.append(f"| `{r_tag}` | {r_date[:4]} | {r_bullets[0]} |")
    table = "\n".join(rows)
    ppro_line = f"`libs/{ppro_lib}/`" if ppro_lib else "None (Sound Manager SFX only)"
    return f"""# Realmz Source Reconstruction (`{ver}`)

Clean, chronological C89 source-code reconstruction of **Realmz** (1994–2002) under `src/realmz_orig/`, organized to align directly with [Realmz-Castle/realmz](https://github.com/Realmz-Castle/realmz).

- **Snapshot**: `{ver}` ({idx + 1} / {total})
- **Original Compiler**: {compiler}
- **Audio Dependency**: {ppro_line}
- **Build Notes**: See [`BUILD_CLASSIC.md`](BUILD_CLASSIC.md)
- **Decompilation & automated verification suite**: [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp)

## Version History

| Tag | Year | Summary |
|---|---:|---|
{table}

## License

Non-commercial historical preservation under **CC BY-NC-SA 4.0** (see `LICENSE`). Original Realmz game and design © Tim Phillips / Fantasoft.
"""


import stat


def _rm_readonly(func, path, _exc):
    os.chmod(path, stat.S_IWRITE)
    func(path)


def main() -> None:
    ap = argparse.ArgumentParser(description="Export clean chronological 23-version Realmz source repo.")
    ap.add_argument(
        "--out",
        type=Path,
        default=REPO_ROOT / "build" / "Realmz-Source-Reconstruction",
        help="Output directory for the generated Git repository",
    )
    ap.add_argument(
        "--remote",
        type=str,
        default="https://github.com/iSynic/Realmz-Source-Reconstruction.git",
        help="Git remote URL to configure as 'origin'",
    )
    ap.add_argument("--push", action="store_true", help="Push main and tags to origin after export")
    args = ap.parse_args()

    out_dir: Path = args.out.resolve()
    if out_dir.exists():
        shutil.rmtree(out_dir, onexc=_rm_readonly)
    out_dir.mkdir(parents=True, exist_ok=True)

    run_git(out_dir, ["init", "-b", "classic-lineage"])
    run_git(out_dir, ["config", "core.autocrlf", "false"])
    run_git(out_dir, ["config", "user.name", "iSynic"])
    run_git(out_dir, ["config", "user.email", "isynic@users.noreply.github.com"])
    if args.remote:
        run_git(out_dir, ["remote", "add", "origin", args.remote])

    license_src = REPO_ROOT / "LICENSE"
    total = len(RELEASES)

    for idx, (ver, tag, rel_date, compiler, ppro_lib, headline, bullets) in enumerate(RELEASES):
        ver_dir = REPO_ROOT / "versions" / ver
        if not ver_dir.exists():
            raise SystemExit(f"Missing version directory: {ver_dir}")

        clear_working_tree(out_dir)

        if license_src.exists():
            data = license_src.read_bytes().replace(b"\r\n", b"\n")
            (out_dir / "LICENSE").write_bytes(data)
        (out_dir / "README.md").write_text(
            build_readme(ver, idx, total, compiler, ppro_lib), encoding="utf-8", newline="\n"
        )
        (out_dir / "BUILD_CLASSIC.md").write_text(
            build_classic_notes(ver, compiler, ppro_lib), encoding="utf-8", newline="\n"
        )
        (out_dir / ".gitattributes").write_text("* text=auto eol=lf\n*.rsrc binary\n", encoding="utf-8", newline="\n")

        file_count = export_version_src(ver_dir / "src", out_dir / "src" / "realmz_orig")

        # Include standalone PlayerPRO library for the versions that require it
        if ppro_lib:
            copy_tree_normalized(REPO_ROOT / "libs" / ppro_lib, out_dir / "libs" / ppro_lib)

        # Include only the app's Classic Mac resource fork (no manifest/decomp dumps)
        rsrc_dir = ver_dir / "resources"
        if rsrc_dir.exists():
            for item in sorted(rsrc_dir.iterdir()):
                if item.is_file() and item.suffix.lower() == ".rsrc":
                    (out_dir / "resources").mkdir(parents=True, exist_ok=True)
                    shutil.copy2(item, out_dir / "resources" / "Realmz_resources.rsrc")

        bullet_text = "\n".join(f"- {b}" for b in bullets)
        commit_msg = f"{headline}\n\n{bullet_text}\n"
        date_env = {
            "GIT_AUTHOR_DATE": rel_date,
            "GIT_COMMITTER_DATE": rel_date,
        }
        run_git(out_dir, ["add", "-A"])
        run_git(out_dir, ["commit", "-m", commit_msg], env=date_env)
        run_git(out_dir, ["tag", "-a", tag, "-m", headline], env=date_env)
        print(f"[{idx + 1:2d}/{total}] {tag:12s} ({rel_date[:10]}) - {file_count:3d} src files - {headline}")

    print(f"\nExported {total} clean version commits to: {out_dir}")


if __name__ == "__main__":
    main()
