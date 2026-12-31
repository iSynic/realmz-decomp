# Realmz 3.0 Architecture & Version Diff (`2.5 → 3.0 → 3.3`)

Complete binary-truth architectural comparison of **Realmz 3.0** (Classic 68k Macintosh, compiled with THINK C 6 / Symantec C 7, `vers#1 = "Version 3.0"`, `"3.0 Copyright © 1994-1996 Tim Phillips."`) against **Realmz 2.5** and **Realmz 3.3**.

---

## 1. High-Level Summary (`2.5 → 3.0 → 3.3`)

| Aspect | Realmz 2.5 | Realmz 3.0 | Realmz 3.3 |
|---|---|---|---|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | **THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B)** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) |
| **`CODE` Resources** | 16 total (`CODE 0..15`) | **17 total (`CODE 0..16`)** | 17 total (`CODE 0..16`) |
| **Total `CODE 1..16` Size** | 341,018 B | **351,946 B** (-11,072 B vs 3.3) | 363,018 B |
| **`belowA5` Globals** | 214,954 B | **230,952 B** (-3,706 B vs 3.3) | 234,658 B |
| **`aboveA5` / JT** | 298 JT entries | **2,576 B / 318 JT entries** (-2 vs 3.3) | 2,592 B / 320 JT entries |
| **`DREL 0` Fixups** | — | **20** (identical count to 3.3) | 20 |
| **Strings (`DATA 0`)** | 537 | **589** | 618 |
| **Non-ASCII `DATA 0` Tables** | — | **25** (23/25 byte-identical to 3.3; only piracy serial hash table differs: 275 B vs 351 B) | 25 |
| **Resources (non-code)** | 1,619 (3,533,878 B) | **1,719 (3,820,813 B across 34 types)** | 1,750 (4,821,840 B) |
| **Menus (`MENU`)** | `128..138, 145, 146, 200` (5-item 145) | **`128..138, 145, 146, 200` (item counts 100% identical to 3.3)** | `128..138, 145, 146, 200` |
| **Dialogs (`DLOG`)** | `128..173, 200` | **`128..175, 200` (includes `DLOG 172`)** | `128..171, 173..175, 200` |
| **`ppat` Resources** | — | **`[128, 129, 130]` only** (no `131..134` dialog textures!) | `[128..134]` + `Alternate Realmz Interface` |
| **Map Stride (`CL` / `Data A1`)** | `0x516C` (20,844 B) | **`0x7110` (28,944 B, with `0x1FA4` `seen` fog-of-war)** | `0x7110` (28,944 B) |
| **Preferences (`PRFN 128`)** | 57 B (`C&N Prefs`) | **57 B (`C&N Prefs` only, no `Finder File Tags`)** | 57 B (`C&N Prefs` + `Finder File Tags`) |
| **Music Engine** | `:Realmz Music:Default Music` (`CODE 14`) | **Full PlayerPRO/MADLibrary (`CODE 16`, 18,932 B, `STR# 140` byte-identical to 3.3)** | Full PlayerPRO/MADLibrary (`CODE 16`, 27,148 B) |
| **`GetNewControl` IDs** | — | **60/60 IDs 100% identical to 3.3** | 60 IDs |
| **ANSI Runtime (`CODE 13`)** | 25,266 B | **26,872 B (byte-identical size to 3.3)** | 26,872 B |

---

## 2. Realmz 3.0 `CODE` Segment Map (`build/extracted_30/extracted/`)

| Segment | 3.0 Size (B) | 3.3 Size (B) | Delta | JT (3.0) | CRELs (3.0) | Key Notes |
|---|---:|---:|---:|---:|---:|---|
| `CODE 1` | 1,234 | 1,234 | +0 | 10 | 0 | THINK C 6 / Symantec C 7 `__Startup__` loader |
| `CODE 2` | 31,320 | 30,478 | +842 | 8 | 1,620 | `actionpicker`, `attack`, `attack2`, `booty`, `buttonchoice` (no `checkpirate`/`registergame` here) |
| `CODE 3` | 32,084 | 24,868 | +7,216 | 18 | 2,490 | `castspell`, `change`, `shopchoice`, `combat` (moved to CODE 4 in 3.3), `checkkeypad` (974 B) |
| `CODE 4` | 28,400 | 30,492 | -2,092 | 10 | 2,112 | `combatchoice`, `thiefenc`, `encounter`, `encounter2` (moved to CODE 16 in 3.3) |
| `CODE 5` | 28,902 | 29,384 | -482 | 20 | 2,074 | `combatmap`, `fileprep`, `HandleMenuChoice`, `iconselect` |
| `CODE 6` | 24,282 | 24,384 | -102 | 14 | 1,601 | `items`, `killbody`, `levelup`, `loadsavedgame` (`0x7110` stride + `Journal`), `loadland` (308 B), `loadpixmap` (with `Data Castle`) |
| `CODE 7` | 24,252 | 24,286 | -34 | 6 | 1,815 | `modify`, `moveicon`, `moveparty`, `newland`, `scrolltext` (sole `BackPixPat` caller in 3.0) |
| `CODE 8` | 26,454 | 27,252 | -798 | 24 | 1,896 | `movemonster`, `Name`, `newcharacter`, `partyselect`, `plotportrait`, `yesno`, `resolvespell` |
| `CODE 9` | 16,432 | 16,624 | -192 | 28 | 1,040 | `savegame` (`0x7110` stride + `Journal`), `saveland` (278 B), `initscenario`, `shareware` (no `num==123`), `showcharge2` (100 B, no `showitemstats`), `iteminfo`, `warn` |
| `CODE 10` | 31,276 | 30,266 | +1,010 | 26 | 2,068 | `checkpirate` (+0x0004, 566 B, 70 serials + `reset data`), `checkpiratename` (+0x023A, 732 B), `showresults`, `Spellselect`, `temple`, `textbox`, `timeclick`, `threed` |
| `CODE 11` | 19,638 | 22,728 | -3,090 | 36 | 1,332 | `MenuInit` (1,488 B, `:Realmz PC Editor 3.0` / `2.5.2`), `updatemonstermenu`, `scratch`, `scratch2`, `updatefat` (`BackColor` yellow/red), `viewcharacter` |
| `CODE 12` | 12,028 | 11,548 | +480 | 20 | 886 | `ToolBoxInit` (4,026 B, no `Alternate Realmz Interface` / `Bag of Holding` / `ppat 131..134`), `MainLoop`, `openmain`, `quitgame` (removes `:Data Files:Journal`), `initbuffers` |
| `CODE 13` | 26,872 | 26,872 | +0 | 34 | 0 | THINK C 6 / Symantec C 7 ANSI C runtime library |
| `CODE 14` | 19,036 | 18,548 | +488 | 18 | 1,167 | `GWorldInit` (`ppat 128..130`), `Render`, `beast`, `savepref` (538 B), `getpref` (548 B), `createpref` (160 B), `openpref` (272 B, `C&N Prefs` only), `preferences` (no Indoor Party Icon) |
| `CODE 15` | 10,804 | 16,906 | -6,102 | 32 | 559 | `bodycount`, `updatenpcmenu`, `cansee`/`cansee2`, inline MacTraps glue |
| `CODE 16` | 18,932 | 27,148 | -8,216 | 14 | 9 | PlayerPRO / MADLibrary music driver (`RInitMusic`, `MADDirectSave`, `SetUpEffect`, etc.) |

