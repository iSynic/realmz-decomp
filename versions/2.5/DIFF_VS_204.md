# Realmz 2.5 Architecture & Version Diff (`2.0.4 → 2.5 → 3.3`)

Complete binary-truth architectural comparison of **Realmz 2.5** (Classic 68k Macintosh, compiled with THINK C 6 / Symantec C 7, `vers#1 = "Version 2.5"`, `1994-1996 Tim Phillips`) against **Realmz 2.0.4** and **Realmz 3.3**.

---

## 1. High-Level Summary (`2.0.4 → 2.5 → 3.3`)

| Aspect | Realmz 2.0.4 | Realmz 2.5 | Realmz 3.3 |
|---|---|---|---|
| **Compiler / ABI** | THINK C 5.0.1 (`CODE 1` = 1,214 B) | **THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B)** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) |
| **`CODE` Resources** | 16 total (`CODE 0..14, 17`) | **16 total (`CODE 0..15`)** | 17 total (`CODE 0..16`) |
| **Game Code Size** | 259,258 B (253.2 KB) | **314,324 B (307.0 KB)** (+55.1 KB over 2.0.4) | 334,912 B (327.1 KB) |
| **`belowA5` Globals** | 179,248 B | **214,954 B** (+35,706 B over 2.0.4) | 234,658 B |
| **Jump Table Entries** | 263 | **298** | 320 |
| **Strings (`DATA 0`)** | 453 | **537** (352 shared with 3.3 vs 269 with 2.0.4) | 618 |
| **Resources (non-code)** | 1,552 | **1,619** (3,533,878 B across 31 types) | 1,750 |
| **Menus (`MENU`)** | `128..138, 200` | **`128..138, 145, 146, 200`** (adds Music & NPCs) | `128..138, 145, 146, 200` |
| **Dialogs (`DLOG`)** | `128..170, 200` | **`128..173, 200`** (adds 171, 172, 173) | `128..171, 173..175, 200` |
| **Map Stride (`CL` / `Data A1`)** | `0x516C` (20,844 B) | **`0x516C` (20,844 B)** (no `90×90` `seen` fog-of-war) | `0x7110` (28,944 B, with `0x1FA4` `seen`) |
| **Free Disk Space Guard** | None | **512 KB (`0x7D000`)** in `CODE 6` & `CODE 9` | 512 KB (`0x7D000`) |
| **Preferences (`PRFN 128`)** | `:Data Files:Realmz Preferences` | **`PRFN 128` (57 B, identical to 3.3)** + `C&N Prefs` | `PRFN 128` (57 B) + `C&N Prefs` + `Finder File Tags` |
| **Music Engine** | Sound Manager SFX only | **`:Realmz Music:Default Music`** (`CODE 14`, 5-item `MENU 145`) | Full PlayerPRO/MADLibrary (`CODE 16`, 18-item `MENU 145` + `STR# 140`) |
| **3D Dungeon Engine** | `CODE 17` (7,286 B) | **`CODE 14` (27,694 B)** (GWorld + orderform + prefs + music) | `CODE 14` (18,548 B) |
| **ANSI / MacTraps** | `CODE 13` (25,206 B) + `CODE 14` (370 B) | **`CODE 13` (25,266 B)** + inline in **`CODE 15` (11,924 B)** | `CODE 13` (26,872 B) + `CODE 15` (16,906 B) |

---

## 2. Realmz 2.5 `CODE` Segment Map (`extracted_25/`)

