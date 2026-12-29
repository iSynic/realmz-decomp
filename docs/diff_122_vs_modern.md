# Realmz 1.2.2 — Codebase Architecture & Diff vs. Modern Source (`realmz-orig` / `realmz-main`)

This document is the architectural reference for **Realmz 1.2.2** (`Ref/Realmz 1.2.2/Realmz 1.2.2.rsrc`) and records the concrete compiler, data-structure, Mac Toolbox, file-format, and gameplay differences discovered while byte-matching it against the later Classic/Carbon/SDL source trees (`Ref/realmz-orig-47b4d099/src/realmz_orig/` and `Ref/realmz-main/`).

---

## Part I — Realmz 1.2.2 Codebase Architecture

### 1. Executable & `CODE` Segment Map

Realmz 1.2.2 is a Classic 68020 Macintosh multi-segment application built with **THINK C 5.0.x** (68020 ON, 68881 OFF / SANE `_FP68K`, Far DATA + `CREL`, Global Optimizer ON). Its resource fork contains **15 `CODE` resources** (`CODE 0..11`, `13`, `15`, `16`; there is no `CODE 12` or `CODE 14`), totaling **236,994 bytes** of code/jump-table data (**208,256 bytes** across **11 game segments** containing **227 functions**):

| Resource | Virtual Addr | Size (B) | Functions | Role & Contents | Decompilation Status |
|---|---|---:|---:|---|---|
| **`CODE 0`** | `A5+0x0020` | 2,008 | JT | Segment Loader Jump Table (`belowA5` = 72,292 B) | Mapped & parsed |
| **`CODE 1`** | `0xA0010000` | 1,214 | Runtime | THINK C 5.0.x `__Startup__`, `DATA 0` RLE + `DREL 0` relocator | **1,198/1,198 B (100%)** |
| **`CODE 2`** | `0xA0020000` | 32,228 | 14 | Large core gameplay / event / map / camp routines | Pending |
| **`CODE 3`** | `0xA0030000` | 13,856 | 14 | Combat helpers (`nexttarget`, `checkfortype`, `checkmoney`, `checkforitem`, `combaterror`) | **5 / 14** (`src/code03_segment.c`) |
| **`CODE 4`** | `0xA0040000` | 25,058 | 12 | Main action / combat engine + `delay` | **1 / 12** (`canary_match.c`) |
| **`CODE 5`** | `0xA0050000` | 30,882 | 25 | Combat/spell resolution + `getselection` | **1 / 25** (`canary_match.c`) |
| **`CODE 6`** | `0xA0060000` | 10,342 | 14 | `levelup`, `makescroll`, `loadsavedgame`, `killbody`, `showmap`, data/map/spell loaders | **14 / 14** (`code06_segment.c` + `code06_part2.c`) |
| **`CODE 7`** | `0xA0070000` | 23,164 | 25 | Gameplay/UI/dialog subsystems | Pending |
| **`CODE 8`** | `0xA0080000` | 14,638 | 18 | Character roster (`addcharlist`, `deletechar`, `poolmoney`), dialogs (`pickportrait`, `yesno`, `choice2`), icon/item plotting (`ploticon*`, `plotitem`, `placemonster`) | **10 / 18** (`src/code08_segment.c`) |
| **`CODE 9`** | `0xA0090000` | 13,258 | 25 | `savegame`, `saveland`, `initscenario`, `openshop`, `direction`, `scatter`, `Dialog*`, `showpartyinfo`, `showmoninfo`, `showresult`, `drawspellfields`, `showtargets` | **23 / 25** (`src/code09_segment.c`) |
| **`CODE 10`** | `0xA00A0000` | 20,166 | 24 | Gameplay/UI/spell subsystems | Pending |
| **`CODE 11`** | `0xA00B0000` | 10,298 | 25 | `wear`, 8-bit CLUT `FadeScreen` suite, HUD/party/item/spell/fatigue updaters, `viewcharacter`, `checkdemo`, `warn` | **25 / 25** (`src/code11_segment.c`) |
| **`CODE 13`** | `0xA00D0000` | 334 | Lib | THINK C 5.0.1 `MacTraps` library stubs | **Library exact** (renamed in Ghidra) |
| **`CODE 15`** | `0xA00F0000` | 14,366 | 31 | `MainLoop`, `HandleEvent`, `newcharacter`, `selectportrait`, `updatemain`, `allocbuffers`, `checksave`, `savechar`, `setfiletype`, `openscenario`, `quitgame`, `sound` | **24 / 31** (`src/code15_segment.c`) |
| **`CODE 16`** | `0xA0100000` | 25,206 | Lib | THINK C 5.0.1 `ANSI` C library (`stdio`, `string`, `stdlib`, `CtoPstr`/`PtoCstr`) | **Library exact** (50 thunks renamed) |