---

## 3. Exact 3.0-Specific Adaptations Applied Over 3.3 Seed

Realmz 3.0 already introduces the 3.x engine (`0x7110` fog-of-war map stride, `Combat Data`, `Data Castle`, full `CODE 16` PlayerPRO/MADLibrary music with `STR# 140`, identical `MENU 128..200` item counts, and 60/60 identical `GetNewControl` IDs). `versions/3.0/src/` was seeded from `versions/3.3/src/` and adapted to exact 3.0 binary truth:

1. **No Textured Dialog `BackPixPat` (`ppat 131..134` absent in 3.0)**:
   - Realmz 3.0's resource fork only has `ppat` IDs `[128, 129, 130]` (used by `GWorldInit`) and its binary contains only **1** `BackPixPat` (`0xAA0B`) trap (in `CODE 7` `scrolltext.c`), versus **87** in 3.3.
   - Removed `OpenResFile("\p:Alternate Realmz Interface")` and `GetPixPat(131..134)` from `ToolBoxInit` (`centercursor.c`), stripped all 76 3.3-only `BackPixPat(...)` calls across 48 source files (preventing `BackPixPat(NULL)` crashes on Classic Mac OS), and restored 3.0's exact `BackColor(yellowColor)` / `BackColor(redColor)` / `RGBBackColor(&greycolor)` fatigue bar in `updatefat.c`.
2. **Startup & Data Files (`centercursor.c`, `menuinit.c`, `misc_seg11.c`, `quitgame.c`)**:
   - Removed 3.3-only `OpenResFile("\p:Scenario Development Kit:Bag of Holding")` and `controlKey` `":Data Files: Data I1"` / `":Data Files: Data  I2"` renames in `ToolBoxInit` (`centercursor.c`) and checks in `scratch`/`scratch2` (`misc_seg11.c`).
   - Updated PC Editor lookup in `menuinit.c` (`":Realmz PC Editor"`, `":Realmz PC Editor 3.0"`, `":Realmz PC Editor 2.5.2"`) and removed `":Realmz PC Editor 3.2"` from `misc_seg11.c`.
   - Added `remove(":Data Files:Journal");` in `quitgame.c` matching 3.0 `CODE 12` `quitgame`.
3. **Preferences (`pref_seg14.c`, `pref.c`, `preferences.c`)**:
   - Removed 3.3-only `Finder File Tags` modes `3..5` in `openpref` and `'MACS'`/`'pref'` branch in `createpref` (`pref_seg14.c`).
   - Removed 3.3-only `autonote` + `blank1..blank10` (`+0x12C..+0x13C`) reads/writes in `getpref`/`savepref` (`pref.c`).
   - Removed 3.3-only `"Select New Indoor Party Icon"` `litemHit == 8` branch in `preferences.c`.
4. **Registration, Piracy Check & Item Charges (`share-movecost-dialog.c`, `checkpirate.c`, `checkpiratename.c`, `showcharge.c`)**:
   - Removed 3.3-only `else if (num == 123)` (`"Enter the code you got from Fantasoft."` / `openpref(5)`) branch in `shareware` (`share-movecost-dialog.c`).
   - Updated `checkpirate.c` and `checkpiratename.c` to 3.0's `Data SUB -> Data SU8` / `CL -> CU` and `Realmz 2.5..1.2.2` paths (removing 3.3-only `Data I1`/`Data  I2` and `Realmz 3.0..3.3` paths).
   - Updated `showcharge2` (`showcharge.c`) to exact 3.0 binary truth (100 B): removed 3.3-only `showitemstats()` call and restored `blueColor` `"\p  X "` + `"\p !"` for `ch == -1 && item.sp1 > 1100`.
5. **Host C89 Verification**:
   - `python tools/check_c89_host.py 3.0`: **60/60 TUs compiled cleanly under MSVC `/TC` (x86), 0 compile errors, 0 duplicate symbols, 0 unresolved project symbols** (0.53s).
