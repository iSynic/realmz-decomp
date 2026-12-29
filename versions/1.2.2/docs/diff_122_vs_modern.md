# Realmz 1.2.2 — Codebase Architecture & Diff vs. Later Versions (2.0.4 / 8.x Classic / `realmz-main`)

This document is the architectural reference for **Realmz 1.2.2** (`Ref/Realmz 1.2.2/Realmz 1.2.2.rsrc`) and records the concrete compiler, data-structure, Mac Toolbox, file-format, and gameplay differences discovered while byte-matching it against Tim Phillips's later **8.x Classic** codebase and the modern **`realmz-main`** port.

---

## Part I — Realmz 1.2.2 Codebase Architecture

### 1. Executable & `CODE` Segment Map

Realmz 1.2.2 is a Classic 68020 Macintosh multi-segment application built with **THINK C 5.0.x** (68020 ON, 68881 OFF / SANE `_FP68K`, Far DATA + `CREL`, Global Optimizer ON). Its resource fork contains **15 `CODE` resources** (`CODE 0..11`, `13`, `15`, `16`; there is no `CODE 12` or `CODE 14`), totaling **236,994 bytes** of code/jump-table data (**208,256 bytes** across **11 game segments** containing **227 functions**):

| Resource | Virtual Addr | Size (B) | Functions | Role & Contents | Decompilation Status |
|---|---|---:|---:|---|---|
| **`CODE 0`** | `A5+0x0020` | 2,008 | JT | Segment Loader Jump Table (`belowA5` = 72,292 B) | Mapped & parsed |
| **`CODE 1`** | `0xA0010000` | 1,214 | Runtime | THINK C 5.0.x `__Startup__`, `DATA 0` RLE + `DREL 0` relocator | **1,198/1,198 B (100%)** |
| **`CODE 2`** | `0xA0020000` | 32,228 | 14 | `actionpicker`, `attack`, `attack2`, `beast`, `bodyfield`, `bodyground`, `booty`, `updatebootymoney`, `buttonchoice`, `cansee`, `castspell`, `showspelllist`, `centerfield`, `cast` | **14 / 14** (`src/code02_a_segment.c`, `src/code02_b_segment.c` + `part2.c`) |
| **`CODE 3`** | `0xA0030000` | 13,856 | 14 | `centerpict`, `nexttarget`, `change`, `checkforenemy`, `checkforsecret`, `checkfortype`, `checkkeypad`, `checkmoney`, `checkrange`, `checkforitem`, `chooseclass`, `collide`, `combat`, `combaterror` | **14 / 14** (`src/code03_segment.c` + `part2.c`) |
| **`CODE 4`** | `0xA0040000` | 25,058 | 12 | `combatinfo`, `checkdelay`, `combatchoice`, `combatmap`, `combatsetup`, `combatupdate`, `combatupdate2`, `compactitems`, `delay`, `Display`, `drawbody`, `dropitem` | **12 / 12** (`src/code04_a_segment.c`, `src/code04_b_segment.c`) |
| **`CODE 5`** | `0xA0050000` | 30,882 | 25 | `thiefenc`, `encounter`, `encounter2`, `fastplot`, `fileprep`, `flashrange`, `loaddoor*`, `savedoor2`, `flashmessage`, `getbattleorder`, `getchoice`, `getnumspells`, `getrange`, `getscroll`, `getselection`, `getword`, `Gender`, `HandleMenuChoice`, `heal`, `iconselect`, `inwindow`, `getup`, `items`, `iteminfo` | **25 / 25** (`src/code05_a_*`, `code05_b_*`, `code05_c_*`) |
| **`CODE 6`** | `0xA0060000` | 10,342 | 14 | `levelup`, `makescroll`, `loadsavedgame`, `killbody`, `showmap`, data/map/spell loaders | **14 / 14** (`src/code06_segment.c` + `part2.c`) |
| **`CODE 7`** | `0xA0070000` | 23,164 | 25 | `MenuInit`, `picklock`, `getexp`, `cleartarget`, `pict`, `string`, `loadextracode`, `tween`, `twixt`, `randrange`, `updateprep`, `movecalc`, `strength`, `GetDialogNum`, `xy`, `modify`, `cancast`, `itemcost`, `moveicon`, `movemonster`, `moveparty`, `Name`, `newcharacter`, `newland`, `number` | **25 / 25** (`src/code07_a_*`, `code07_b_*`) |
| **`CODE 8`** | `0xA0080000` | 14,638 | 18 | `partyselect`, `partyloss`, `placemonster`, `addcharlist`, `deletechar`, `poolmoney`, `pickportrait`, `yesno`, `choice2`, `pickrace`, `reduce`, `pickclass`, `removeitem`, `resist`, `resolvespell`, `ploticon*`, `plotitem` | **18 / 18** (`src/code08_segment.c` + `part2.c`) |
| **`CODE 9`** | `0xA0090000` | 13,258 | 25 | `savegame`, `saveland`, `initscenario`, `openshop`, `shareware`, `showresults`, `direction`, `scatter`, `Dialog*`, `showpartyinfo`, `showmoninfo`, `showresult`, `drawspellfields`, `showtargets` | **25 / 25** (`src/code09_segment.c` + `part2.c`) |
| **`CODE 10`** | `0xA00A0000` | 20,166 | 24 | `showspellinfo`, `ShowStats`, `showtargets_10`, `spelllist`, `spelleffect`, `spellinfoupdate`, `Spellselect`, `spelltargets`, `swap`, `takegold`, `temple`, `textbox`, `timeclick`, `threed`, `updatewalls`, `plotwall`, `tickcheck`, `updatetorch`, `downbutton`, `upbutton`, `finddxdy`, `toweap`, `tomissle`, `missileset` | **24 / 24** (`src/code10_a_*`, `code10_b_*`) |
| **`CODE 11`** | `0xA00B0000` | 10,298 | 25 | `wear`, 8-bit CLUT `FadeScreen` suite, HUD/party/item/spell/fatigue updaters, `viewcharacter`, `checkdemo`, `warn` | **25 / 25** (`src/code11_segment.c`) |
| **`CODE 13`** | `0xA00D0000` | 334 | Lib | THINK C 5.0.1 `MacTraps` library stubs | **Library exact** (renamed in Ghidra) |
| **`CODE 15`** | `0xA00F0000` | 14,366 | 31 | `ToolBoxInit`, `MainLoop`, `HandleEvent`, `openmain`, `mainloop2`, `initbuffers`, `scrollitems`, `shopchoice`, `newcharacter`, `selectportrait`, `updatemain`, `allocbuffers`, `checksave`, `savechar`, `setfiletype`, `openscenario`, `quitgame`, `sound` | **31 / 31** (`src/code15_segment.c` + `part2.c`) |
| **`CODE 16`** | `0xA0100000` | 25,206 | Lib | THINK C 5.0.1 `ANSI` C library (`stdio`, `string`, `stdlib`, `CtoPstr`/`PtoCstr`) | **Library exact** (50 thunks renamed) |