### 2. Memory & `belowA5` Globals Architecture

All global variables and string/data constants live in a single **72,292-byte `belowA5` block** (`0x7FFEE59C..0x7FFFFFFF` in Ghidra), initialized at launch by `CODE 1` from the RLE-compressed `DATA 0` resource and patched via `DREL 0` / per-segment `CREL` relocation tables.

- **162 `belowA5` globals** are verified and synced across `src/realmz_globals.h`, `docs/globals_map.json`, and `build/ghidra_projects/Realmz122.gpr`.
- **Primary global state groups**:
  - **Party & Character Roster**: `CharRecord c[6]` (`0xC30` = 3,120 B, `0x208` B each), scratch `CharRecord characterl` & `characterr`, `charnum`, `charselectnew`, `charselectold`, `charup`, `pos[6][2]`, `select[6]`, `long moneypool[3]`.
  - **Combat & Monsters**: `MonsterRecord monster[10]` (`0xAA` = 170 B each), `monpos[10][2]`, `nummon`, `incombat`, `undead`, `SpellField spellfield[20]` (`0x12` B each), `q[]`, `lightthresh`.
  - **Map & Scenario Buffers**: `door[2000]` (4,000 B), `field[20][20]` / land layer, `randlevel`, `enc_buf`, `enc2_buf`, `treasure_buf`, `note_buf`, `logdata`, `quest[128]`, `scenarioname[]`, `filename[]`.
  - **Windows, Dialogs & Offscreen Buffers**: `mainwin`, `look`, `background`, `charstat`, `gshop`, `gswap`, `bootywindow`, `itemswindow`, `templewindow`, `spellwindow`, `scroll`, `gGeneration`, `gCurrent`, plus 3 Color QuickDraw offscreen `PixMap`s (`gthePixels`, `gbuff2pm`, `gbuff3pm`) and `gbuff1` backdrop cache.

### 3. On-Disk File & Directory Layout

Realmz 1.2.2 uses Classic Mac colon-delimited relative HFS paths with Finder creator `'RLMZ'`:

