# Realmz 4.1.2 vs Realmz 3.3 Binary & Function Diff Manifest

Generated from `F:\Unarchiver\Realmz 4.1.2\Realmz 4.1.2.rsrc` (`extracted_412/`) against `extracted_33/` and `versions/3.3/docs/match_progress.json`.

## 1. Executive Summary

| Metric | Realmz 3.3 | Realmz 4.1.2 | Delta |
|---|---:|---:|---:|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | **Identical compiler & ANSI runtime** |
| **`CODE` Resources** | 17 (`CODE 0` + `CODE 1..16`) | 17 (`CODE 0` + `CODE 1..16`) | `0` |
| **Game `CODE` Segments** | 14 (`CODE 2..12`, `CODE 14..16`) | 14 (`CODE 2..12`, `CODE 14..16`) | `0` |
| **Total Game Code Size** | 334,912 B | 339,086 B | +4,174 B |
| **`belowA5` Globals** | 234,658 B | 234,480 B | -178 B |
| **Jump Table Entries (`CODE 0`)** | 320 | 326 | +6 |
| **CREL Fixups** | 21,535 | 21,781 | +246 |
| **Game Functions** | 377 | **382** | +5 |
| **Resources Exported** | `Realmz_3.3_resources.rsrc` | `Realmz_4.1.2_resources.rsrc` (1,746 rsrcs, 4,884,252 B) | 34 types |
| **Ghidra Project** | `build/ghidra_projects/Realmz33` | `build/ghidra_projects/Realmz412` (960 funcs, 5,178 A-traps) | Analyzed |

### Function Classification (382 Game Functions)

- **(a) Byte-identical to 3.3 (reloc/JT/BSR-masked):** **311** / 382 (81.4%) — including **111** raw byte-for-byte identical even without relocation masking. Direct 3.3 source port!
- **(b) Modified from 3.3:** **66** / 382 (17.3%) — incremental bug fixes, custom class/name support, combat/UI tweaks, and 6 cross-segment moves.
- **(c) Brand new in 4.1.2:** **5** / 382 (1.3%) — 1 MacTraps glue stub (`CODE 15`) + 4 new functions in `CODE 16` (character format converter + new UI/resource helpers).
- **Removed from 3.3:** **0** (0 functions removed — 100% of 3.3 functions accounted for!).
- **Runtime segments (`CODE 1` & `CODE 13`):** Identical size (`1,234 B` & `26,872 B`); `CODE 1` differs in only 1 byte (C entry A5 offset `0xBA → 0xC2`), `CODE 13` differs in only 21 A5/JT offset bytes.

---

## 2. Per-Segment Breakdown

