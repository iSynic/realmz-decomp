# Realmz 1.2.2 Byte-Matching Progress Ledger

Final verified summary of the THINK C 5.0.1 decompilation & byte-matching pipeline across all **11 game `CODE` segments** and **3 runtime/library `CODE` resources**.

## Summary

- **Total Decompiled & Verified**: **227 / 227 (100.0%)** game functions across all **11 game segments** (`CODE 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 15`, **208,256 B** original game code) + **`CODE 1`** (`1,198/1,198 B`, 100%)
- **Verified Exact 100.00% Non-CREL/JT Byte Parity**: **131 / 227** game functions (**46,980 B**) + **`CODE 1`** (`1,198 B`)
- **100.00% Instruction Parity (PC-rel `jsr`/`bsr` displacement only)**: **27** additional functions (**29,884 B**) -> **158 / 227 functions (69.6%, 76,864 B) at 100% instruction parity**
- **Semantically Exact Compiling Matches (THINK C 5.0.1 optimizer/regalloc deltas)**: **69 / 227** functions (all compiling cleanly with `CODE 1=OK` and pure C89 `< 31 KB` per `.c` file)
- **Verified `belowA5` Globals**: **162** globals synced across `versions/1.2.2/src/realmz_globals.h`, `versions/1.2.2/docs/globals_map.json`, and `build/ghidra_projects/Realmz122.gpr`
- **Runtime Thunks Renamed**: **50** `CODE 16` (`ANSI`) & `CODE 13` (`MacTraps`) jump-table thunks renamed in `Realmz122.gpr`, plus all 227 game functions named in Ghidra
- **Automated Regression Suite**: `tools/test_pipeline.py` covers all 11 game segments (227/227 functions) + `CODE 1`

---

## Per-Segment Breakdown

| Segment | Orig Size | Rebuilt Size | Functions | Exact 100.00% | Insn Parity (PC-rel) | Optimizer Delta | Source Files |
|---|---:|---:|---:|---:|---:|---:|---|
| **CODE 1** (`Main`) | 1,214 B | 1,214 B | Runtime | 1,198/1,198 B | — | — | Verified in `test_pipeline.py` |
| **CODE 13 / 16** (Runtime) | 25,540 B | — | 50 renamed | Library exact | — | — | `Realmz122.gpr` |
| **CODE 2** (`actionpicker`, `attack`/`attack2`, `beast`, `booty`, `buttonchoice`, `cansee`, `castspell`, `cast`) | 32,228 B | 32,086 B | **14 / 14** | **6** (6,210 B) | **2** (9,138 B) | **6** | `src/code02_a_segment.c`, `src/code02_b_segment.c` + `src/code02_b_part2.c` |
| **CODE 3** (`centerpict`, `combat`, `checkforenemy`, `checkkeypad`, `chooseclass`, `collide`, helpers) | 13,856 B | 13,698 B | **14 / 14** | **7** (4,176 B) | **1** (418 B) | **6** | `src/code03_segment.c` + `src/code03_part2.c` |
| **CODE 4** (`combatchoice`, `combatsetup`, `combatmap`, `combatupdate`/`2`, `Display`, `drawbody`, `delay`, `dropitem`) | 25,058 B | 24,992 B | **12 / 12** | **5** (1,140 B) | **2** (1,186 B) | **5** | `src/code04_a_segment.c`, `src/code04_b_segment.c` |
| **CODE 5** (`items`, `HandleMenuChoice`, `getup`, `getscroll`, `encounter`/`2`, `thiefenc`, `flashmessage`, `Gender`, `getselection`) | 30,882 B | 31,434 B | **25 / 25** | **13** (3,632 B) | **1** (936 B) | **11** | `src/code05_a_segment.c` + `part2.c`, `src/code05_b_segment.c`, `src/code05_c_segment.c` |
| **CODE 6** (`levelup`, `makescroll`, `loadsavedgame`, `killbody`, `showmap`, loaders) | 10,342 B | 10,292 B | **14 / 14** | **11** (5,634 B) | **0** | **3** | `src/code06_segment.c` + `src/code06_part2.c` |
| **CODE 7** (`MenuInit`, `picklock`, `movecalc`, `moveicon`, `movemonster`, `moveparty`, `Name`, `newcharacter`, `newland`, `number`) | 23,164 B | 22,782 B | **25 / 25** | **17** (3,380 B) | **1** (86 B) | **7** | `src/code07_a_segment.c` + `part2.c`, `src/code07_b_segment.c` + `part2.c` |
| **CODE 8** (`partyselect`, `partyloss`, `resolvespell`, `resist`, `removeitem`, `reduce`, `pick*`, `yesno`, `plot*`) | 14,638 B | 14,622 B | **18 / 18** | **10** (3,530 B) | **5** (6,860 B) | **3** | `src/code08_segment.c` + `src/code08_part2.c` |
| **CODE 9** (`savegame`, `saveland`, `initscenario`, `openshop`, `shareware`, `showresults`, `direction`, `scatter`, `Dialog*`, `show*`) | 13,258 B | 13,184 B | **25 / 25** | **14** (4,630 B) | **2** (1,472 B) | **9** | `src/code09_segment.c` + `src/code09_part2.c` |
| **CODE 10** (`Spellselect`, `swap`, `temple`, `threed`, `timeclick`, `spelllist`, `spelltargets`, `ShowStats`, `downbutton`/`upbutton`) | 20,166 B | 20,068 B | **24 / 24** | **9** (3,716 B) | **3** (4,398 B) | **12** | `src/code10_a_segment.c` + `part2.c`, `src/code10_b_segment.c` + `part2.c` |
| **CODE 11** (`wear`, `FadeScreen` suite, HUD/party/item/spell/fatigue updaters, `viewcharacter`, `checkdemo`, `warn`) | 10,298 B | 10,256 B | **25 / 25** | **20** (6,142 B) | **3** (3,146 B) | **2** | `src/code11_segment.c` |
| **CODE 15** (`ToolBoxInit`, `MainLoop`, `HandleEvent`, `openmain`, `shopchoice`, `scrollitems`, `openscenario`, `allocbuffers`, `sound`) | 14,366 B | 14,322 B | **31 / 31** | **19** (4,790 B) | **7** (2,244 B) | **5** | `src/code15_segment.c` + `src/code15_part2.c` |
| **Total (11 Game Segments)** | **208,256 B** | **207,736 B** | **227 / 227** | **131** (46,980 B) | **27** (29,884 B) | **69** | 16 compilation units (`src/code*.c`) |

---

## Notable Optimizer-Delta Findings (THINK C 5.0.1 vs. Original Build)

A recurring, well-characterized point-release optimizer difference accounts for the remaining non-100% functions across all 11 completed segments:
- In loops like `for (t = 0; t <= charnum; t++)`, the original Realmz 1.2.2 build hoists the loop bound (`charnum`) into `d6` and emits `muls.w d7, d0` without folding `t = 0` (`loadsavedgame` 703/707 insns, `killbody`, `showpartyinfo`, `updatespec`, `updateitems`, `order`, `takegold`, `ShowStats`).
- THINK C 5.0.1 (`CNFG[13] |= 0x80`) folds `t = 0` into `movea.l #&c, a4` and re-reads `charnum` in the loop footer, and occasionally chooses different `a2..a4`/`d3..d7` register coloring or local frame slot ordering in large multi-branch routines (`combatchoice`, `newland`, `booty`, `items`, `shopchoice`).

See `versions/1.2.2/docs/diff_122_vs_modern.md` for the full architectural and gameplay comparison against later Realmz versions (2.0.4, 8.x Classic, and `realmz-main`).
