# Realmz 8.0.7 Beta vs Realmz 7.1.2 Binary & Function Diff Manifest

Generated from `build/extracted_807b/Realmz 8.0.7 Beta/Realmz 8.0.7.rsrc` (`build/extracted_807b/extracted/`) anchored on `versions/7.1.2/`.

## 1. Executive Summary

| Metric | Realmz 7.1.2 | Realmz 8.0.7 Beta | Delta / Notes |
|---|---:|---:|---|
| **Compiler / ABI** | Metrowerks CodeWarrior 68k Far-Model | **Metrowerks CodeWarrior 68k Far-Model** | Same compiler; ANSI C runtime split into `CODE 2` |
| **`CODE` Resources** | 2 (`CODE 0` + `CODE 1`) | **3** (`CODE 0` + `CODE 1` `'Mac Libraries'` + `CODE 2` `'ANSI Libraries'`) | `CODE 2` holds 30,809 B of Metrowerks ANSI C runtime (0 MacsBug symbols, 731 internal relocs) |
| **`CODE 1` Size** | 485,276 B | **427,044 B** | `-58,232 B` total (`+9,864 B` game code: 409,354 → 419,218 B; ANSI runtime moved to `CODE 2` & PlayerPRO removed) |
| **`CODE 2` Size** | — | **30,809 B** | `'ANSI Libraries'` (`0x74AE` code + 3 reloc streams: 374→A5, 47→CODE1, 310→self, 100% decoded) |
| **`DATA 0` Size** | 55,884 B | **56,727 B** | `+843 B` (exact 100% decode: 56,727 / 56,727 B) |
| **Globals (`A5`)** | `belowA5` = `0x1F48` (8,008 B), `aboveA5` = `0x3F578` (259,448 B) | `belowA5` = **`0x1DF0`** (7,664 B), `aboveA5` = **`0x3F280`** (258,688 B) | Adds `extrax` (`0x8003F264`, `160`), `extray` (`0x8003F262`, `96`), `inpartyselect` (`0x8003E4A0`) |
| **Relocations** | 27,288 | **29,581** (`28,850` in `DATA 0` + `731` in `CODE 2`) | `DATA 0`: 34 data→A5, 1 data→CODE1, 28,800 code1→A5, 15 code1→CODE1 |
| **MacsBug Symbols** | 341 (333 game + 8 runtime) | **339** (**331** game + **8** runtime) | `+4` added, `-6` removed (`-2` net) |
| **`DATA 0` Strings** | 545 unique | **517** unique (674 total) | `800 X 600` monitor check, `Character Editor 10.0..10.1 DEMO`, PlayerPRO/MADH strings removed |
| **Non-CODE Resources** | 108 (`Realmz_7.1.2_resources.rsrc`) | **108** (`Realmz_8.0.7-beta_resources.rsrc`) | Only 2 changed: `~SIZE #-1` (10 B) and `~vers #1` (`v8.0.7 Copyright © 1994-2002 Tim Phillips.`); `PRFN 128`, `MENU`, `CNTL`, `DITL`, `RLMZ #0` 100% byte-identical |
| **Ghidra Analysis** | `Realmz712` (696 funcs, 5,741 A-traps) | **`build/extracted_807b/ghidra_proj/Realmz807b`** (379 funcs, 5,255 A-traps) | Smoke report: `build/ghidra_smoke_807b.txt` |
| **MSVC `/TC` Host Build** | 60 TUs, 0 errors, 0 dupes | **60 TUs, 0 errors, 0 dupes** | Verified via `tools/check_c89_host.py 8.0.7-beta` |

## 2. Common Function Diff (327 Common Game Functions)

- **219 / 327** common game functions are **exact same size** as Realmz 7.1.2 (150 100% reloc+call-masked opcode-identical; remaining 69 differ only in `belowA5` displacements and `CODE 2` jump-table calls).
- **108 / 327** common game functions changed size:
  - **78 / 108** reference the new `extrax` (`0x8003F264` = `160`) and/or `extray` (`0x8003F262` = `96`) 800×600 viewport offset globals.
  - **30 / 108** are non-coordinate changes (PlayerPRO music removal, `getappname` removal, `MenuInit` Character Editor 10.x, `Display` calling `updateshopwings`, `setfree2` beta-tester list trim).

## 3. Added & Removed Functions (+4 / -6)

