# Realmz 7.0.9 (*Divine Right 7.0.9*) vs Realmz 6.1.2 Binary & Function Diff

Generated from `build/extracted_709/Realmz 7.0.9/Divine Right 7.0.9.rsrc` (`build/extracted_709/extracted/`) anchored on `versions/6.1.2/`.

## 1. Identity & Classification

**`Divine Right 7.0.9` IS the Realmz 7.0.9 game engine** (compiled with Metrowerks CodeWarrior 68k Far-Model, `vers#1: "Version 7.0.9"`, `"v7.0.9 Copyright © 1994-2000 Tim Phillips."`, creator `DVRT`), packaged with **Divinity scenario-testing & developer extensions** rather than being the standalone Divinity scenario editor (`Divinity.rsrc`, 261 KB):

- Contains all core Realmz gameplay functions (`actionpicker`, `age`, `attack`, `attack2`, `booty`, `castspell`, `combat`, `combatchoice`, `newland`, `save`, `load`, `viewcharacter`, `wear`, etc.).
- Adds a **Divinity Developer Menu (`MENU 139`)** gated by `usercheck2()`, exposing live scenario **Warp (`warp`, DLOG -159)**, **String Editor (`editstring` / `makestring` / `getstring` / `downbutton2`, DLOG -21)**, and a **Party Boost / Cheat** option.
- Uses **Divine Right backdrop dialog `1129` (`0x469`)** (replacing `129` in `ToolBoxInit` and `partyloss`), opens `:Divine Right Module` and `:Divine Development X-tras`, and registers via **`regdiv` (DLOG 11177)** + **`getdivineuser`**.

## 2. Metrowerks CW 68k Far-Model Metrics

| Metric | Realmz 6.1.2 | Realmz 7.0.9 (*Divine Right*) | Delta |
|---|---:|---:|---:|
| **Compiler / ABI** | CW 68k Far-Model | CW 68k Far-Model | Same |
| **`CODE` Resources** | 2 (`CODE 0`, `CODE 1`) | 2 (`CODE 0`, `CODE 1`) | 0 |
| **`CODE 1` Size** | 469,956 B | **490,992 B** | +21,036 B |
| **`DATA 0` Size** | 50,881 B | **56,003 B** | +5,122 B |
| **`belowA5` Size** | 8,008 B (`0x1F48`) | **8,008 B (`0x1F48`)** | 0 B (byte-identical) |
| **`aboveA5` Size** | 258,024 B (`0x3EFE8`) | **259,320 B (`0x3F4F8`)** | +1,296 B |
| **CW Relocations** | 26,519 | **27,667** (`25` d->A5, `10` d->C1, `27,241` c->A5, `391` c->C1) | +1,148 (100% exact decode) |
| **MacsBug Symbols** | 316 (308 game + 8 rt) | **347 (339 game + 8 rt)** | +31 (+34 added, -3 removed) |
| **`DATA 0` Strings** | 582 | **715** | +133 |
| **Exported Resources** | 107 | **108** (`Realmz_7.0.9_resources.rsrc`) | +1 (`DVRT#0`, `TEXT#3000`, `styl#3000`, -`RLMZ#0`, -`icl8#142`) |
| **Ghidra 12.2 Analysis** | 671 funcs, 5,938 A-traps | **702 funcs, 5,786 A-traps** (`build/ghidra_smoke_709.txt`) | +31 funcs |
| **Host C89 Build (`/TC`)** | 60 TUs, 0 errors | **60 TUs, 0 errors, 0 dup syms** | Clean |

## 3. Function Deltas (339 Game Functions: +34 Added, -3 Removed, 305 Common)

### Added Functions (34)

