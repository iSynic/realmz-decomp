# Realmz 3.3 Byte-Match Progress Ledger

Final verified summary of the **THINK C 5.0.1** decompilation & byte-matching pipeline for **Realmz 3.3** across all **14 game `CODE` segments** and **2 runtime/library `CODE` resources** (17 total `CODE` resources including `CODE 0` jump table). Generated alongside [match_progress.json](match_progress.json) and [match_204_hints.json](match_204_hints.json).

## Summary

- **Total Decompiled & Verified**: **377 / 377 (100.0%)** game functions across all **14 game segments** (`CODE 2..12, 14, 15, 16`, **334,912 B** original game code)
- **Verified Exact 100.00% Non-CREL/JT Byte Parity**: **139 / 377** game functions (**36.9%**)
- **100.00% Instruction Parity (PC-rel `jsr`/`bsr` offset only)**: **42** additional functions → **181 / 377 functions (48.0%) at 100% instruction parity**
- **Semantically Exact Compiling Matches (THINK C 6/7 vs. 5.0.1 optimizer/68020/near-A5 deltas)**: **196 / 377** functions (**0 pending / 0 unmatched**; all compiling cleanly in THINK C 5.0.1, pure C89, `< 32 KB` per `.c` file)
- **Runtime Libraries Identified**: **`CODE 0`** (Jump Table), **`CODE 1`** (`__Startup__`, 1,234 B, THINK C 6/7), **`CODE 13`** (`ANSI`, 26,872 B, 0 CRELs)
- **Automated Regression Suite**: `tools/test_v33.py` covers all 14 game segments (377/377 functions) + THINK C 5.0.1 file-size & pure-C89 checks

---

## Per-Segment Breakdown

| Segment | Size (B) | Functions | Exact 100% | PC-rel Exact | Semantic / Opt-Delta | Source Files |
|---|---:|---:|---:|---:|---:|---|
| **CODE 1** (`__Startup__`) | 1,234 | Runtime | THINK C 6/7 | — | — | 1,234 B vs THINK C 5.0.1 1,214 B |
| **CODE 13** (Runtime) | 26,872 | Runtime | Library exact | — | — | THINK C 6/7 ANSI library (0 CRELs) |
| **CODE 2** (`actionpicker`, `attack*`, `bodyfield`, `booty`, `checkpirate*`, `registergame`) | 30,478 | **10 / 10** | **4** | **0** | **6** | `src/code02_{a,b}_*` |
| **CODE 3** (`castspell`, `showspelllist`, `center*`, `check*`, `shopchoice`, `chooseclass`) | 24,868 | **19 / 19** | **5** | **1** | **13** | `src/code03_{a1,a2,b,c}_*` |
| **CODE 4** (`combat`, `combatinfo`, `combatchoice`, `Display`, `drawbody`, `dropitem`) | 30,492 | **9 / 9** | **5** | **1** | **3** | `src/code04_{a,b,c}_*` |
| **CODE 5** (`combatmap`, `combatupdate*`, `fileprep`, `getchoice`, `getup`, `HandleMenuChoice`) | 29,384 | **23 / 23** | **16** | **1** | **6** | `src/code05_{a,b,c,d}_*` |
| **CODE 6** (`items`, `killbody`, `levelup`, `loadsavedgame`, `load*`, `makescroll`, `showmap`) | 24,384 | **15 / 15** | **10** | **0** | **5** | `src/code06_{a,b}_*` |
| **CODE 7** (`modify`, `cancast`, `itemcost`, `moveicon`, `moveparty`, `scrolltext`, `newland`) | 24,286 | **7 / 7** | **6** | **0** | **1** | `src/code07_{a,b}_*` |
| **CODE 8** (`movemonster`, `newcharacter`, `partyselect`, `pick*`, `removeitem`, `resolvespell`) | 27,252 | **25 / 25** | **15** | **3** | **7** | `src/code08_{a,b,c}_*` |
| **CODE 9** (`savegame`, `saveland`, `shoploop`, `initscenario`, `shareware`, `iteminfo`, `warn`) | 16,624 | **28 / 28** | **13** | **1** | **14** | `src/code09_{segment,part2}.c` |
| **CODE 10** (`showresults`, `ShowStats`, `Spellselect`, `swap`, `temple`, `threed`, `updatewalls`) | 30,266 | **25 / 25** | **11** | **4** | **10** | `src/code10_{a,b}_*` |
| **CODE 11** (`MenuInit`, `movecalc`, `scrollitems`, `scratch*`, `viewcharacter`, `wear`, HUD) | 22,728 | **53 / 53** | **25** | **17** | **11** | `src/code11_{a,b,c}_*` |
| **CODE 12** (`ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `sound`, `selectmusic`, `music`) | 11,548 | **18 / 18** | **6** | **4** | **8** | `src/code12_{segment,part2}.c` |
| **CODE 14** (`beast`, `GWorldInit`, `HideMenuBar`, `Render`, `SetViewVariables`, `preferences`, `orderform`) | 18,548 | **19 / 19** | **10** | **1** | **8** | `src/code14_{a,b}_*` |
| **CODE 15** (`bodycount`, `updatenpcmenu`, `buttonchoice`, `checkcomputer`, `combatsetup`, `destroymonster` + MacTraps) | 16,906 | **35 / 35** | **4** | **0** | **31** | `src/code15_{a,b,c}_*` |
| **CODE 16** (`thiefenc`, `encounter*`, `fade_gamma`, `show_splash` + PlayerPRO / MADLibrary MOD engine) | 27,148 | **91 / 91** | **9** | **9** | **73** | `src/code16_{a,b,c,d,e}_*` |
| **Total (14 Game Segments)** | **334,912** | **377 / 377** | **139** | **42** | **196** | **36 compilation units (`versions/3.3/src/code*.c`)** |

---

## Notable Compiler-Delta Findings (THINK C 6/7 vs. THINK C 5.0.1)

Realmz 3.3 was compiled with **THINK C 6 / Symantec C 7** (evidenced by the 1,234 B `CODE 1` startup loader, 26,872 B `CODE 13` ANSI library, 68020 instructions in PlayerPRO/MADLibrary `CODE 16`, and near-A5 data addressing in library modules). Building all 377 functions cleanly with **THINK C 5.0.1** still achieves **139 exact 100% byte-for-byte matches** and **181/377 (48.0%) 100% instruction parity**, while the remaining 196 semantic matches cleanly document the exact 68020/near-A5/optimizer deltas.

See [diff_33_vs_204.md](diff_33_vs_204.md) for the complete Realmz 3.3 architecture guide and **1.2.2 → 2.0.4 → 3.3 → 8.x (Classic) → `realmz-main`** evolution analysis.
