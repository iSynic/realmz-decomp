# Realmz 5.1 vs Realmz 5.1.5 Binary & Function Diff Manifest

Generated from `build/extracted_51/unpacked/Realmz 5.1/Realmz 5.1.rsrc` (`build/extracted_51/extracted/`) against `extracted_515/` and `versions/5.1.5/`.

## 1. Executive Summary

| Metric | Realmz 5.1 | Realmz 5.1.5 | Delta (5.1 vs 5.1.5) |
|---|---:|---:|---:|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | **Identical compiler & startup** |
| **`CODE` Resources** | 18 (`CODE 0` + `CODE 1..17`) | 18 (`CODE 0` + `CODE 1..17`) | 0 |
| **Game `CODE` Segments** | 15 (`CODE 2..11`, `CODE 13..17`; `CODE 12` = 25,314 B ANSI) | 15 (`CODE 2..11`, `CODE 13..17`; `CODE 12` = 25,314 B ANSI) | 0 |
| **Total Game Code Size** | 367,982 B | 371,182 B | -3,200 B |
| **`belowA5` Globals** | 245,160 B | 253,236 B | -8,076 B (incl. -3,150 B `scen_extra_515` `Data Spell`) |
| **`aboveA5` Size** | 2,744 B | 2,744 B | 0 |
| **Jump Table Entries (`CODE 0`)** | 339 | 339 | 0 (same seg/A5 layout; 25 function-slot remaps in CODE 2/8) |
| **CREL Fixups** | 23,721 | 24,024 | -303 |
| **DREL Fixups** | 20 | 20 | 0 |
| **`DATA 0` / `ZERO 0`** | 2,710 B / 180 B | 2,734 B / 188 B | -24 B / -8 B (all tables byte-identical) |
| **`STRS 0` String Pool** | 14,180 B | 14,464 B | -284 B |
| **Game Functions** | **380** | 379 (LINK/JT) / 418 (total) | +1 (local `CODE 13 0x06D4`, -2 `open_data_races/caste_515`) |
| **`GetNewControl` IDs** | 63 | 63 | **100% identical** |
| **Resources Exported** | `Realmz_5.1_resources.rsrc` (1,677 rsrcs, 5,372,395 B, 35 types) | `Realmz_5.1.5_resources.rsrc` (1,698 rsrcs, 5,445,565 B, 35 types) | -21 (`PRFN`/`MENU`/`CNTL` identical) |
| **Ghidra Project** | `build/extracted_51/ghidra_proj/Realmz51` (`build/ghidra_smoke_51.txt`: 996 funcs, 5,620 A-traps) | `Realmz515` (998 funcs, 5,662 A-traps) | Analyzed |

## 2. Per-Segment Size Breakdown

| Segment | 5.1 Size | 5.1.5 Size | Delta | 5.1 CRELs | Key Notes |
|---|---:|---:|---:|---:|---|
| `CODE 01` | 1,234 | 1,234 | 0 | 0 | Identical THINK C 6/7 startup |
| `CODE 02` | 21,190 | 19,862 | +1,328 | 1,438 | `registergame` lives in CODE 2 (+1,462 B); no `open_data_races_515`/`open_data_caste_515` (-124 B); `xy` (-72 B), `openscenario` (-74 B) |
| `CODE 03` | 22,290 | 22,330 | -40 | 1,588 | `centerpict` (-40 B: no `land_type_515 == 10` horse icon branch) |
| `CODE 04` | 31,824 | 31,888 | -64 | 2,450 | `combat` (-12 B: no `nomagic_mon_515`), `combat_helper_2A8E` (-52 B: 1-arg `cancast`) |
| `CODE 05` | 28,390 | 28,580 | -190 | 1,990 | `combatmap` (-190 B: no `land_type_515 == 10` or `td.extra[1] == 5`) |
| `CODE 06` | 31,182 | 31,266 | -84 | 2,218 | `castspell` (-12 B, 1-arg `cancast`), `items` (-4 B, 1-arg `cancast`), `loadsavedgame` (-68 B) |
| `CODE 07` | 29,808 | 31,148 | -1,340 | 2,229 | `cancast` (-30 B: 1 arg, no `nomagic_party_515`), `newland` (-1,310 B) |
| `CODE 08` | 30,594 | 32,474 | -1,880 | 2,225 | `HandleEvent` & `newcharacter` live in CODE 17; `partyselect` (-1,040 B: no `Data RI`), `pickrace_515` (+20 B), `reduce` (-8 B), `resolvespell` (-20 B) |
| `CODE 09` | 32,416 | 32,560 | -144 | 1,799 | `showiteminfo_515` (-144 B: no `item.sp1 == -10` or scenario-bound notice) |
| `CODE 10` | 30,308 | 30,372 | -64 | 2,078 | `checkpirate` (-44 B), `checkpiratename` (-14 B), `takegold` (-4 B), `timeclick` (-16 B: no `no_regen_515`), `toweap` (+14 B: `char who`) |
| `CODE 11` | 20,108 | 20,112 | -4 | 1,315 | `updatecontrols` (-4 B: 1-arg `cancast`) |
| `CODE 12` | 25,314 | 25,314 | 0 | 0 | Identical ANSI runtime |
| `CODE 13` | 17,414 | 17,230 | +184 | 942 | Local helper `0x06D4` (+218 B), `shareware` (-24 B: single `BitSet(..., 6)`), `booty` (-10 B: 1-arg `cancast`) |
| `CODE 14` | 18,766 | 18,778 | -12 | 1,178 | `getpref` (swapped `BitSet` 6/8 order), `checkserial` (-12 B: single `BitSet(..., 6)`) |
| `CODE 15` | 17,628 | 17,636 | -8 | 1,000 | `buttonchoice` (-8 B: 1-arg `cancast`) |
| `CODE 16` | 29,824 | 29,934 | -110 | 807 | `encounter2` (-110 B: no `"boat"`/`"turn"` cheats; `"alter land"` instead of `"change land"`) |
| `CODE 17` | 6,276 | 7,012 | -736 | 464 | `registergame` moved to CODE 2; `HandleEvent` & `newcharacter` moved in from CODE 8; `ToolBoxInit` (-166 B: no `Scenario Names`, direct `Data Race`, single `BitSet(..., 6)`) |

