# Realmz 2.2.2 vs 2.0.4 Diff Summary

Source archive: `C:\Users\erich\Downloads\archive_org_realmz\macformat_9\Mac Format 9\Bienvenidos, hazme dobleclick\Shareware Internet\Juegos\rlmz\Realmz 2.2.2 ƒ\Realmz 2.2.2.bin`  
Unpacked into `extracted_222/`, staged in `build/realmz_222_stage/`, non-code resources exported to `versions/2.2.2/resources/Realmz_2.2.2_resources.rsrc`.

## Binary & Segment Metrics

| Metric | Realmz 2.0.4 | Realmz 2.2.2 | Delta |
|---|---:|---:|---:|
| `aboveA5` size | 2,136 B | 2,288 B | +152 B |
| `belowA5` size | 179,248 B | 186,500 B | +7,252 B |
| Jump-table entries | 263 | 282 | +19 |
| `DATA 0` size | 14,200 B | 15,886 B | +1,686 B |
| `ZERO 0` size | 806 B | 934 B | +128 B |
| `DREL 0` fixups | 20 | 20 | 0 |
| Strings in `DATA 0` | 453 | 494 | +41 |
| `CODE` segments | 15 (`1..14, 17`) | 15 (`1..15`) | `CODE 17` merged into `CODE 14`; `CODE 15` added |

### Per-Segment Size Changes
- `CODE 1` (1,214 B) and `CODE 13` (25,206 B): byte-identical THINK C 5.0.x startup and ANSI library.
- `CODE 2` (+3,980 B, +1 JT): expanded `attack`, `beast`, and combat/display helpers.
- `CODE 3..6` (+174 B .. +762 B): incremental updates in `castspell`, `centerpict`, `shopchoice`, `combatchoice`, `thiefenc`, `HandleMenuChoice`, `iteminfo`, `loadsavedgame`, `levelup`.
- `CODE 7` (+1,588 B): expanded `movecalc`, `preferences` (+144 B for Disable Music / Disable NPCs checkboxes), `scratch` (low disk space warning).
- `CODE 8..9` (+596 B, +306 B): `partyselect`, `resolvespell`, `shoploop`, `initscenario`, `showcharge2`.
- `CODE 10` (+2,032 B, +1 JT): `:Data Files:` migration, `:Save:Game A..J:Data I1` support, old-version check strings (`:Realmz 2.0.3`, `:Realmz 2.0.4`, `:Realmz 2.1`, `:Realmz PC Editor`).
- `CODE 11` (-230 B, -1 JT): `CleanupFade` (+298 B), `MenuInit` (+84 B for `MENU 145` Music and `MENU 146` NPCs), `viewcharacter`.
- `CODE 12` (+210 B): `selectportrait` (+214 B, new `DLOG 173`), `memout`, `initbuffers`, `quitgame`, `saveback`.
- `CODE 14` (25,120 B, 13 JT): absorbs 2.0.4's `CODE 17` + new MADH/MAD1 MOD music playback (`:Realmz Music:Default Music`) + Print Order Form (`DLOG 146` / `DLOG 171`).
- `CODE 15` (1,276 B, 21 JT): THINK C MacTraps/Sound Manager glue.

## Resource Fork Changes (`1,575` non-code resources, `3,474,056` B)
- **`vers 1`**: short `"\pVersion 2.2.2"`, long `"2.2.2 Copyright © 1994-95 Tim Phillips."`.
- **`MENU`**:
  - `MENU 128` (Apple): added item 2 `"Print Order Form"`.
  - `MENU 133`: updated copyright to `1994-95`.
  - `MENU 145` (NEW): `"Music"` submenu (`Play Music`, `Choose New Music`, `-`, `Currently Playing`, `No Music Selected`).
  - `MENU 146` (NEW): `"NPCs"` menu (6 dynamic NPC slots).
  - `MENU 200`: updated Journal shortcut label (`⌘T For Entry/⌘J To View`).
- **`DLOG`/`DITL`**:
  - `DITL 167` (Preferences): added item 28 (`Disable Music`) and item 29 (`Disable NPCs`).
  - Added `DLOG/DITL 146` (Print Order Form), `171` (Foreign Exchange Rate), `173` (Portrait Picker).
- **`crsr`**: added `165..168`, removed `133` (`notecursor`).
- **`CNTL`**: added `178..183`; **`PICT`**: added `164, 204`, removed `198`.

## Source Changes Applied Over 2.0.4 Seed
1. **Working Directory Migration (`:Current:` → `:Data Files:`)**: Updated all 54 `:Current:*` paths across 11 `.c` files (`encounters.c`, `flashrange-loaddoor.c`, `handlemenuchoice.c`, `loadland-loadpixmap.c`, `loadsavedgame.c`, `loadsavedgame_seg06.c`, `newland.c`, `quitgame.c`, `save-direction-order.c`, `setupnewgame.c`, `textbox-time.c`), including `:Current:Data CE` → `:Data Files Data:CE`.
2. **Version String**: Updated `versionstr` in `globals_1.c` to `"\pVersion 2.2.2"`.
3. **DATA 0 Combat Tile Tables (`combat_tile_tables.h`)**: Added row 60 (`{{180,180,180},{180,180,180},{180,180,180}}`) to `tile_base_data[61][3][3]`, matching `extracted_222/relocated/globals_below_a5.bin` at `A5-145148` byte-for-byte.
4. **Preferences Struct & Dialog (`variables.h`, `preferences.c`)**: Mapped `pref_autoweapswitch` (+32), `pref_disablemusic` (+33), `pref_disablenpcs` (+34) in `gPrefs204` and wired `DITL 167` items 28 & 29.
5. **Menu Bar (`menuinit.c`, `globals_1.c`, `variables.h`)**: Wired `gNPCs = GetMHandle(146)` and `gMusic = GetMenu(145); InsertMenu(gMusic, -1)`.
6. **Cursor Guard (`ToolBoxInit.c`)**: Guarded `HLock((Handle)notecursor)` against `NULL` since `crsr 133` was removed in 2.2.2.
7. **Cross-Version Alias Parity (`variables.h`, `globals_1.c`, `realmz_globals.h`)**: Aliased `demodata -> gotword` and `maprect -> textrect` for 0/0/0/0 parity on `audit_a5_truth.py`.