### 2. Memory & `belowA5` Globals Architecture

All global variables and string/data constants live in a single **72,292-byte `belowA5` block** (`0x7FFEE59C..0x7FFFFFFF` in Ghidra), initialized at launch by `CODE 1` from the RLE-compressed `DATA 0` resource and patched via `DREL 0` / per-segment `CREL` relocation tables.

- **162 `belowA5` globals** are verified and synced across `versions/1.2.2/src/realmz_globals.h`, `versions/1.2.2/docs/globals_map.json`, and `build/ghidra_projects/Realmz122.gpr`.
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
- **`tools/test_pipeline.py`**: Automated regression suite covering all **11 game segments (227 / 227 functions)** + `CODE 1` + source C89/32 KB guardrails.

---

## Part II — Structural & Behavioral Diff: Realmz 1.2.2 vs. Later Versions (8.x Classic / `realmz-main`)

### 1. Compiler, ABI & Build Architecture

| Aspect | Realmz 1.2.2 | Later Versions (8.x Classic / `realmz-main`) |
|---|---|---|
| **Compiler** | **THINK C 5.0.x** (68020 ON, 68881 OFF / SANE `_FP68K`, Far DATA + `CREL`, Global Optimizer ON) | CodeWarrior (PPC/Carbon, later Windows/SDL port) |
| **Function Definitions** | Mixed K&R (`void foo(a, b) char a, b;`) and ANSI prototypes; K&R `char`/`Boolean` params sit at odd stack offsets (`9(a6)`, `0xB(a6)`) | Pure ANSI C prototypes |
| **Floating Point** | 10-byte SANE extended (`_FP68K` trap `0xA9EB`; e.g., `CODE 9:direction` emits 160 B trailing SANE `0.0` constant pool) | IEEE-754 hardware `float`/`double` |
| **Struct Array Alignment** | THINK C 5.0.1 aligns `char[]` arrays (len >= 2) to even offsets inside structs | Standard 2/4-byte alignment |
| **Globals & Source Limits** | Single 72,292-byte `belowA5` block (`DATA 0` + `DREL 0`); THINK C enforces **32 KB max per `.c` source file** and **32 KB max per-file global data** | Standard BSS/DATA sections, no 32 KB limits |
| **Optimizer Nuance** | Minor point-release delta vs. THINK C 5.0.1 in a few `t=0` loop bound hoists (`loadsavedgame`, `killbody`, `showpartyinfo`, `updateitems`, `updatespec`, `order`) | Modern optimizing compilers |