| Segment | Size (B) | JT Entries | CRELs | Key Contents |
|---|---:|---:|---:|---|
| `CODE 1` | 1,234 | 10 | 0 | THINK C 6 / Symantec C 7 `__Startup__` loader |
| `CODE 2` | 32,106 | 8 | 1,683 | `actionpicker`, `attack`, `attack2`, `beast`, `bodyfield`, `bodyground`, `booty`, `updatebootymoney`, `buildmonster` (no 3.3 `checkpirate`/`registergame`) |
| `CODE 3` | 31,420 | 18 | 2,437 | `castspell`, `showspelllist`, `drawquickslot`, `center*`, `change`, `check*`, `class`, `collide`, `combaterror` |
| `CODE 4` | 28,388 | 10 | 2,104 | `combat`, `combatinfo`, `combatchoice`, `compactitems`, `delay`, `Display`, `drawbody`, `dropitem`, `thiefenc`, `encounter`, `encounter2` |
| `CODE 5` | 27,858 | 21 | 2,009 | `combatmap`, `combatupdate*`, `fastplot`, `fileprep`, `flash*`, `loaddoor*`, `getchoice`, `getscroll`, `getup`, `HandleMenuChoice`, `iconselect` |
| `CODE 6` | 23,952 | 14 | 1,588 | `items`, `killbody`, `levelup`, `loadsavedgame` (`0x516C` land stride + Journal), `loadland` (`0x516C`), `loadpixmap` (`Data P/I1/I2/SUB`, no `Data Castle`), `loadspell*`, `makescroll`, `showmap` |
| `CODE 7` | 23,600 | 5 | 1,808 | `modify`, `cancast`, `itemcost`, `moveicon`, `moveparty`, `newland` (16,430 B; no `scrolltext`) |
| `CODE 8` | 26,388 | 24 | 1,892 | `movemonster`, `Name`, `newcharacter`, `partyselect`, `partyloss`, `plot*`, `pick*`, `yesno`, `reduce`, `removeitem`, `resist`, `resolvespell` |
| `CODE 9` | 15,940 | 28 | 1,008 | `savegame` (with `Journal`, `0x516C` land stride), `saveland` (`0x516C`), `order`, `shoploop`, `initscenario` (`0x516C`), `checkdemo`, `shareware`, `checkscenarios`, `iteminfo`, `warn` |
| `CODE 10` | 30,820 | 25 | 1,988 | `showresults`, `ShowStats`, `spelleffect`, `spelllist`, `Spellselect`, `swap`, `temple`, `textbox`, `timeclick`, `threed`, `updatewalls`, `missileset` |
| `CODE 11` | 22,942 | 38 | 1,444 | `getversion`, `MenuInit`, `updatemonstermenu`, `movecalc`, `scrollitems`, `scratch`/`scratch2`, `savechar`, `quitgame`, `openscenario`, `update*`, `viewcharacter`, `wear` |
| `CODE 12` | 11,292 | 19 | 839 | `ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `openmain`, `updatemain`, `allocbuffers`, `initbuffers`, `sound` |
| `CODE 13` | 25,266 | 29 | 0 | THINK C 6 / Symantec C 7 ANSI C runtime library |
| `CODE 14` | 27,694 | 19 | 900 | `GWorldInit`, `HideMenuBar`/`ShowMenuBar`, `updatecompass`, `UpdateWindow`, `Render`, `SetViewVariables`, 2.5 music driver (`:Realmz Music:Default Music`), `orderform`, `getpref`/`savepref`/`openpref`/`createpref` (`C&N Prefs`) |
| `CODE 15` | 11,924 | 30 | 589 | `bodycount`, `updatenpcmenu`, `monsterupdate`, `buttonchoice`, `checkcomputer`, `cansee`/`cansee2`, `combatsetup`, `destroymonster`, `emptyque`, `lookupicon`, inline MacTraps glue |

---

## 3. Exact 2.5-Specific Adaptations Applied Over 3.3 Seed

Because Realmz 2.5 shares 93% of its strings (352/380), THINK C 6 ABI, `PRFN 128` (57 B byte-identical), `MENU 145`/`146`, `CODE 14` (`GWorldInit`/`orderform`/`pref`), and `CODE 15` (`bodycount`/`updatenpcmenu`/MacTraps) with 3.3 — and its 307 KB of game code requires the 15-slot unified layout (`is_33`) — `versions/2.5/src/` was seeded from `versions/3.3/src/` and adapted to exact 2.5 binary truth:

1. **Map Stride (`0x516C` vs `0x7110`)**: Removed `seen`/`landmap` (`0x1FA4` B) reads/writes in `loadland-loadpixmap.c`, `save-direction-order.c` (`savegame`, `saveland`), `setupnewgame.c` (`initscenario`), `loadsavedgame_seg06.c`, and fog-of-war tile hiding in `centerpict.c`.
2. **Startup & Data Files (`centercursor.c`, `loadland-loadpixmap.c`, `misc_seg11.c`)**:
   - Removed 3.3-only `fopen(":Data Files:Combat Data")` (absent in 2.5 `Data Files`), `OpenResFile(":Alternate Realmz Interface")`, `":Scenario Development Kit:Bag of Holding"`, `":Data Files:Data Castle"`, and `":Data Files: Data I1"` / `":Data Files: Data  I2"` renames/checks.
   - Restricted PC Editor lookup to `":Realmz PC Editor"` in `menuinit.c` and `misc_seg11.c`.
3. **Menus (`menuinit.c`, `handlemenuchoice.c`, `centercursor.c`)**:
   - `MENU 128` (Apple): 2 items (`About Realmz™`, `Print Order Form`) + DAs (removed 3.3 scenario info items 4..9).
   - `MENU 135` (Sound): 8 items (`1..8`, Sound F/X volume only; removed 3.3 Music Volume items `12..19` and `+2` offset).
   - `MENU 145` (Music): 5 items (`Play Music`, `Choose New Music`, `-`, `Currently Playing`, `No Music Selected`; removed 3.3 playlist toggles `8..18`).
4. **Music (`music.c`)**: Uses `":Realmz Music:Default Music"` (no `STR# 140` in 2.5) and never exits to shell if audio driver init returns non-zero.
5. **Registration & Preferences (`share-movecost-dialog.c`, `pref_seg14.c`, `checkpirate.c`, `checkpiratename.c`, `registergame.c`)**:
   - Removed 3.3-only `Finder File Tags` modes (`3..5`) in `pref_seg14.c`, `":Data Files:CU"` rename and `num == 123` branch in `share-movecost-dialog.c`, and stubbed `checkpirate`/`checkpiratename`/`registergame` (absent from 2.5 `CODE 2`).
