# Realmz 4.3.4 vs Realmz 4.1.2 Binary & Function Diff Manifest

Generated from `build/extracted_434/Realmz™ 4.3.4/Realmz 4.3.4.rsrc` (`build/extracted_434/extracted/`) against `extracted_412/` (`versions/4.1.2/`) and `extracted_515/` (`versions/5.1.5/`).

## 1. Executive Summary

| Metric | Realmz 4.1.2 | Realmz 4.3.4 | Delta |
|---|---:|---:|---:|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | **Identical compiler & ANSI runtime** |
| **`CODE` Resources** | 17 (`CODE 0` + `CODE 1..16`) | 17 (`CODE 0` + `CODE 1..11, 13..17`) | `0` (`CODE 12` moved to `CODE 17`) |
| **Game `CODE` Segments** | 14 (`CODE 2..12, 14..16`) | 14 (`CODE 2..11, 14..17`) | `0` (`CODE 13` = 26,872 B ANSI) |
| **Total Game Code Size** | 339,086 B | 350,976 B | +11,890 B |
| **`belowA5` Globals** | 234,480 B | 227,980 B | -6,500 B (`STRS 0` enabled: 13,458 B) |
| **`aboveA5` Size** | 2,640 B | 2,624 B | -16 B |
| **Jump Table Entries (`CODE 0`)** | 326 | 324 | -2 |
| **CREL Fixups** | 21,781 | 22,466 | +685 |
| **DREL Fixups** | 20 | 20 | `0` |
| **Separate `STRS 0`** | None (0 B) | **13,458 B** (551 strings) | **First version with Separate STRS** |
| **`PRFN 128` Size** | 57 B | **64 B** (byte-identical to 5.1.5) | +7 B |
| **Game Functions** | 382 | **371** (primary) | 248 identical, 113 modified, 10 new |
| **Resources Exported** | `Realmz_4.1.2_resources.rsrc` (1,746 rsrcs, 4,884,252 B) | `Realmz_4.3.4_resources.rsrc` (1,650 rsrcs, 4,972,186 B) | 34 types |
| **Ghidra Project** | `build/ghidra_projects/Realmz412` | `build/extracted_434/ghidra_project/Realmz434` (966 funcs, 5,340 A-traps) | Analyzed (`68000:BE:32:Mac`) |

## 2. Per-Segment Breakdown

| Segment | Base VAddr | 4.1.2 Size | 4.3.4 Size | Delta | CREL | JT | Notes |
|---|---:|---:|---:|---:|---:|---:|---|
| `CODE 01` | `0xA0010000` | 1,234 | 1,234 | 0 | 0 | 10 | THINK C startup loader |
| `CODE 02` | `0xA0020000` | 27,390 | 30,440 | +3,050 | 1,606 | 10 | Absorbed `MenuInit`, `openscenario` from `CODE 11` |
| `CODE 03` | `0xA0030000` | 24,908 | 25,456 | +548 | 1,932 | 17 | `centerfield` (5.1.5-exact), `castspell`, `chooseclass` |
| `CODE 04` | `0xA0040000` | 21,244 | 31,780 | +10,536 | 2,441 | 7 | Absorbed `combat` from `CODE 12` |
| `CODE 05` | `0xA0050000` | 28,926 | 24,474 | -4,452 | 1,614 | 19 | `HandleMenuChoice` moved to `CODE 17`; `combatmap` +1,596 B (Desert) |
| `CODE 06` | `0xA0060000` | 23,896 | 25,072 | +1,176 | 1,656 | 14 | `loadpixmap` +80 B (`Data Desert`), `showmap` (5.1.5-exact), `levelup` |
| `CODE 07` | `0xA0070000` | 24,332 | 25,262 | +930 | 1,885 | 6 | `newland` +972 B (`Data Solids` / `Data Desert`) |
| `CODE 08` | `0xA0080000` | 27,050 | 26,506 | -544 | 1,841 | 24 | `newcharacter` moved to `CODE 17`; added `clamp_515`, 4-arg `plotportrait`, `pickrace`, `choice2` (`Data SD2`) |
| `CODE 09` | `0xA0090000` | 16,672 | 17,134 | +462 | 1,078 | 28 | Absorbed `registergame` from `CODE 10`; added `popup_strlist` (5.1.5-exact) |
| `CODE 10` | `0xA00A0000` | 28,656 | 28,288 | -368 | 1,931 | 24 | `checkpirate` (96 serials, 16 removes), `checkpiratename` (57 names), `spelleffect` (2-arg multi-target) |
| `CODE 11` | `0xA00B0000` | 28,402 | 27,974 | -428 | 1,813 | 50 | Added scenario installer (`0x02F0`), `checkreg` (`0x28FE`), custom portrait/tactical helpers (`0x29F6`..`0x2C5C`), updated `updatespec` |
| `CODE 13` | `0xA00D0000` | 26,872 | 26,872 | 0 | 0 | 34 | THINK C ANSI runtime (byte-identical size) |
| `CODE 14` | `0xA00E0000` | 18,526 | 18,724 | +198 | 1,171 | 15 | `openpref` (5.1.5-exact, `Finder Tag Preferences`), `savepref`, `checkserial`, `orderform`, `preferences` |
| `CODE 15` | `0xA00F0000` | 17,258 | 17,170 | -88 | 966 | 34 | `destroymonster` (5.1.5-exact), `FSRead`/`FSWrite` shared entry |
| `CODE 16` | `0xA0100000` | 30,552 | 31,098 | +546 | 866 | 21 | `MyDoubleBackProc` + `show_splash` (5.1.5-exact) |
| `CODE 17` | `0xA0110000` | 0 | 21,598 | +21,598 | 1,666 | 11 | Former `CODE 12` (`ToolBoxInit`, `HandleEvent`, `openmain`) + `newcharacter`, `HandleMenuChoice`, `shareware` |