### 2. Core Data Structure Evolution (`versions/1.2.2/src/realmz_globals.h`)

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

#### `CODE 9` — Save/Init, Shop, Shareware & Tactical Overlays (25 / 25 functions)
- **`savegame`** (`0xA0090004`, 2,028 B — 100% matched): Mirrors `loadsavedgame` with 5 slots (`A–E`), raw bulk `fwrite` of `belowA5` blocks to `Data I1`, and copies `:Current:*` files verbatim with Finder type `"save"`.
- **`initscenario`** (`0xA0090BE6`, 1,952 B): Merges three separate scenario map files per realm (`Data DD + LD + RD -> :Current:CL`, `Data DDD + DL + RDD -> :Current:CD`), initializes `quest[128]` (`quest[0] = -1`), and resets fatigue to `fat = 4`.
- **`direction`** (`0xA0090888`, 488 B — 100% matched): Takes K&R `float dx, dy` (promoted through SANE `_FP68K` extended math) and tests all 8 octants with independent `if` statements rather than `else if`.
- **`showpartyinfo`** (`0xA0091D9C`, 680 B): Holding `Cmd` (`cmdKey`) inspects the entire party (`0..charnum`) in a single `PopUpMenuSelect` (`MENU 131`) with character portrait icons; clicking an item in single-character mode toggles `wear()` / `removeitem()` directly.
- **`shareware` & `showresults`** (`src/code09_part2.c`): `shareware` (`0xA009182A`, 1,240 B) implements the `DLOG 166` registration-key entry and `:Data Files:Data D` write-out directly; `showresults` (`0xA0092BCA`, 1,938 B) renders combat/spell hit banners (`infosmall`) and chains `showresult()` overlays for poison, regeneration, and backstab/special damage.

