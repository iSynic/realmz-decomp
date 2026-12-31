# Realmz Versions — Detailed Breakdowns & Documentation Index

This reference document holds the complete per-segment decompilation tables, version-by-version documentation links, and full repository directory layout referenced from the top-level [`README.md`](../README.md).

---

## Multi-Version Match Summary (**7,362 / 7,362 Functions across 23 Versions**)

| Metric | Realmz 1.2.2 | Realmz 1.5.4 | Realmz 1.6.2 | Realmz 2.0.4 | Realmz 2.2 | Realmz 2.2.2 | Realmz 2.4 | Realmz 2.5 | Realmz 3.0 | Realmz 3.1 | Realmz 3.3 | Realmz 4.1.2 | Realmz 4.2 | Realmz 4.3.4 | Realmz 5.1 | Realmz 5.1.5 | Realmz 6.1.2 | Realmz 6.2 | Realmz 7.0.4 | Realmz 7.0.9 | Realmz 7.1.2 | Realmz 8.0.7-beta | Realmz 8r1 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **Compiler** | THINK C 5.0.1 | THINK C 5.0.1 | THINK C 5.0.1 | THINK C 5.0.1 | THINK C 5.0.1 | THINK C 5.0.1 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | THINK C 6 / Symantec 7 | **CodeWarrior 68k Far** | **CodeWarrior 68k Far** | **CodeWarrior 68k Far** | **CodeWarrior 68k Far** | **CodeWarrior 68k Far** | **CodeWarrior 68k Far** | **CodeWarrior 68k Far** |
| **Game Functions** | **227 / 227** (11 segs) | **224 / 224** (11 segs) | **226 / 226** (11 segs) | **241 / 241** (12 segs) | **310 / 310** (13 segs) | **279 / 279** (13 segs) | **242 / 242** (13 segs) | **325 / 325** (13 segs) | **337 / 337** (14 segs) | **355 / 355** (14 segs) | **377 / 377** (14 segs) | **382 / 382** (14 segs) | **382 / 382** (14 segs) | **371 / 371** (14 segs) | **380 / 380** (15 segs) | **418 / 418** (15 segs) | **308 / 308** (MacsBug) | **311 / 311** (MacsBug) | **333 / 333** (MacsBug) | **339 / 339** (MacsBug) | **333 / 333** (MacsBug) | **331 / 331** (MacsBug) | **331 / 331** (MacsBug) |
| **Original Game Code** | **208,256 B** | **225,530 B** | **248,590 B** | **258,888 B** | **287,570 B** | **287,962 B** | **301,022 B** | **314,324 B** | **323,840 B** | **328,042 B** | **334,912 B** | **339,134 B** | **339,508 B** | **350,976 B** | **368,018 B** | **367,722 B** | **398,560 B** (`CODE 1`) | **403,964 B** (`CODE 1`) | **483,838 B** (`CODE 1`) | **490,992 B** (`CODE 1`) | **485,276 B** (`CODE 1`) | **427,044 B** (`CODE 1` + `CODE 2` ANSI) | **427,044 B** (`CODE 1` + `CODE 2` ANSI) |
| **Exact / Diff Parity** | 131 exact / 158 instr | 115 exact / 81 near / 28 mod | 226 funcs (11 segs ≈ 2.0.4) | 148 exact / 167 instr | 310 funcs (13 segs, MAD1) | 279 funcs (13 segs, MAD1) | 242 funcs (13 segs, PRFN 40B) | 325 funcs (13 segs ≈ 3.3) | 337 funcs (14 segs ≈ 3.3) | 355 funcs (14 segs ≈ 3.3) | 139 exact / 181 instr | 311 id / 66 mod / 5 new | 368 id / 14 mod vs 4.1.2 | 371 funcs (STRS 0, PRFN 64B) | 380 funcs (15 segs ≈ 5.1.5) | 184 id / 182 mod / 52 new | 308 MacsBug-named (95% ≈ 8.x) | 276 id / 32 mod / 3 new vs 6.1.2 | 184 id / 122 mod / 27 new vs 6.1.2 | 305 common / 34 new (*Divine Right*) | 184 id / 122 mod / 27 new vs 6.1.2 | 327 common / +4 new / -6 rem vs 7.1.2 | 211 id / 116 mod / +4 new / -6 rem vs 7.1.2 |
| **Compiling Coverage** | **227 / 227** (0 pending) | **224 / 224** (38/38 TUs) | **226 / 226** (38/38 TUs) | **241 / 241** (0 pending) | **310 / 310** (39/39 TUs) | **279 / 279** (39/39 TUs) | **242 / 242** (39/39 TUs) | **325 / 325** (60/60 TUs) | **337 / 337** (60/60 TUs) | **355 / 355** (60/60 TUs) | **377 / 377** (0 pending) | **382 / 382** (60/60 TUs) | **382 / 382** (60/60 TUs) | **371 / 371** (60/60 TUs) | **380 / 380** (60/60 TUs) | **418 / 418** (60/60 TUs) | **308 / 308** (60/60 TUs) | **311 / 311** (60/60 TUs) | **333 / 333** (60/60 TUs) | **339 / 339** (60/60 TUs) | **333 / 333** (60/60 TUs) | **331 / 331** (60/60 TUs) | **331 / 331** (60/60 TUs) |
| **`belowA5` Globals** | 72,292 B | 76,516 B | 177,478 B | 179,248 B | 186,388 B | 186,500 B | 201,422 B | 214,954 B | 230,952 B | 234,158 B | 234,658 B | 234,480 B | 234,868 B | 227,980 B | 245,160 B | 253,236 B | 258,024 B (`aboveA5` Far) | 258,968 B (`aboveA5` Far) | 259,272 B (`aboveA5` Far) | 259,320 B (`aboveA5` Far) | 259,448 B (`aboveA5` Far) | 258,688 B (`aboveA5` Far) | 258,688 B (`aboveA5` Far) |
| **Unified Build & Oracle** | **PASS** (3.41 MB, boot + 26-ckpt combat) | **PASS** (3.58 MB, `0.060%` overland) | **PASS** (11.57 MB, `0.060%` overland) | **PASS** (3.95 MB, `0.060%` overland) | **PASS** (3.64 MB, `0.060%` overland) | **PASS** (3.64 MB, `0.157%` overland) | **PASS** (3.66 MB, `0.194%` overland) | **PASS** (3.79 MB, `0.193%` overland) | **PASS** (4.27 MB, `0.076%` overland) | **PASS** (4.27 MB, `0.076%` overland) | **PASS** (5.28 MB, Bywater + combat) | **PASS** (5.34 MB, `0.061%` overland) | **PASS** (5.34 MB, `0.061%` overland) | **PASS** (5.42 MB, `0.061%` overland) | **PASS** (5.84 MB, `0.061%` overland) | **PASS** (5.92 MB, `0.061%` overland) | **PASS** (558 KB, `0.061%` overland) | **PASS** (563 KB, `0.061%` overland) | **PASS** (562 KB, `0.061%` overland) | **PASS** (562 KB, `0.000%` exact) | **PASS** (562 KB, `0.061%` overland) | **PASS** (566 KB, `0.000%` title/items, `0.061%` overland) | **PASS** (575 KB, `0.000%` title, `0.061%` overland) |
| **Unit Tests / Audits** | `test_pipeline.py` (22) + JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | `test_v204.py` (14) + JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | `test_v33.py` (16) + JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth | JT/A5/BinaryTruth |

