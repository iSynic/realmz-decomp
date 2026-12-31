# Realmz 7.0.4 vs Realmz 6.1.2 Binary & Function Diff Manifest

Generated from `build\extracted_704\Realmz 7.0.4\Realmz 7.0.4.rsrc` (`build\extracted_704\extracted\`) against `versions/6.1.2/`.

## 1. Executive Summary

| Metric | Realmz 6.1.2 | Realmz 7.0.4 | Delta / Notes |
|---|---:|---:|---|
| **Compiler / ABI** | Metrowerks CW 68k Far-Model | **Metrowerks CW 68k Far-Model** | Same toolchain, single flat `CODE 1` |
| **`CODE 1` Size** | 469,956 B | **483,838 B** | +13,882 B (game region starts at `0x116E4`) |
| **`DATA 0` Size** | 50,881 B | **55,580 B** | +4,699 B (100% exact decode + all 6 reloc streams) |
| **Globals (`A5`)** | `belowA5=0x1F48`, `aboveA5=0x3EFE8` | `belowA5=0x1F48`, `aboveA5=0x3F4C8` | +1,248 B (`stackdoor[20]`, `stackcounter[20]`, `stackindex`, etc.) |
| **Relocations** | 26,519 CW relocs | **27,184** CW relocs | `25` data->A5, `10` data->CODE1, `26,758` code->A5, `391` code->CODE1 |
| **MacsBug Symbols** | 316 (308 game + 8 runtime) | **341** (**333** game + **8** runtime) | +27 added, -2 removed |
| **Resources Exported** | 107 rsrcs (`Realmz_6.1.2_resources.rsrc`) | **108** rsrcs (`Realmz_7.0.4_resources.rsrc`) | Media in `Data Files/The Family Jewels.rsrc` (1,675 rsrcs) |
| **Ghidra Project** | `Realmz612` (671 funcs, 5,938 A-traps) | **`Realmz704`** (**696** funcs, **5,711** A-traps) | `build/ghidra_smoke_704.txt`, 146/149 changed/added decompiled |
| **`vers 1` String** | `Version 6.1.2` | **`Version 7.0.4`** | `v7.0.4 Copyright © 1994-99 Tim Phillips.` |

## 2. Function Deltas (333 Game Functions)

- **Structurally identical (reloc/displacement-only diffs):** **184**
- **Added functions (+27):**
  - **`MyrRealmz.c` (18 functions — Myriad 1999 cross-platform Mac/PC wrapper layer):** `MyrCopyScreen`, `MyrCopyMask`, `MyrCopyIconMask`, `MyrPreserveScreen`, `MyrRestoreScreen`, `MyrScreenToScreen`, `MyrStrPtoC`, `MyrStrCtoP`, `MyrParamText`, `MyrAppendMenu`, `MyrFopen`, `MyrOpenResFile`, `MyrRemove`, `MyrDrawCString`, `MyrPascalDiStr`, `MyrCDiStr`, `MyrNumToString`, `MyrDump`
  - **`stack.c` (2 functions — ECODE execution stack):** `pushonstack` (`0xA007DBFA`, 60 B), `pulloffstack` (`0xA007DC44`, 78 B)
  - **`updatecanlist.c` (1 function):** `updatecanlist` (`0xA008257E`, 332 B — recomputes `canheal`/`canidentify`/`candetect` across party spellbooks)
  - **`handlemenuchoice.c` (3 functions):** `RedrawAllRealmz` (`0xA0048952`, 68 B), `DoFreeBeforeQuit` (`0xA00489A8`, 522 B), `DoQuitRealmz` (`0xA0048BC6`, 94 B)
  - **`main.c` (3 functions):** `MyrInitCheckMemory` (`0xA005280A`, 8 B), `MyrCheckMemory` (`0xA0052828`, 8 B), `regscen_pc_custom` (`0xA0054C0E`, 1,318 B)
- **Removed functions (-2):**
  - `specailabs` (was in `main.c`)
  - `DiStr` (replaced by `MyrPascalDiStr` and `MyrCDiStr`)
- **Modified functions (117 size-changed + 5 same-size changed = 122):**
  - **78** small/wrapper-only updates replacing direct QuickDraw/Dialog/File calls with `Myr*` wrappers (`MyrCopyScreen`, `MyrDrawCString`, `MyrNumToString`, `MyrFopen`, `MyrPascalDiStr`, `MyrCDiStr`, `MyrParamText`, `MyrAppendMenu`, `MyrCheckMemory`).
  - **Key behavioral & feature changes reconstructed from Ghidra 7.0.4:**
    - `newland` (+4,464 B): ECODE execution stack (`pushonstack`/`pulloffstack`) + `regscen_pc_custom` + `MyrDump`.
    - `load` (+1,428 B) & `save` (+1,418 B): field-by-field `fread`/`fwrite` serialization for PC cross-platform compatibility (same on-disk format).
    - `cast` (`spellanim.c`, +704 B): 5 new XOR vector/oval spell animations (`spellinfo[19] == 20..24`).
    - `quitgame` (-506 B): simplified to `DoFreeBeforeQuit(); ExitToShell();`.
    - `HandleMenuChoice` (+46 B): Info menu (`MENU 128`) adds 4 scenarios (*Mithril Vault*, *War in the Sword Lands*, *Twin Sands of Time*, *Dagger of Silences* -> `TEXT 1136..1139`), shifts Character Editor/About Divinity to `1150..1151`, Music menu item 2 -> `1152`, File Quit -> `DoQuitRealmz()`, `RedrawAllRealmz()`.
    - `spelltargets` (+386 B): adds `spellinfo[23] == 9` (all friends), `10` (all enemies), and `12` (all living combatants).
    - `updatechar` (+240 B): extends attacks/round display table from `6 / 1` up to `19 / 2` and `>  10` via `MyrDrawCString`.
    - `strength` (+110 B): extends strength tohit/damage bonus table from 25 up to **30** (+40 tohit / +8 damage).
    - `cansee` (+66 B): wraps tile IDs > 2000 and > 3000 before `tiledef_515[].opaque` check.
    - `xy` (+74 B): draws `"????"` when `hidexy_515 != 0` via `MyrDrawCString`.

## 3. Resource & Data File Deltas

- **App Resource Fork (`Realmz_7.0.4_resources.rsrc`, 108 resources):** `vers 1` updated to `7.0.4`, `DITL 300` updated (1914 -> 2062 B), `TEXT 3000`/`styl 3000` added, `PRFN 128` preserved (64 B).
- **External Media (`Data Files/The Family Jewels.rsrc`, 1,675 resources):** +25 added (`TEXT`/`styl` `1139`, `1150..1152`, `DLOG`/`DITL 300`, new `cicn` icons), -8 removed, `MENU 128` (+4 scenario info items), `MENU 130` (+*Dagger of Silences*).
