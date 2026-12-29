# Realmz 2.0.4 Byte-Match Progress Ledger

Final verified summary of the **THINK C 5.0.1** decompilation & byte-matching pipeline for **Realmz 2.0.4** across all **12 game `CODE` segments** and **3 runtime/library `CODE` resources**. Generated alongside [match_progress.json](match_progress.json) and [match_122_hints.json](match_122_hints.json).

## Summary

- **Total Decompiled & Verified**: **241 / 241 (100.0%)** game functions across all **12 game segments** (`CODE 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 17`, **258,888 B** original game code) + **`CODE 1`** (`1,198/1,198 B`, 100%)
- **Verified Exact 100.00% Non-CREL/JT Byte Parity**: **148 / 241** game functions (**61.4%**) + **`CODE 1`** (`1,198 B`)
- **100.00% Instruction Parity (PC-rel `jsr`/`bsr` offset or 2B SANE mantissa only)**: **19** additional functions → **167 / 241 functions (69.3%) at 100% instruction parity**
- **Semantically Exact Compiling Matches (THINK C 5.0.1 optimizer/regalloc deltas)**: **74 / 241** functions (**0 pending / 0 unmatched**; all compiling cleanly with `CODE 1=OK`, pure C89, `< 31 KB` per `.c` file)
- **Runtime Libraries Identified**: **`CODE 1`** (`__Startup__`, 1,214 B), **`CODE 13`** (`ANSI.rsrc`, 25,206 B), **`CODE 14`** (`MacTraps.rsrc`, 370 B)
- **Automated Regression Suite**: `tools/test_v204.py` covers all 12 game segments (241/241 functions) + THINK C 5.0.1 file-size & pure-C89 checks

---

## Per-Segment Breakdown

| Segment | Size (B) | Functions | Exact 100% | PC-rel / SANE Exact | Semantic / Opt-Delta | Source Files |
|---|---:|---:|---:|---:|---:|---|
| **CODE 1** (`__Startup__`) | 1,214 | Runtime | 1,198/1,198 B | — | — | Verified in `tools/test_v204.py` |
| **CODE 13 / 14** (Runtime) | 25,576 | Runtime | Library exact | — | — | `ANSI.rsrc` (25,206 B) + `MacTraps.rsrc` (370 B) |
| **CODE 2** (`actionpicker`, `attack`/`attack2`, `beast`, `booty`, `buttonchoice`, `cansee`) | 27,072 | **10 / 10** | **5** | **1** | **4** | `src/code02_a_*`, `src/code02_b_*` |
| **CODE 3** (`castspell`, `centerpict`, `check*`, `chooseclass`, `shopchoice`, `combat`, `combatmap`) | 32,302 | **20 / 20** | **5** | **1** | **14** | `src/code03_{a,b,c,d}_*` |
| **CODE 4** (`combatchoice`, `combatsetup`, `combatinfo`, `Display`, `drawbody`, `thiefenc`, `encounter*`) | 31,150 | **14 / 14** | **9** | **2** | **3** | `src/code04_a_*`, `src/code04_b_*` |
| **CODE 5** (`fastplot`, `fileprep`, `flash*`, `getchoice`, `getscroll`, `getup`, `HandleMenuChoice`, `iconselect`) | 21,576 | **20 / 20** | **16** | **0** | **4** | `src/code05_{a,b,c}_*` |
| **CODE 6** (`items`, `iteminfo`, `killbody`, `levelup`, `loadsavedgame`, `loaditem`, `makescroll`, `showmap`) | 23,842 | **16 / 16** | **10** | **0** | **6** | `src/code06_a_*`, `src/code06_b_*` |
| **CODE 7** (`preferences`, `savechar`, `scrollitems`, `scratch`, `itemcost`, `moveicon`, `movemonster`, `newcharacter`, `newland`) | 30,720 | **30 / 30** | **20** | **4** | **6** | `src/code07_{a,b,c}_*` |
| **CODE 8** (`partyselect`, `partyloss`, `pickportrait`, `picklock`, `yesno`, `pickrace`, `pickclass`, `removeitem`, `resolvespell`) | 19,158 | **22 / 22** | **18** | **2** | **2** | `src/code08_segment.c`, `src/code08_part2.c` |
| **CODE 9** (`savegame`, `saveland`, `shoploop`, `initscenario`, `shareware`, `showpartyinfo`, `openshop`, `warn`) | 15,048 | **27 / 27** | **12** | **1** | **14** | `src/code09_segment.c`, `src/code09_part2.c` |
| **CODE 10** (`showresults`, `ShowStats`, `spelllist`, `Spellselect`, `swap`, `takegold`, `temple`, `threed`, `updatewalls`) | 27,500 | **25 / 25** | **11** | **4** | **10** | `src/code10_a_*`, `src/code10_b_*` |
| **CODE 11** (`wear`, `MenuInit`, `updatemonstermenu`, `viewcharacter`, `setfree`, `FadeScreen` suite, HUD updaters) | 13,040 | **26 / 26** | **21** | **2** | **3** | `src/code11_a_*`, `src/code11_b_*` |
| **CODE 12** (`ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `openmain`, `updatemain`, `selectportrait`, `sound`) | 10,194 | **26 / 26** | **17** | **2** | **7** | `src/code12_segment.c`, `src/code12_part2.c` |
| **CODE 17** (`updatecompass`, `UpdateWindow`, `Render`, `GWorldInit`, `SetViewVariables`) | 7,286 | **5 / 5** | **4** | **0** | **1** | `src/code17_segment.c` |
| **Total (12 Game Segments)** | **258,888** | **241 / 241** | **148** | **19** | **74** | **26 compilation units (`versions/2.0.4/src/code*.c`)** |

---

## Notable Optimizer-Delta Findings (THINK C 5.0.1 vs. Original Build)

Consistent with Realmz 1.2.2, the remaining non-100% functions stem from two well-characterized THINK C 5.0.1 point-release differences:
- **Loop-bound hoisting & zero-folding**: Original Realmz 2.0.4 hoists loop bounds (`charnum`) into `d6` and emits `muls.w d7, d0` without folding `t = 0`, whereas THINK C 5.0.1 (`CNFG[13] |= 0x80`) folds `t = 0` into `movea.l #&c, a4` and re-reads `charnum` in the loop footer.
- **SANE `0.33` constant rounding**: In `combatsetup` (`CODE 4`) and `partyselect` (`CODE 8`), all instructions match 100% except 2 bytes of low mantissa (`0xF5C3` vs `0xF800`) on the floating-point literal `0.33`.

See [diff_204_vs_122_modern.md](diff_204_vs_122_modern.md) for the complete Realmz 2.0.4 architecture guide and **1.2.2 → 2.0.4 → Modern (8.x)** structural & gameplay comparison.
