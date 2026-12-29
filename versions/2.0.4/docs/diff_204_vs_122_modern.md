# Realmz 2.0.4 Architecture & Diff: 1.2.2 → 2.0.4 → Modern (8.x)

This document summarizes the complete **Realmz 2.0.4** Classic 68020 Macintosh architecture uncovered during the **241 / 241 (100%)** THINK C 5.0.1 decompilation, and traces how the codebase evolved from **Realmz 1.2.2 (1994)** through **Realmz 2.0.4** toward the later **Modern (8.x / `realmz-orig`)** PowerPC/Carbon era.

---

## 1. Realmz 2.0.4 Binary Architecture

| Property | Realmz 1.2.2 | Realmz 2.0.4 | Delta |
|---|---:|---:|---|
| **Compiler / Toolchain** | THINK C 5.0.x (68020 + 68881/SANE) | THINK C 5.0.x (68020 + 68881/SANE) | Same toolchain |
| **Game `CODE` Segments** | 11 (`CODE 2..11, 15`) | **12** (`CODE 2..12, 17`) | `+1` (`CODE 17` 3D/GWorld renderer; `CODE 15` → `CODE 12`) |
| **Runtime `CODE` Segments** | `CODE 1`, `CODE 13` (`MacTraps`), `CODE 16` (`ANSI`) | `CODE 1`, `CODE 13` (`ANSI`), `CODE 14` (`MacTraps`) | Runtime IDs compacted |
| **Total Game Code Size** | 208,256 B (227 functions) | **258,888 B** (**241 functions**) | **+50,632 B (+24.3%)**, +14 functions |
| **`belowA5` Globals Size** | 72,292 B (`0x7FFEE59C..0x7FFFFFFF`) | **179,248 B** (`0x7FFD43D0..0x7FFFFFFF`) | **+106,956 B (+148%)** — in-memory item caches, 210B monsters, 3D tables |
| **Jump Table (`CODE 0`)** | 206 entries | 241+ entries across 12 game + 2 runtime segments | Expanded for new 2.0.4 routines |

### Complete 16-Resource `CODE` Segment Map (Realmz 2.0.4)

