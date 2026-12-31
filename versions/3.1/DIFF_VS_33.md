# Realmz 3.1 Architecture & Version Diff (`3.1 → 3.3`)

Complete binary-truth architectural comparison of **Realmz 3.1** (Classic 68k Macintosh, compiled with THINK C 6 / Symantec C 7, `vers#1 = "Version 3.1"`, `3.1 Copyright © 1994-1996 Tim Phillips.`) against **Realmz 3.3**.

---

## 1. High-Level Summary (`3.1 → 3.3`)

| Aspect | Realmz 3.1 | Realmz 3.3 |
|---|---|---|
| **Compiler / ABI** | **THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B)** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) |
| **`CODE` Resources** | **17 total (`CODE 0..16`)** | 17 total (`CODE 0..16`) |
| **Game Code Size (`CODE 2..12, 14..16`)** | **327,632 B (320.0 KB)** | 334,912 B (327.1 KB) (`-7,280 B`) |
| **`aboveA5` / `belowA5` Globals** | **2,560 B / 234,158 B** | 2,592 B / 234,658 B (`-500 B`) |
| **Jump Table Entries (`CODE 0`)** | **316** | 320 (`-4`) |
| **`DREL 0` / `CREL` Fixups** | **20 / 20,984** | 20 / 21,593 |
| **Strings (`DATA 0`)** | **554** (369 unique shared with 3.3) | 618 |
| **Non-ASCII `DATA 0` Tables** | **31 / 31** (30 byte-identical to 3.3; 1 string table diff) | 31 |
| **Resources (non-code)** | **1,716** (3,819,000 B across 34 types) | 1,750 |
| **Menus (`MENU`)** | **`128..138, 145, 146, 200`** (`MENU 130` has 14 items, adds `Blood Ties`) | `128..138, 145, 146, 200` (`MENU 130` has 13 items) |
| **Dialogs (`DLOG`)** | **`128..171, 173..175, 200`** (exact same IDs) | `128..171, 173..175, 200` |
| **Preferences (`PRFN 128`)** | **`PRFN 128` (57 B, byte-identical to 3.3)** + `C&N Prefs` | `PRFN 128` (57 B) + `C&N Prefs` + `Finder File Tags` |
| **Map Stride (`CL` / `Data A1`)** | **`0x7110` (28,944 B, with `90×90` `seen` fog-of-war)** | `0x7110` (28,944 B) |
| **`GetNewControl` (`0xA9BE`) IDs** | **100% identical set across `CODE 2, 6, 9, 12`** | Identical |
| **`BackPixPat` (`0xAA0B`) / `GetPixPat` (`0xAA0C`)** | **1 (`CODE 7`) / 4 (`CODE 7`×1, `CODE 14`×3)** | 87 / 9 (3.3 added `:Alternate Realmz Interface` dialog pixpats) |
| **Music Engine (`CODE 16`)** | **PlayerPRO / MADLibrary (27,078 B, `STR# 140` identical)** | PlayerPRO / MADLibrary (27,148 B) |
| **ANSI Runtime (`CODE 13`)** | **26,872 B (34 JT)** | 26,872 B (34 JT) |

---

## 2. Realmz 3.1 `CODE` Segment Map (`build/extracted_31/extracted/`)