## 3. Reconstructed Functional Deltas Applied to `versions/5.1/src/`

1. **`cancast(short who)` (1-arg ABI)**: Removed `quiet` parameter and `nomagic_party_515` check in `modify-cancast.c`; updated all callers (`booty.c`, `buttonchoice.c`, `castspell.c`, `combatinfo-combatchoice.c`, `items.c`, `updatecontrols.c`).
2. **Removed 5.1.5-only scenario flags**:
   - `hidexy_515` removed from `xy()` (`misc_seg11.c`).
   - `no_regen_515` removed from `reduce()` (`reduce.c`) and `timeclick()` (`textbox-time.c`).
   - `nomagic_mon_515` removed from `combat()` (`combat.c`).
3. **Removed 5.1.5-only `land_type_515 == 10` & snow tile expansion**:
   - `centerpict.c`: always uses `GetCIcon(13006 - killparty)` for `in_horse`.
   - `combatmap.c`: removed `land_type_515 == 10` and `td.extra[1] == 5`; restored `tempfield[x][y] - 6` in `case 4`.
4. **Removed 5.1.5-only per-scenario data overrides**:
   - `openscenario.c`: removed `Data Spell` (3,150 B) load; added `SysBeep(20)` when initializing missing `Data Solids`.
   - `new_515_seg02.c` / `new_515_seg08.c` / `centercursor.c`: removed `open_data_races_515` (`CODE 2 0x4D1A`) and `open_data_caste_515` (`CODE 2 0x4D58`); open `:Data Files:Data Race` and `:Data Files:Data Caste` directly.
   - `centercursor.c`: removed `OpenResFile("\p:Data Files:Scenario Names")`.
   - `partyselect_seg08.c`: removed `Data RI` scenario-restriction loader and button 21 handler.
5. **Registration / piracy bit-flag parity**:
   - `checkpirate.c`, `checkpiratename.c`, `checkserial.c`, `share-movecost-dialog.c`, `centercursor.c`: `BitSet(..., 6)` only (5.1.5 added `BitSet(..., 8)`).
   - `checkpirate.c`: exact 4 `remove()` targets (`:Realmz PC Editor 5.0 copy`, `:Realmz PC Editor`, `:Realmz 5.0 Copy`, `:Realmz Copy`).
   - `pref.c` (`getpref`): `BitSet(&serial, 6); BitSet(&serial, 8);` order.
   - `registergame.c`: `BitSet(&bonus, 8L)`, `BitSet(&templong, 8L)`, and `moveparty(-1)` on failure when `FrontWindow() == look`.
6. **UI / cheat strings**:
   - `new_515_seg09.c` (`showiteminfo_515`): removed `item.sp1 == -10` condition text and scenario-bound item warning; restored 5.1 `item.sp1 == 121` text.
   - `encounters.c` (`encounter2`): removed `"boat"` and `"turn"` cheats; restored `"alter land"`.
7. **A5 alias collision cleanup**:
   - `scrolltext.c`: replaced `box` with `backrect` (matches binary `A5-0x5F70`).
   - `registergame.c`: replaced `splash_rect_33` with `maprect` (matches binary `A5-0x5F58`).

## 4. Build Configuration

- `is_33 = True` (13-slot unified wrapper layout)
- `m68020 = False` (required for THINK C 5.0.1 unified builds)
- `separate_strs = True`
- Host C89 pre-check (`tools/check_c89_host.py 5.1`): **60 TUs, 0 compile errors, 0 duplicate symbols**.