| Segment | Base VAddr | 3.3 Size | 4.1.2 Size | Delta | 3.3 Funcs | 4.1.2 Funcs | Identical | Modified | New | Notes |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `CODE 02` | `0xA0020000` | 30,478 | 27,390 | -3,088 | 10 | 7 | 4 | 3 | 0 | 3 anti-piracy funcs moved to `CODE 10`; `attack`, `attack2`, `booty` modified |
| `CODE 03` | `0xA0030000` | 24,868 | 24,908 | +40 | 19 | 19 | 16 | 3 | 0 | 16/19 identical; minor edits to `checkforenemy`, `shopchoice`, `collide` |
| `CODE 04` | `0xA0040000` | 30,492 | 21,244 | -9,248 | 9 | 8 | 7 | 1 | 0 | `combat` moved to `CODE 12`; 7/8 identical; `combatchoice` +814 B |
| `CODE 05` | `0xA0050000` | 29,384 | 28,926 | -458 | 23 | 23 | 17 | 6 | 0 | 16/23 identical; `getnumspells` rewritten (-516 B); `HandleMenuChoice`, `getscroll`, `getup` updated |
| `CODE 06` | `0xA0060000` | 24,384 | 23,896 | -488 | 15 | 15 | 10 | 5 | 0 | 10/15 identical; `items` (-320 B), `levelup` (-160 B), `loadsavedgame`, `loadland`, `makescroll` |
| `CODE 07` | `0xA0070000` | 24,286 | 24,332 | +46 | 7 | 7 | 5 | 2 | 0 | 5/7 identical; minor edits to `moveicon` (+40 B), `newland` (+6 B) |
| `CODE 08` | `0xA0080000` | 27,252 | 27,050 | -202 | 25 | 25 | 17 | 8 | 0 | 17/25 identical; `pickclass` rewritten (-282 B, Custom Names); 7 others modified |
| `CODE 09` | `0xA0090000` | 16,624 | 16,672 | +48 | 28 | 28 | 21 | 7 | 0 | 21/28 identical; minor updates to `savegame`, `initscenario`, `iteminfo`, `showspecial`, `warn` |
| `CODE 10` | `0xA00A0000` | 30,266 | 28,656 | -1,610 | 25 | 27 | 20 | 7 | 0 | Absorbed `checkpirate`, `checkpiratename`, `registergame` from `CODE 2`; `Spellselect` moved to `CODE 11` |
| `CODE 11` | `0xA00B0000` | 22,728 | 28,402 | +5,674 | 53 | 54 | 41 | 13 | 0 | Absorbed `Spellselect` from `CODE 10`; 41/54 identical; 13 HUD/char/menu funcs updated |
| `CODE 12` | `0xA00C0000` | 11,548 | 21,274 | +9,726 | 18 | 18 | 14 | 4 | 0 | Absorbed `combat` (10,062 B) from `CODE 4`; `showitemstats` moved to `CODE 16`; 14/18 identical |
| `CODE 14` | `0xA00E0000` | 18,548 | 18,526 | -22 | 19 | 19 | 17 | 2 | 0 | 17/19 identical; minor edits to `beast` (-50 B) and `orderform` (+28 B) |
| `CODE 15` | `0xA00F0000` | 16,906 | 17,258 | +352 | 35 | 36 | 32 | 3 | 1 | 32/36 identical; `monsterupdate`, `updatenpcmenu`, `buttonchoice` (+314 B) + 1 new 14 B MacTrap glue |
| `CODE 16` | `0xA0100000` | 27,148 | 30,552 | +3,404 | 91 | 96 | 90 | 2 | 4 | **Entire PlayerPRO/MADLibrary (85 funcs) + `encounter`/`encounter2` 100% identical**; +4 new funcs at head, absorbed `showitemstats` |

---

## 3. Cross-Segment Moves (`3.3 → 4.1.2`)

| Function | 3.3 Location | 4.1.2 Location | 4.1.2 Size | Status |
|---|---|---|---:|---|
| `checkpirate` | `CODE 02` @ `27328` (616 B) | `CODE 10` @ `0x0004` | 656 B | modified (sim=0.9712, Δ=+40 B) |
| `checkpiratename` | `CODE 02` @ `27944` (1,228 B) | `CODE 10` @ `0x0294` | 1,204 B | modified (sim=0.9898, Δ=-24 B) |
| `registergame` | `CODE 02` @ `29172` (1,306 B) | `CODE 10` @ `0x0748` | 1,306 B | identical (sim=1.0000, Δ=+0 B) |
| `Spellselect` | `CODE 10` @ `8544` (5,582 B) | `CODE 11` @ `0x2FDA` | 5,322 B | modified (sim=0.9482, Δ=-260 B) |
| `combat` | `CODE 04` @ `4` (10,062 B) | `CODE 12` @ `0x2BCC` | 10,062 B | modified (sim=0.9934, Δ=+0 B) |
| `showitemstats` | `CODE 12` @ `11194` (354 B) | `CODE 16` @ `0x0924` | 368 B | modified (sim=0.9697, Δ=+14 B) |

---

## 4. Brand-New Functions in 4.1.2 (5 total)

| Segment | Offset | VAddr | Size (B) | JT | Purpose / Clues |
|---|---:|---:|---:|:---:|---|
| `CODE 15` | `0x3F34` | `0xA00F3F34` | 14 | Yes | New 14-byte MacTraps glue stub (called by `CODE 16 @ 0x0004`) |
| `CODE 16` | `0x0004` | `0xA0100004` | 276 | No | Static Resource Manager helper (`_GetResource`/`_WriteResource`/`_AddResource`) |
| `CODE 16` | `0x0118` | `0xA0100118` | 1,526 | Yes | New interactive picker/dialog UI (calls `warn`, `sound`, `GetIndString`, `DialogStr`, `pict`, `ploticon3`) |
| `CODE 16` | `0x070E` | `0xA010070E` | 534 | Yes | New modal dialog/validation helper (calls `warn`, `sound`, `GetIndString` + Dialog Manager) |
| `CODE 16` | `0x0A94` | `0xA0100A94` | 682 | Yes | Character format converter & invalid-item cleaner (`old format` / `invalid items` strings; calls `loaditem`, `dropitem`, `removeitem`, `getnumspells`, `wear`) |