#### `CODE 15` — Event Loop, Toolbox Init, Shop Loop & Audio (31 / 31 functions)
- **`ToolBoxInit`** (`0xA00F0004`, 2,098 B): Initializes Classic Mac managers (`InitGraf`..`TEInit`), checks Color QuickDraw / 8-bit depth, loads cursors (`sword`, `mouse`, directional `crsr`), and builds initial windows/menus without Carbon/SDL wrappers.
- **`HandleEvent`** (`0xA00F08D4`, 318 B): Checks `alphaLock` (`0x400`) on **every** `WaitNextEvent` call (`warn(21)` for Caps Lock!), handles `osEvt` (`15`) MultiFinder suspend/resume with `sound(20003)`, and is driven by `MainLoop`'s tight `for (;;) HandleEvent();`.
- **`shopchoice` & `scrollitems`** (`0xA00F25A8`, 4,206 B; `0xA00F1F28`, 1,664 B — 100% matched): Handle live shop/trade window clicks, scrollbar tracking, item identification/equipment toggles, and character switching (`cl`/`cr`) directly via `FindControl`/`TrackControl`.
- **`newcharacter`** (`0xA00F0BEC`, 384 B): Demo/unregistered builds (`!checkdemo()`) skip `selectportrait()` and lock new characters to race `0` (Human).
- **`savechar`** (`0xA00F1A44`, 348 B): Strips scenario-specific items (`item.type == 25`) before writing `:Character Files:<name>`, and maps caste `1..8` to Finder file types (`SAVE`..`SPEL`) via `setfilekind()`.
- **`openscenario`** (`0xA00F3616`, 384 B): Checks `BitTst(&templong, 8)` on `:Data Files:Data D` to enforce registration before opening `:Scenarios:<name>:Scenario` via `OpenResFile`.
- **`sound`** (`0xA00F3796`, 136 B): Round-robins `'snd '` resources across `sndchan[0..maxchan]`, using sign of `id` to select async (`id > 0`) vs. sync (`id < 0`) `SndPlay`.

#### `CODE 8` — Roster Files, Party Selection & Spell Resolution (18 / 18 functions)
- **`partyselect`** (`0xA0080004`, 4,640 B): Full party assembly/management dialog with `:Data Files:Data CD` browsing, `:Character Files:` loading, and a 26-byte trailing SANE float pool.
- **`resolvespell` & `resist`** (`0xA0082BA6`, 2,994 B; `0xA008280C`, 922 B): Apply all spell damage, healing, condition, summon, and saving-throw formulas directly against 1.2.2's `char` `condition[40]` / `save[8]` fields.
- **`addcharlist` / `deletechar`**: Operate on fixed 32-byte records (`30`-byte name + `2`-byte race) in `:Data Files:Data CD` (up to 500 entries) and individual files under `:Character Files:`.
- **`plotitem`** (`0xA00837E6`, 328 B — 100% matched): Renders unidentified items in QuickDraw `TextFace(outline)` (`8`) and skips charge display.
- **`pickportrait` / `yesno` / `choice2`**: Direct `GetNewDialog` + `ModalDialog` loops with custom `downbutton`/`upbutton` bevel rendering and `ploticon3` button press feedback.

#### `CODE 2` — Core Combat, Booty, Line-of-Sight & Spell Casting (14 / 14 functions)
- **`attack` & `attack2`** (`0xA002036A`, 2,344 B — 100% matched; `0xA0020C92`, 6,680 B — 99.92%): Split melee/missile attack resolution from monster special-attack/condition handling, using 1.2.2's 1-byte `char` stats and hardcoded caste/weapon checks.
- **`booty` & `buttonchoice`** (`0xA002304C`, 7,462 B; `0xA0024E8E`, 3,916 B): Handle post-combat treasure distribution (`bootywindow`) and main-screen control dispatch (`rest`, `camp`, `shop`, `items`, `swap`, `spells`, `overview`) with direct Classic Control Manager calls.
- **`cansee`, `castspell`, `cast`** (`0xA0025DDA`, 630 B — 100% matched; `0xA0026050`, 4,158 B; `0xA002744A`, 2,458 B — 99.70%): Raycast visibility on the 90×90 `field` grid and execute tactical spell targeting/casting without later Carbon/PC abstractions.

#### `CODE 3` — Main Combat Loop & Battlefield Helpers (14 / 14 functions)
- **`combat`** (`0xA0031D4A`, 6,110 B): Orchestrates the turn-based combat round loop, initiative queue `q[]`, monster AI turns, spell-field ticks, and victory/flee/TPK transitions.
- **`centerpict` & `checkkeypad`** (`0xA0030004`, 1,634 B — 100% matched; `0xA003147A`, 418 B — 99.33%): Redraw the 320×320 overland/dungeon viewport and map Mac extended-keyboard numpad keycodes to 8-way movement deltas.
- **`checkforenemy`, `checkforsecret`, `checkforitem`, `chooseclass`, `collide`**: Implement monster proximity/retreat checks, secret-door/trap detection, inventory scans, 8-caste selection (`chooseclass`, 100% matched), and spell-field collision damage.

