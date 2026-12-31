# Realmz 7.1.2 vs Realmz 6.1.2 Binary & Function Diff Manifest

Generated from `build/extracted_712/Realmz 7.1.2/Realmz 7.1.2.rsrc` (`build/extracted_712/extracted/`) anchored on `versions/6.1.2/`.

## 1. Executive Summary

| Metric | Realmz 6.1.2 | Realmz 7.1.2 | Delta / Notes |
|---|---:|---:|---|
| **Compiler / ABI** | Metrowerks CodeWarrior 68k Far-Model | **Metrowerks CodeWarrior 68k Far-Model** | Same compiler & flat `CODE 1` ABI |
| **`CODE` Resources** | 2 (`CODE 0` + `CODE 1`) | **2** (`CODE 0` + `CODE 1`) | Flat 32-bit far-model |
| **`CODE 1` Size** | 469,956 B | **485,276 B** | `+15,320 B` |
| **`DATA 0` Size** | 50,881 B | **55,884 B** | `+5,003 B` (exact 100% decode: 55,884 / 55,884 B) |
| **Globals (`A5`)** | `belowA5` = `0x1F48` (8,008 B), `aboveA5` = `0x3EFE8` (258,024 B) | `belowA5` = **`0x1F48`** (8,008 B, 100% byte-identical), `aboveA5` = **`0x3F578`** (259,448 B) | `+1,424 B` in `aboveA5` (`stackdoor[20]`, `stackcounter[20]`, `stackindex`, `topfantasoftsceanrio`, `customspellresnum`, `holdcode[5]`, C strings) |
| **Relocations** | 26,519 (`26,093` code→A5, `391` code→CODE1, `35` data) | **27,288** (`26,862` code→A5, `391` code→CODE1, `25` data→A5, `10` data→CODE1) | `+769` relocs |
| **MacsBug Symbols** | 316 (308 game + 8 runtime) | **341** (**333** game + **8** runtime) | `+27` added, `-2` removed (`+25` net) |
| **`DATA 0` Strings** | 443 unique | **548** unique (701 total) | Pascal→C string conversion via Myrmidon layer |
| **Non-CODE Resources** | 107 (`Realmz_6.1.2_resources.rsrc`) | **108** (`Realmz_7.1.2_resources.rsrc`) | `+TEXT#3000`, `+styl#3000`, `-icl8#142`, `~DITL#300` (1914→2706 B), `~RLMZ#0`, `~vers#1` (`v7.1.2 Copyright © 1994-2000 Tim Phillips.`) |
| **`PRFN 128`** | 64 B | **64 B** | 100% byte-identical |
| **Ghidra Analysis** | `Realmz612` (671 funcs, 5,938 A-traps) | **`build/extracted_712/ghidra_proj/Realmz712`** (696 funcs, 5,741 A-traps) | Smoke report: `build/ghidra_smoke_712.txt` |
| **MSVC `/TC` Host Build** | 60 TUs, 0 errors, 0 dupes | **60 TUs, 0 errors, 0 dupes** | Verified via `tools/check_c89_host.py 7.1.2` |

## 2. Relocation-Masked Opcode Diff (Common 306 Functions)

Masking out all 32-bit `code1_to_a5` and `code1_to_code1` relocation addresses in `CODE 1`:
- **184 / 306** common functions are **100% opcode-identical** to Realmz 6.1.2 (zero instruction changes).
- **122 / 306** common functions changed size (primarily Myrmidon wrapper substitutions plus the v7.1 logic updates detailed below).

## 3. Added & Removed Functions (+27 / -2)

### Removed Functions (2)
- `DiStr` (50 B) — replaced by `MyrPascalDiStr` and `MyrCDiStr`
- `specailabs` (24 B) — removed from `main.c`

### Added Functions (27)