---

## 5. Modified Functions (66 total)

| Segment | 4.1.2 Offset | Function | 3.3 Size | 4.1.2 Size | Delta | Similarity | Notes |
|---|---:|---|---:|---:|---:|---:|---|
| `CODE 02` | `0x03B0` | `attack` | 3,440 | 3,718 | +278 | 0.8935 |  |
| `CODE 02` | `0x1236` | `attack2` | 9,022 | 9,298 | +276 | 0.9545 |  |
| `CODE 02` | `0x3A52` | `booty` | 12,952 | 12,460 | -492 | 0.9209 |  |
| `CODE 03` | `0x3722` | `checkforenemy` | 1,656 | 1,672 | +16 | 0.9963 |  |
| `CODE 03` | `0x4B48` | `shopchoice` | 4,270 | 4,266 | -4 | 0.9950 |  |
| `CODE 03` | `0x5E58` | `collide` | 516 | 544 | +28 | 0.9784 |  |
| `CODE 04` | `0x0184` | `combatchoice` | 18,290 | 19,104 | +814 | 0.9563 |  |
| `CODE 05` | `0x0004` | `combatmap` | 3,514 | 3,500 | -14 | 0.9869 |  |
| `CODE 05` | `0x0ED2` | `combatupdate2` | 2,276 | 2,276 | +0 | 0.9984 |  |
| `CODE 05` | `0x2C42` | `getnumspells` | 746 | 230 | -516 | 0.2273 |  |
| `CODE 05` | `0x304C` | `getscroll` | 2,238 | 1,980 | -258 | 0.9337 |  |
| `CODE 05` | `0x3824` | `getup` | 4,464 | 4,524 | +60 | 0.9906 |  |
| `CODE 05` | `0x4D64` | `HandleMenuChoice` | 6,402 | 6,672 | +270 | 0.9595 |  |
| `CODE 06` | `0x0004` | `items` | 10,712 | 10,392 | -320 | 0.9735 |  |
| `CODE 06` | `0x2F72` | `levelup` | 1,962 | 1,802 | -160 | 0.8048 |  |
| `CODE 06` | `0x367C` | `loadsavedgame` | 4,192 | 4,196 | +4 | 0.9961 |  |
| `CODE 06` | `0x49A4` | `loadland` | 308 | 290 | -18 | 0.9651 |  |
| `CODE 06` | `0x4D06` | `makescroll` | 2,134 | 2,140 | +6 | 0.9972 |  |
| `CODE 07` | `0x034C` | `moveicon` | 5,720 | 5,760 | +40 | 0.9933 |  |
| `CODE 07` | `0x1DDE` | `newland` | 16,680 | 16,686 | +6 | 0.9959 |  |
| `CODE 08` | `0x0A42` | `newcharacter` | 3,244 | 3,278 | +34 | 0.9163 |  |
| `CODE 08` | `0x1766` | `partyselect` | 5,780 | 5,784 | +4 | 0.9892 |  |
| `CODE 08` | `0x3212` | `plotitem` | 476 | 480 | +4 | 0.9565 |  |
| `CODE 08` | `0x33F2` | `plotportrait` | 326 | 274 | -52 | 0.6889 |  |
| `CODE 08` | `0x4726` | `pickclass` | 742 | 460 | -282 | 0.2500 |  |
| `CODE 08` | `0x4FB8` | `removeitem` | 898 | 928 | +30 | 0.9719 |  |
| `CODE 08` | `0x5358` | `resist` | 1,090 | 1,090 | +0 | 0.9673 |  |
| `CODE 08` | `0x579A` | `resolvespell` | 4,564 | 4,624 | +60 | 0.9916 |  |
| `CODE 09` | `0x0004` | `savegame` | 2,892 | 2,876 | -16 | 0.9848 |  |
| `CODE 09` | `0x12E8` | `initscenario` | 2,694 | 2,748 | +54 | 0.9897 |  |
| `CODE 09` | `0x290A` | `showcharge2` | 54 | 58 | +4 | 0.9143 |  |
| `CODE 09` | `0x2944` | `showpartyinfo` | 982 | 986 | +4 | 0.9863 |  |
| `CODE 09` | `0x34D0` | `showspecial` | 288 | 302 | +14 | 0.9385 |  |
| `CODE 09` | `0x35FE` | `iteminfo` | 1,290 | 1,284 | -6 | 0.9678 |  |
| `CODE 09` | `0x3E96` | `warn` | 656 | 650 | -6 | 0.9973 |  |
| `CODE 10` | `0x0004` | `checkpirate` | 616 | 656 | +40 | 0.9712 | Moved from `CODE 02` |
| `CODE 10` | `0x0294` | `checkpiratename` | 1,228 | 1,204 | -24 | 0.9898 | Moved from `CODE 02` |
| `CODE 10` | `0x0C62` | `showresults` | 2,980 | 3,250 | +270 | 0.8942 |  |
| `CODE 10` | `0x1E5E` | `ShowStats` | 1,362 | 1,634 | +272 | 0.8344 |  |
| `CODE 10` | `0x267E` | `spelllist` | 1,792 | 2,056 | +264 | 0.7324 |  |
| `CODE 10` | `0x419A` | `temple` | 2,640 | 2,640 | +0 | 0.9968 |  |
| `CODE 10` | `0x4E86` | `timeclick` | 2,358 | 2,358 | +0 | 0.9966 |  |
| `CODE 11` | `0x004A` | `MenuInit` | 1,488 | 1,584 | +96 | 0.9661 |  |
| `CODE 11` | `0x0C10` | `updateprep` | 324 | 324 | +0 | 0.9870 |  |
| `CODE 11` | `0x1B86` | `savechar` | 414 | 402 | -12 | 0.7711 |  |
| `CODE 11` | `0x2A10` | `checkstat` | 240 | 220 | -20 | 0.8571 |  |
| `CODE 11` | `0x2FDA` | `Spellselect` | 5,582 | 5,322 | -260 | 0.9482 | Moved from `CODE 10` |
| `CODE 11` | `0x44A4` | `updatemoney` | 238 | 244 | +6 | 0.9841 |  |
| `CODE 11` | `0x47F6` | `updatechar` | 1,152 | 1,156 | +4 | 0.9803 |  |
| `CODE 11` | `0x4C7A` | `updatecharinfo` | 972 | 1,190 | +218 | 0.7904 |  |
| `CODE 11` | `0x5120` | `updatecharshort` | 586 | 590 | +4 | 0.9822 |  |
| `CODE 11` | `0x536E` | `updatecontrols` | 890 | 890 | +0 | 0.9954 |  |
| `CODE 11` | `0x5C12` | `updatespec` | 734 | 748 | +14 | 0.8971 |  |
| `CODE 11` | `0x602E` | `viewcharacter` | 1,760 | 1,744 | -16 | 0.9868 |  |
| `CODE 11` | `0x66FE` | `wear` | 1,978 | 2,036 | +58 | 0.9765 |  |
| `CODE 12` | `0x0034` | `ToolBoxInit` | 4,232 | 4,264 | +32 | 0.9951 |  |
| `CODE 12` | `0x14BC` | `selectportrait` | 466 | 480 | +14 | 0.9794 |  |
| `CODE 12` | `0x169C` | `newcharacter` | 350 | 322 | -28 | 0.9467 |  |
| `CODE 12` | `0x2BCC` | `combat` | 10,062 | 10,062 | +0 | 0.9934 | Moved from `CODE 04` |
| `CODE 14` | `0x0004` | `beast` | 2,352 | 2,302 | -50 | 0.9888 |  |
| `CODE 14` | `0x2992` | `orderform` | 2,712 | 2,740 | +28 | 0.9677 |  |
| `CODE 15` | `0x0824` | `monsterupdate` | 316 | 340 | +24 | 0.9588 |  |
| `CODE 15` | `0x0978` | `updatenpcmenu` | 208 | 208 | +0 | 0.9600 |  |
| `CODE 15` | `0x0A48` | `buttonchoice` | 5,728 | 6,042 | +314 | 0.9686 |  |
| `CODE 16` | `0x0924` | `showitemstats` | 354 | 368 | +14 | 0.9697 | Moved from `CODE 12` |
| `CODE 16` | `0x0D3E` | `thiefenc` | 2,432 | 2,450 | +18 | 0.9935 |  |

