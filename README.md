# Realmz Decompilation (`realmz-decomp`)

A C89 source reconstruction and automated **THINK C 5.0.1** byte-matching pipeline for Classic 68020 Macintosh **Realmz** by Tim Phillips / Fantasoft, supporting both **Realmz 1.2.2** and **Realmz 2.0.4** under `versions/`:

- **`versions/1.2.2/`** — **Realmz 1.2.2** (1994): all **227 / 227 (100.0%)** game functions across all 11 game `CODE` segments (`CODE 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 15`) are decompiled, renamed in Ghidra, compiled cleanly with headless **THINK C 5.0.1** inside [Systemless](https://github.com/fuzziqersoftware/resource_dasm), and regression-tested.
- **`versions/2.0.4/`** — **Realmz 2.0.4**: all **241 / 241 (100.0%)** game functions across all 12 game `CODE` segments (`CODE 2..12, 17`, including the new `CODE 17` offscreen `GWorld` 3D dungeon renderer) are decompiled, compiled cleanly with headless **THINK C 5.0.1**, and regression-tested.

---

## Multi-Version Match Summary

| Metric | Realmz 1.2.2 (`versions/1.2.2/`) | Realmz 2.0.4 (`versions/2.0.4/`) |
|---|---|---|
| **Total Game Functions Decompiled** | **227 / 227 (100.0%)** across 11 `CODE` segments | **241 / 241 (100.0%)** across 12 `CODE` segments |
| **Original Game Code Size** | **208,256 B** | **258,888 B** |
| **Exact 100.00% Non-CREL/JT Byte Parity** | **131 / 227** functions (**57.7%**) + `CODE 1` | **148 / 241** functions (**61.4%**) + `CODE 1` |
| **100% Instruction Parity (incl. PC-rel / SANE)** | **158 / 227** (**69.6%**) | **167 / 241** (**69.3%**) |
| **Semantically Exact Compiling Matches (Opt Delta)** | **69 / 227** (**0 pending**) | **74 / 241** (**0 pending**) |
| **Runtime Libraries Identified** | `CODE 1` (`__Startup__`), `CODE 13` (`MacTraps`), `CODE 16` (`ANSI`) | `CODE 1` (`__Startup__`), `CODE 13` (`ANSI`), `CODE 14` (`MacTraps`) |
| **`belowA5` Globals Block** | 72,292 B (162 verified globals) | 179,248 B (in-memory item cache, 210B monsters, 3D tables) |
| **Automated Regression Suite** | `tools/test_pipeline.py` (22 tests) | `tools/test_v204.py` (14 tests, all 12 segments + C89/32KB checks) |

---

## Realmz 2.0.4 Per-Segment Breakdown

| Segment | Size (B) | Functions | Exact 100% | PC-rel / SANE Exact | Opt-Delta / Semantic | Source Files |
|---|---:|---:|---:|---:|---:|---|
| **CODE 1** (`__Startup__`) | 1,214 | Runtime | 1,198/1,198 B | — | — | Verified in `tools/test_v204.py` |
| **CODE 2** (`actionpicker`, `attack*`, `beast`, `booty`, `buttonchoice`) | 27,072 | **10 / 10** | 5 | 1 | 4 | `versions/2.0.4/src/code02_{a,b}_*` |
| **CODE 3** (`castspell`, `combat`, `combatmap`, `check*`, `shopchoice`) | 32,302 | **20 / 20** | 5 | 1 | 14 | `versions/2.0.4/src/code03_{a,b,c,d}_*` |
| **CODE 4** (`combatchoice`, `combatsetup`, `Display`, `thiefenc`, `encounter*`) | 31,150 | **14 / 14** | 9 | 2 | 3 | `versions/2.0.4/src/code04_{a,b}_*` |
| **CODE 5** (`fileprep`, `HandleMenuChoice`, `getup`, `getscroll`, `iconselect`) | 21,576 | **20 / 20** | 16 | 0 | 4 | `versions/2.0.4/src/code05_{a,b,c}_*` |
| **CODE 6** (`items`, `loadsavedgame`, `loaditem`, `makescroll`, `showmap`) | 23,842 | **16 / 16** | 10 | 0 | 6 | `versions/2.0.4/src/code06_{a,b}_*` |
| **CODE 7** (`preferences`, `moveicon`, `scrollitems`, `newcharacter`, `newland`) | 30,720 | **30 / 30** | 20 | 4 | 6 | `versions/2.0.4/src/code07_{a,b,c}_*` |
| **CODE 8** (`partyselect`, `resolvespell`, `pickportrait`, `picklock`, `removeitem`) | 19,158 | **22 / 22** | 18 | 2 | 2 | `versions/2.0.4/src/code08_{segment,part2}.c` |
| **CODE 9** (`savegame`, `shoploop`, `initscenario`, `shareware`, `openshop`, `warn`) | 15,048 | **27 / 27** | 12 | 1 | 14 | `versions/2.0.4/src/code09_{segment,part2}.c` |
| **CODE 10** (`showresults`, `ShowStats`, `Spellselect`, `swap`, `temple`, `threed`) | 27,500 | **25 / 25** | 11 | 4 | 10 | `versions/2.0.4/src/code10_{a,b}_*` |
| **CODE 11** (`MenuInit`, `viewcharacter`, `wear`, `FadeScreen`, HUD updaters) | 13,040 | **26 / 26** | 21 | 2 | 3 | `versions/2.0.4/src/code11_{a,b}_*` |
| **CODE 12** (`ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `sound`) | 10,194 | **26 / 26** | 17 | 2 | 7 | `versions/2.0.4/src/code12_{segment,part2}.c` |
| **CODE 17** (`GWorldInit`, `Render`, `SetViewVariables`, `UpdateWindow`, `updatecompass`) | 7,286 | **5 / 5** | 4 | 0 | 1 | `versions/2.0.4/src/code17_segment.c` |

## Realmz 1.2.2 Per-Segment Breakdown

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

### Realmz 2.0.4
- **[`versions/2.0.4/docs/diff_204_vs_122_modern.md`](versions/2.0.4/docs/diff_204_vs_122_modern.md)** — Complete Realmz 2.0.4 architecture (16 `CODE` resources, 179,248-byte `belowA5` globals, `CODE 17` 3D `GWorld` renderer) and **1.2.2 → 2.0.4 → 8.x (Classic)** structural & gameplay comparison.
- **[`versions/2.0.4/docs/match_progress.md`](versions/2.0.4/docs/match_progress.md)** & **[`versions/2.0.4/docs/match_progress.json`](versions/2.0.4/docs/match_progress.json)** — Full 241/241 per-segment and per-function byte-matching ledger.
- **[`versions/2.0.4/docs/match_122_hints.json`](versions/2.0.4/docs/match_122_hints.json)** & **[`versions/2.0.4/docs/function_map.md`](versions/2.0.4/docs/function_map.md)** — 1.2.2-to-2.0.4 function similarity map and binary boundaries.

### Realmz 1.2.2
- **[`versions/1.2.2/docs/diff_122_vs_modern.md`](versions/1.2.2/docs/diff_122_vs_modern.md)** — Complete Realmz 1.2.2 architecture (`CODE` map, 72,292-byte `belowA5` globals layout, HFS file formats, Toolbox resource IDs) and diff against later versions (2.0.4 / 8.x Classic / `realmz-main`).
- **[`versions/1.2.2/docs/match_progress.md`](versions/1.2.2/docs/match_progress.md)** & **[`versions/1.2.2/docs/match_progress.json`](versions/1.2.2/docs/match_progress.json)** — Full 227/227 per-segment and per-function byte-matching ledger.
- **[`versions/1.2.2/docs/globals_map.json`](versions/1.2.2/docs/globals_map.json)**, **[`versions/1.2.2/docs/function_map.md`](versions/1.2.2/docs/function_map.md)**, & **[`versions/1.2.2/docs/compiler_fingerprint.json`](versions/1.2.2/docs/compiler_fingerprint.json)**.

---

## Repository Structure

```text
versions/
  1.2.2/
    src/                      Decompiled 1.2.2 C89 sources (227/227 funcs, < 32 KB per .c file)
    docs/                     1.2.2 architecture guide, 227/227 progress ledger & global map
  2.0.4/
    src/                      Decompiled 2.0.4 C89 sources (241/241 funcs, < 32 KB per .c file)
    docs/                     2.0.4 architecture & 1.2.2->2.0.4->8.x Classic diff, 241/241 ledger
tools/
  build_thinkc5.py            Headless THINK C 5.0.1 multi-segment build driver via Systemless
  match_segment.py            Per-function non-CREL/JT byte matcher (handles switch JTs & SANE pools)
  diff_func_disasm.py         Normalized 68k instruction-level SequenceMatcher differ
  segment_diff.py             CREL- and JT-masked binary diffing utilities
  thinkc_unpack.py            Resource fork / CODE / DATA 0 RLE / DREL 0 / CREL unpacker
  thinkc_to_elf.py            Relocated 68k ELF builder for Ghidra import
  ghidra_mcp.py               Warm Ghidra 12.2 bridge for decompilation, xrefs, and symbol syncing
  test_pipeline.py            22-test Realmz 1.2.2 automated regression suite
  test_v204.py                Realmz 2.0.4 automated regression suite (all 12 game segments)
```

---

## Running Verification

> **Note:** No copyrighted game binaries, data files, or THINK C binaries are included in this repository (`Ref/`, `extracted/`, `extracted_*/`, and `build/` are gitignored).

To run the full verification pipeline locally, place the Realmz 1.2.2 / 2.0.4 resource forks, THINK C 5.0.1 (`Ref/THINKC/`), and the Systemless CLI oracle in their configured paths, unpack the reference segments, and run:

```powershell
python tools/thinkc_unpack.py
python -m unittest discover -s tools -p "test_*.py" -v
```

To compile and diff a single 2.0.4 segment (for example, `CODE 9`):

```powershell
python tools/match_segment.py --extracted-dir extracted_204 --seg 9 `
  --src versions/2.0.4/src/code09_segment.c --src2 versions/2.0.4/src/code09_part2.c `
  --stubs versions/2.0.4/src/code09_stubs.c --spec versions/2.0.4/src/code09_spec.json `
  --out build/v204/code09_out.rsrc
```
