# Realmz 1.2.2 Byte-Matching Progress Ledger

Updated automatically during the THINK C 5.0.1 decompilation & byte-matching pipeline run.

## Summary

- **Verified Exact 100.00% Non-CREL/JT Byte Parity**: **74 / 227** game functions (**22,466 B**) + **`CODE 1`** (`1,198/1,198` B, 100%)
- **100.00% Instruction Parity (PC-rel `jsr` displacement only)**: **10** additional functions (**5,112 B**) → **84 functions (27,578 B) at 100% instruction parity**
- **Total Decompiled & Regression-Tested**: **103 / 227** game functions across **8 CODE segments** (`CODE 1, 3, 4, 5, 6, 8, 9, 11, 15`)
- **Verified `belowA5` Globals**: **162** globals synced across `src/realmz_globals.h`, `docs/globals_map.json`, and `build/ghidra_projects/Realmz122.gpr`
- **Runtime Thunks Renamed**: **50** `CODE 16` (`ANSI`) & `CODE 13` (`MacTraps`) jump-table thunks renamed in `Realmz122.gpr`
- **Automated Regression Suite**: `tools/test_pipeline.py` (**16 / 16 tests passing**)

---

## Per-Segment Breakdown

| Segment | Size | Functions Written | Exact 100.00% | Insn Parity (PC-rel) | Optimizer Delta | Source Files |
|---|---:|---:|---:|---:|---:|---|
| **CODE 1** (`Main`) | 1,214 B | Complete | 1,198/1,198 B | — | — | Verified in `test_pipeline.py` |
| **CODE 13 / 16** (Runtime) | 25,540 B | 50 renamed | — | — | — | `Realmz122.gpr` |
| **CODE 6** (`levelup`, `makescroll`, `loadsavedgame`, loaders) | 10,342 B | **14 / 14** | **11** (5,634 B) | — | 3 (`loadsavedgame` 703/707 insns, `showmap` -2B, `killbody`) | `src/code06_segment.c` + `src/code06_part2.c` + `src/code06_stubs.c` |
| **CODE 11** (`FadeScreen`, `wear`, UI updaters) | 10,298 B | **25 / 25** | **20** (6,142 B) | **3** (3,146 B) | 2 (`updateitems` -20B, `updatespec` -22B) | `src/code11_segment.c` + `src/code11_stubs.c` |
| **CODE 9** (`savegame`, `initscenario`, `openshop`, `direction`, `scatter`, `Dialog*`) | 13,258 B | **23 / 25** | **14** (4,790 B) | **1** (232 B) | 8 (`initscenario` 95.55%, `showpartyinfo` 210/215 insns, `order`, `dividemoney`, `showmoninfo`, `showresult`, `drawspellfields`, `showtargets`) | `src/code09_segment.c` + `src/code09_stubs.c` |
| **CODE 3** (Combat helpers) | 13,856 B | **5 / 14** | **3** (596 B) | — | 2 (`checkfortype`, `checkforitem`) | `src/code03_segment.c` + `src/code03_stubs.c` |
| **CODE 15** (`MainLoop`, `HandleEvent`, `openscenario`, `updatemain`, `allocbuffers`, `sound`) | 14,366 B | **24 / 31** | **17** (2,474 B) | **4** (908 B) | 3 (`newcharacter` -2B, `loadmonstermenu` -2B, `savechar`) | `src/code15_segment.c` + `src/code15_stubs.c` |
| **CODE 8** (`pickportrait`, `yesno`, `choice2`, `addcharlist`, `deletechar`, `poolmoney`, `plot*`) | 14,638 B | **10 / 18** | **7** (1,532 B) | **2** (842 B) | 1 (`placemonster`) | `src/code08_segment.c` + `src/code08_stubs.c` |
| **CODE 4 / 5** (Canaries: `delay`, `getselection`) | — | **2** | **2** (100 B) | — | — | `src/canary_delay.c` |

---

## Notable Optimizer-Delta Findings (THINK C 5.0.1 vs. Original Build)

A recurring, well-characterized point-release optimizer difference accounts for the remaining non-100% functions in completed segments:
- In loops like `for (t = 0; t <= charnum; t++)`, the original Realmz 1.2.2 build hoists the loop bound (`charnum`) into `d6` and emits `muls.w d7, d0` without folding `t = 0` (`loadsavedgame` 703/707 insns, `killbody`, `showpartyinfo`, `updatespec`, `updateitems`, `order`).
- THINK C 5.0.1 (`CNFG[13] |= 0x80`) folds `t = 0` into `movea.l #&c, a4` and re-reads `charnum` in the loop footer.

See `docs/diff_122_vs_modern.md` for the full architectural and gameplay comparison against `realmz-orig` / `realmz-main`.