---

## 6. Key Gameplay & Data Highlights (from `DATA 0` String Diff)

- **Version / Editor Paths:** `:Realmz 4.0`, `:Realmz 4.0.1`, `:Realmz 4.1 copy`, `:Realmz PC Editor 4.0`, `Realmz of Arcana Scenarios`, `:Data Files:Arcana Data`, `:Lost Realmz:Lost Realmz Data:Bag of Holding`.
- **Custom Class Names (`:Data Files:Custom Names`):** Hardcoded class name strings (`Fighter`, `Cleric`, `Mage`, `Thief`, `Monk`, `Enchan`) were removed from `DATA 0`, explaining the `pickclass` rewrite (`CODE 8 @ 0x4726`, `-282 B`).
- **Character Conversion & Validation (`CODE 16 @ 0x0A94`, `CODE 8`):** Converts old-format characters, deletes invalid items, and validates attributes (`Brawn`, `Judgment`, `Agility`, `Vitality`, `Luck`, `Knowledge` between 3 and 25).
- **Combat & UI Polish:** `Sneak Attack!` (was `Backstabing!`), `Major Wound!` (was `Critical Hit!`), `Creature Disarms`, `Swap Positions`, `Attack Friend`, `Lost Victory Points`, `DRVs Successful`, `give creature` / `Creature ID:`.