| Module | Functions | Total Size (B) | Purpose |
|---|---|---:|---|
| `MyrRealmz.c` (NEW) | `MyrCopyScreen`, `MyrCopyMask`, `MyrCopyIconMask`, `MyrPreserveScreen`, `MyrRestoreScreen`, `MyrScreenToScreen`, `MyrStrPtoC`, `MyrStrCtoP`, `MyrParamText`, `MyrAppendMenu`, `MyrFopen`, `MyrOpenResFile`, `MyrRemove`, `MyrDrawCString`, `MyrPascalDiStr`, `MyrCDiStr`, `MyrNumToString`, `MyrDump` | 886 | Myriad 1999 Classic Mac / PC portability abstraction layer |
| `stack.c` (NEW) | `pushonstack`, `pulloffstack` | 138 | 20-deep nested encounter macro stack (`stackdoor[20]`, `stackcounter[20]`, `stackindex`) |
| `updatecanlist.c` (NEW) | `updatecanlist` | 332 | Recomputes per-character `canheal` (special 57), `canidentify` (special 48), `candetect` (special 63) flags; called from `booty` |
| `main.c` | `MyrInitCheckMemory`, `MyrCheckMemory`, `regscen_pc_custom` | 1,332 | Memory check hooks + custom scenario (>23) registration dialog |
| `quitgame.c` | `RedrawAllRealmz`, `DoFreeBeforeQuit`, `DoQuitRealmz` | 684 | Cleanly split quit/cleanup/redraw helpers (`quitgame` shrunk from 522 B to 16 B wrapper) |

## 4. Major Behavioral Changes in 7.1.2

1. **Nested Encounter Macro Stack (`newland.c`, `stack.c` — `newland` +4,680 B):**
   - Adds `stackdoor[20]`, `stackcounter[20]`, `stackindex` so encounter macros can nest cleanly (`pushonstack` / `pulloffstack`).
   - Opcode `case 99:` checks `scen_num_33 > topfantasoftsceanrio` (`23`) and dispatches custom scenarios to `regscen_pc_custom()`.
2. **Cross-Platform Field-by-Field Save/Load (`save` +1,726 B, `load` +1,744 B):**
   - Replaces bulk memory-block `fwrite`/`fread` of `Data I1` globals with ~80 explicit per-global writes/reads for Mac/Windows save compatibility while keeping the exact on-disk `Data I1` layout.
3. **Extended Strength Table (`misc_seg11.c` — `strength` +110 B):**
   - Extends `strength()` switch from max 25 up to **30** (`26→30/+6`, `27→30/+7`, `28→35/+7`, `29→35/+8`, `30→40/+8`), still clamped by caste max damage bonus.
4. **Update Gems & Required Manual Check (`centercursor.c` — `ToolBoxInit` +206 B):**
   - Initializes `topfantasoftsceanrio = 23`, calls `MyrInitCheckMemory()` / `MyrCheckMemory()`, opens `:Data Files:Realmz Update Gem 1..7` via `MyrOpenResFile`, and verifies `:Realmz Manual` via `MyrFopen` / `MyrParamText`.
5. **Line-of-Sight Bit Clearing (`cansee.c` — `cansee` +66 B, `cansee2` +108 B):**
   - Clears tile fog/secret bits 1 & 2 (`BitClr`) before decoding multi-thousand tile offsets and clamping `> 399` to `tile_base_515`.
6. **Monster Magic Resistance Scaling (`buildmonster.c` — `buildmonster` +48 B):**
   - Adds extra `3 * howhard` scaling when `9 < monpick.magres < 99` and clamps negative `magres` to `0`.
7. **Doubled Journal Capacity & Quit Refactor (`handlemenuchoice.c` -86 B, `quitgame.c` -506 B):**
   - Journal index limit doubled from `2999`/`3000` to **`5999`/`6000`**.
   - File→Quit delegates to `DoQuitRealmz()` / `DoFreeBeforeQuit()`; redraw calls `RedrawAllRealmz()`.
8. **Order Form (`orderform.c` +602 B, `DITL #300` 1914→2706 B) & `GetVersStr` (+40 B):**
   - `orderform` clears bit 6 on `showserial` and uses `MyrPascalDiStr`/`MyrCDiStr`/`MyrNumToString`.
   - `GetVersStr` falls back to `""` on NULL `vers` handle and calls `MyrStrPtoC`.
