# Realmz 1.6.2 — Binary & Architectural Diff vs 1.2.2 and 2.0.4

## Executive Summary

Realmz 1.6.2 (`vers#1: 1.6.2`, MacFormat 4 distribution) is a Classic Mac 68k THINK C 5.0.x application (`15` `CODE` resources: `CODE 0` jump table + `CODE 1` startup + `CODE 2..12` game segments + `CODE 13` ANSI + `CODE 14` MacTraps, `belowA5 = 177,478` bytes, `257` jump-table entries, `403` strings).

Architecturally, **1.6.2 is the direct predecessor of 2.0.4** rather than a minor patch over 1.2.2:
- **vs 1.2.2**: `belowA5` grew from `72,292` B to `177,478` B (+105,186 B), introducing the full 1.6.x/2.0.x engine (Preferences dialog `DLOG 167`, scenario menu `MENU 130` with City of Bywater / Prelude to Pestilence / Assault on Giant Mountain, Note Keeper `MENU 200`, expanded `CODE 2..12` layout, `257` vs `249` JT entries).
- **vs 2.0.4**: `CODE 2..12` have the **exact same segment layout**, the first `79,544` bytes of `globals_below_a5.bin` (including all combat tile tables at `0x9F46`) are **byte-for-byte identical**, and `1.6.2` differs from `2.0.4` by a clean, well-defined set of features added in 2.0.x.

## Segment Comparison

| Segment | 1.2.2 Size | 1.6.2 Size | 2.0.4 Size | 1.6.2 vs 2.0.4 | Notes |
|---:|---:|---:|---:|---:|---|
| CODE 1 | 1,214 B | 1,214 B | 1,214 B | 0 B | THINK C 5.0.x startup loader |
| CODE 2 | 32,228 B | 26,822 B | 27,072 B | -250 B | Combat / attack / booty / buttonchoice |
| CODE 3 | 13,856 B | 31,230 B | 32,302 B | -1,072 B | Spells / centerpict / checkkeypad / combat / shopchoice |
| CODE 4 | 25,058 B | 31,504 B | 31,150 B | +354 B | combatchoice / combatsetup / encounters |
| CODE 5 | 30,882 B | 21,010 B | 21,576 B | -566 B | fileprep / getup / HandleMenuChoice (no Journal) |
| CODE 6 | 10,342 B | 23,332 B | 23,842 B | -510 B | items / levelup / loadsavedgame / showmap |
| CODE 7 | 23,164 B | 30,468 B | 30,720 B | -252 B | preferences / moveicon / newcharacter / newland |
| CODE 8 | 14,638 B | 19,728 B | 19,158 B | +570 B | partyselect / pickportrait / reduce / resolvespell |
| CODE 9 | 13,258 B | 15,244 B | 15,048 B | +196 B | savegame / initscenario / shareware / showtargets |
| CODE 10 | 20,166 B | 26,466 B | 27,500 B | -1,034 B | showresults / temple / textbox / threed (2D only) |
| CODE 11 | 10,298 B | 12,770 B | 13,040 B | -270 B | fade / update* / viewcharacter / wear (no `setfree`) |
| CODE 12 | — | 10,016 B | 10,194 B | -178 B | ToolBoxInit / main / openmain / quitgame |
| CODE 13 | 334 B (glue) | 25,206 B | 25,206 B | 0 B | THINK C 5.0.x ANSI.rsrc (identical) |
| CODE 14 | — | 350 B | 370 B | -20 B | THINK C 5.0.x MacTraps glue |
| CODE 15/16 | 14,366 / 25,206 B | — | — | — | 1.2.2-only segment IDs |
| CODE 17 | — | — | 7,286 B | -7,286 B | 2.0.4-only 3D raycaster (`GWorldInit`, `Render`, `UpdateWindow`, `SetViewVariables`, `updatecompass`) |

## Key Functional Differences (1.6.2 vs 2.0.4)

1. **No 3D Raycaster (`CODE 17` absent)**:
   - `GWorldInit`, `UpdateWindow`, `SetViewVariables`, `Render`, `updatecompass` do not exist in 1.6.2.
   - Dungeons (`threed.c`) render exclusively in classic 2D top-down wall view (`updatewalls` / `plotwall`) with no Space-bar 3D view toggle and no `"Space bar to toggle view."` / `"3D View Only."` banner.
   - All `UpdateWindow` / `UpdateWindow3D` / `GWorldInit` / `drawmap` / `update_light` calls in `ToolBoxInit.c`, `buttonchoice.c`, `centerpict_seg03.c`, `handlemenuchoice.c`, `mapstuff.c`, `newland.c`, `reduce.c`, `resolvespell.c`, and `threed.c` are absent in 1.6.2.
2. **No Journal Feature**:
   - `MENU 200` (`Maps/Notes`) has only `Note Keeper`, `-`, and scenario maps (`theItem - 3` / `t + 2` indexing vs `theItem - 4` / `t + 3` in 2.0.4).
   - No `:Current:Journal` copy/save/remove in `loadsavedgame_seg06.c`, `save-direction-order.c`, `quitgame.c`, `handlemenuchoice.c`, or `textbox-time.c` (`Cmd+T` `"Note Taken."`).
3. **Classic `MENU 129` (`Game` menu) Item Ordering**:
   - `1.6.2`: `1=Quit`, `2=-`, `3=Load Saved Game`, `4=-`, `5=Save Current Game`, `6=Fast Save`, `7=Revert to previous game`.
   - `2.0.4`: reordered to `1=Load`, `2=Revert`, `3=Save`, `4=Fast Save`, `5=-`, `6=Quit`.
   - Updated across `handlemenuchoice.c`, `booty.c`, `combatsetup.c`, and `partyloss.c`.
4. **Preferences Dialog (`DITL 167`)**:
   - `1.6.2` has 24 items (checkboxes `5..24`); items `25` (`Switch To 256 Colors On Startup`) and `27` (`Auto switch to melee in combat`) were added in 2.0.4.
5. **No `setfree` Anti-Piracy Killer**:
   - `setfree` (`CODE 11` in 2.0.4, deleting `:Realmz 1.2..2.0.2` and `:Data Files:Data 1`) does not exist in 1.6.2.
6. **Registration Prompts & Restrictions (`newland.c`)**:
   - Uses 1.6.2 wording (`"...on line 1 of the registration form."` / `"...on line 2 of the registration form for this scenario."`) and omits 2.0.4's `case 98` `"Sorry, you cannot enter this area until you have registered."`.
7. **Compiler Codegen**:
   - `1.6.2` was compiled without the THINK C 6 loop-invariant address-hoisting pass present in `2.0.4`, producing slightly larger non-hoisted loops (+8B to +92B) for identical C functions.

## DATA 0 & Resource Parity

- `versions/1.6.2/resources/Realmz_1.6.2_resources.rsrc`: 1,541 non-code resources (11,797,712 bytes) exported byte-for-byte with round-trip verification.
- `combat_tile_tables.h`: verified byte-for-byte identical at `DATA 0 + 0x9F46` (2,034 bytes).
- `RealmzQDGlobals gQD` (206 bytes), contiguous `gPrefs204` (`Realmz Preferences`) and `Data I1` blocks, and all `variables.h` aliases (`demodata -> gotword`, `maprect -> textrect`, etc.) verified with 0 audit issues.