| Path / File | Purpose |
|---|---|
| `:Data Files:Data D` | Registration/demo check (`4`-byte flags + `40`-byte `demodata` user block; bit 8 gates scenario open) |
| `:Data Files:Data CD` | Master character roster index (up to 500 fixed 32-byte records: 30B name + 2B race) |
| `:Data Files:Data ID` | Item definitions (`ItemRecord`, `0x64` = 100 bytes each, loaded by `loaditem`) |
| `:Data Files:Data SD` / `Data AD` | Spell definitions (`loadspell`/`loadspell2`) and 7×7 area-of-effect spell-field masks (`49` B each) |
| `:Data Files:Data M` / `Data MD` | Active land/dungeon map backing files (`0x516C` = 20,844 B per level in `saveland`) |
| `:Data Files:Data P` / `Data Q` / `Data X` | Auxiliary game/editor tables (`0x208` B, `0x1AA` B, `0x2880` B blocks) |
| `:Character Files:<name>` | Individual `CharRecord` (`0x208` B) files; Finder type mapped by caste (`SAVE`, `CHAR`, `PART`, `MAPD`, `LOGD`, `ITEM`, `MONS`, `SPEL`) |
| `:Scenarios:<name>:<name>` & `:Scenario` | Scenario header (`reclevel[5]`) + scenario resource fork (`OpenResFile`), plus `Data DD/LD/RD` (land), `Data DDD/DL/RDD` (dungeon), `Data SD` (shops), `Data TD2` (treasure), `Data ED`/`ED2` (encounters), `Data M` (monsters) |
| `:Current:CL`, `CD`, `CS`, `CT`, `CE`, `CE2`, `DN`, `WN` | Active working copies staged by `initscenario` (land, dungeon, shops, treasure, encounters, notes) |
| `:Save:Game A:` .. `:Save:Game E:` | 5 save slots containing `Data A1` (land), `Data B1` (dungeon), `Data C1`/`D1` (notes), `Data E1` (log), `Data F1`/`G1` (encounters), `Data H1` (treasure), `Data I1` (party & globals) |
| `Temp 1` .. `Temp 9` | Temporary scratch files cleaned up in `quitgame()` |

### 4. Classic Mac Toolbox Resource Map

| Resource Type | Key IDs Verified in Decompiled Code |
|---|---|
| **`DLOG`** | `138` (`viewcharacter`), `140` (`warn`), `144` (`yesno`), `160` (`showspecial`), `161` (`selectportrait`), `162` (`pickportrait`), `168` (`choice2`), `170` (`makescroll`) |
| **`WIND`** | `129` (`openshop` color window) |
| **`CNTL`** | `128..141`, `153`, `173..174`, `200..201` (shop/camp buttons & scrollbars) |
| **`MENU`** | `131` (dynamic popup menu for `showpartyinfo` / `showmoninfo`) |
| **`STR#`** | `3` (warning/status strings), `133` (40 condition names), `1201` (14 special ability names), `5000` (monster names) |
| **`PICT`** | `148`, `151`, `154`, `157`, `162`, `170`, `175`, `181`, `184`, `189..192` (caste status strips), `195`, `199` (fatigue bar), `200`, `225` |
| **`cicn`** | `129`, `133`, `135..136` (UI button states), `162..167` (combat hit/damage/heal icons), `177` (bleeding), `257`/`263` (default portraits), `2015` (dead), `2019` (unconscious), `9000`/`9050` (combat sprites) |
| **`crsr`** | `138..146` (8-way directional arrows), `147+` (remaining spell target count cursors) |
| **`snd `** | `128..141`, `600+item.sound`, `607`/`609` (popup open/close), `630`/`640`/`644`/`645`/`647`/`681`/`686`, `6000`/`6001` (UI error/confirm), `20003` (resume chime), `30005` (shop enter) |
| **`vers`** | `1` (read by `CODE 11:getversion`) |

### 5. Build & Byte-Matching Pipeline (`tools/`)

- **`tools/build_thinkc5.py`**: Drives headless THINK C 5.0.1 inside `systemless`, compiles multi-segment projects (`--multi-segment`), extracts built `CODE` resources, and compares against `extracted/code/CODE_NN.bin` (`--ignore-crel --ignore-jt`).
- **`tools/match_segment.py`**: Splits compiled segments on `unlk a6; rts` boundaries (handling switch jump tables & trailing SANE constant pools up to 512 B) and reports per-function byte & instruction parity.
- **`tools/diff_func_disasm.py`**: Normalized 68k instruction-level `SequenceMatcher` differ for pinpointing single-instruction or register-allocation deltas.
- **`tools/ghidra_mcp.py`**: Warm Ghidra 12.2 bridge (`127.0.0.1:18422`) over `Realmz122.gpr` for decompilation, xrefs, and persisting symbol/global renames.
- **`tools/test_pipeline.py`**: Automated regression suite (**16 / 16 tests passing**) verifying `CODE 1`, `CODE 3`, `CODE 4/5`, `CODE 6`, `CODE 8`, `CODE 9`, `CODE 11`, and `CODE 15`.

