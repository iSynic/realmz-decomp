#!/usr/bin/env python3
"""Export all 23 verified Realmz reconstructions (1.2.2 -> 8r1) as a single
chronological Git repository with one evolving src/ tree and annotated tags.

Usage:
    python tools/export_lineage_repo.py [--out build/Realmz-Source-Reconstruction]
                                        [--remote https://github.com/iSynic/Realmz-Source-Reconstruction.git]
                                        [--push]
"""

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

# Chronological release table:
# (version, tag, approx_release_date, compiler_era, func_count, headline, ppro_lib)
RELEASES = [
    ("1.2.2", "v1.2.2", "1994-11-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, Sound Manager SFX)", 227,
     "Initial Classic Mac 68k baseline", None),
    ("1.5.4", "v1.5.4", "1994-12-20T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, Sound Manager SFX)", 224,
     "Resource compression & early bugfix pass", None),
    ("1.6.2", "v1.6.2", "1995-02-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, Sound Manager SFX)", 226,
     "Backdrop preferences & scenario polish", None),
    ("2.0.4", "v2.0.4", "1995-05-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, Sound Manager SFX)", 241,
     "Expanded 2.x engine, prefs & scenario mechanics", None),
    ("2.2", "v2.2", "1995-07-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, early PlayerPRO 4)", 241,
     "First PlayerPRO 4 MOD/MAD music integration", None),
    ("2.2.2", "v2.2.2", "1995-08-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, early PlayerPRO 4)", 241,
     "PlayerPRO segment repack & 2.2.x fixes", None),
    ("2.4", "v2.4", "1995-11-15T12:00:00-0600",
     "THINK C 5.0.1 (68k, 10-slot, early PlayerPRO 4)", 241,
     "Destroy the Necronomicon & Data S spell loading", None),
    ("2.5", "v2.5", "1996-02-15T12:00:00-0600",
     "THINK C 6 (68k, 15-slot, early PlayerPRO 4)", 335,
     "Major 15-slot engine transition & expanded map stride", None),
    ("3.0", "v3.0", "1996-05-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68k, 15-slot, PlayerPRO 4)", 337,
     "Full PlayerPRO 4 ('BGGB') & 3.x map architecture (0x7110)", "playerpro4"),
    ("3.1", "v3.1", "1996-07-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68k, 15-slot, PlayerPRO 4)", 355,
     "3.1 engine updates & expanded spell/combat handling", "playerpro4"),
    ("3.3", "v3.3", "1996-11-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68k, 15-slot, PlayerPRO 4)", 377,
     "Alternate Realmz Interface (PixPat), Bag of Holding & Data I2", "playerpro4"),
    ("4.1.2", "v4.1.2", "1997-04-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68020+, 15-slot, PlayerPRO 4)", 382,
     "Character conversion, 68020+ build & 4.x expansions", "playerpro4"),
    ("4.2", "v4.2", "1997-07-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68020+, 15-slot, PlayerPRO 4)", 382,
     "Combat Haste/possession fixes & Divinity Bag of Holding path", "playerpro4"),
    ("4.3.4", "v4.3.4", "1997-11-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68k, 15-slot, PlayerPRO 4)", 371,
     "Separate STRS 0, 64B PRFN 128, Desert tileset & Data Solids", "playerpro4"),
    ("5.1", "v5.1", "1998-06-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68k, 15-slot, PlayerPRO 4)", 380,
     "Custom races/castes (Data Race / Data Caste) & 5.x engine", "playerpro4"),
    ("5.1.5", "v5.1.5", "1998-10-15T12:00:00-0600",
     "THINK C 6 / Symantec 7 (68k, 15-slot, PlayerPRO 4)", 418,
     "Snow tileset, per-scenario Data Spell/Race/Caste & final THINK C release", "playerpro4"),
    ("6.1.2", "v6.1.2", "1999-04-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (CODE 1 + The Family Jewels + PlayerPRO 5)", 308,
     "CodeWarrior 68k Far port, The Family Jewels split & PlayerPRO 5 (MADH)", "playerpro5"),
    ("6.2", "v6.2", "1999-08-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (CODE 1 + PlayerPRO 5)", 311,
     "20-deep AP subroutine call stack, opcodes 76-78/105/111-112 & new spell FX", "playerpro5"),
    ("7.0.4", "v7.0.4", "2000-03-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (CODE 1 + PlayerPRO 5)", 333,
     "Myriad Myr* portability wrappers, stat cap 30 & extended attacks/round", "playerpro5"),
    ("7.0.9", "v7.0.9", "2000-06-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (Divine Right DVRT + PlayerPRO 5)", 339,
     "Divine Right 7.0.9 developer/scenario-testing engine extensions", "playerpro5"),
    ("7.1.2", "v7.1.2", "2000-10-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (CODE 1 + PlayerPRO 5)", 333,
     "Realmz Update Gems 1-7, 6000-entry journal & final 640x480 release", "playerpro5"),
    ("8.0.7-beta", "v8.0.7-beta", "2002-04-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (CODE 1+2, 800x600, SFX only)", 331,
     "800x600 widescreen UI overhaul, QuickInfo bar & PlayerPRO removal", None),
    ("8r1", "v8r1", "2002-06-15T12:00:00-0600",
     "CodeWarrior 68k Far-Model (CODE 1+2, 800x600, SFX only)", 331,
     "Final Classic Mac 68k release (Realmz 8.0.7 r1)", None),
]