| Segment | 3.1 Size (B) | 3.3 Size (B) | Delta | 3.1 JT | 3.1 CREL | Key Notes |
|---|---:|---:|---:|---:|---:|---|
| `CODE 1` | 1,234 | 1,234 | 0 | 10 | 0 | THINK C 6 / Symantec C 7 `__Startup__` loader |
| `CODE 2` | 31,376 | 30,478 | +898 | 8 | 1,627 | `actionpicker`, `attack`, `attack2`, `bodyfield`, `bodyground`, `booty` (-1,868 B; no `BackPixPat`/item stats), `buttonchoice` & `checkcomputer` (in CODE 2 in 3.1, moved to CODE 15 in 3.3); no `checkpirate`/`registergame` |
| `CODE 3` | 24,676 | 24,868 | -192 | 17 | 1,868 | Same 17 JT; `BackPixPat` absent in 3.1 |
| `CODE 4` | 30,438 | 30,492 | -54 | 7 | 2,329 | Same 7 JT; 7/9 funcs exact opcode+len match (`combat`/`combatchoice` -20B/-34B) |
| `CODE 5` | 29,224 | 29,384 | -160 | 20 | 2,104 | Same 20 JT; 16/23 funcs exact match; remaining diffs are `-20B` dialog `BackPixPat`+`EraseRect` |
| `CODE 6` | 24,160 | 24,384 | -224 | 14 | 1,600 | Same 14 JT; `loadland`/`loadpixmap` exact match (`0x7110` stride + `Data Castle`); `loadsavedgame` (-80 B, no `registergame`/`warn(125)`/`Data  I2`) |
| `CODE 7` | 24,508 | 24,286 | +222 | 6 | 1,821 | Same 6 JT; retains the single 3.1 `GetPixPat`/`BackPixPat` in `scrolltext` |
| `CODE 8` | 26,984 | 27,252 | -268 | 24 | 1,947 | Same 24 JT; dialog `BackPixPat`+`EraseRect` absent |
| `CODE 9` | 16,406 | 16,624 | -218 | 28 | 1,037 | Same 28 JT; `shareware` (-150 B: no `checkpirate`, no `num==123` `Finder File Tags` reset); `showcharge2` has no `showitemstats()` |
| `CODE 10` | 31,082 | 30,266 | +816 | 26 | 2,035 | Contains 3.1 `checkpiratename` (842 B, 30-entry blacklist; moved to CODE 2 in 3.3) |
| `CODE 11` | 19,744 | 22,728 | -2,984 | 36 | 1,349 | `MenuInit` checks `PC Editor` / `3.0` / `2.5.2`; `scratch`/`scratch2` omit `PC Editor 3.2` & `Data  I2`; `updatefat` uses `BackColor(yellowColor/redColor)` instead of `BackPixPat`; `updatepartyselect..openscenario` live in CODE 12 in 3.1 |
| `CODE 12` | 12,220 | 11,548 | +672 | 20 | 902 | `ToolBoxInit` (-72 B: no `:Alternate Realmz Interface`, no 4 `GetPixPat(131..134)`, no `Bag of Holding`, no `checkpirate`, no `controlKey` Data I1/I2 rename); `openmain` (-64 B: no `BackPixPat`/`EraseRect`); `mainloop2` (-8 B); no `showitemstats`; holds `updatepartyselect..openscenario` |
| `CODE 13` | 26,872 | 26,872 | 0 | 34 | 0 | THINK C 6 / Symantec C 7 ANSI C runtime library |
| `CODE 14` | 19,332 | 18,548 | +784 | 18 | 1,187 | `GWorldInit` (retains `GetPixPat(128..130)`), `music`/`selectmusic` (moved to CODE 12 in 3.3), `openpref`/`createpref` (`C&N Prefs` only; no `Finder File Tags` modes 3..5) |
| `CODE 15` | 10,814 | 16,906 | -6,092 | 32 | 560 | `bodycount`, `updatenpcmenu`, inline MacTraps glue (`buttonchoice`/`checkcomputer` are in CODE 2 in 3.1) |
| `CODE 16` | 27,078 | 27,148 | -70 | 16 | 618 | `encounter`/`encounter2` (no `BackPixPat`), PlayerPRO / MADLibrary music engine |

---

## 3. Exact 3.1-Specific Adaptations Applied Over 3.3 Seed

1. **Removed 3.3-Only `:Alternate Realmz Interface` / Dialog `BackPixPat` System**:
   - `centercursor.c` (`ToolBoxInit`): removed `OpenResFile("\p:Alternate Realmz Interface")`, `GetPixPat(131..134)`, `checkpirate(...)`, `OpenResFile("\p:Scenario Development Kit:Bag of Holding")`, and `controlKey` `Data I1`/`Data  I2` renames.
   - `openmain.c`: removed `BackPixPat(base)` and the 4 3.3-only `EraseRect` calls (exact `-64 B` + `-8 B` match).
   - `updatefat.c`: restored 3.1 `BackColor(yellowColor)` / `BackColor(redColor)` + `RGBBackColor(&greycolor)` for the fatigue bar.
   - Removed all 71 non-`scrolltext.c` `BackPixPat(...)` calls across `versions/3.1/src/*.c` (preserving `scrolltext.c`'s genuine 3.1 `GetPixPat`/`BackPixPat` in `CODE 7` and `GWorldInit_seg14_2.c`'s `GetPixPat(128..130)` in `CODE 14`).
2. **Preferences (`pref_seg14.c`)**:
   - Removed 3.3-only `Finder File Tags` modes `3..5` in `openpref` and always create `'RLMZ'/'PREF'` in `createpref`.
3. **Registration & Anti-Piracy (`share-movecost-dialog.c`, `loadsavedgame_seg06.c`, `checkpiratename.c`, `checkpirate.c`, `registergame.c`)**:
   - Removed `checkpirate` and `num == 123` (`Finder File Tags` / `Stay Honest`) branch in `shareware`.
   - Removed `warn(125)` / `registergame(1)` branch in `loadsavedgame`.
   - Trimmed `checkpiratename` to 3.1's exact 30-entry blacklist and removed `Data  I2`, `PC Editor`, `Realmz 3.2`, and `save_prefs_b(4)`.
   - Stubbed absent `checkpirate` and `registergame`.
4. **Menu / Diagnostics / Item Charges (`menuinit.c`, `misc_seg11.c`, `showcharge.c`)**:
   - `MenuInit`: checks `":Realmz PC Editor"`, `":Realmz PC Editor 3.0"`, `":Realmz PC Editor 2.5.2"` (matching 3.1 binary).
   - `scratch` / `scratch2`: removed `":Realmz PC Editor 3.2"` and `":Data Files: Data  I2"`.
   - `showcharge2`: removed `showitemstats()` call (absent in 3.1).

---

## 4. Verification Status

- **Host C89 Compile (`tools/check_c89_host.py 3.1`)**: 60/60 TUs compiled cleanly under MSVC `/TC` with **0 compile errors** and **0 duplicate symbols**.
- **Unified Build Config**: `is_33=True`, `m68020=False`, `separate_strs=True` (same THINK C 5.0.1 unified 15-slot build config as `3.3`).