---

## Part II — Structural & Behavioral Diff: Realmz 1.2.2 vs. Modern Source

### 1. Compiler, ABI & Build Architecture

| Aspect | Realmz 1.2.2 | Modern (`realmz-orig` / `realmz-main`) |
|---|---|---|
| **Compiler** | **THINK C 5.0.x** (68020 ON, 68881 OFF / SANE `_FP68K`, Far DATA + `CREL`, Global Optimizer ON) | CodeWarrior (PPC/Carbon, later Windows/SDL port) |
| **Function Definitions** | Mixed K&R (`void foo(a, b) char a, b;`) and ANSI prototypes; K&R `char`/`Boolean` params sit at odd stack offsets (`9(a6)`, `0xB(a6)`) | Pure ANSI C prototypes |
| **Floating Point** | 10-byte SANE extended (`_FP68K` trap `0xA9EB`; e.g., `CODE 9:direction` emits 160 B trailing SANE `0.0` constant pool) | IEEE-754 hardware `float`/`double` |
| **Struct Array Alignment** | THINK C 5.0.1 aligns `char[]` arrays (len >= 2) to even offsets inside structs | Standard 2/4-byte alignment |
| **Globals & Source Limits** | Single 72,292-byte `belowA5` block (`DATA 0` + `DREL 0`); THINK C enforces **32 KB max per `.c` source file** and **32 KB max per-file global data** | Standard BSS/DATA sections, no 32 KB limits |
| **Optimizer Nuance** | Minor point-release delta vs. THINK C 5.0.1 in a few `t=0` loop bound hoists (`loadsavedgame`, `killbody`, `showpartyinfo`, `updateitems`, `updatespec`, `order`) | Modern optimizing compilers |

### 2. Core Data Structure Evolution (`src/realmz_globals.h`)

1. **Party Size (`CharRecord c[6]`)**:
   - Verified `0x208` (520 bytes) per `CharRecord`, `fread(c, 0xC30, 1, fp)` in `loadsavedgame` / `fwrite(c, 0xC30, 1, op)` in `savegame` (`6 * 520 = 3,120 = 0xC30` bytes).
   - Almost all stat/attribute fields (`st`, `in`, `wi`, `de`, `co`, `lu`, `ch`, `race`, `caste`, `level`, `dodge`, `missile`, `normattacks`, `magres`, `condition[40]`) are **`char`** (1 byte) in 1.2.2 vs. `short` in later builds.
   - `money[3]` is **`unsigned short[3]`** (`poolmoney` zero-extends before adding to `long moneypool[3]`).
   - `scrollcase[5]` sits at `+0x1DA..+0x1ED` (`5 * 4 = 20` bytes: `castcaste`, `castlevel`, `castnum`, `powerlevel`).
2. **Monster Record (`MonsterRecord`, `0xAA` = 170 bytes)**:
   - `pict` (`unsigned char`) at `+0x03`, `traiter` at `+0x08`, `size` at `+0x09`, `type1` at `+0x0B`, `save[6]` at `+0x2E`, `immune[6]` at `+0x34`, `items[6]` (`short[6]`) at `+0x54`, `f62` (menu icon) at `+0x62`, `stamina` at `+0x68`, 4 saved under-tile shorts (`f6c..f72`) at `+0x6C..+0x73`, `target` at `+0x74`, `movement` at `+0x78`, `condition[40]` at `+0x7A`.
3. **Item Record (`ItemRecord`, `0x64` = 100 bytes)**:
   - `st` (+0x00), `itemid` (+0x02), `icon` (+0x04), `type` (+0x06), `nohands` (+0x0A), `lu` (+0x0C), `movement` (+0x0E), `ac` (+0x10), `magres` (+0x12), `damage` (+0x14), `spellpoints` (+0x16), `sound` (+0x18), `race[9]` (+0x22), `caste[17]` (+0x34), `sp1..sp5` (+0x56..+0x5E).
