# Realmz 8r1 (v8.0.7) vs Realmz 7.1.2 Binary-Truth Diff

## Executive Summary
- **Source binary**: `F:\Unarchiver\Realmz 8r1\Realmz 8.r1.rsrc` (`vers#1`: `v8.0.7 Copyright © 1994-2002 Tim Phillips.`)
- **Compiler / Model**: Metrowerks CodeWarrior 68k Far-Model
- **Resources**: 113 total (109 exported non-code resources + `CODE 0/1/2` + `DATA 0`).
  - Added `icns 49081` (2,296 B), updated `SIZE -1` (65535), updated `vers 1` (`7.1.2` -> `8.0.7`, © 1994-2002).
  - `PRFN 128`, `DLOG 300`, `DITL 300`, `TEXT`, `styl`, `BNDL`, `FREF`, `ICN#`, `icl4`, `icl8`, `ics#`, `ics4`, `ics8` preserved byte-for-byte.
- **Code / Data Layout**:
  - `CODE 0`: 24 B (`aboveA5 = 0x3F280` / 258,688 B, `belowA5 = 0x1DF0` / 7,664 B, `jt_size = 0x8`, `jt_off = 0x20`).
  - `CODE 1`: 427,044 B (`0x68424`), containing startup loader (`0x0000..0x0A25`), **331 game functions** (`actionpicker`..`wear`), and **8 math runtime functions** (`cos`, `sin`, `sqrt`, `nanl`, `nan`, `__inf`, `num2dec`, `NaN`) = **339 MacsBug symbols**.
  - `CODE 2`: 30,809 B (`0x7859`), CodeWarrior 68k Far C/MacOS standard library runtime segment (`0x74AE` B code + 939 B relocation tail, 0 MacsBug symbols, 187 `RTS`, 46 `LINK A6` frames; entry at `0x0C` is `__exit`/`atexit`). Moving C/MacOS runtime from `CODE 1` into `CODE 2` accounts for `CODE 1` shrinking by ~58 KB vs `7.1.2` (`485,276` B -> `427,044` B).
  - `DATA 0`: 56,727 B (3 compressed chunks + 6 relocation streams totaling **28,850** relocations: `data_to_a5=34`, `data_to_code1=1`, `data_to_self=0`, `code1_to_a5=28800`, `code1_to_code1=15`, `code1_to_self=0`; 0 leftover bytes).

## Major Architectural Changes (7.1.2 -> 8r1 / 8.0.7)

### 1. 800×600 Widescreen UI & 15×13 Map Viewport
- **Minimum display requirement**: raised from `640 × 480` (`< 460` height check) to `800 × 600` (`< 580` height check; `GlobalTop = (depth - 600)/2 + 20`, `GlobalLeft = (width - 800)/2`).
- **Bit depth check**: relaxed from `pixelSize != 8` to `pixelSize < 8` (allowing 16/32-bit displays without forcing 256-color switch).
- **Screen-expansion globals**:
  - `gHOffset` (`A5+0x3F264`, `short`, initialized to `160` / `0xA0` = +5 tiles wide)
  - `gVOffset` (`A5+0x3F262`, `short`, initialized to `96` / `0x60` = +3 tiles tall)
  - Applied across ~74 functions for `MoveControl`, `MoveWindow`, `SetRect`, `MoveTo`, and main/combat/shop/item/booty/dialog layouts.
- **Map & Combat viewport**: expanded from `10 × 10` tiles (`320 × 320` px, center `(5, 5)`, max `(9, 9)`) to **`15 × 13` tiles** (`480 × 416` px, center `(8, 6)` overland / `(7, 6)` combat, max `(14, 12)`):
  - `centerpict`, `centerfield`, `checklayout`, `checkkeypad`, `attack2`, `getup`, `drawspell`, `spelltargets`, `moveicon`, `combat`, `combatchoice`, `combatsetup`, `combatupdate`, `combatupdate2`, `GWorldInit`, `xy`.
- **`mainscreeninit` (`openmain.c`)**: `GetNewControl(1000, ...)` -> `GetNewControl(1001, ...)`; all main-window controls shifted by `(gHOffset, gVOffset)` via `MoveControl`.
- **3D Dungeon click zones**: `threed_up_8r1`, `threed_down_8r1`, `threed_left_8r1`, `threed_right_8r1` (`A5+0x3BF52..0x3BF6A`) initialized in `ToolBoxInit` centered by `(gHOffset/2, gVOffset/2)` and used in `threed.c`.
- **New 800×600 Quick-Info bar & Shop Wings** (`new_8r1.c`):
  - `quickinfo(char_idx, item_slot, item_id, win_kind)` (774 B): renders PICT `218` (`0xDA`) bottom quick-info bar (`top=460, height=gVOffset, width=800`) in items/booty/shop windows with item description and stat bonuses.
  - `updateshopwings(left_idx, right_idx)` (356 B): renders PICT `217` (`0xD9`) left/right shop wings (`0..80` and `720..800`, `top=387..460`) showing item count and encumbrance.
  - `stringnozero(val)` (50 B) and `stringnozeronoplus(val)` (42 B): formatted positive stat drawers.
  - `quickinfo_btn_8r1` (`A5+0x3F266`, `ControlHandle`): new control created in `Showitems` (`openshop`) and handled in `choice` (`shopchoice`) / `change`.
