# Realmz Decompilation (`realmz-decomp`)

A C89 source reconstruction and automated **THINK C 5.0.1** byte-matching pipeline for Classic 68020 Macintosh **Realmz** by Tim Phillips / Fantasoft, organized for multi-version support under `versions/`:

- **`versions/1.2.2/`** — **Realmz 1.2.2** (1994): all **227 / 227 (100.0%)** game functions across all 11 game `CODE` segments (`CODE 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 15`) are decompiled, renamed in Ghidra, compiled cleanly with headless **THINK C 5.0.1** inside [Systemless](https://github.com/fuzziqersoftware/resource_dasm), and regression-tested.
- **`versions/2.0.4/`** — **Realmz 2.0.4**: in progress.

---

## Realmz 1.2.2 Match Summary

| Metric | Result |
|---|---|
| **Total Game Functions Decompiled** | **227 / 227 (100.0%)** across 11 game `CODE` segments |
| **Rebuilt vs. Original Code Size** | **207,736 B** vs. **208,256 B** (**99.75%**) |
| **Exact 100.00% Non-CREL/JT Byte Parity** | **131 / 227** functions (**46,980 B**) + **`CODE 1`** (`1,198/1,198 B`, 100%) |
| **100% Instruction Parity (PC-rel `jsr`/`bsr` offset only)** | **27 / 227** functions (**29,884 B**) → **158 / 227 (69.6%)** at 100% instruction parity |
| **Semantically Exact Compiling Matches (THINK C 5.0.1 opt deltas)** | **69 / 227** functions (**0 pending / 0 unmatched**) |
| **Runtime Libraries Identified** | **`CODE 13`** (`MacTraps`, 334 B) & **`CODE 16`** (`ANSI`, 25,206 B — 50 thunks renamed) |
| **Verified `belowA5` Globals** | **162** synced across `versions/1.2.2/src/realmz_globals.h` and `versions/1.2.2/docs/globals_map.json` |
| **Automated Regression Suite** | **22 / 22 tests passing** (`tools/test_pipeline.py`) |

### Per-Segment Breakdown

| Segment | Size (B) | Functions | Exact 100% | PC-rel Exact | Opt-Delta / Semantic | Source Files |
|---|---:|---:|---:|---:|---:|---|
| **CODE 1** (`__Startup__`) | 1,214 | Runtime | 1,198/1,198 B | — | — | Verified in `tools/test_pipeline.py` |
| **CODE 2** (`attack*`, `beast`, `booty`, `cast*`, `buttonchoice`) | 32,228 | **14 / 14** | 6 | 2 | 6 | `versions/1.2.2/src/code02_a_*`, `versions/1.2.2/src/code02_b_*` |
| **CODE 3** (`combat`, `centerpict`, `change`, `check*`, `chooseclass`) | 13,856 | **14 / 14** | 7 | 3 | 4 | `versions/1.2.2/src/code03_segment.c`, `versions/1.2.2/src/code03_part2.c` |
| **CODE 4** (`combatchoice`, `combatsetup`, `combatmap`, `Display`, `delay`) | 25,058 | **12 / 12** | 5 | 2 | 5 | `versions/1.2.2/src/code04_a_*`, `versions/1.2.2/src/code04_b_*` |
| **CODE 5** (`items`, `HandleMenuChoice`, `encounter*`, `getup`, `flash*`) | 30,882 | **25 / 25** | 13 | 1 | 11 | `versions/1.2.2/src/code05_a_*`, `versions/1.2.2/src/code05_b_*`, `versions/1.2.2/src/code05_c_*` |
| **CODE 6** (`levelup`, `makescroll`, `loadsavedgame`, `showmap`, loaders) | 10,342 | **14 / 14** | 11 | 0 | 3 | `versions/1.2.2/src/code06_segment.c`, `versions/1.2.2/src/code06_part2.c` |
| **CODE 7** (`MenuInit`, `movecalc`, `moveicon`, `newland`, `picklock`) | 23,164 | **25 / 25** | 17 | 5 | 3 | `versions/1.2.2/src/code07_a_*`, `versions/1.2.2/src/code07_b_*` |
| **CODE 8** (`partyselect`, `resolvespell`, `pick*`, `removeitem`, `plot*`) | 14,638 | **18 / 18** | 10 | 5 | 3 | `versions/1.2.2/src/code08_segment.c`, `versions/1.2.2/src/code08_part2.c` |
| **CODE 9** (`savegame`, `initscenario`, `openshop`, `shareware`, `showresults`) | 13,258 | **25 / 25** | 14 | 2 | 9 | `versions/1.2.2/src/code09_segment.c`, `versions/1.2.2/src/code09_part2.c` |
| **CODE 10** (`ShowStats`, `spelllist`, `Spellselect`, `swap`, `temple`, `threed`) | 20,166 | **24 / 24** | 9 | 5 | 10 | `versions/1.2.2/src/code10_a_*`, `versions/1.2.2/src/code10_b_*` |
| **CODE 11** (`wear`, `FadeScreen`, HUD/party/item/spell updaters, `warn`) | 10,298 | **25 / 25** | 20 | 3 | 2 | `versions/1.2.2/src/code11_segment.c` |
| **CODE 15** (`ToolBoxInit`, `main`, `MainLoop`, `HandleEvent`, `shopchoice`, `sound`) | 14,366 | **31 / 31** | 19 | 7 | 5 | `versions/1.2.2/src/code15_segment.c`, `versions/1.2.2/src/code15_part2.c` |

---

## Documentation

- **[`versions/1.2.2/docs/diff_122_vs_modern.md`](versions/1.2.2/docs/diff_122_vs_modern.md)** — Complete Realmz 1.2.2 codebase architecture (`CODE` map, 72,292-byte `belowA5` globals layout, on-disk HFS file formats, Mac Toolbox resource IDs) and detailed structural/behavioral diff against modern Realmz (`realmz-orig` / `realmz-main`).
- **[`versions/1.2.2/docs/match_progress.md`](versions/1.2.2/docs/match_progress.md)** & **[`versions/1.2.2/docs/match_progress.json`](versions/1.2.2/docs/match_progress.json)** — Per-segment and per-function byte-matching ledger.
- **[`versions/1.2.2/docs/globals_map.json`](versions/1.2.2/docs/globals_map.json)** — Verified `belowA5` global addresses (`0x7FFEE59C..0x7FFFFFFF`), types, and struct offsets.
- **[`versions/1.2.2/docs/function_map.md`](versions/1.2.2/docs/function_map.md)** & **[`versions/1.2.2/docs/compiler_fingerprint.json`](versions/1.2.2/docs/compiler_fingerprint.json)** — Original binary function boundaries and THINK C 5.0.x compiler fingerprint.

---

## Repository Structure

```text
versions/
  1.2.2/
    src/
      realmz_globals.h        Shared 1.2.2 structs (CharRecord, MonsterRecord, ItemRecord, ...) & globals
      codeNN_*segment.c       Decompiled C89 source (all files < 32 KB for THINK C 5.0.1)
      codeNN_*stubs.c         Cross-segment stubs & globals compiled into CODE 3 alongside ANSI
      codeNN_*spec.json       Per-function offset/length verification specs
    docs/
      diff_122_vs_modern.md   Architecture guide & 1.2.2-vs-modern diff
      match_progress.*        Full 227/227 progress ledger
      globals_map.json        Verified belowA5 global map
  2.0.4/                      Realmz 2.0.4 decompilation (in progress)
tools/
  build_thinkc5.py        Headless THINK C 5.0.1 multi-segment build driver via Systemless
  match_segment.py        Per-function non-CREL/JT byte matcher (handles switch JTs & SANE pools)
  diff_func_disasm.py     Normalized 68k instruction-level SequenceMatcher differ
  segment_diff.py         CREL- and JT-masked binary diffing utilities
  thinkc_unpack.py        Resource fork / CODE / DATA 0 RLE / DREL 0 / CREL unpacker
  thinkc_to_elf.py        Relocated 68k ELF builder for Ghidra import
  ghidra_mcp.py           Warm Ghidra 12.2 bridge for decompilation, xrefs, and symbol syncing
  test_pipeline.py        22-test automated regression suite
```

---

## Running Verification

> **Note:** No copyrighted game binaries, data files, or THINK C binaries are included in this repository (`Ref/`, `extracted/`, `extracted_*/`, and `build/` are gitignored).

To run the full verification pipeline locally, place the Realmz 1.2.2 resource fork (`Ref/Realmz 1.2.2/Realmz 1.2.2.rsrc`), THINK C 5.0.1 (`Ref/THINKC/`), and the Systemless CLI oracle in their configured paths, unpack the reference segments, and run:

```powershell
python tools/thinkc_unpack.py
python -m unittest discover -s tools -p "test_*.py" -v
```

To compile and diff a single segment (for example, `CODE 6`):

```powershell
python tools/match_segment.py --segment 6 `
  --src versions/1.2.2/src/code06_segment.c --src2 versions/1.2.2/src/code06_part2.c `
  --stubs versions/1.2.2/src/code06_stubs.c --spec versions/1.2.2/src/code06_spec.json `
  --out build/code06_out.rsrc
```