4. **Active Spell Fields (`SpellField spellfield[20]`, `0x12` = 18 bytes at `0x7FFEF722`)**:
   - `icon` (+0x0A), `x` (+0x0C), `y` (+0x0D), `shape` (+0x0E), `active` (+0x0F).

### 3. Notable Gameplay & Implementation Differences by Segment

#### `CODE 6` — Leveling, Scrolls & Save Loading
- **`levelup` (`0xA0060422`, 1,854 B — 100% matched)**:
  - **Hardcoded Caste Switch vs. Data-Driven Profiles**: 1.2.2 hardcodes all 8 castes (`case 1..8`) directly inside `switch(characterl.caste)` with nested `switch(characterl.level)` tables for `normattacks` and monk/assassin condition immunities (`condition[15]`, `condition[14]`, `condition[10]`). Modern Realmz loads external race/caste profile files via `loadprofile(race, caste)`.
  - **Death by Old Age (`maxage[9]`)**: 1.2.2 initializes `short maxage[9] = {100, 1200, 1200, 100, 300, 500, 750, 300, 100};` and checks `if (characterl.age / 365 >= maxage[characterl.race - 1]) alive = 0;`, displaying `"This character has died of old age!"` via `flashmessage` instead of `ModalDialog`. Removed in later `levelup.c`.
  - **Hardcoded To-Hit Display Bug**: 1.2.2 calls `DialogNum(8, 5);` (hardcoded `5`) instead of `DialogNum(8, tohit);`, and only handles `normattacks` cases `0..8` (up to `"4 / 1"`) vs. `0..12` (up to `"6 / 1"`) in modern.
  - **No Shareware Level-6 Cap**: Modern `levelup.c` caps unregistered players at level 6 (`if (level > 6 && !doreg()) warn(40)`). 1.2.2 has no registration gate inside `levelup`.
- **`loadsavedgame` (`0xA0060D06`, 2,566 B — 703/707 insns)**:
  - **5 Save Slots (`A–E`) vs. 10 (`A–J`)**: 1.2.2 supports only `:Save:Game A:` through `E:`, and defaults unregistered scenarios to menu item `5` (`":Scenarios:City of Bywater:"`) instead of `10`.
  - **Bulk Struct/Block `fread`**: Reads contiguous `belowA5` memory blocks in 6 bulk `fread` calls (`13` shorts, `2` floats, `240` chars, `19` longs, `18`-byte `tm`, `0xC30`-byte `c[6]`) — later broken up field-by-field for PC endian conversion.
  - **No `lowHD` / `GetVInfo` Check**, no `holdover` monster array, and no Mac/PC `#ifdef PC` save-order scrambling.
- **`makescroll` (`0xA0061AB6`, 2,028 B — 100% matched)**:
  - Uses global `t`/`tt` loop counters, clamps `numparch > 7` to `7` (instead of displaying `GetCIcon(179)`), loops `while (!gQuit)`, plays `sound(647)` again on exit, and calls 4-argument `dropitem(charselectnew, 806, tt, 0)` (no 5th `Boolean` flag).

#### `CODE 11` — Equipment, Screen Fades & HUD Updaters (25 / 25 functions)
- Uses direct Classic QuickDraw (`GetNewDialog`, `SetPort`, `PlotCIcon`, `DisposCIcon`, `CopyBits`, `EraseRect`, direct `CTabHandle` manipulation via `SetEntries`/`MakeITable`) instead of Carbon/GWorld/SDL accessors (`SetPortDialogPort`, `GetDialogWindow`, `ErasePortRect`, `BackPixPat(base)`).
- **`FadeOut`** (`0xA00B06E0`): Only decrements CLUT entries `0..126` in its loop before calling `FadeBlack()`, whereas `FadeIn` iterates `0..254`.
- **`checkdemo`** (`0xA00B25B0`): Directly reads 4-byte flags + 40-byte `demodata` from `:Data Files:Data D` without the later `doreg()`/`doreg3()` split.
- **`updatespec`** (`0xA00B1F24`): Embeds the full `cbase[14][8]`, `cgain[14][8]`, `rbase[14][9]`, `demodif[14][9]`, and `stmodif[14][10]` skill tables directly on the stack (8 castes, 9 races) rather than loading external race/caste files.

