# Realmz Decompilation (`realmz-decomp`)

A C89 source reconstruction and automated **THINK C 5.0.1** / **Metrowerks CodeWarrior 68k** analysis & build pipeline for Classic 68020 Macintosh **Realmz** by Tim Phillips / Fantasoft, covering **6 complete versions** (**1,953 / 1,953 functions total**) under `versions/`:

- **`versions/1.2.2/`** — **Realmz 1.2.2** (1994): all **227 / 227 (100.0%)** game functions across all 11 game `CODE` segments (`CODE 2..11, 15`) are decompiled, renamed in Ghidra, compiled cleanly as a bootable unified Classic Mac app with headless **THINK C 5.0.1** inside [Systemless](https://github.com/benletchford/systemless), oracle-verified, and regression-tested.
- **`versions/2.0.4/`** — **Realmz 2.0.4**: all **241 / 241 (100.0%)** game functions across all 12 game `CODE` segments (`CODE 2..12, 17`, including the new `CODE 17` offscreen `GWorld` 3D dungeon renderer) are decompiled, compiled as a bootable unified app, oracle-verified, and regression-tested.
- **`versions/3.3/`** — **Realmz 3.3**: all **377 / 377 (100.0%)** game functions across all 14 game `CODE` segments (`CODE 2..12, 14, 15, 16`, including the PlayerPRO / MADLibrary MOD music engine in `CODE 16`, expanded 3D `GWorld` + preferences/orderform in `CODE 14`, `scrolltext` + 16.7 KB `newland` in `CODE 7`, and fog-of-war land maps) are decompiled, compiled as a bootable unified app, oracle-verified (11-checkpoint *City of Bywater* playthrough), and regression-tested.
- **`versions/4.1.2/`** — **Realmz 4.1.2**: all **382 / 382 (100.0%)** game functions across all 14 game `CODE` segments (`CODE 2..12, 14, 15, 16` — **311 identical**, **66 modified**, and **5 brand-new** vs `3.3`, introducing the 6-attribute system, ascending AC, point-buy spell selection, `:Data Files:Custom Names` spell/race editors, old-format character converter, and *Realmz of Arcana* / PC Editor 4.0 support) are reconstructed, compiled cleanly into a bootable unified Classic Mac app, and Systemless oracle-verified (`0.000%` exact title match).
- **`versions/5.1.5/`** — **Realmz 5.1.5** (1998, final pure-68k THINK C / Symantec C release): all **418 / 418 (100.0%)** game functions across all 15 game `CODE` segments (`CODE 2..11, 13..17` — **184 identical**, **182 modified**, and **52 brand-new** vs `4.1.2`, introducing the 872-byte `CharRecord` with 13 career statistics & age groups, data-driven `Data Race`/`Data Caste` tables, 40-byte `TileDef` tilesets, 18-NPC `holdover`, simultaneous AoE spell animations, and scenario installer/uninstaller) are reconstructed, compiled cleanly into a bootable unified Classic Mac app (5.91 MB), and Systemless oracle-verified (`0.000%` exact title match + all 6 starter characters loaded).
- **`versions/6.1.2/`** — **Realmz 6.1.2** (1999, first **Metrowerks CodeWarrior 68k Far-Model** release): all **308 / 308 (100.0%)** MacsBug-named game functions (unpacked from single flat `CODE 1` + compressed `DATA 0` via `tools/cw68k_unpack.py`, with external 7.25 MB `:Data Files:The Family Jewels` resources, ColorGammaLib, QuickTime/GWorld `movie` viewer, `Data CI` contact info, 30-caste browser, `Data RI` restrictions, and `showrange`/`showque`) are reconstructed, compiled cleanly into a bootable unified 68k app (548 KB), and Systemless oracle-verified (`99.962%` pixel-identical title screen, 0 errors).
- **`libs/playerpro4/`** — **Standalone 68k PlayerPRO 4 / MADLibrary**: isolated, zero-dependency C89 reconstruction of Antoine Rosset's lost 68k tracker music engine (**94 functions**, 8 modular `.c` files + `include/PlayerPRO4.h`), preserved for **THINK C**, **CodeWarrior 68k**, and **Retro68K**.

> **Want to build or verify from source?** See **[`BUILD.md`](BUILD.md)** for the <1-second host C89 pre-checker, headless THINK C 5.0.1 unified application builder, Systemless boot-tester & oracle differ, binary-truth verifier, manual Classic Mac IDE instructions, and the 52-test regression suite.

---

## Multi-Version Match Summary (**1,953 / 1,953 Functions**)

| Metric | Realmz 1.2.2 | Realmz 2.0.4 | Realmz 3.3 | Realmz 4.1.2 | Realmz 5.1.5 | Realmz 6.1.2 |
|---|---|---|---|---|---|---|
| **Compiler** | THINK C 5.0.1 | THINK C 5.0.1 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | **CodeWarrior 68k Far** |
| **Game Functions** | **227 / 227** (11 segs) | **241 / 241** (12 segs) | **377 / 377** (14 segs) | **382 / 382** (14 segs) | **418 / 418** (15 segs) | **308 / 308** (MacsBug) |
| **Original Game Code** | **208,256 B** | **258,888 B** | **334,912 B** | **339,134 B** | **367,722 B** | **398,560 B** (`CODE 1`) |
| **Exact / Diff Parity** | 131 exact / 158 instr | 148 exact / 167 instr | 139 exact / 181 instr | 311 id / 66 mod / 5 new | 184 id / 182 mod / 52 new | 308 MacsBug-named (95% ≈ 8.x) |
| **Compiling Coverage** | **227 / 227** (0 pending) | **241 / 241** (0 pending) | **377 / 377** (0 pending) | **382 / 382** (60/60 TUs) | **418 / 418** (60/60 TUs) | **308 / 308** (60/60 TUs) |
| **`belowA5` Globals** | 72,292 B | 179,248 B | 234,658 B | 234,480 B | 253,236 B | 258,024 B (`aboveA5` Far) |
| **Unified Build & Oracle** | **PASS** (3.41 MB, 0.000%) | **PASS** (3.95 MB, 0.000%) | **PASS** (5.27 MB, 11-step) | **PASS** (5.33 MB, 0.000%) | **PASS** (5.91 MB, 0.000%) | **PASS** (548 KB, 99.96%) |
| **Verification** | `test_pipeline.py` (22) | `test_v204.py` (14) | `test_v33.py` (16) | `oracle_diff.py 4.1.2` | `oracle_diff.py 5.1.5` | `oracle_diff.py 6.1.2` |

---

## Realmz 3.3 Per-Segment Breakdown (**377 / 377**)

| Segment | Size (B) | Functions | Exact 100% | PC-rel Exact | Semantic / Opt-Delta | Source Files |
|---|---:|---:|---:|---:|---:|---|
| **CODE 1** (`__Startup__`) | 1,234 | Runtime | THINK C 6/7 | — | — | 1,234 B vs THINK C 5.0.1 1,214 B |
| **CODE 13** (`ANSI`) | 26,872 | Runtime | Library exact | — | — | THINK C 6/7 ANSI library (0 CRELs) |
| **CODE 2** (`actionpicker`, `attack*`, `booty`, `checkpirate*`, `registergame`) | 30,478 | **10 / 10** | 4 | 0 | 6 | `versions/3.3/src/code02_{a,b}_*` |
| **CODE 3** (`castspell`, `center*`, `check*`, `shopchoice`, `chooseclass`) | 24,868 | **19 / 19** | 5 | 1 | 13 | `versions/3.3/src/code03_{a1,a2,b,c}_*` |
| **CODE 4** (`combat`, `combatinfo`, `combatchoice`, `Display`, `drawbody`) | 30,492 | **9 / 9** | 5 | 1 | 3 | `versions/3.3/src/code04_{a,b,c}_*` |
| **CODE 5** (`combatmap`, `fileprep`, `getchoice`, `getup`, `HandleMenuChoice`) | 29,384 | **23 / 23** | 16 | 1 | 6 | `versions/3.3/src/code05_{a,b,c,d}_*` |
| **CODE 6** (`items`, `killbody`, `levelup`, `loadsavedgame`, `makescroll`, `showmap`) | 24,384 | **15 / 15** | 10 | 0 | 5 | `versions/3.3/src/code06_{a,b}_*` |
| **CODE 7** (`modify`, `itemcost`, `moveicon`, `moveparty`, `scrolltext`, `newland`) | 24,286 | **7 / 7** | 6 | 0 | 1 | `versions/3.3/src/code07_{a,b}_*` |
| **CODE 8** (`movemonster`, `newcharacter`, `partyselect`, `pick*`, `resolvespell`) | 27,252 | **25 / 25** | 15 | 3 | 7 | `versions/3.3/src/code08_{a,b,c}_*` |
| **CODE 9** (`savegame`, `saveland`, `shoploop`, `initscenario`, `shareware`, `iteminfo`) | 16,624 | **28 / 28** | 13 | 1 | 14 | `versions/3.3/src/code09_{segment,part2}.c` |
| **CODE 10** (`showresults`, `ShowStats`, `Spellselect`, `swap`, `temple`, `threed`) | 30,266 | **25 / 25** | 11 | 4 | 10 | `versions/3.3/src/code10_{a,b}_*` |
| **CODE 11** (`MenuInit`, `movecalc`, `scrollitems`, `viewcharacter`, `wear`, HUD) | 22,728 | **53 / 53** | 25 | 17 | 11 | `versions/3.3/src/code11_{a,b,c}_*` |
| **CODE 12** (`ToolBoxInit`, `realmz_main`, `MainLoop`, `sound`, `selectmusic`, `music`) | 11,548 | **18 / 18** | 6 | 4 | 8 | `versions/3.3/src/code12_{segment,part2}.c` |
| **CODE 14** (`beast`, `GWorldInit`, `HideMenuBar`, `Render`, `preferences`, `orderform`) | 18,548 | **19 / 19** | 10 | 1 | 8 | `versions/3.3/src/code14_{a,b}_*` |
| **CODE 15** (`bodycount`, `updatenpcmenu`, `checkcomputer`, `combatsetup`, `destroymonster`, MacTraps) | 16,906 | **35 / 35** | 4 | 0 | 31 | `versions/3.3/src/code15_{a,b,c}_*` |
| **CODE 16** (`thiefenc`, `encounter*`, `fade_gamma`, `show_splash`, PlayerPRO / MADLibrary) | 27,148 | **91 / 91** | 9 | 9 | 73 | `versions/3.3/src/code16_{a,b,c,d,e}_*` |

## Realmz 2.0.4 Per-Segment Breakdown (**241 / 241**)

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

## Realmz 1.2.2 Per-Segment Breakdown (**227 / 227**)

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

- **[`BUILD.md`](BUILD.md)** — Complete build & verification guide: <1s host C89 pre-check (`check_c89_host.py`), headless THINK C 5.0.1 unified app builds (`build_unified_app.py`), Systemless boot-testing (`boot_realmz.py`), manual Classic Mac IDE builds (THINK C 5/6/7, CodeWarrior Pro, Retro68K), and the 52-test byte-matching suite.
- **[`libs/playerpro4/README.md`](libs/playerpro4/README.md)** — Standalone 68k **PlayerPRO 4 / MADLibrary** C89 library (94 functions, 8 modular `.c` files + `include/PlayerPRO4.h`, zero Realmz dependencies) for THINK C, CodeWarrior 68k, and Retro68K.

### Realmz 6.1.2
- **[`versions/6.1.2/DIFF_VS_515.md`](versions/6.1.2/DIFF_VS_515.md)** & **[`versions/6.1.2/docs/diff_vs_515.json`](versions/6.1.2/docs/diff_vs_515.json)** — Complete Realmz 6.1.2 (Metrowerks CodeWarrior 68k Far-Model) vs 5.1.5 analysis (308 MacsBug-named game functions, `:Data Files:The Family Jewels` external resource fork, ColorGammaLib, QuickTime/GWorld `movie` viewer, `Data CI` contact info, 30-caste browser, `Data RI` restrictions).
- **[`versions/6.1.2/docs/function_map.md`](versions/6.1.2/docs/function_map.md)** & **[`versions/6.1.2/docs/data0_strings_612.txt`](versions/6.1.2/docs/data0_strings_612.txt)**.

### Realmz 5.1.5
- **[`versions/5.1.5/DIFF_VS_412.md`](versions/5.1.5/DIFF_VS_412.md)** & **[`versions/5.1.5/docs/diff_vs_412.json`](versions/5.1.5/docs/diff_vs_412.json)** — Complete Realmz 5.1.5 vs 4.1.2 function diff (184 identical, 182 modified, 52 brand-new functions; 872-byte `CharRecord` with 13 career stats & age groups, `Data Race`/`Data Caste`, 40-byte `TileDef`, 18-NPC `holdover`, simultaneous AoE animations, scenario installer/uninstaller).
- **[`versions/5.1.5/docs/function_map.md`](versions/5.1.5/docs/function_map.md)**, **[`versions/5.1.5/docs/jt_symbol_map.txt`](versions/5.1.5/docs/jt_symbol_map.txt)**, & **[`versions/5.1.5/docs/compiler_fingerprint.json`](versions/5.1.5/docs/compiler_fingerprint.json)**.

### Realmz 4.1.2
- **[`versions/4.1.2/DIFF_VS_33.md`](versions/4.1.2/DIFF_VS_33.md)** & **[`versions/4.1.2/docs/diff_vs_33.json`](versions/4.1.2/docs/diff_vs_33.json)** — Complete Realmz 4.1.2 vs 3.3 function diff (311 identical, 66 modified, 5 brand-new functions; 6-attribute system, ascending AC, point-buy spell selection, `:Data Files:Custom Names` editors, old-format character converter, and *Realmz of Arcana* support).
- **[`versions/4.1.2/docs/function_map.md`](versions/4.1.2/docs/function_map.md)**, **[`versions/4.1.2/docs/jt_symbol_map.txt`](versions/4.1.2/docs/jt_symbol_map.txt)**, & **[`versions/4.1.2/docs/compiler_fingerprint.json`](versions/4.1.2/docs/compiler_fingerprint.json)**.

### Realmz 3.3
- **[`versions/3.3/docs/diff_33_vs_204.md`](versions/3.3/docs/diff_33_vs_204.md)** — Complete Realmz 3.3 architecture (17 `CODE` resources, 234,658-byte `belowA5` globals, PlayerPRO / MADLibrary MOD music engine, expanded `CODE 14` 3D `GWorld` + preferences/orderform, `scrolltext` + 16.7 KB `newland`) and **1.2.2 → 2.0.4 → 3.3 → 8.x (Classic) → `realmz-main`** evolution.
- **[`versions/3.3/docs/match_progress.md`](versions/3.3/docs/match_progress.md)** & **[`versions/3.3/docs/match_progress.json`](versions/3.3/docs/match_progress.json)** — Full 377/377 per-segment and per-function byte-matching ledger.
- **[`versions/3.3/docs/function_map.md`](versions/3.3/docs/function_map.md)** & **[`versions/3.3/docs/match_204_hints.json`](versions/3.3/docs/match_204_hints.json)** — Clean verified 377/377 function map and 2.0.4-to-3.3 similarity hints.

### Realmz 2.0.4
- **[`versions/2.0.4/docs/diff_204_vs_122_modern.md`](versions/2.0.4/docs/diff_204_vs_122_modern.md)** — Complete Realmz 2.0.4 architecture (16 `CODE` resources, 179,248-byte `belowA5` globals, `CODE 17` 3D `GWorld` renderer) and **1.2.2 → 2.0.4 → 8.x (Classic)** structural & gameplay comparison.
- **[`versions/2.0.4/docs/match_progress.md`](versions/2.0.4/docs/match_progress.md)** & **[`versions/2.0.4/docs/match_progress.json`](versions/2.0.4/docs/match_progress.json)** — Full 241/241 per-segment and per-function byte-matching ledger.
- **[`versions/2.0.4/docs/match_122_hints.json`](versions/2.0.4/docs/match_122_hints.json)** & **[`versions/2.0.4/docs/function_map.md`](versions/2.0.4/docs/function_map.md)** — 1.2.2-to-2.0.4 function similarity map and binary boundaries.

### Realmz 1.2.2
- **[`versions/1.2.2/docs/diff_122_vs_modern.md`](versions/1.2.2/docs/diff_122_vs_modern.md)** — Complete Realmz 1.2.2 architecture (`CODE` map, 72,292-byte `belowA5` globals layout, HFS file formats, Toolbox resource IDs) and diff against later versions (2.0.4 / 3.3 / 8.x Classic / `realmz-main`).
- **[`versions/1.2.2/docs/match_progress.md`](versions/1.2.2/docs/match_progress.md)** & **[`versions/1.2.2/docs/match_progress.json`](versions/1.2.2/docs/match_progress.json)** — Full 227/227 per-segment and per-function byte-matching ledger.
- **[`versions/1.2.2/docs/globals_map.json`](versions/1.2.2/docs/globals_map.json)**, **[`versions/1.2.2/docs/function_map.md`](versions/1.2.2/docs/function_map.md)**, & **[`versions/1.2.2/docs/compiler_fingerprint.json`](versions/1.2.2/docs/compiler_fingerprint.json)**.

---

## Repository Structure

Each version separates clean, community-facing **8.x-named C89 source files** (`src/`: `levelup.c`, `loadsavedgame.c`, `combatchoice.c`, `booty.c`, `items.c`, `newland.c`, `partyselect.c`, `wear.c`, `fade.c`, `GWorldInit.c`, `main.c`, `playerpro.c`, etc.) from the THINK C 5.0.1 segment verification drivers, stubs, and specs (`harness/`):

```text
BUILD.md                      Community build, boot-test, IDE, and verification guide
libs/
  playerpro4/                 Standalone 68k PlayerPRO 4 / MADLibrary (94 funcs, 8 .c files + PlayerPRO4.h)
versions/
  1.2.2/
    src/                      Clean 8.x-named C89 files + variables.h, prototypes.h, globals_1..3.c, mactraps_glue.c (227/227 funcs)
    project/                  Unified multi-segment seg*.c wrappers + segments.json (< 28 KB per segment)
    resources/                Build-ready Classic Mac UI/art/audio .rsrc (1,321 resources, CC BY-NC-SA 4.0) + manifest.json
    harness/                  THINK C 5.0.1 segment #include drivers, stubs, and specs
    docs/                     1.2.2 architecture guide, 227/227 progress ledger & global map
  2.0.4/
    src/                      Clean 8.x-named C89 files + variables.h, prototypes.h, globals_1..3.c, mactraps_glue.c (241/241 funcs)
    project/                  Unified multi-segment seg*.c wrappers + segments.json
    resources/                Build-ready Classic Mac UI/art/audio .rsrc (1,552 resources, CC BY-NC-SA 4.0) + manifest.json
    harness/                  THINK C 5.0.1 segment #include drivers, stubs, and specs
    docs/                     2.0.4 architecture & 1.2.2->2.0.4->8.x (Classic) diff, 241/241 ledger
  3.3/
    src/                      Clean 8.x-named C89 files + variables.h, prototypes.h, globals_1..3.c (377/377 funcs)
    project/                  Unified multi-segment seg*.c wrappers + segments.json
    resources/                Build-ready Classic Mac UI/art/audio .rsrc (1,750 resources, CC BY-NC-SA 4.0) + manifest.json
    harness/                  THINK C 5.0.1 segment #include drivers, stubs, and specs
    docs/                     3.3 architecture & 1.2.2->2.0.4->3.3->8.x (Classic)->realmz-main diff, 377/377 ledger
  4.1.2/
    src/                      Clean 8.x-named C89 files + charconvert_412.c, variables.h, prototypes.h, globals_1..3.c (382/382 funcs)
    project/                  Unified multi-segment seg*.c wrappers + segments.json
    resources/                Build-ready Classic Mac UI/art/audio .rsrc (1,746 resources, CC BY-NC-SA 4.0) + manifest.json
    DIFF_VS_33.md             Complete 4.1.2 vs 3.3 function classification & slice guide
    docs/                     4.1.2 function map, JT symbol map, compiler fingerprint & diff JSON
  5.1.5/
    src/                      Clean 8.x-named C89 files + new_515_seg*.c, variables.h, prototypes.h, globals_1..3.c (418/418 funcs)
    project/                  Unified multi-segment seg*.c wrappers + segments.json
    resources/                Build-ready Classic Mac UI/art/audio .rsrc (1,698 resources, CC BY-NC-SA 4.0) + manifest.json
    DIFF_VS_412.md            Complete 5.1.5 vs 4.1.2 function classification & slice guide
    docs/                     5.1.5 function map, JT symbol map, compiler fingerprint & diff JSON
  6.1.2/
    src/                      Clean 8.x-named C89 files + age.c, contactinfo.c, gammafade.c, movie.c, showque.c, showrange.c, etc. (308/308 funcs)
    project/                  Unified multi-segment seg*.c wrappers + segments.json
    resources/                Build-ready Classic Mac app .rsrc (107 resources, pairs with :Data Files:The Family Jewels, CC BY-NC-SA 4.0)
    DIFF_VS_515.md            Complete 6.1.2 (CW68k MacsBug) vs 5.1.5 classification & slice guide
    docs/                     6.1.2 MacsBug function map, DATA 0 string dump & diff JSON
tools/
  cw68k_unpack.py             Metrowerks CodeWarrior 68k Far-Model CODE 1 + DATA 0 decompressor, MacsBug extractor & ELF builder
  check_c89_host.py           Fast (<1s) host C89 syntax, type & cross-TU symbol pre-checker (MSVC/clang/gcc)
  build_unified_app.py        Headless unified multi-segment Classic Mac app builder (1.2.2, 2.0.4, 3.3, 4.1.2, 5.1.5, 6.1.2)
  boot_realmz.py              Headless Systemless boot-tester & PNG screenshot capture for built .rsrc apps
  oracle_diff.py              Automated side-by-side Systemless oracle playthrough & pixel/state differ (orig vs rebuilt)
  verify_binary_truth.py      Binary-truth auditor (Checks A–G: paths, buffer sizes, arity across all 410 funcs, split heap buffers)
  audit_unified.py            Cross-version unified-build static auditor (duplicate pointers, Pascal strings, row decays)
  mac_stubs/                  Lightweight Classic Mac Toolbox headers for host C89 pre-checking
  build_thinkc5.py            Headless THINK C 5.0.1 multi-segment build driver via Systemless
  match_segment.py            Per-function non-CREL/JT byte matcher (handles switch JTs & SANE pools)
  split_to_8x_layout.py       Splits segment units into 8.x-named src/*.c + thin harness/*.c drivers
  export_resources.py         Strips CODE/CREL/DATA/DREL to emit build-ready .rsrc + manifest.json
  diff_func_disasm.py         Normalized 68k instruction-level SequenceMatcher differ
  segment_diff.py             CREL- and JT-masked binary diffing utilities
  thinkc_unpack.py            Resource fork / CODE / DATA 0 RLE / DREL 0 / CREL unpacker
  thinkc_to_elf.py            Relocated 68k ELF builder for Ghidra import
  ghidra_mcp.py               Warm Ghidra 12.2 bridge for decompilation, xrefs, and symbol syncing
  test_pipeline.py            22-test Realmz 1.2.2 automated regression suite
  test_v204.py                14-test Realmz 2.0.4 automated regression suite (all 12 game segments)
  test_v33.py                 16-test Realmz 3.3 automated regression suite (all 14 game segments)
```

---

## License

This repository (including the reconstructed C89 source code and Classic Mac non-code UI/art/audio resources under `versions/*/resources/`) is distributed under the **Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International Public License (CC BY-NC-SA 4.0)** — the same license under which Tim Phillips / Fantasoft released the Realmz source code. See [`LICENSE`](LICENSE) for the full text.

> **Note:** THINK C 5.0.1 and compiled executable binaries (`Ref/`, `extracted/`, `extracted_*/`, and `build/`) are excluded via `.gitignore`.

---

## Quick Start: Building & Verification

See **[`BUILD.md`](BUILD.md)** for full instructions, including manual Classic Mac IDE setup (THINK C 5.0.1/6/7, CodeWarrior Pro on Mac OS 9, and Retro68K) and the standalone `libs/playerpro4/` music engine.

```bash
# 1. Fast (<1s) host C89 syntax & cross-TU symbol pre-check across all 6 versions (no THINK C needed)
python tools/check_c89_host.py --all

# 2. Build a unified, bootable Classic Mac 68k app headlessly (1.2.2, 2.0.4, 3.3, 4.1.2, 5.1.5, or 6.1.2)
python tools/build_unified_app.py 6.1.2

# 3. Run automated side-by-side Systemless oracle verification (original vs rebuilt)
python tools/oracle_diff.py 6.1.2

# 4. Run the binary-truth static auditor (paths, buffer sizes, split heap buffers, all-function arity)
python tools/verify_binary_truth.py

# 5. Run the full 52-test byte-matching regression suite (requires reference binaries + THINK C 5.0.1)
python tools/thinkc_unpack.py
python -m unittest discover -s tools -p "test_*.py" -v
```

To compile and diff a single 3.3 segment (for example, `CODE 9`):

```bash
python tools/match_segment.py --extracted-dir extracted_33 --seg 9 \
  --src versions/3.3/harness/code09_segment.c --src2 versions/3.3/harness/code09_part2.c \
  --stubs versions/3.3/harness/code09_stubs.c --spec versions/3.3/harness/code09_spec.json \
  --out build/v33/code09_out.rsrc
```
