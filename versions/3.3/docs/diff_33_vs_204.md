# Realmz 3.3 Architecture & Version Diff (`1.2.2 → 2.0.4 → 3.3 → 8.x (Classic) → realmz-main`)

Complete binary architecture guide for **Realmz 3.3** (Classic 68k Macintosh, compiled with THINK C 6 / Symantec C 7) and structural/gameplay comparison across the Realmz lineage: **1.2.2 → 2.0.4 → 3.3 → 8.x (Classic) → `realmz-main`**.

---

## 1. High-Level Evolution (`1.2.2 → 2.0.4 → 3.3 → 8.x (Classic) → realmz-main`)

| Aspect | Realmz 1.2.2 (1994) | Realmz 2.0.4 | Realmz 3.3 | 8.x (Classic) / `realmz-main` |
|---|---|---|---|---|
| **Compiler / ABI** | THINK C 5.0.1 (`CODE 1` = 1,214 B) | THINK C 5.0.1 (`CODE 1` = 1,214 B) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | CodeWarrior PPC / Carbon / Modern C++ (`realmz-main`) |
| **`CODE` Resources** | 14 total (11 game + `CODE 0, 1, 13, 16`) | 16 total (12 game + `CODE 0, 1, 13, 14`) | **17 total** (14 game + `CODE 0, 1, 13`) | PEF/CFM / Mach-O flat executable |
| **Game Code Size** | 208,256 B (227 funcs) | 258,888 B (241 funcs) | **334,912 B (377 funcs)** | Expanded scenario engine + SDL/OpenGL port |
| **`belowA5` Globals** | 72,292 B | 179,248 B | **234,658 B** (+55,410 B over 2.0.4) | Heap-allocated engine state |
| **ANSI Runtime** | `CODE 16` (25,206 B) | `CODE 13` (25,206 B) | **`CODE 13` (26,872 B, 0 CRELs)** | MSL / libc |
| **MacTraps Glue** | `CODE 13` (370 B) | `CODE 14` (370 B) | Folded into **`CODE 15`** (24 glue stubs, `0x3B90..0x40AC`) | Native Toolbox / Carbon |
| **Music Engine** | Sound Manager SFX only | Sound Manager SFX only | **PlayerPRO / MADLibrary MOD engine (`CODE 16`)** + `selectmusic`/`music` (`CODE 12`) | QuickTime / SDL_mixer |
| **3D Dungeon Engine** | Direct-screen `threed` (`CODE 10`) | Offscreen `GWorld` (`CODE 17`, 5 funcs) | Expanded **`CODE 14`** (19 funcs: `GWorldInit`, `Render`, `SetViewVariables`, `HideMenuBar`/`ShowMenuBar`, `preferences`, `orderform`) | Full-color / modern renderer |
| **Map & Fog-of-War** | 20,844 B (`0x516C`) land/dungeon | 20,844 B (`0x516C`) land/dungeon | **28,944 B (`0x7110`) land** (+`90×90` `seen` fog-of-war map, `0x1FA4` B); dungeon stays `0x516C` | Full fog-of-war & automap |
| **Spell Fields** | 20 active fields (file-backed `Data AD`) | 20 active fields (file-backed `Data AD`) | **60 active fields** with in-memory `7×7` shape masks (`spellmask`) | Expanded AoE engine |
| **Scenario Opcodes (`newland`)** | ~55 opcodes (6.9 KB) | ~75 opcodes (10.7 KB) | **127+ opcodes (`16,680 B`)** + 5th param & modes `-1/2/3` | Full 8.x scripting engine |

---

## 2. Realmz 3.3 17-Resource `CODE` Segment Map

Realmz 3.3 ships **17 `CODE` resources** (`CODE 0` jump table + `CODE 1..16`), totaling **334,912 bytes** of game code across **14 game segments** (377 functions) plus **28,106 bytes** of runtime startup & ANSI library code:

