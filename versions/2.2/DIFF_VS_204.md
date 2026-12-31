# Realmz 2.2 vs Realmz 2.0.4 Binary & Source Diff

## Overview
- **Source archive**: `MacFormat 8/Shareware Internet/Juegos/Realmz 2.2 ƒ/Realmz 2.2.bin` (MacBinary -> `build/realmz_22_stage/Realmz 2.2.rsrc`, 3,846,025 bytes)
- **Compiler**: THINK C 5.x (identical `CODE 1` 1,214 B and `CODE 13` ANSI library 25,206 B)
- **Unpack stats**:
  - `2.0.4`: 15 CODE segments, `belowA5 = 179,248 B`, 263 JT entries, 20 DREL, 453 strings
  - `2.2`: 15 CODE segments, `belowA5 = 186,388 B` (+7,140 B), 281 JT entries (+18), 20 DREL, 18,668 CREL, 493 strings (+40)

## Segment Layout Diff (`CODE 1..18`)
| Segment | 2.0.4 Size (Fns) | 2.2 Size (Fns) | Delta | Summary of Changes |
|---|---:|---:|---:|---|
| CODE 1 | 1,214 B | 1,214 B | 0 B | Identical THINK C runtime startup |
| CODE 2 | 27,072 B (10) | 31,044 B (12) | +3,972 B (+2) | `attack`, `attack2`, `beast`, `booty`, `buttonchoice` updates + 2 new combat/NPC helpers |
| CODE 3 | 32,302 B (16) | 32,626 B (16) | +324 B | `centerfield`, `checkforsecret`, `checkmoney`, `combatmap` (61st terrain row `180`) |
| CODE 4 | 31,150 B (13) | 31,906 B (13) | +756 B | `combatchoice`, `combatsetup`, `combatupdate2`, `dropitem`, `encounters` (`:Data Files Data:CE`) |
| CODE 5 | 21,576 B (18) | 21,798 B (18) | +222 B | `getword` (+214 B) |
| CODE 6 | 23,842 B (15) | 23,946 B (15) | +104 B | `iteminfo`, `loadsavedgame`, `loadspell`/`loadspell2` (`:Data Files:Data S` direct open, -10 B each) |
| CODE 7 | 30,720 B (28) | 32,274 B (28) | +1,554 B | `preferences` (+144 B: Disable Music & Disable NPCs), `cancast`, `moveicon`, `newland` (+1,450 B) |
| CODE 8 | 19,158 B (20) | 19,754 B (20) | +596 B | `number` (+486 B), `removeitem` (+100 B) |
| CODE 9 | 15,048 B (24) | 15,236 B (24) | +188 B | `savegame`, `shoploop`, `showcharge2` |
| CODE 10 | 27,500 B (22) | 29,462 B (23) | +1,962 B (+1) | `showresults`, `spelllist`, `Spellselect`, `swap`, `temple`, `updatewalls`, `setfree` moved here (+630 B) |
| CODE 11 | 13,040 B (24) | 12,810 B (23) | -230 B (-1) | `MenuInit` (+84 B: Music & NPCs menus), `updatelight`, `updatespec`, `updatespell`; `setfree` moved to CODE 10 |
| CODE 12 | 10,194 B (17) | 10,384 B (17) | +190 B | `ToolBoxInit` / `allocbuffers` (`Music Disabled In Preferences`) |
| CODE 13 | 25,206 B (185) | 25,206 B (185) | 0 B | Identical THINK C ANSI C library |
| CODE 14 | 370 B (4) | — | -370 B | Merged into CODE 16 |
| CODE 16 | — | 1,210 B (12) | +1,210 B | Runtime/Sound/Gamma glue |
| CODE 17 | 7,286 B (5) | — | -7,286 B | Macrocosm 3D renderer moved into CODE 18 |
| CODE 18 | — | 25,120 B (52) | +25,120 B | MAD1 PlayerPRO music engine + Macrocosm 3D renderer + Print Order Form |

## Key Functional & Data Changes in 2.2
1. **Working Directory Migration (`:Current:` -> `:Data Files:`)**:
   - All 54 temporary/active game file paths migrated from `:Current:*` to `:Data Files:*` (and `:Current Data:CE` -> `:Data Files Data:CE`).
   - `loadspell` and `loadspell2` open `":Data Files:Data S"` directly instead of calling `getfilename("Data S")`.
2. **Combat Terrain Table (`DATA 0` / `combat_tile_tables.h`)**:
   - `tile_base_data` expanded from 60 to 61 3×3 terrain tiles (`+18 B` at `A5-145038 + 1080`), inserting tile 60 = `{{180,180,180},{180,180,180},{180,180,180}}`.
   - `combatmap.c` updated from `twixt(temp, 1, 60)` to `twixt(temp, 1, 61)`.
3. **Preferences (`DLOG 167` / `DITL 167`, `gPrefs204`)**:
   - Added item 28 (`Disable Music` -> `pref_disablemusic`) and item 29 (`Disable NPCs` -> `pref_disablenpcs`) inside the 40-byte `RealmzPrefs204` struct.
   - Wired all 12 unprefixed preference aliases (`hidedesktop`, `colormenus`, `autocash`, `autojoin`, `defaultspell`, `dropitemprotection`, `forgettreasure`, `manualbandage`, `showbleedmessage`, `showcast`, `shownextroundmessage`, `autoswitchmelee`) directly to `gPrefs204` so `WIND 132` black backdrop and all preference flags work on boot.
4. **Menus & UI Resources**:
   - `MBAR 128` adds `MENU 146` (`NPCs`) and `MENU 145` (`Music`).
   - `MENU 128` adds `Print Order Form`; `MENU 133` updates copyright to `©1994-95`; `MENU 200` updates Journal shortcut text.
   - `vers 1` updated to `2.2` (`versionstr = "\pVersion 2.2"`).
5. **Anti-Piracy (`setfree.c`)**:
   - Added removal entries for `:Realmz 2.1`, `:Realmz 2.0.4`, `:Realmz 2.0.3`, `:Realmz PC Editor`, and `:Save:Game A..J:Data I1`.
6. **Alias Parity (`variables.h`)**:
   - Aliased `demodata -> gotword` and `maprect -> textrect` (eliminating duplicate globals in `globals_1.c` / `realmz_globals.h`).