---

## Per-Segment Breakdowns

### Realmz 3.3 (**377 / 377**)

| Segment | Size (B) | Functions | Exact 100% | PC-rel Exact | Semantic / Opt-Delta |
|---|---:|---:|---:|---:|---:|
| **CODE 1** (`__Startup__`) | 1,234 | Runtime | THINK C 6/7 | — | — |
| **CODE 13** (`ANSI`) | 26,872 | Runtime | Library exact | — | — |
| **CODE 2** (`actionpicker`, `attack*`, `booty`, `checkpirate*`, `registergame`) | 30,478 | **10 / 10** | 4 | 0 | 6 |
| **CODE 3** (`castspell`, `center*`, `check*`, `shopchoice`, `chooseclass`) | 24,868 | **19 / 19** | 5 | 1 | 13 |
| **CODE 4** (`combat`, `combatinfo`, `combatchoice`, `Display`, `drawbody`) | 30,492 | **9 / 9** | 5 | 1 | 3 |
| **CODE 5** (`combatmap`, `fileprep`, `getchoice`, `getup`, `HandleMenuChoice`) | 29,384 | **23 / 23** | 16 | 1 | 6 |
| **CODE 6** (`items`, `killbody`, `levelup`, `loadsavedgame`, `makescroll`, `showmap`) | 24,384 | **15 / 15** | 10 | 0 | 5 |
| **CODE 7** (`modify`, `itemcost`, `moveicon`, `moveparty`, `scrolltext`, `newland`) | 24,286 | **7 / 7** | 6 | 0 | 1 |
| **CODE 8** (`movemonster`, `newcharacter`, `partyselect`, `pick*`, `resolvespell`) | 27,252 | **25 / 25** | 15 | 3 | 7 |
| **CODE 9** (`savegame`, `saveland`, `shoploop`, `initscenario`, `shareware`, `iteminfo`) | 16,624 | **28 / 28** | 13 | 1 | 14 |
| **CODE 10** (`showresults`, `ShowStats`, `Spellselect`, `swap`, `temple`, `threed`) | 30,266 | **25 / 25** | 11 | 4 | 10 |
| **CODE 11** (`MenuInit`, `movecalc`, `scrollitems`, `viewcharacter`, `wear`, HUD) | 22,728 | **53 / 53** | 25 | 17 | 11 |
| **CODE 12** (`ToolBoxInit`, `realmz_main`, `MainLoop`, `sound`, `selectmusic`, `music`) | 11,548 | **18 / 18** | 6 | 4 | 8 |
| **CODE 14** (`beast`, `GWorldInit`, `HideMenuBar`, `Render`, `preferences`, `orderform`) | 18,548 | **19 / 19** | 10 | 1 | 8 |
| **CODE 15** (`bodycount`, `updatenpcmenu`, `checkcomputer`, `combatsetup`, `destroymonster`, MacTraps) | 16,906 | **35 / 35** | 4 | 0 | 31 |
| **CODE 16** (`thiefenc`, `encounter*`, `fade_gamma`, `show_splash`, PlayerPRO / MADLibrary) | 27,148 | **91 / 91** | 9 | 9 | 73 |