TEXT_EXTS = {".c", ".h", ".md", ".txt", ".json"}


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


def copy_file_normalized(src: Path, dst: Path) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    if src.suffix.lower() in TEXT_EXTS:
        data = src.read_bytes().replace(b"\r\n", b"\n").replace(b"\r", b"\n")
        dst.write_bytes(data)
    else:
        shutil.copy2(src, dst)


def copy_tree_normalized(src: Path, dst: Path) -> None:
    if not src.exists():
        return
    for item in sorted(src.rglob("*")):
        if item.is_file():
            rel = item.relative_to(src)
            copy_file_normalized(item, dst / rel)


def clear_working_tree(repo_dir: Path) -> None:
    for child in list(repo_dir.iterdir()):
        if child.name == ".git":
            continue
        if child.is_dir():
            shutil.rmtree(child)
        else:
            child.unlink()


def find_diff_doc(ver_dir: Path) -> Path | None:
    diffs = sorted(ver_dir.glob("DIFF_VS_*.md"))
    if diffs:
        return diffs[0]
    mp = ver_dir / "docs" / "match_progress.md"
    if mp.exists():
        return mp
    return None


def extract_diff_excerpt(doc_path: Path | None, max_lines: int = 28) -> str:
    if not doc_path or not doc_path.exists():
        return ""
    lines = doc_path.read_text(encoding="utf-8", errors="replace").splitlines()
    picked = []
    for line in lines:
        s = line.strip()
        if not s:
            if picked and picked[-1] != "":
                picked.append("")
            continue
        picked.append(line)
        if len(picked) >= max_lines:
            break
    return "\n".join(picked).strip()


def build_readme(ver: str, idx: int, total: int, compiler_era: str, func_count: int, ppro_lib: str | None) -> str:
    ppro_line = f"`libs/{ppro_lib}/`" if ppro_lib else "None (Sound Manager SFX only)"
    history_rows = []
    for r_ver, r_tag, r_date, r_era, r_fns, r_head, _ in RELEASES[: idx + 1]:
        year = r_date[:4]
        history_rows.append(f"| `{r_tag}` | {year} | {r_fns} | {r_head} |")
    history_table = "\n".join(history_rows)

    return f"""# Realmz Source Reconstruction (`{ver}`)

Chronological C89 source-code lineage of **Realmz** (originally by Tim Phillips / Fantasoft, 1994–2002), reconstructed from original Classic Mac 68k binaries and verified against Systemless differential oracles in [realmz-decomp](https://github.com/iSynic/realmz-decomp).

## Current Snapshot (`{ver}` — Commit {idx + 1} / {total})

- **Compiler / Era**: {compiler_era}
- **Reconstructed Game Functions**: {func_count}
- **Audio Library**: {ppro_line}
- **Layout**:
  - `src/` — Reconstructed C89 game source
  - `project/` — THINK C 5.0.1 unified segment wrappers
  - `resources/` — Non-CODE Classic Mac resource fork (`Realmz_resources.rsrc`) + `manifest.json`
  - `docs/RELEASE_NOTES.md` — Binary diff & reconstruction notes for this release

## Reconstructed Lineage (So Far)

| Tag | Year | Functions | Milestone |
|---|---:|---:|---|
{history_table}

## License

Preserved for historical research and non-commercial reconstruction under **CC BY-NC-SA 4.0** (see `LICENSE`). Original game assets and design © Tim Phillips / Fantasoft.
"""