- **Combat, Roster & Scenario Script Enhancements**:
  - `inpartyselect_8r1` (`A5+0x3E4A0`, `char`): guards `updatechar`/`updatepictbox`/`updateprep` X offsets during `partyselect`.
  - `monbattleid_8r1[100]` (`A5+0x3F096`, `short[100]`): populated in `combatsetup.c` from `battle.battle[][]` and queried/updated by `newland` opcodes `123`/`124`.
  - `summon_monid_8r1` (`A5+0x3F15E`, `short`): records `summonid` in `combatchoice`.
  - `no_npc_combat_8r1` (`A5+0x3D1B6`, `char`): set by new `newland` opcode `105`.
  - `DeathQueueEntry` / `TodoQue33`: expanded from 14 B to 16 B by adding `short monnum` at `+0x04` (`killbody.c`).
  - `combat.c`: added `cansee` LOS check for monster ranged spells; `combatupdate2`: added 800×600 right-wing PICT `164` monster immunity/save indicator lights.

### 2. MADH Music Engine Stripped
- `music()` (`894 B -> 8 B`) and `updatemusic()` (`244 B -> 8 B`) replaced by empty stubs.
- `ToolBoxInit`: removed `MADInitLibrary` / `Plugs` initialization and `GetMCInfo`/`SetMCInfo` calls (also removed from `main`).
- `DoFreeBeforeQuit`: removed `MADStopDriver`/`CleanDriver`/`MADDisposeMusic`/`MADDisposeDriver`.
- `HandleMenuChoice`: removed Music menu (`case 145`) handler.
- Removed `DATA 0` strings: `Custom 1..3 Music`, `MADH`, `MADDispose (*music) !`, `Plugs`, `Err Plug*`, `Error in MADH`, `Error in VInstall`, `NewPtrSys Error`, `String to biiig !`.

### 3. Preferences, Character Editor, and Registration Cleanup
- `PrefRecord33` (`savepref`): `NewHandleClear(0x13E)` -> `NewHandleClear(0x140)` (+2 bytes).
- `getpref`: removed `checkformismatch()` call.
- `MenuInit`: replaced Character Editor `7.0.0..7.1.0` / `7.0.0..7.1.0 DEMO` probes with `10.0 DEMO`, `10.0.1 DEMO`, `10.1 DEMO`.
- `ToolBoxInit`: removed `MyrRemove(":Realmz 6.0.5")`, `MyrRemove(":Realmz 6.1 b8")`, and `Realmz Update Gem 1..3` probes (retaining `4..7`).
- `HandleMenuChoice`: removed `"Not a valid location for a note."` guard, `GetNewDialog(164)` -> `GetNewDialog(1164)` (`0x48C`), updated bottom-bar redraw to `pict(203, ...)` with `(gHOffset, gVOffset)`.
- `saveland`: level bounds check `30 -> 20`.
- **6 removed functions**: `MyrCopyMask`, `MyrPreserveScreen`, `MyrRestoreScreen`, `MyrScreenToScreen`, `getappname`, `checkformismatch`.

### 4. `r1` Community Patch Notes (`r1 changes.txt`)
- The `Realmz 8r1` distribution pairs the `v8.0.7` engine binary (`Realmz 8.r1.rsrc`) with `r1` data-file and scenario balance/bugfix patches (`Data Files/` spells, items, races, castes, and scenario scripts for CoB, PtP, AoGM, CitC, DtN, WD, TSoT).

## Function-Level Breakdown (331 Game Functions)
- **Identical to 7.1.2**: 211
- **Same-size semantic changes**: 8 (`attack2`, `checklayout`, `checkkeypad`, `getup`, `drawspell`, `savepref`, `saveland`, `spelltargets`)
- **Size-changed vs 7.1.2**: 108 (including 2 stubbed music functions `music`, `updatemusic`)
- **Added in 8r1**: 4 (`quickinfo`, `stringnozero`, `stringnozeronoplus`, `updateshopwings`)
- **Removed from 7.1.2**: 6 (`MyrCopyMask`, `MyrPreserveScreen`, `MyrRestoreScreen`, `MyrScreenToScreen`, `getappname`, `checkformismatch`)