### Removed Functions (6)
- `MyrCopyMask` (46 B) — unused Myrmidon helper removed from `MyrRealmz.c`
- `MyrPreserveScreen` (54 B) — unused Myrmidon helper removed from `MyrRealmz.c`
- `MyrRestoreScreen` (54 B) — unused Myrmidon helper removed from `MyrRealmz.c`
- `MyrScreenToScreen` (56 B) — unused Myrmidon helper removed from `MyrRealmz.c`
- `getappname` (36 B) — removed from `seg14_b.c` (callers use `PtoCstr(tempstr)` + `MyrFopen` directly)
- `checkformismatch` (306 B) — removed from `portrait-picklock.c`

### Added Functions (4)

| Module | Function | Size (B) | Address | Purpose |
|---|---|---:|---|---|
| `quickinfo.c` (NEW) | `quickinfo` | 774 | `0xA0045C18` | 800×600 bottom item quick-info panel (`PICT 218`, description `textbox` with `inbooty=TRUE` to silence beep, min/max damage, bonus, AC, move, magres, SP) |
| `quickinfo.c` (NEW) | `stringnozeronoplus` | 42 | `0xA0045F2A` | Draws positive `short` value via `NumToString`/`DrawString` (skips `<= 0`) |
| `quickinfo.c` (NEW) | `stringnozero` | 50 | `0xA0045F6A` | Draws positive `short` value prefixed with `"+"` (skips `<= 0`) |
| `quickinfo.c` (NEW) | `updateshopwings` | 356 | `0xA004CAB4` | Draws left (`0..80`) and right (`720..800`) 800×600 shop wing panels (`PICT 217`) showing `numitems`, `load`, and `loadmax` |

## 4. Major Behavioral Changes in 8.0.7 Beta

1. **800×600 Resolution & Dynamic `extrax`/`extray` Layout (`ToolBoxInit`, `mainscreeninit`, `UpdateWindow`, `updatemain`, `Showitems`, +73 UI functions):**
   - `ToolBoxInit` sets `GlobalTop = (depth - 600) / 2 + 20`, `GlobalLeft = (width - 800) / 2`, enforces minimum monitor height `580` (`"Sorry, this monitor is not displaying 800 X 600 pixels or greater.  This will not do."`), and initializes `extrax = 160` (`5×32px`) and `extray = 96` (`3×32px`).
   - All `CNTL` resources remain byte-identical to 7.1.2; `mainscreeninit` (`openmain.c`) and `Showitems` (`saveshop.c`) dynamically reposition controls via `MoveControl` by `+extrax`/`+extray` (main window) or `+extrax/2` (shop window).
   - `UpdateWindow` (`MacrocosmMain.c`) and `updatewalls` (`threed.c`) center the 3D dungeon viewport inside the expanded `320+extrax × 320+extray` window using `+extrax/2` and `+extray/2`.
   - `partyselect_seg08.c` toggles `inpartyselect` (`0x8003E4A0`) so `updatechar`, `updatepictbox`, and `updateprep` subtract `inpartyselect * extrax` inside the 640px party-select dialog.
2. **Item Quick-Info Panel & Shop Side-Wings (`quickinfo.c`, `Showitems`, `Display`, `change`, `shopchoice`, `moveicon`):**
   - Bottom 800×600 quick-info strip (`PICT 218`, y=`460..556`) displays instant item stats and description.
   - Left/right 80px shop wings (`PICT 217`, x=`0..80` and `720..800`) display encumbrance (`load`/`loadmax`) and `numitems`.
3. **PlayerPRO / MADH Music Engine Removed (`music.c`, `centerpict.c`, `quitgame.c`, `handlemenuchoice.c`):**
   - `music()` (`894 → 8 B`) and `updatemusic()` (`244 → 8 B`) reduced to empty no-op stubs.
   - `DoFreeBeforeQuit` (`-66 B`) drops `MADStopDriver`/`CleanDriver`/`MADDispose*`.
   - `HandleMenuChoice` (`-372 B`) removes `case 145:` Music menu dispatch.
4. **Menu & Registration Updates (`menuinit.c`, `centercursor.c`, `pref.c`, `main.c`, `checkserial.c`):**
   - `MenuInit` (`-150 B`) checks `:Character Editor 10.0 DEMO`, `:Character Editor 10.0.1 DEMO`, `:Character Editor 10.1 DEMO` via `MyrOpenResFile`.
   - `getappname()` and `checkformismatch()` removed; old 6.0.5/6.1b8 `MyrRemove` cleanup removed from `ToolBoxInit`.