| Module | Functions | Purpose |
|---|---|---|
| `myr.c` (20) | `MyrInitCheckMemory`, `MyrCheckMemory`, `MyrCopyScreen`, `MyrCopyMask`, `MyrCopyIconMask`, `MyrPreserveScreen`, `MyrRestoreScreen`, `MyrScreenToScreen`, `MyrStrPtoC`, `MyrStrCtoP`, `MyrParamText`, `MyrAppendMenu`, `MyrFopen`, `MyrOpenResFile`, `MyrRemove`, `MyrDrawCString`, `MyrPascalDiStr`, `MyrCDiStr`, `MyrNumToString`, `MyrDump` | Cross-platform (Myriad / Windows port) abstraction wrappers around Classic Mac Toolbox & stdio |
| `divinity.c` (10) | `downbutton2`, `makestring`, `getstring`, `editstring`, `warp`, `getdivineuser`, `regdiv`, `regscen_pc_custom`, `pushonstack`, `pulloffstack` | Divine Right developer warp (DLOG -159), string table editor (DLOG -21), registration (DLOG 11177), PC custom scenario registration, and 20-deep `ECrecord` stack (`ecstack[20]`) |
| `quitgame.c` (3) | `RedrawAllRealmz`, `DoFreeBeforeQuit`, `DoQuitRealmz` | Refactored quit/redraw lifecycle extracted from `quitgame()` (now 16 B) and `HandleMenuChoice()` |
| `updatecanlist.c` (1) | `updatecanlist` (332 B) | Scans party `spellbook[7][12]` to set `canheal`/`canidentify`/`candetect` (replacing 6.1.2 macro alias) |

### Removed Functions (3)

- `specailabs` (24 B)
- `getappname` (36 B)
- `DiStr` (50 B — replaced by `MyrPascalDiStr` / `MyrCDiStr`)

## 4. Key Behavioral & `DATA 0` Table Changes

1. **Stat Cap Raised from 25 to 30 (`updatespec.c`, `misc_seg11.c`, `DATA 0 +0x041C..+0x05F9`):**
   - All 10 stat bonus tables (`stmodif`, `demodif`, `range_tbl`) expanded from **14 to 19 entries** (`3..7, 17..30`).
   - Brawn damage bonus (`stmodif[3]`) became linear `+1..+14` (was `+1,+1,+2,+2,+3,+3,+4,+4,+4`).
   - `strength()` switch extended through `case 26..30` (up to `+40` tohit, `+8` damage).
2. **Attack Rate Display Expanded (`updatechar.c`, `DATA 0 +0x05FA..+0x0677`):**
   - Extended from 14 entries (`>   6`) to **22 entries** (`0   1` through `19  2`, `>  10`).
3. **20-Deep Complex Encounter Stack (`newland.c`, `divinity.c`):**
   - `newland` (+4,538 B) replaces deep recursion with `pushonstack` (53 call sites) / `pulloffstack` using `ecstack_709[20]` (800 B) + `ecstackcode_709[20]` + `ecstackptr_709`, plus `regscen_pc_custom`.
4. **Divine Right Startup, Registration & Preferences:**
   - `ToolBoxInit` and `partyloss` open backdrop dialog **`1129`** (`0x469`) instead of `129`.
   - `ToolBoxInit` opens `:Divine Right Module` and `:Divine Development X-tras`, calls `getdivineuser()` and `regdiv()` (DLOG `11177`).
   - `checkformismatch()` simplified to `return 1;` (14 B).
   - `MenuInit` adds `:Character Editor 6.2.2 DEMO` through `7.1.0 DEMO` and raises installed scenario cap to **100**.
5. **Line-of-Sight & Usability Fixes:**
   - `cansee()` adds third `-1000` tile reduction for tiles `>= 3000`.
   - `canuseitem()` (`canuse`) sets `canuse_race_err_515` on `race_only` mismatch.
6. **Non-CODE Resource Invariants:**
   - `PRFN 128` is **100% byte-identical** to 6.1.2.
   - `GetNewControl` (0xA9BE), `GetMenu` (0xA9BF), `GetNewMBar` (0xA9C0), and all `Alert` traps have **0 differing IDs** vs 6.1.2.
   - `GetNewDialog` (0xA97C) differs only in `ToolBoxInit`/`partyloss` (`129` -> `1129`) and the 3 new dialogs (`editstring` `-21`, `warp` `-159`, `regdiv` `11177`).
