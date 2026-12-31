# Realmz 2.4 vs Realmz 2.0.4 — Binary & Architectural Diff

Complete binary diff and reconstruction notes for **Realmz 2.4** (`build/realmz_24_stage/Realmz 2.4/Realmz 2.4/Realmz 2.4.rsrc`, 3,880,107 B) relative to **Realmz 2.0.4** (and bridging toward **Realmz 3.3**).

---

## 1. High-Level Binary Comparison

| Metric | Realmz 2.0.4 | Realmz 2.4 | Realmz 3.3 |
|---|---:|---:|---:|
| **Compiler / ABI** | THINK C 5.0.1 (`CODE 1` = 1,214 B) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B, 68020) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B, 68020) |
| **Total `CODE` segments** | 15 (`CODE 1..14, 17`) | **15 (`CODE 1..15`)** | 16 (`CODE 1..16`) |
| **`belowA5` Globals** | 179,248 B | **201,422 B** (+22,174 B) | 234,658 B (+33,236 B) |
| **`DATA 0` Initialized** | 14,200 B | **16,964 B** (+2,764 B) | 21,998 B |
| **Jump Table Entries** | 263 | **292** (+29) | 320 |
| **CREL Fixups** | 17,764 | **19,584** | — |
| **Extracted Strings** | 453 (299 unique) | **521 (364 unique)** | 618 (437 unique) |
| **Non-Code Resources** | — | **1,604 resources (3,493,217 B)** | — |
| **Land Map Record Stride** | `0x516C` (20,844 B) | **`0x516C` (20,844 B)** — no `seen[90][90]` yet | `0x7110` (28,944 B) |
| **Preferences Dialog (`DITL 167`)** | 27 items (902 B) | **31 items (1,004 B)** | 65 items (1,594 B) |
| **Version Resource (`vers 1`)** | `Version 2.0.4` | **`Version 2.4`** (`2.4 Copyright © 1994-1996 Tim Phillips.`) | `Version 3.3` |

---

## 2. Segment-by-Segment Comparison (`CODE 1..15`)

Realmz 2.4 preserves **Realmz 2.0.4's exact 11-segment game layout (`CODE 2..12`)**, while replacing `CODE 14` (370 B MacTraps) + `CODE 17` (7,286 B 3D GWorld) with:
- **`CODE 14` (26,984 B, 18 JT, 55 LINK.W)**: PlayerPRO / MADLibrary MOD/MAD1 music driver (`Decompress MAD1 failed.`, `Header: I NEED MEMORY !!! NOW !`, `Error in SndPlayDoubleBuffer`, `Error in VInstall`, `MemoryError in FreqSetUp`).
- **`CODE 15` (4,660 B, 26 JT, 18 LINK.W)**: Consolidated MacTraps glue stubs + offscreen 3D `GWorld` renderer (formerly `CODE 17`).