| Resource | Size (B) | Functions | Role |
|---|---:|---:|---|
| `CODE 0` | Jump Table | — | Segment loader jump table & A5 world sizing (`belowA5` = 179,248 B) |
| `CODE 1` | 1,214 | Runtime | THINK C 5.0.x `__Startup__` & `DATA 0` / `DREL 0` / `CREL` relocator |
| `CODE 2` | 27,072 | 10 | Combat actions (`actionpicker`, `attack`, `attack2`, `beast`, `booty`, `buttonchoice`, `cansee`) |
| `CODE 3` | 32,302 | 20 | Main combat loop & targeting (`castspell`, `combat`, `combatmap`, `checkkeypad`, `shopchoice`, `collide`) |
| `CODE 4` | 31,150 | 14 | Combat AI/choice & encounters (`combatchoice` 17,108 B, `combatsetup`, `Display`, `thiefenc`, `encounter`, `encounter2`) |
| `CODE 5` | 21,576 | 20 | Menus, dialogs & map I/O (`fileprep`, `HandleMenuChoice`, `getup`, `getscroll`, `getchoice`, `iconselect`, `flashmessage`) |
| `CODE 6` | 23,842 | 16 | Inventory, save-load & caches (`items` 10,412 B, `loadsavedgame`, `loaditem` in-memory cache, `setspellsmenu`, `levelup`, `makescroll`) |
| `CODE 7` | 30,720 | 30 | Scenario scripting & character creation (`newland` 10,708 B, `moveicon` 6,002 B, `newcharacter`, `preferences`, `scrollitems`, `scratch`) |
| `CODE 8` | 19,158 | 22 | Party/portrait management & spell resolution (`partyselect`, `resolvespell`, `pickportrait`, `picklock`, `pickrace`, `pickclass`, `removeitem`) |
| `CODE 9` | 15,048 | 27 | Save/load, scenario staging, shop loop & registration (`savegame`, `initscenario`, `shoploop`, `openshop`, `shareware`, `showpartyinfo`, `warn`) |
| `CODE 10` | 27,500 | 25 | Spell UI, temple, 2D/3D view & trading (`Spellselect`, `showresults`, `swap`, `temple`, `threed`, `updatewalls`, `takegold`) |
| `CODE 11` | 13,040 | 26 | Menus, character viewer, equipment & HUD (`MenuInit`, `updatemonstermenu`, `viewcharacter`, `setfree`, `wear`, `FadeScreen` suite) |
| `CODE 12` | 10,194 | 26 | App entry, main loop & sound (`ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `openmain`, `updatemain`, `selectportrait`, `sound`) |
| `CODE 13` | 25,206 | Runtime | THINK C 5.0.x `ANSI.rsrc` standard C library |
| `CODE 14` | 370 | Runtime | THINK C 5.0.x `MacTraps.rsrc` glue |
| `CODE 17` | 7,286 | 5 | **NEW in 2.0.4**: Offscreen `GWorld` 3D dungeon renderer (`updatecompass`, `UpdateWindow`, `Render`, `GWorldInit`, `SetViewVariables`) |

---

## 2. Key Structural & Memory Layout Diffs (1.2.2 → 2.0.4 → Modern)

### 2.1 `MonsterRecord`: 170 B (`0xAA`) → 210 B (`0xD2`)
- **1.2.2**: `MonsterRecord` was `170` bytes (`0xAA`), looking up monster display names via `STR# 5000` indexed by `monster[m].pict + 1`.
- **2.0.4**: Expanded by **+40 bytes** to `210` bytes (`0xD2`), embedding `char name[40]` directly at `+0xAA..+0xD1` (plus `attacknum` at `+0xA4`). `showmoninfo` (`CODE 9`) now copies `monster[m].name` directly instead of calling `GetIndString(..., 5000, ...)`.
- **Modern (8.x)**: Retains the embedded monster name and expands further for PC/Mac cross-platform serialization (`CvtTabMonsterToPc`).

### 2.2 `SpellField`: 18 B (`0x12`) → 20 B (`0x14`)
- **1.2.2**: `SpellField` was 18 bytes (`0x12`).
- **2.0.4**: Expanded to 20 bytes (`0x14`), matching the 20-byte `QueRecord` / spell-field layout used across `CODE 3` and `CODE 10`.

### 2.3 Global Flag Widening (`char` / `Boolean` → `short`)
- Multiple combat and UI state flags that were 1-byte `char`/`Boolean` in 1.2.2 were widened to 16-bit `short` in 2.0.4 (`incombat`, `inspell`, `nummon`, `undead`, `reply`, `lg`, `scribing`, `poisoned`, `regenerate`, `canundo`, `infocombat`), eliminating sign-extension traps and matching `CODE 4`, `CODE 9`, and `CODE 10` codegen.
- `CharRecord` remained **520 bytes (`0x208`)**, with `+0xF6` used as a 1-byte `toggle` flag in 2.0.4.

### 2.4 In-Memory Item Cache (`loaditem` in `CODE 6`) & `Data A` Preload
- **1.2.2**: `loaditem(id)` opened `:Data Files:Data ID` on disk and `fseek`/`fread`ed a single 100-byte `ItemRecord` on every lookup.
- **2.0.4**: `loaditem` (`CODE 6 + 0x4948`, 252 B) switches over in-memory global arrays (`allweapons`..`allsupply`, accounting for much of the `belowA5` growth from 72 KB to 179 KB) for instant O(1) item lookups, paired with `setspellsmenu` (`CODE 6 + 0x5706`) preloading `Data A`.
- **Modern (8.x)**: Keeps the in-memory item tables and adds endianness conversion wrappers (`MyrFopen`, `CvtTabItemToPc`).

### 2.5 `CODE 17`: True 3D Offscreen `GWorld` Dungeon Renderer
- **1.2.2**: Dungeon rendering used flat 2D/pseudo-3D tile plotting in `CODE 10` (`threed`, `plotwall`).
- **2.0.4**: Introduces a dedicated **`CODE 17`** segment (7,286 B, 5 functions: `updatecompass`, `UpdateWindow`, `Render`, `GWorldInit`, `SetViewVariables`) that initializes an offscreen QuickDraw `GWorld`, computes perspective frustum/view tables, renders 3D dungeon walls/floors/ceilings, and draws the compass overlay. `CODE 10` (`threed`, `updatewalls`) dispatches between 2D and 3D modes.
- **Modern (8.x)**: Preserves the `GWorld` 3D renderer while migrating window ports to Carbon `GetWindowPort` / `GetDialogWindow`.

---

## 3. Gameplay, Scripting & File Format Diffs (1.2.2 → 2.0.4 → Modern)

| Feature | Realmz 1.2.2 | Realmz 2.0.4 | Modern (8.x / `realmz-orig`) |
|---|---|---|---|
| **Save Slots** | 5 slots (`Game A:` .. `Game E:`) | **10 slots** (`Game A:` .. `Game J:`, menu items `4..13`) | 10 slots (`A..J`) + `lowHD` free-space check |
| **Saved Files** | `D1`, `C1`, `H1`, `F1`, `G1`, `I1`, `B1`, `A1`, `E1` | Adds **`Data TD3`** (timed encounters, 40B records), **`Journal`** (256B pages), **`+10B` extra state** in `Data I1`, and `note_buf` `0x104` → `0x10C`; adds `CountResources('RLMZ')` anti-tamper check | Adds `site`, `holdover`, `definespells`, `bank`, `storage`, `testlocation` anti-hack, and PC/Mac byte-swapping |
| **Error Handling (`scratch`)** | `scratch(void)` — single generic fatal error | **`scratch(short code)`** — numbered diagnostic codes (e.g., `135..197`, `250`, `395`, `-501`) across all file I/O | `scratch(code)` + `scratch2(code)` |
| **Scenario Scripting (`newland`, `CODE 7`)** | 8,324 B | **10,708 B** — adds **10 new opcodes** (`54`, `60`, `92–99`) and extends existing opcodes | Further extended for later scenarios |
| **Preferences (`preferences`, `CODE 7`)** | None | **NEW** `preferences` (`0x0946`, 2,118 B) dialog for sound, speed, 2D/3D view, and screen-centering (`leftshift`/`topshift`) | Expanded `pref.c` |
| **Shop Event Loop** | Inline in `CODE 15` | Dedicated `shoploop` (`CODE 9 + 0x0EC4`), `openshop(short mode)` with `mode == 2` fast refresh and `ctrl_f17e` (CNTL 144) | `seeshop` in `save-direction-order.c` + bank integration |
| **Registration (`shareware`, `CODE 9`)** | Single serial-code check in `Data D` | Adds **serial-number transfer mode (`911`)** allowing users to migrate old serial numbers, plus `±15` tolerance window and reminder banners | `showabout.c` / `orderform.c` |
| **Party & Item UI** | `showpartyinfo` modes `0` (conditions) & `1` (items); `showcharge` red-only for `>0` | Adds `showpartyinfo` **mode `2`** (special abilities with `+/-`), `showcharge`/`showcharge2` blue `"  X 0"` for depleted items, `selectportrait`/`pickportrait` (`CODE 8`/`12`), and `MenuInit`/`updatemonstermenu`/`viewcharacter` (`CODE 11`) | Expanded character sheet & spell shortcuts |
| **Spells & Gold (`CODE 10`)** | 1-arg `takegold`; base `Spellselect` | **2-arg `takegold`** (gold + gems); expanded `Spellselect` (`0x1F6E`, 4,832 B) with polymorph, summon, charm, dispel, detect, and resurrect handling | Full multi-school spell system |
| **Multi-Monitor / Window Positioning** | Hardcoded `(0, 20)` / `(30, 150)` coordinates | Global `leftshift` / `topshift` offsets applied to `MoveWindow` and `OffsetRect` across `openshop`, `showspecial`, `shareware`, `warn`, and dialogs | Preserved via `leftshift` / `topshift` |