#### `CODE 4` — Tactical Input, Combat Setup & Sprite Rendering (12 / 12 functions)
- **`combatchoice`** (`0xA0040184`, 14,094 B): The largest single function in Realmz 1.2.2; handles all player combat-turn mouse/keyboard actions (melee, missile, move, guard, flee, cast, item use, inspect, wait) in a single event loop.
- **`combatsetup` & `combatmap`** (`0xA00443C2`, 3,692 B; `0xA00438A0`, 2,850 B): Load monster groups (`Data M`), place party/monsters onto the tactical `field[90][90]`, and render the battlefield tiles.
- **`Display`, `drawbody`, `dropitem`, `delay`** (`delay` 48 B, `drawbody` 618 B, `dropitem` 234 B — all 100% matched): Manage tactical combat overlays, multi-tile (`size 0..3`) monster sprite drawing, item removal, and `TickCount()` pacing.

#### `CODE 5` — Menus, Inventory, Encounters & Item Inspector (25 / 25 functions)
- **`items` & `iteminfo`** (`0xA00550F4`, 9,222 B; `0xA00574FA`, 936 B — 97.73%): Full character inventory window (`split`, `join`, `use` door/spell/scrollcase, `identify`, `trade`, `drop`, `wear`/`removeitem`, `ScrollRect` up/down) and item stat popup.
- **`HandleMenuChoice`** (`0xA00531A8`, 3,206 B): Dispatches Apple, File, Game (scenarios 5..19), Bestiary, Speed, Volume, Party, and Maps/Notes (`DLOG 164`, `:Current:DN`/`:Current:WN`) menu commands.
- **`thiefenc`, `encounter`, `encounter2`, `getup`, `getscroll`, `Gender`**: Implement lock/trap encounters, multi-choice encounter dialogs (`CE`/`CE2`), unconscious recovery, scroll reading, and character gender selection (13/25 functions 100% exact).

#### `CODE 7` — Initialization, Lock-Picking, Drag-Drop Shop, Character Gen & Encounter VM (25 / 25 functions)
- **`newland`** (`0xA0073908`, 8,324 B): The overland/dungeon encounter scripting VM (`53` opcodes + `-14`/`-23`), reading `doorlist[100]`, `extracode[5]` (`Data EDCD`), `:Current:CE`/`CE2`, and dispatching text, combat, teleports, dungeon 3D entry, quests, and shop/treasure triggers.
- **`moveicon`** (`0xA0071180`, 4,400 B): Implements live `CopyBits` icon drag-and-drop between `characterl`, `characterr`, and shop inventory lists (`shop_items`/`shop_counts`) with `optionKey` inspect and `shiftKey` quick-transfer.
- **`newcharacter`** (`0xA0072D1C`, 3,014 B): Embeds 1.2.2's hardcoded 9-race × 8-caste stat bonus/minimum/save tables directly on the stack (before modern external race/caste profiles).
- **`MenuInit`, `picklock`, `movecalc`, `strength`, `Name`, `movemonster`, `moveparty`**: 17/25 functions in `CODE 7` hit 100.00% exact non-CREL/JT byte parity.

#### `CODE 10` — Spell Selection, Swap, Temple, 3D Dungeon & Time/Torch (24 / 24 functions)
- **`Spellselect` & `spelllist`** (`0xA00A1406`, 2,818 B; `0xA00A0862`, 1,690 B — 98.67%): Note that in 1.2.2 the two function roles are swapped relative to the later `spellselect.c`/`spelllist.c` filenames.
- **`swap` & `temple`** (`0xA00A2342`, 2,434 B — 99.60%; `0xA00A2D8E`, 2,294 B — 96.43%): Handle party-member roster swapping (`gswap`) and temple healing/resurrection/curse-removal services.
- **`threed`, `updatewalls`, `plotwall`, `timeclick`, `tickcheck`, `updatetorch`**: Implement the first-person 3D dungeon renderer (`plotwall`, `tickcheck` 100% matched), torch light-radius decay, and game-clock progression (`tyme[18]`).
