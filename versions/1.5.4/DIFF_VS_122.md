# Realmz 1.5.4 — Binary Diff vs 1.2.2 and 2.0.4

## Executive Summary

| Metric | Realmz 1.2.2 | Realmz 1.5.4 | Realmz 2.0.4 |
|---|---:|---:|---:|
| Compiler | THINK C 5.0.x (68k) | THINK C 5.0.x (68k) | THINK C 5.0.x (68k) |
| CODE segments (total / game) | 14 / 11 | 14 / 11 | 15 / 12 |
| Below-A5 globals (bytes) | 72,292 | 76,516 | 179,248 |
| Jump-table entries | 249 | 256 | 263 |
| `MonsterRecord` stride | 170 B (`0xAA`) | 210 B (`0xD2`) | 210 B (`0xD2`) |
| `CharRecord` stride | 520 B (`0x208`) | 520 B (`0x208`) | 520 B (`0x208`) |
| `Realmz Preferences` size | 26 B | 32 B (`0x20`) | 40 B (`0x28`) |
| Combat tile tables (`DATA 0`) | 1.2.2 set | **Exact 2.0.4 match** (`0x51AA..0x5A62`) | 2.0.4 set (`0x9F46..0xA7FE`) |
| Macrocosm 3D raycaster (`CODE 17`) | No | No (2D `threed`/`updatewalls`) | Yes (`GWorldInit`/`Render`) |

## Function Classification Summary (224 game functions)

- **EXACT_122** (100% normalized match to 1.2.2): **53**
- **EXACT_204** (100% normalized match to 2.0.4): **62**
- **NEAR_122** (>=90% match to 1.2.2): **28**
- **NEAR_204** (>=90% match to 2.0.4): **53**
- **MODIFIED / NEW** (<90% match to both): **28**

### Key Architectural Changes from 1.2.2 -> 1.5.4

1. **210-byte `MonsterRecord` (`Monster204`)**: Expanded from 170 bytes in 1.2.2 to 210 bytes in 1.5.4 (adding 40-byte `monname[40]` at `+0xAA..+0xD1`), matching 2.0.4.
2. **32-byte `Realmz Preferences`**: Expanded from 1.2.2 to 32 bytes (`gPrefs` fields `+0..+31`), introducing the modal Preferences dialog (`preferences.c`, DLOG 167).
3. **New functions introduced by 1.5.4 (shared with 2.0.4)**: `preferences`, `shoploop`, `calcw`, `quiet`, `scratch`, `plotportrait`, `updatemonstermenu`.
4. **Updated combat tile tables**: All four `DATA 0` tile tables (`tile_road_data`, `tile_base_data`, `tile_spec1_data`, `tile_spec2_data`) match 2.0.4 byte-for-byte.
5. **Retained 1.x features (before 2.0.4)**:
   - Opens `:Override`, `:Development`, `:Scenarios:City of Bywater:Scenario` (no separate `:Realmz Portraits`, `:Realmz Sounds`, or `:Data Files:Data 1`).
   - No Macrocosm 3D raycaster (`CODE 17` / `GWorldInit` / `Render` / `UpdateWindow` / `updatecompass`); retains 1.2.2's 2D `threed` / `updatewalls`.
   - No `setfree` (`Data D` override) or `checkstat`.
   - No `:Current:Journal` / `Data NN` notes file.

## Modified / Transitional Functions (<90% similarity to both 1.2.2 and 2.0.4)

| Segment | Offset | Size (B) | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---:|---|---|
| CODE 03 | 0x27F8 | 1200 | change (934B, 82.4%) | change (1082B, 87.7%) |
| CODE 03 | 0x35FC | 380 | checkkeypad (418B, 83.7%) | showtargets_10 (442B, 30.4%) |
| CODE 03 | 0x4F92 | 7588 | combat (6110B, 63.0%) | combat (8296B, 86.0%) |
| CODE 06 | 0x00DC | 1256 | fileprep (886B, 73.0%) | fileprep (1996B, 74.1%) |
| CODE 06 | 0x32DA | 3248 | HandleMenuChoice (3206B, 73.9%) | thiefenc (2458B, 20.6%) |
| CODE 08 | 0x0004 | 988 | viewcharacter (746B, 25.4%) | killbody (1110B, 87.9%) |
| CODE 08 | 0x03E0 | 1860 | beast (1802B, 20.6%) | levelup (1984B, 81.6%) |
| CODE 08 | 0x0B24 | 3216 | savegame (2028B, 35.9%) | loadsavedgame (3788B, 84.9%) |
| CODE 08 | 0x197C | 134 | loadextracode (94B, 73.7%) | savedoor2 (102B, 78.0%) |
| CODE 08 | 0x26FC | 114 | setfiletype (82B, 44.9%) | setspellsmenu (268B, 59.2%) |
| CODE 09 | 0x0BC0 | 1270 | movecalc (712B, 71.5%) | movecalc (752B, 74.4%) |
| CODE 11 | 0x0004 | 2364 | savegame (2028B, 70.5%) | loadsavedgame (3788B, 36.8%) |
| CODE 12 | 0x0728 | 2344 | showresults (1938B, 81.8%) | showresults (2548B, 84.9%) |
| CODE 12 | 0x59A2 | 2208 | threed (1946B, 88.7%) | threed (3036B, 61.1%) |
| CODE 14 | 0x017E | 428 | FadeIn (216B, 67.1%) | FadeIn (216B, 67.1%) |
| CODE 14 | 0x1858 | 422 | updatepictbox (308B, 82.5%) | updatepictbox (338B, 85.3%) |
| CODE 14 | 0x19FE | 224 | combaterror (216B, 46.4%) | plotportrait (326B, 71.3%) |
| CODE 14 | 0x1E80 | 1090 | viewcharacter (746B, 70.4%) | viewcharacter (1688B, 72.2%) |
| CODE 16 | 0x0A82 | 140 | realmz_main (106B, 85.4%) | realmz_main (190B, 84.9%) |
| CODE 16 | 0x0D3C | 572 | selectportrait (352B, 75.8%) | selectportrait (402B, 82.5%) |
| CODE 16 | 0x13C2 | 992 | mainloop2 (578B, 54.8%) | mainloop2 (1098B, 88.9%) |
| CODE 16 | 0x19A0 | 176 | updatepartyselect (104B, 74.3%) | updatepartyselect (104B, 74.3%) |
| CODE 16 | 0x1A50 | 272 | centeronwho (222B, 89.9%) | centeronwho (222B, 89.9%) |
| CODE 16 | 0x1B60 | 218 | checksave (234B, 80.1%) | checksave (258B, 81.5%) |
| CODE 16 | 0x1C3A | 940 | initbuffers (652B, 81.9%) | initbuffers (700B, 85.4%) |
| CODE 16 | 0x22A4 | 418 | openscenario (382B, 89.0%) | openscenario (496B, 89.7%) |
| CODE 16 | 0x28CA | 1742 | change (934B, 16.4%) | preferences (2118B, 88.8%) |
| CODE 16 | 0x2F98 | 746 | mainloop2 (578B, 41.7%) | shoploop (674B, 87.5%) |