---

## 7. Ready-to-Swarm Work Slices

Because **311 of 382 functions (81.4%) are byte-identical to 3.3** (modulo relocs) and the compiler/ABI is identical, `versions/4.1.2/src/` can be seeded directly from `versions/3.3/src/` and verified in parallel across 6 balanced work slices:

| Slice | Segments | Modified | New | Total Funcs | Focus |
|---|---|---:|---:|---:|---|
| **Slice A (Globals & Seed)** | `variables.h` + `CODE 14, 7, 3` | 7 | 0 | 45 | Reconcile `-178 B` `belowA5` layout; quick-win near-identical segments (`CODE 14`, `7`, `3`) |
| **Slice B (Combat Core)** | `CODE 2, 4, 12` | 8 | 0 | 33 | `attack`, `attack2`, `booty`, `combatchoice` (+814 B), `combat` (moved to `CODE 12`), `ToolBoxInit`, `HandleEvent` |
| **Slice C (Maps, Items, Menus)** | `CODE 5, 6` | 12 | 0 | 38 | `getnumspells` rewrite, `HandleMenuChoice`, `getscroll`, `getup`, `items`, `levelup`, `loadsavedgame`, `loadland` |
| **Slice D (Party, AI, Save/Shop)** | `CODE 8, 9` | 15 | 0 | 53 | `pickclass` rewrite (Custom Names), `newcharacter`, `plotportrait`, `resolvespell`, `savegame`, `initscenario`, `iteminfo` |
| **Slice E (UI, Spells, HUD)** | `CODE 10, 11` | 19 | 0 | 81 | `checkpirate*`/`registergame` (moved to `CODE 10`), `showresults`, `ShowStats`, `spelllist`, `Spellselect` (moved to `CODE 11`), `MenuInit`, `updatecharinfo` |
| **Slice F (Glue & New 4.1.2 Code)** | `CODE 15, 16` | 5 | 5 | 132 | `buttonchoice` (+314 B), 1 new MacTrap glue (`CODE 15`), 4 new functions in `CODE 16` (char converter + UI dialogs); 85 PlayerPRO funcs verbatim from 3.3 |

Full machine-readable per-function diff: [`versions/4.1.2/docs/diff_vs_33.json`](docs/diff_vs_33.json).