### Realmz 2.0.4 (**241 / 241**)

| Segment | Size (B) | Functions | Exact 100% | PC-rel / SANE Exact | Opt-Delta / Semantic |
|---|---:|---:|---:|---:|---:|
| **CODE 1** (`__Startup__`) | 1,214 | Runtime | 1,198/1,198 B | — | — |
| **CODE 2** (`actionpicker`, `attack*`, `beast`, `booty`, `buttonchoice`) | 27,072 | **10 / 10** | 5 | 1 | 4 |
| **CODE 3** (`castspell`, `combat`, `combatmap`, `check*`, `shopchoice`) | 32,302 | **20 / 20** | 5 | 1 | 14 |
| **CODE 4** (`combatchoice`, `combatsetup`, `Display`, `thiefenc`, `encounter*`) | 31,150 | **14 / 14** | 9 | 2 | 3 |
| **CODE 5** (`fileprep`, `HandleMenuChoice`, `getup`, `getscroll`, `iconselect`) | 21,576 | **20 / 20** | 16 | 0 | 4 |
| **CODE 6** (`items`, `loadsavedgame`, `loaditem`, `makescroll`, `showmap`) | 23,842 | **16 / 16** | 10 | 0 | 6 |
| **CODE 7** (`preferences`, `moveicon`, `scrollitems`, `newcharacter`, `newland`) | 30,720 | **30 / 30** | 20 | 4 | 6 |
| **CODE 8** (`partyselect`, `resolvespell`, `pickportrait`, `picklock`, `removeitem`) | 19,158 | **22 / 22** | 18 | 2 | 2 |
| **CODE 9** (`savegame`, `shoploop`, `initscenario`, `shareware`, `openshop`, `warn`) | 15,048 | **27 / 27** | 12 | 1 | 14 |
| **CODE 10** (`showresults`, `ShowStats`, `Spellselect`, `swap`, `temple`, `threed`) | 27,500 | **25 / 25** | 11 | 4 | 10 |
| **CODE 11** (`MenuInit`, `viewcharacter`, `wear`, `FadeScreen`, HUD updaters) | 13,040 | **26 / 26** | 21 | 2 | 3 |
| **CODE 12** (`ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `sound`) | 10,194 | **26 / 26** | 17 | 2 | 7 |
| **CODE 17** (`GWorldInit`, `Render`, `SetViewVariables`, `UpdateWindow`, `updatecompass`) | 7,286 | **5 / 5** | 4 | 0 | 1 |

### Realmz 1.2.2 (**227 / 227**)

| Segment | Size (B) | Functions | Exact 100% | PC-rel Exact | Opt-Delta / Semantic |
|---|---:|---:|---:|---:|---:|
| **CODE 1** (`__Startup__`) | 1,214 | Runtime | 1,198/1,198 B | — | — |
| **CODE 2** (`attack*`, `beast`, `booty`, `cast*`, `buttonchoice`) | 32,228 | **14 / 14** | 6 | 2 | 6 |
| **CODE 3** (`combat`, `centerpict`, `change`, `check*`, `chooseclass`) | 13,856 | **14 / 14** | 7 | 3 | 4 |
| **CODE 4** (`combatchoice`, `combatsetup`, `combatmap`, `Display`, `delay`) | 25,058 | **12 / 12** | 5 | 2 | 5 |
| **CODE 5** (`items`, `HandleMenuChoice`, `encounter*`, `getup`, `flash*`) | 30,882 | **25 / 25** | 13 | 1 | 11 |
| **CODE 6** (`levelup`, `makescroll`, `loadsavedgame`, `showmap`, loaders) | 10,342 | **14 / 14** | 11 | 0 | 3 |
| **CODE 7** (`MenuInit`, `movecalc`, `moveicon`, `newland`, `picklock`) | 23,164 | **25 / 25** | 17 | 5 | 3 |
| **CODE 8** (`partyselect`, `resolvespell`, `pick*`, `removeitem`, `plot*`) | 14,638 | **18 / 18** | 10 | 5 | 3 |
| **CODE 9** (`savegame`, `initscenario`, `openshop`, `shareware`, `showresults`) | 13,258 | **25 / 25** | 14 | 2 | 9 |
| **CODE 10** (`ShowStats`, `spelllist`, `Spellselect`, `swap`, `temple`, `threed`) | 20,166 | **24 / 24** | 9 | 5 | 10 |
| **CODE 11** (`wear`, `FadeScreen`, HUD/party/item/spell updaters, `warn`) | 10,298 | **25 / 25** | 20 | 3 | 2 |
| **CODE 15** (`ToolBoxInit`, `main`, `MainLoop`, `HandleEvent`, `shopchoice`, `sound`) | 14,366 | **31 / 31** | 19 | 7 | 5 |

---

## Version Documentation Index

- **Realmz 8r1** (`v8.0.7`): [`DIFF_VS_712.md`](../versions/8r1/DIFF_VS_712.md) | [`data0_strings_8r1.txt`](../versions/8r1/docs/data0_strings_8r1.txt) | [`match_progress.json`](../versions/8r1/docs/match_progress.json)
- **Realmz 8.0.7-beta**: [`DIFF_VS_712.md`](../versions/8.0.7-beta/DIFF_VS_712.md) | [`data0_strings_807b.txt`](../versions/8.0.7-beta/docs/data0_strings_807b.txt) | [`match_progress.json`](../versions/8.0.7-beta/docs/match_progress.json)
- **Realmz 7.1.2**: [`DIFF_VS_612.md`](../versions/7.1.2/DIFF_VS_612.md) | [`function_map.json`](../versions/7.1.2/docs/function_map.json) | [`data0_strings_712.txt`](../versions/7.1.2/docs/data0_strings_712.txt) | [`match_progress.json`](../versions/7.1.2/docs/match_progress.json)
- **Realmz 7.0.9** (*Divine Right 7.0.9*): [`DIFF_VS_612.md`](../versions/7.0.9/DIFF_VS_612.md) | [`data0_strings_709.txt`](../versions/7.0.9/docs/data0_strings_709.txt) | [`match_progress.json`](../versions/7.0.9/docs/match_progress.json)
- **Realmz 7.0.4**: [`DIFF_VS_612.md`](../versions/7.0.4/DIFF_VS_612.md) | [`data0_strings_704.txt`](../versions/7.0.4/docs/data0_strings_704.txt) | [`match_progress.json`](../versions/7.0.4/docs/match_progress.json)
- **Realmz 6.2**: [`DIFF_VS_612.md`](../versions/6.2/DIFF_VS_612.md) | [`data0_strings_62.txt`](../versions/6.2/docs/data0_strings_62.txt) | [`match_progress.json`](../versions/6.2/docs/match_progress.json)
- **Realmz 6.1.2**: [`DIFF_VS_515.md`](../versions/6.1.2/DIFF_VS_515.md) | [`function_map.md`](../versions/6.1.2/docs/function_map.md) | [`data0_strings_612.txt`](../versions/6.1.2/docs/data0_strings_612.txt) | [`diff_vs_515.json`](../versions/6.1.2/docs/diff_vs_515.json)
- **Realmz 5.1.5**: [`DIFF_VS_412.md`](../versions/5.1.5/DIFF_VS_412.md) | [`function_map.md`](../versions/5.1.5/docs/function_map.md) | [`jt_symbol_map.txt`](../versions/5.1.5/docs/jt_symbol_map.txt) | [`diff_vs_412.json`](../versions/5.1.5/docs/diff_vs_412.json)
- **Realmz 5.1**: [`DIFF_VS_515.md`](../versions/5.1/DIFF_VS_515.md) | [`jt_symbol_map.txt`](../versions/5.1/docs/jt_symbol_map.txt) | [`match_progress.json`](../versions/5.1/docs/match_progress.json)
- **Realmz 4.3.4**: [`DIFF_VS_412.md`](../versions/4.3.4/DIFF_VS_412.md) | [`jt_symbol_map.txt`](../versions/4.3.4/docs/jt_symbol_map.txt) | [`diff_vs_412.json`](../versions/4.3.4/docs/diff_vs_412.json) | [`match_progress.json`](../versions/4.3.4/docs/match_progress.json)
- **Realmz 4.2**: [`DIFF_VS_412.md`](../versions/4.2/DIFF_VS_412.md) | [`match_progress.json`](../versions/4.2/docs/match_progress.json) | [`compiler_fingerprint.json`](../versions/4.2/docs/compiler_fingerprint.json)
- **Realmz 4.1.2**: [`DIFF_VS_33.md`](../versions/4.1.2/DIFF_VS_33.md) | [`function_map.md`](../versions/4.1.2/docs/function_map.md) | [`jt_symbol_map.txt`](../versions/4.1.2/docs/jt_symbol_map.txt) | [`diff_vs_33.json`](../versions/4.1.2/docs/diff_vs_33.json)
- **Realmz 3.3**: [`diff_33_vs_204.md`](../versions/3.3/docs/diff_33_vs_204.md) | [`match_progress.md`](../versions/3.3/docs/match_progress.md) | [`function_map.md`](../versions/3.3/docs/function_map.md)
- **Realmz 3.1**: [`DIFF_VS_33.md`](../versions/3.1/DIFF_VS_33.md) | [`match_progress.json`](../versions/3.1/docs/match_progress.json)
- **Realmz 3.0**: [`DIFF_VS_33.md`](../versions/3.0/DIFF_VS_33.md) | [`function_map.md`](../versions/3.0/docs/function_map.md) | [`match_progress.json`](../versions/3.0/docs/match_progress.json)
- **Realmz 2.5**: [`DIFF_VS_204.md`](../versions/2.5/DIFF_VS_204.md) | [`function_map.md`](../versions/2.5/docs/function_map.md) | [`match_progress.json`](../versions/2.5/docs/match_progress.json)
- **Realmz 2.4**: [`DIFF_VS_204.md`](../versions/2.4/DIFF_VS_204.md) | [`function_map.md`](../versions/2.4/docs/function_map.md) | [`match_progress.json`](../versions/2.4/docs/match_progress.json)
- **Realmz 2.2.2**: [`DIFF_VS_204.md`](../versions/2.2.2/DIFF_VS_204.md) | [`function_map.md`](../versions/2.2.2/docs/function_map.md) | [`match_progress.json`](../versions/2.2.2/docs/match_progress.json)
- **Realmz 2.2**: [`DIFF_VS_204.md`](../versions/2.2/DIFF_VS_204.md) | [`function_map.md`](../versions/2.2/docs/function_map.md) | [`match_progress.json`](../versions/2.2/docs/match_progress.json)
- **Realmz 2.0.4**: [`diff_204_vs_122_modern.md`](../versions/2.0.4/docs/diff_204_vs_122_modern.md) | [`match_progress.md`](../versions/2.0.4/docs/match_progress.md) | [`function_map.md`](../versions/2.0.4/docs/function_map.md)
- **Realmz 1.6.2**: [`DIFF_VS_122.md`](../versions/1.6.2/DIFF_VS_122.md) | [`function_map.md`](../versions/1.6.2/docs/function_map.md) | [`match_progress.json`](../versions/1.6.2/docs/match_progress.json)
- **Realmz 1.5.4**: [`DIFF_VS_122.md`](../versions/1.5.4/DIFF_VS_122.md) | [`function_map.md`](../versions/1.5.4/docs/function_map.md) | [`match_progress.json`](../versions/1.5.4/docs/match_progress.json)
- **Realmz 1.2.2**: [`diff_122_vs_modern.md`](../versions/1.2.2/docs/diff_122_vs_modern.md) | [`match_progress.md`](../versions/1.2.2/docs/match_progress.md) | [`function_map.md`](../versions/1.2.2/docs/function_map.md) | [`globals_map.json`](../versions/1.2.2/docs/globals_map.json)

---

## Tooling Directory (`tools/`)

- **Build & Pre-Check**: `check_c89_host.py`, `build_unified_app.py`, `build_thinkc5.py`, `export_resources.py`, `mac_stubs/`
- **Binary-Truth Auditors**: `audit_jt_and_a5.py`, `audit_a5_truth.py`, `verify_binary_truth.py`, `audit_unified.py`
- **Systemless Oracles**: `oracle_diff.py`, `boot_realmz.py`, `oracle_scenarios/`
- **Unpacking & Matching**: `thinkc_unpack.py`, `cw68k_unpack.py`, `thinkc_to_elf.py`, `match_segment.py`, `diff_func_disasm.py`, `segment_diff.py`, `ghidra_mcp.py`
- **Unit Test Suites**: `test_pipeline.py` (22 tests, 1.2.2), `test_v204.py` (14 tests, 2.0.4), `test_v33.py` (16 tests, 3.3)