## 3. Key Feature & Data Deltas (`4.1.2 → 4.3.4`)

1. **Separate `STRS 0` (13,458 B)** enabled for the first time (`separate_strs=True`).
2. **64-byte `PRFN 128` preferences** (byte-for-byte identical to 5.1.5) stored in `"Finder Tag Preferences"`; legacy `:Data Files:Realmz Preferences` migration removed from `ToolBoxInit`.
3. **Custom Portraits & Tacticals**: `ToolBoxInit` opens `:Data Files:Portraits` (`res_file_403a`) and `:Data Files:Tacticals` (`res_file_403c`) instead of `:Realmz Portraits`; `:Alternate Realmz Interface` supported.
4. **Desert Tileset**: `loadpixmap` adds `case 5: ":Data Files:Data Desert"`.
5. **Scenario `Data Solids`**: `openscenario` loads/initializes 1,024-byte `Data Solids` file per scenario.
6. **Piracy & Registration**:
   - `checkpirate`: exact 96-entry `DATA 0` serial table (first 96 of 5.1.5's 97 entries) + 16 4.x `remove()` targets.
   - `checkpiratename`: exact 57-entry blacklist from `STRS 0`, renames `:Data Files:Data RI` ↔ `:Data Files: Data  R1`.
   - `pref.c` / `checkserial.c`: `BitSet(&showserial, 6)` + `blank1`/`blank2` persistence.
7. **2-Arg `spelleffect(short t, short multi)`**: simultaneous multi-target spell animation (1.000 opcode match to 5.1.5).
8. **`updatespec` DATA 0 tables**: exact 4.3.4 `cbase[12][8]` / `cgain[12][8]` + upgraded 14-column `demodif`/`stmodif`/`range_tbl` (stats 3..7, 17..25).
9. **Window/UI parity**: `openmain` (1.000 match to 5.1.5), `centerfield`, `flashmessage`, `destroymonster`, `show_splash`, `addcharlist`, `deletechar`, `choice2` (`Data SD2` fallback), `textbox` (`:Data Files:CTD3`).
10. **Zero systemic defects**:
    - `check_c89_host`: 60/60 TUs, **0** compile errors, **0** duplicate symbols
    - `audit_jt_and_a5`: **0** P1 CRIT, **0** P2 [2A] A5 collisions (`box`→`backrect`, `splash_rect_33`→`maprect`), **0** P3 [3A] control ID issues, **0** P3 [3B] port/coord issues
    - `audit_a5_truth`: **0** C2 contiguous I/O, **0** C3 coord mismatches
    - `verify_binary_truth`: **0** Check A missing paths, **0** Check C/D/G/H criticals