| Segment | 2.0.4 Size (JT) | 2.4 Size (JT) | Delta (B) | Role |
|---:|---:|---:|---:|---|
| `CODE 1` | 1,214 (10) | **1,234 (10)** | +20 | THINK C 6 / Symantec C 7 startup loader |
| `CODE 2` | 27,072 (9) | **30,554 (8)** | +3,482 | Combat actions, `attack`/`attack2`, `booty`, `buttonchoice`, `cansee` |
| `CODE 3` | 32,302 (18) | **29,996 (18)** | -2,306 | Spellcasting, map centering, checks, `shopchoice`, `combat`, `combatmap` |
| `CODE 4` | 31,150 (13) | **32,562 (11)** | +1,412 | `combatchoice`, `combatsetup`, `combatupdate`, `encounters` |
| `CODE 5` | 21,576 (19) | **27,404 (21)** | +5,828 | `fastplot`, `fileprep`, `flashmessage`, `loaddoor`, `HandleMenuChoice` |
| `CODE 6` | 23,842 (15) | **23,176 (14)** | -666 | `items`, `killbody`, `levelup`, `loadsavedgame`, `loadland`, `showmap` |
| `CODE 7` | 30,720 (24) | **32,252 (23)** | +1,532 | `moveicon`, `movemonster`, `moveparty`, `newcharacter`, `newland`, `preferences` |
| `CODE 8` | 19,158 (21) | **22,824 (23)** | +3,666 | `partyselect`, `partyloss`, `ploticon`, `pick*`, `reduce`, `resist`, `resolvespell` |
| `CODE 9` | 15,048 (26) | **15,788 (28)** | +740 | `savegame`, `saveland`, `shoploop`, `setupnewgame`, `shareware`, `warn` |
| `CODE 10` | 27,500 (24) | **30,036 (25)** | +2,536 | `showresults`, `ShowStats`, `spelleffect`, `spelllist`, `temple`, `textbox`, `threed` |
| `CODE 11` | 13,040 (20) | **13,810 (19)** | +770 | `getversion`, `MenuInit`, `updatemonstermenu`, HUD `update*`, `viewcharacter`, `wear` |
| `CODE 12` | 10,194 (19) | **10,976 (19)** | +782 | `ToolBoxInit`, `MainLoop`, `HandleEvent`, `openmain`, `sound`, `music` |
| `CODE 13` | 25,206 (29) | **25,500 (29)** | +294 | THINK C 6 / Symantec C 7 ANSI standard library (0 CRELs) |
| `CODE 14` | 370 (11) | **26,984 (18)** | +26,614 | PlayerPRO / MAD1 tracker music driver |
| `CODE 15` | — | **4,660 (26)** | +4,660 | MacTraps glue + 3D `GWorld` renderer (formerly `CODE 17`) |

---

## 3. Key Functional & Resource Changes Applied in `versions/2.4/`

1. **File Path Migration (`:Current:*` → `:Data Files:*`, `Data CD` → `:Character Files:Data CD`)**:
   - All 73 temporary/active session file paths (`CD`, `CE`, `CE2`, `CL`, `CLD`, `CS`, `CT`, `CTD3`, `DN`, `WN`, `Journal`) moved from `:Current:` to `:Data Files:`.
   - Character roster file moved from `:Data Files:Data CD` to `:Character Files:Data CD` (matching `Realmz 2.4/Character Files/Data CD`).
   - Added `OpenResFile("\p:Realmz Aux A")` and `OpenResFile("\p:Realmz Aux B")` in `ToolBoxInit.c`.
2. **Menu Bar (`MBAR 128`) & Version Information**:
   - `MBAR 128`: `(128, 129, 130, 136, 132, 146, 200, 137, 145)` — adds `MENU 146` (NPCs) and `MENU 145` (Music: `Play Music`, `Choose New Music`, `Currently Playing`).
   - `MENU 128` (Apple) adds `Print Order Form`.
   - `MENU 135` (Sound) remains 2.0.4's 8-item Sound menu (pre-3.3 split).
   - `MENU 137` (Preferences) adds `Version Information` (`Realmz - `, `Items - `, `Spells - `, `Realmz PC Editor - `), populated in `MenuInit()` with `versionstr = "\pVersion 2.4"`.
3. **Globals, Aliases & Pitfall Fixes**:
   - `versionstr` updated to `"\pVersion 2.4"` in `globals_1.c`.
   - Wired all 11 previously-unwired preference flags (`hidedesktop`, `colormenus`, `defaultspell`, `showcast`, `dropitemprotection`, `forgettreasure`, `autocash`, `autojoin`, `manualbandage`, `showbleedmessage`, `shownextroundmessage`) directly into contiguous `gPrefs204` so `WIND 132` black desktop backdrop and preference toggles work identically to the original binary.
   - Aliased `demodata -> gotword` and `maprect -> textrect` in `variables.h` for `0/0/0/0` cross-version A5 truth parity.
   - Verified `RealmzQDGlobals gQD`, `DATA 0` tables (`combat_tile_tables.h`), `MoveWindow(itemswindow, GlobalLeft, GlobalTop, FALSE)`, `SetPort(mainwin)` in `flashrange-loaddoor.c`, and 10-slot `< 28 KB` segment packing (`m68020=False`).