#### `CODE 9` — Save/Init, Shop & Tactical Overlays (23 / 25 functions)
- **`savegame`** (`0xA0090004`, 2,028 B — 100% matched): Mirrors `loadsavedgame` with 5 slots (`A–E`), raw bulk `fwrite` of `belowA5` blocks to `Data I1`, and copies `:Current:*` files verbatim with Finder type `"save"`.
- **`initscenario`** (`0xA0090BE6`, 1,952 B): Merges three separate scenario map files per realm (`Data DD + LD + RD -> :Current:CL`, `Data DDD + DL + RDD -> :Current:CD`), initializes `quest[128]` (`quest[0] = -1`), and resets fatigue to `fat = 4`.
- **`direction`** (`0xA0090888`, 488 B — 100% matched): Takes K&R `float dx, dy` (promoted through SANE `_FP68K` extended math) and tests all 8 octants with independent `if` statements rather than `else if`.
- **`showpartyinfo`** (`0xA0091D9C`, 680 B): Holding `Cmd` (`cmdKey`) inspects the entire party (`0..charnum`) in a single `PopUpMenuSelect` (`MENU 131`) with character portrait icons; clicking an item in single-character mode toggles `wear()` / `removeitem()` directly.

#### `CODE 15` — Event Loop, Character Creation, Offscreen Buffers & Audio (24 / 31 functions)
- **`HandleEvent`** (`0xA00F08D4`, 318 B): Checks `alphaLock` (`0x400`) on **every** `WaitNextEvent` call (`warn(21)` for Caps Lock!), handles `osEvt` (`15`) MultiFinder suspend/resume with `sound(20003)`, and is driven by `MainLoop`'s tight `for (;;) HandleEvent();`.
- **`newcharacter`** (`0xA00F0BEC`, 384 B): Demo/unregistered builds (`!checkdemo()`) skip `selectportrait()` and lock new characters to race `0` (Human).
- **`savechar`** (`0xA00F1A44`, 348 B): Strips scenario-specific items (`item.type == 25`) before writing `:Character Files:<name>`, and maps caste `1..8` to Finder file types (`SAVE`..`SPEL`) via `setfilekind()`.
- **`openscenario`** (`0xA00F3616`, 384 B): Checks `BitTst(&templong, 8)` on `:Data Files:Data D` to enforce registration before opening `:Scenarios:<name>:Scenario` via `OpenResFile`.
- **`sound`** (`0xA00F3796`, 136 B): Round-robins `'snd '` resources across `sndchan[0..maxchan]`, using sign of `id` to select async (`id > 0`) vs. sync (`id < 0`) `SndPlay`.

#### `CODE 8` — Roster Files, Portraits & Dialog Helpers (10 / 18 functions)
- **`addcharlist` / `deletechar`**: Operate on fixed 32-byte records (`30`-byte name + `2`-byte race) in `:Data Files:Data CD` (up to 500 entries) and individual files under `:Character Files:`.
- **`plotitem`** (`0xA00837E6`, 328 B — 100% matched): Renders unidentified items in QuickDraw `TextFace(outline)` (`8`) and skips charge display.
- **`pickportrait` / `yesno` / `choice2`**: Direct `GetNewDialog` + `ModalDialog` loops with custom `downbutton`/`upbutton` bevel rendering and `ploticon3` button press feedback.