| Resource | Base VAddr | Size (B) | Funcs | Role & Key Contents |
|---|---:|---:|---:|---|
| **`CODE 0`** | — | JT | — | Multi-segment jump table & A5-world descriptor (`belowA5 = 234,658 B`) |
| **`CODE 1`** | `0xA0010000` | 1,234 | Runtime | THINK C 6 / Symantec C 7 `__Startup__` loader (20 B larger than 5.0.1's 1,214 B) |
| **`CODE 2`** | `0xA0020000` | 30,478 | 10 | Combat actions & anti-piracy: `actionpicker`, `attack`, `attack2`, `bodyfield`, `bodyground`, `updatebootymoney`, `booty`, `checkpirate`, `checkpiratename`, `registergame` |
| **`CODE 3`** | `0xA0030000` | 24,868 | 19 | Spellcasting, map centering, checks, & shop UI: `castspell`, `showspelllist`, `drawquickslot`, `center*`, `nexttarget`, `change`, `check*`, `shopchoice`, `chooseclass`, `collide`, `combaterror` |
| **`CODE 4`** | `0xA0040000` | 30,492 | 9 | Core combat loop & UI: `combat` (10.1 KB), `combatinfo`, `checkdelay`, `combatchoice` (18.3 KB), `compactitems`, `delay`, `Display`, `drawbody`, `dropitem` |
| **`CODE 5`** | `0xA0050000` | 29,384 | 23 | Combat map/updates, file dialogs, input, menus: `combatmap`, `combatupdate*`, `fastplot`, `fileprep`, `flash*`, `loaddoor*`/`savedoor2`, `getchoice`, `getscroll`, `getup`, `HandleMenuChoice`, `iconselect` |
| **`CODE 6`** | `0xA0060000` | 24,384 | 15 | Inventory, death, leveling, save loading, automap: `items`, `killbody`, `levelup`, `loadsavedgame`, `loadlog`/`savelog`, `loaditem`/`loadland`/`loadpixmap`/`loadspell*`, `makescroll`, `fastplotmap`, `showmap`, `setspellsmenu` |
| **`CODE 7`** | `0xA0070000` | 24,286 | 7 | Movement, styled-text viewer, & scenario script engine: `modify`, `cancast`, `itemcost`, `moveicon` (5.7 KB), `moveparty`, `scrolltext` (new 3.3), `newland` (16.7 KB) |
| **`CODE 8`** | `0xA0080000` | 27,252 | 25 | Monster AI movement, character creation, party/item pickers, spell resolution: `movemonster`, `Name`, `newcharacter`, `partyselect`, `partyloss`, `plot*`, `pick*`, `yesno`, `choice2`, `reduce`, `removeitem`, `resist`, `resolvespell` |
| **`CODE 9`** | `0xA0090000` | 16,624 | 28 | Save/load, shop loop, scenario init, registration, popups, item inspector: `savegame`, `saveland`, `order`, `shoploop`, `initscenario`, `checkdemo`, `shareware`, `checkscenarios`, `showpartyinfo`, `showmoninfo`, `openshop`, `iteminfo`, `drawspellfields`, `warn` |
| **`CODE 10`** | `0xA00A0000` | 30,266 | 25 | Combat results, stats, spell selection, swap, temple, 3D walls: `showresults`, `ShowStats`, `spelleffect`, `spelllist`, `Spellselect`, `swap`, `temple`, `textbox`, `timeclick`, `threed`, `updatewalls`, `missileset` |
| **`CODE 11`** | `0xA00B0000` | 22,728 | 53 | Consolidated utilities & HUD updaters (merged from 2.0.4 `CODE 7`, `11`, `12`): `getversion`, `MenuInit`, `updatemonstermenu`, `movecalc`, `scrollitems`, `scratch`/`scratch2`, `savechar`, `quitgame`, `openscenario`, `update*`, `viewcharacter`, `wear` |
| **`CODE 12`** | `0xA00C0000` | 11,548 | 18 | Application startup, main event loop, sound & music controllers: `ToolBoxInit`, `realmz_main`, `MainLoop`, `HandleEvent`, `openmain`, `updatemain`, `allocbuffers`, `initbuffers`, `sound`, `selectmusic`, `music`, `showitemstats` |
| **`CODE 13`** | `0xA00D0000` | 26,872 | Runtime | THINK C 6 / Symantec C 7 ANSI standard library (0 CRELs) |
| **`CODE 14`** | `0xA00E0000` | 18,548 | 19 | Offscreen 3D `GWorld` renderer (formerly `CODE 17`) + beast/monster builder + preferences & order form: `beast`, `buildmonster`, `GWorldInit`, `HideMenuBar`, `ShowMenuBar`, `updatecompass`, `UpdateWindow`, `Render`, `SetViewVariables`, `orderform`, `getpref`/`savepref`/`openpref`/`createpref`, `checkserial`, `preferences` |
| **`CODE 15`** | `0xA00F0000` | 16,906 | 35 | Combat/NPC helpers + MacTraps glue: `bodycount`, `updatenpcmenu`, `monsterupdate`, `buttonchoice`, `checkcomputer`, `cansee`/`cansee2`, `combatsetup`, `destroymonster`, `emptyque`, `lookupicon` + 24 MacTraps/Toolbox glue stubs (`0x3B90..0x40AC`) |
| **`CODE 16`** | `0xA0100000` | 27,148 | 91 | Encounters, gamma fade/splash, & **PlayerPRO / MADLibrary** tracker music engine: `thiefenc`, `encounter`, `encounter2`, `fade_gamma`, `show_splash`, `delay` + 85 PlayerPRO/MADLibrary MOD/S3M/MADK mixing & playback functions |

---

## 3. Major Additions (`Added in 3.3`)

1. **PlayerPRO / MADLibrary MOD Music Engine (`CODE 16`, `CODE 12`)**:
   - Realmz 3.3 embeds the full **PlayerPRO / MADLibrary** tracker playback engine in `CODE 16` (`MADLoadMusicRsrc`, `MADLoadMusicPtr`, `LoadMODFile`, `MADIdentity`, `CreateSndChannel`, `GetSoundHeaderLen`, `GetMADCommand`, 8-bit/16-bit mono & stereo `SampleInt8`/`SampleInt16`/`SampleStereo8`/`SampleStereo16` mixers, and Sound Manager channel callbacks).
   - `CODE 12` adds `selectmusic` and `music` to drive background music per scenario/location alongside existing Sound Manager SFX (`sound`).
2. **Styled-Text Scroll Viewer (`CODE 7` `scrolltext` @ `0x1B24`, 658 B)**:
   - New offscreen `GWorld` styled-`TEXT` viewer with smooth scrolling, used for scenario introductions, lore scrolls, and extended encounter prose.
3. **20+ New Scenario Script Opcodes in `newland` (`CODE 7` @ `0x1DB6`, 16,680 B)**:
   - Expanded by +5,972 B over 2.0.4 (`10,708 B → 16,680 B`), adding a 5th parameter, execution modes `-1 / 2 / 3`, and new opcodes `55–56`, `81–91`, `100`, `103–104`, `106–107`, and `121–127` (supporting richer quests, timed triggers, NPC recruitment, styled text, and music control).
4. **Land Fog-of-War (`seen[90][90]`, `0x1FA4` B)**:
   - `initscenario`, `savegame`, `saveland` (`CODE 9`), and `loadland` (`CODE 6`) now persist a `90×90`-byte visibility array alongside each land map level, increasing the `:Current:CL` / `Data A1` record stride from `0x516C` (20,844 B) to `0x7110` (28,944 B).
5. **Menu Bar Hiding, Preferences, & Order Form (`CODE 14`)**:
   - Adds `HideMenuBar` / `ShowMenuBar` for fullscreen presentation, `orderform` (2.7 KB interactive registration order-form generator), `preferences` (2.9 KB) backed by `getpref` / `savepref` / `openpref` / `createpref`, and `checkserial`.
6. **NPC Menu, Monster Destruction, & System Diagnostics (`CODE 15`)**:
   - Adds `bodycount`, `updatenpcmenu`, `destroymonster`, `checkcomputer` (hardware/QuickDraw/System capability check), `emptyque`, and `lookupicon`.
7. **Overhauled Anti-Piracy & Registration Pipeline (`CODE 2`, `CODE 9`, `CODE 14`)**:
   - `CODE 2` adds `checkpirate`, `checkpiratename`, and `registergame`.
   - `CODE 9` adds `checkscenarios` (enables/disables scenario items `5..19` in `gGame` based on installed files) and rewrites `checkdemo` / `shareware` to validate in-memory `regnum` bit 8, call `CODE 14` preference/serial helpers, and rename `:Data Files:CU → :Data Files:CL` on successful registration.

---

## 4. Key Structural Changes (`Changed in 3.3`)

- **Expanded `belowA5` Globals (`179,248 B → 234,658 B`)**: Accommodates the `90×90` `seen` fog-of-war buffer, 60 `SpellField` entries (up from 20) plus preloaded `7×7` `spellmask` tables, cached per-character UI rect tables (`charrects[6][10]`), PlayerPRO/MADLibrary driver state, and extended scenario/save state written into `Data I1`.
- **Segment Rebalancing**:
  - `CODE 17` (2.0.4 3D `GWorld` renderer) was merged into `CODE 14` alongside `beast`, `buildmonster`, `preferences`, and `orderform`.
  - `CODE 11` absorbed 20+ utility routines from 2.0.4 `CODE 7` and `CODE 12` (`movecalc`, `scrollitems`, `savechar`, `scratch`/`scratch2`, `openscenario`, `quitgame`, etc.), growing from 26 to 53 functions.
  - `iteminfo` moved from `CODE 6` to `CODE 9` and gained `BackPixPat` textured dialog backgrounds, spell-charge name lookup (`loadspell`), and special-ability bonus formatting.
  - `thiefenc`, `encounter`, and `encounter2` moved from `CODE 4` to `CODE 16` (ahead of PlayerPRO/MADLibrary).
  - `combat` moved from `CODE 3` to `CODE 4`; `combatmap` and `combatupdate*` moved to `CODE 5`; `movemonster`, `Name`, and `newcharacter` moved from `CODE 7` to `CODE 8`.
- **Textured Dialog Backgrounds (`BackPixPat`)**: Modal dialogs across `CODE 9` (`warn`, `showspecial`, `iteminfo`, `shareware`, `openshop`) and other segments now apply a `PixPatHandle` background pattern followed by `EraseRect(&thePort->portRect)` before `DrawDialog`.
- **Free Disk Space Guard**: `savegame` and `initscenario` check available volume space (`< 512,000 B` / `0x7D000`) before writing `:Current:` / `:Save:` files, and `savegame` caps dungeon level copies at 10 levels while removing the separate `Journal` file copy.
- **Compiler Upgrade (THINK C 5.0.1 → THINK C 6 / Symantec C 7)**: Evidenced by `CODE 1` (`1,214 B → 1,234 B`), `CODE 13` ANSI (`25,206 B → 26,872 B`), inline MacTraps glue in `CODE 15`, and 68020 / near-A5 code generation in `CODE 16`.