def main() -> None:
    ap = argparse.ArgumentParser(description="Export chronological 23-version Realmz lineage Git repo.")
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
    ap.add_argument("--push", action="store_true", help="Push main and all tags to origin after export")
    args = ap.parse_args()

    out_dir: Path = args.out.resolve()
    if out_dir.exists():
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    run_git(out_dir, ["init", "-b", "main"])
    run_git(out_dir, ["config", "core.autocrlf", "false"])
    run_git(out_dir, ["config", "user.name", "iSynic"])
    run_git(out_dir, ["config", "user.email", "isynic@users.noreply.github.com"])
    if args.remote:
        run_git(out_dir, ["remote", "add", "origin", args.remote])

    license_src = REPO_ROOT / "LICENSE"
    total = len(RELEASES)

    for idx, (ver, tag, rel_date, compiler_era, func_count, headline, ppro_lib) in enumerate(RELEASES):
        ver_dir = REPO_ROOT / "versions" / ver
        if not ver_dir.exists():
            raise SystemExit(f"Missing version directory: {ver_dir}")

        clear_working_tree(out_dir)

        # Core root files
        if license_src.exists():
            copy_file_normalized(license_src, out_dir / "LICENSE")
        (out_dir / "README.md").write_text(
            build_readme(ver, idx, total, compiler_era, func_count, ppro_lib),
            encoding="utf-8",
            newline="\n",
        )
        (out_dir / ".gitattributes").write_text(
            "* text=auto eol=lf\n*.rsrc binary\n",
            encoding="utf-8",
            newline="\n",
        )

        # Source + project wrappers
        copy_tree_normalized(ver_dir / "src", out_dir / "src")
        copy_tree_normalized(ver_dir / "project", out_dir / "project")

        # Resources (canonical filename so Git tracks deltas cleanly)
        rsrc_dir = ver_dir / "resources"
        if rsrc_dir.exists():
            for item in sorted(rsrc_dir.iterdir()):
                if item.is_file():
                    if item.suffix.lower() == ".rsrc":
                        copy_file_normalized(item, out_dir / "resources" / "Realmz_resources.rsrc")
                    else:
                        copy_file_normalized(item, out_dir / "resources" / item.name)

        # PlayerPRO standalone library for the exact eras that shipped it
        if ppro_lib:
            copy_tree_normalized(REPO_ROOT / "libs" / ppro_lib, out_dir / "libs" / ppro_lib)

        # Release notes / forensic diff doc
        diff_doc = find_diff_doc(ver_dir)
        if diff_doc:
            copy_file_normalized(diff_doc, out_dir / "docs" / "RELEASE_NOTES.md")
        mp_json = ver_dir / "docs" / "match_progress.json"
        if mp_json.exists():
            copy_file_normalized(mp_json, out_dir / "docs" / "match_progress.json")

        # Commit with historical release date
        excerpt = extract_diff_excerpt(diff_doc)
        commit_msg = (
            f"Realmz {ver} - {headline}\n\n"
            f"Era: {compiler_era}\n"
            f"Functions: {func_count}\n"
            f"Audio lib: {ppro_lib if ppro_lib else 'None (Sound Manager SFX)'}\n"
            f"Source: https://github.com/iSynic/realmz-decomp (versions/{ver})\n"
        )
        if excerpt:
            commit_msg += f"\n---\n{excerpt}\n"

        date_env = {
            "GIT_AUTHOR_DATE": rel_date,
            "GIT_COMMITTER_DATE": rel_date,
        }
        run_git(out_dir, ["add", "-A"])
        run_git(out_dir, ["commit", "-m", commit_msg], env=date_env)
        run_git(
            out_dir,
            ["tag", "-a", tag, "-m", f"Realmz {ver}: {headline}"],
            env=date_env,
        )
        print(f"[{idx + 1:2d}/{total}] Committed & tagged {tag:12s} ({rel_date[:10]}) - {headline}")

    print(f"\nExported {total} chronological commits to: {out_dir}")
    if args.push:
        print("Pushing main and tags to origin...")
        run_git(out_dir, ["push", "-u", "origin", "main", "--tags"])
        print("Push complete.")


if __name__ == "__main__":
    main()
