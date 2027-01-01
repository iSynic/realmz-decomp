# Realmz 8.0.7 (68k Classic Mac & Native Windows/Linux SDL3)

A unified single-codebase reconstruction of **Realmz 8.0.7** (distributed with its open-source CC BY-NC-SA 4.0 game assets) that builds **both**:
1. A complete, standalone **Classic Macintosh 68k** application (THINK C 5.0.1, 20 CODE segments `< 32 KB`, `m68020=False`) with full **PlayerPRO 5 / MADLibrary 5** music playback, and
2. Complete, standalone **native Windows / Linux (and macOS-compatible) SDL3** builds (`platform/sdl/`) compiled directly from the exact same shared pure-C89 `src/` tree — with **100% byte-compatible** Classic Mac `Data I1` saves (`14,731` bytes), `PRFN #128` preferences, native HiDPI Classic Mac menu bar + `Port` scaling menu, dual-viewport `800×600 ↔ 640×480`, and full SFX + `libxmp` tracker music (including an in-memory `MADG`→`XM` converter for shipped `Outdoor Music`).

Both builds include the **640×480 ↔ 800×600 dual-viewport toggle** and all three tiers of **Realmz Castle** UI, crash/corruption, and combat/gameplay bugfixes.

---

## Highlights

### 1. Restored PlayerPRO 5 / MADLibrary 5 Music Engine
- Full 145-function **PlayerPRO 5 (`MADH` + `Plugs/`)** engine integrated across two dedicated 68k segments (`seg16_c.c` + `seg16_d.c`), with interrupt-safe `A5` world save/restore (`SetCurrentA5`/`SetA5`) in `MyDoubleBackProc`.
- **External `Plugs/` loader (`CODE #1000` + `STR# #1000`)** updated to scan both resource ID `1000` (all 8 external format plug-ins: `IT`, `MADfg`, `MED`, `MOD`, `MTM`, `OKTA`, `S3M`, `XM`) and `5000..5039` (embedded plug-ins), using the exact 5-argument C calling convention (`order, mutableCPath, aMusic, infoBuf, &plugInit`) verified against `Realmz 7.1.2`.
- Restores the full **Music** menu (`MENU 145`) via a clean, drop-in **`:Data Files:Realmz Update Gem 8`** resource file (leaving `The Family Jewels` untouched), supporting 17 tracks (`STR# 140` + scenario `Custom 1..3 Music`), 3-state per-track playlist modes (Off / Play from Start / Resume Position), live global volume control, and automatic context switching across Overland, Dungeon, Shop, Items, Temple, Camp, Treasure, and Battle.
- Default template preference resource (`PRFN #128`, 320 bytes) ships with **Music enabled by default** (`nomusic = 0`).

### 2. Dual Viewport (`640×480` ↔ `800×600`)
- Runtime `screensize` (`0` = `640×480` classic `10×10` viewport, `1` = `800×600` widescreen `15×13` viewport) and audio output rate (`22.05 kHz` vs `44.1 kHz`) auto-configured on first launch via a 2-tick (~33 ms) CPU probe (`Gestalt('proc')` + fixed-work throughput loop) and monitor-size check: slower 68020/68030/68LC040 Macs (or `< 800×580` screens) automatically default to `640×480 + 22.05 kHz`, while fast 68040s / emulators default to `800×600 + 44.1 kHz`.
- Both settings persist in `PRFN #128` (`blank3`/`blank4`) and can be overridden anytime via **Preferences → `800x600 Screen Size`** and **Preferences → `44 kHz High-Quality Music`** (prompting a clean relaunch to apply).
- Dynamically switches window sizes (`WIND 128/131` via `SizeWindow`), controls (`CNTL 1000/1001`), dialogs (`DLOG 144/1144`, `164/1164`, `169/1169`), 800×600-only panels (`quickinfo`, `updateshopwings`, combat `PICT 164` immunity panel), and `booty` grid layout (`6` vs `9` columns).

### 3. Realmz Castle Bugfixes (All 3 Tiers)
- **Tier 1 — 800×600 UI, Map Centering & Dialogs**:
  - Centered `320×320` overland/dungeon maps in `800×600`, fixed `137`/`139` `InsetRect` + icon and party-dot centering, black side-margin crop, and dual-res `DLOG 169/1169`.
  - Docked 3D dungeon compass (`MacrocosmMain.c`), restored `look` window focus in 3D dungeon combat (`combat.c`), fixed combat button-rect clobbering (`combat.c` `holdrect`) so `PICT 153` never overlaps `Enemies Left`.
  - Fixed missing `gHOffset`/`gVOffset` offsets in `spelleffect.c`, `combatinfo-combatchoice.c`, and `reduce.c`; fixed darkness mask clipping in `centerpict.c`.
  - Fixed `booty` money double-offset, sparkle artifact cleanup, and `inbooty` preservation in `quickinfo()`.
  - Fixed `castspell`/`spellselect` indicator-light coordinates and `abs(spellinfo[26]) - 1` indexing; fixed `movie.c` window sizing; accurate Attack/Defense bonus display in `showstats.c` and `updatecharinfo.c` (with `SetPort(oldport)` always restored).
- **Tier 2 — Crash & Data-Corruption Fixes**:
  - Infinite-loop guards in `nexttarget`/`centerstage`; tile (`< 90`) and body ID (`< 110`) bounds guards in `centerfield.c`; `tiledef_515` bounds guard in `buttonchoice.c`.
  - Fixed `partyselect` empty-slot hiding, bounds/crash guards, and `maxlevel == 0` no-cap handling; null-cleared disposed `mainwin`/`gWindow` in `partyloss.c`.
  - Fixed `makescroll` `long numparch` counter and reset; removed 20-level truncation cap on `Data B1`/`Data A1` and fixed dungeon-save `if (!indung)` bug in `loadsavedgame.c` and `save-direction-order.c`; guarded short legacy `PRFN #128` handles in `pref.c`.
- **Tier 3 — Combat & Gameplay Mechanics Fixes**:
  - Fixed `resist.c` (`spellinfo[27] < 6` for class-6 spells and `return 1;` enabling PC magic resistance) and `files_seg11.c` (`checksave`/`savevs` monster `immune[kind]` & `save[kind - 1]` indexing).
  - Fixed `checkforsecret.c` (`partycondition[3]`), `encounters.c` Open Lock (`knockchance`), `newcharacter.c` base to-hit/damage before aging, and `showcondition.c` equip toggle (`type == 1`).
  - Fixed melee to-hit equipped magic bonus without double-counting `item.damage` (`attack_seg02.c`), misaligned evil/reptilian checks (`attack_seg02.c`, `attack.c`), monster-vs-monster weapon immunity & vs-type checks (`attack.c`), special-attack condition double-application (`attack.c` cases `1..7`, `16`), `case 91` Drop All Equipment (`code07_b_part2.h`), and guarded weapon fumble/disarm bounds across `attack_seg02.c`, `code07_b_part2.h` (`case 122`, fixed `armor[2]` and `dropped_items_33`), and `spelllist.c`.

### 4. Split-Global Unification, Struct Layout & Playtest Fixes
- **Disabled Registration Gating**: Matches modern Realmz source — all registration/demo/scenario checks (`checkreg_515`, `checkdemo`, `NEW_515_seg14_28A6`, `registergame`, `regscen_pc_custom`, ECAP cases `84`/`98`/`99`) succeed unconditionally, pirate checks are no-ops, and startup skips the shareware nag straight to the title screen.
- **PlayerPRO 5 `MADSpec` Alignment & 68k Performance**: Resolved THINK C 5.0.1's even-array-alignment padding on `MADSpec.oPointers[256]` (odd offset `+0x0127`) via `oPointers0` + `oPointersRest[256]` + `P5_OPOINTER()`, keeping `sizeof(MADSpec) == 0x3EAC` exact; optimized `SampleInt8Stereo16`/`SampleInt16Stereo16`/`Sampler16Stereo` (`register` fast-path non-looping loops, `>> 9` bitshift declicking, 32-bit buffer zeroing) nearly halving 44.1 kHz music CPU cost (`83.7k → 44.0k` insns/tick); added a scenario-aware 64-slot LRU `cicn` cache in `centerpict.c`; and purged the unused Myriad/W-ACAM shim (`MyrRealmz.c` and all 28 `Myr*` calls replaced with direct C89 / Mac Toolbox calls).
- **Complex Encounters (`DLOG 153`)**: Restored the missing 96-byte `op[4][8]` + `val[4][8]` header in `Enc2Record` (`sizeof == 0xA0`) so encounter options (Speak, Action, Special, Spells, Scroll, Items) are no longer shifted/crossed out, and fixed all 13 `textbox(..., textrect)` calls in `encounters.c` / `encounters_seg16.c`.
- **Maps/Notes Menu**: Unified `map_e808` / `map_e812` / `map_known` → `haveitem`, fixed `setspellsmenu()` (`t = 1..20` checking `haveitem[t - 1]`), and updated ECAP `case 29` (`map_known[abs(i)] = 1; CheckItem(maps_menu, abs(i) + 4, TRUE); setspellsmenu();`) so earned maps immediately unlock and stay persisted across save/load.
- **`flashmessage()` Argument Order & Timer / Format 2 `snd ` Normalizer**: Fixed 6 calls across `code07_b_part1.h`, `checkforsecret.c`, and `resolvespell.c` that had swapped `(duration, sound_id)`, hardened `flashmessage.c`'s wait loop against skipped ticks, and added `fixup_format2_snd()` in `sound.c` to normalize legacy SoundEdit Format 2 `param2 = 20 → 14` offsets in memory before `SndPlay()`. All intentional divergences from retail 8r1 are marked with `/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***` blocks.
- **Retail `Data I1` Save/Load Compatibility (`14,731` Bytes)**: Fixed the 556-byte `Data I1` core block layout in `loadsavedgame.c` and `save-direction-order.c` (full 256-byte `scenarioname`, `quest[128]`, `map[20]`, `charnum`, `lastspell[6][2]`, and the exact 19-long coordinate/level/moneypool block + 4-byte 7.1b trailer), unified `save_extra2` onto `holdover[20]` so NPC allies persist, and reset `lastpix = -1` on load so terrain tiles always reload cleanly from a cold launch — eliminating `EL1006` and making saves 100% binary-compatible with retail Classic Mac Realmz 8r1.
- **94 Split-Global Aliases Unified**: Audited the entire codebase against original Realmz sources (`src/variables.h` + all 58 TUs) across combat undo/turn state (`canundo`, `undox204`/`undoy204`, `poss`, `poisoned`, `regenerate`, `didattack`/`monstercastblock`, `combatround`, `dropped_items_33`/`numdropped_33`, `up`, `killmon`, `battle.battlemacro`, `deltax`/`deltay`), spell/AoE/save mechanics (`inspell`, `spellmask` → `spellarea33`, `spellinfo[4/7/8/10/19/23/29]`, `powerlevel`, `spellrange`/`oldspellx`/`oldspelly`, `quickcast_flag`), item/thief records (`item.vssmall`/`xcharge`/`drop`, `tempselection`, `thief.tumblers`/`modifer`), overland/dungeon/3D/temple/note-keeper state (`viewtype`/`use3d`, `multiview`, `updatedir`, `floorx`/`floory`, `head`, `temple_id`, `howhard`, `flag_07cc` random encounters, `innotes`, `inboat`, `incamp`, `horseicon`, `getmovecost_515`, `threed.c` 3D `gWindow`/`gBackPix` render order, `spellanim.c` LOS opacity), sound/UI (`reducesound`, `numchannel`, `width`/`depth`, `flag_3c71`, `nofade`, `autoone` rect), party reorder (`orderlist` → `track`), and save/load parity (30-byte extra block, `quickspells`, `autocombat`, `heldover`).

---

## Native Windows / Linux (SDL3) Build & Usage

The native port under `platform/sdl/` compiles the exact same shared pure-C89 `src/` tree using a self-contained C++20 Classic Mac Toolbox layer (`QuickDraw`, `Window/Dialog/Control/TextEdit`, `Menu`, `Resource Fork`, `Sound`, `VFS`) and fetches its only three lightweight dependencies (`SDL3`, `libxmp`, `stb_truetype.h`) automatically via CMake `FetchContent`.

### Building (Windows — Visual Studio 2022 + CMake + Ninja)
```cmd
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
cmake -S platform/sdl -B build/sdl -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/sdl
```

### Building (Linux — GCC/Clang + CMake + Ninja)
```bash
cmake -S platform/sdl -B build/sdl -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/sdl
```

### Running
The build automatically copies all **Realmz 8.0.7** assets (`Data Files/`, `Realmz Music/`, all 40 bundled `Scenarios/` — 13 official + 27 community — and `Character Files/`) alongside `Realmz` / `Realmz.exe` in `build/sdl/bin/`, so it runs completely standalone out of the box!

All saves, preferences (`PRFN #128`), and `Port` display settings are automatically written to a separate writable user directory (`--user-dir`, defaulting to `SDL_GetPrefPath("Fantasoft", "Realmz")`), leaving the bundled game folder untouched.

```powershell
# Default 800x600 widescreen viewport (just double-click Realmz.exe on Windows!)
./build/sdl/bin/Realmz

# Classic 640x480 viewport
./build/sdl/bin/Realmz --640
```

- **Controls**: `Ctrl+<key>` maps to Classic Mac `Cmd+<key>` (e.g., `Ctrl+L` Load, `Ctrl+S` Save, `Ctrl+F` Fast Save, `Ctrl+N` Note Keeper, `Ctrl+B` Begin Adventure). Press `F11` or `Alt+Enter` to toggle fullscreen.
- **CLI Options**: `--data-dir <path>` (optional override), `--user-dir <path>`, `--app-res <path>`, `--640`, `--800`, `--headless`.
- **Save Compatibility**: Saves written by `Realmz` on Windows/Linux are big-endian `14,731`-byte Classic Mac `Data I1` files and load directly in Classic Mac OS / Basilisk II / Systemless (and vice versa).

---

## Installation (Classic Mac OS / Basilisk II / SheepShaver / Mini vMac / Systemless)

The 68k release archives (`Realmz-8.0.7-68k-Music.sit` and `Realmz-8.0.7-68k-Music-MacBinary.zip`) are **complete, ready-to-play Realmz 8.0.7 distributions** containing `Realmz 8.0.7`, `Data Files/` (including `The Family Jewels` and `Realmz Update Gem 8`), `Realmz Music/`, `Plugs/` (the 8 PlayerPRO 5 format plug-ins), `Character Files/`, and all 40 bundled `Scenarios/` (13 official + 27 community):

1. Expand the archive onto your Macintosh volume.
2. Open the **`Realmz 8.0.7`** folder and double-click **`Realmz 8.0.7`**!
3. Music starts enabled by default (`800×600` on monitors `≥ 800×580` / fast 68040s, automatic `640×480` fallback on slower Macs or smaller screens). To switch resolutions manually, toggle **Preferences → `800x600 Screen Size`** and relaunch.

---

## Building & Verifying from Source

### Directory Layout
- `src/` — Pure C89 game sources (`58` translation units + headers), shared by both 68k and SDL3 builds
- `platform/sdl/` — Native cross-platform SDL3 Classic Mac Toolbox layer, big-endian `RecordIO`, `libxmp` + `MADG`→`MOD` music backend, and `CMakeLists.txt`
- `libs/playerpro5/` — Reconstructed PlayerPRO 5 / MADLibrary 5 C89 library (`include/`, `src/`) for 68k Mac
- `project/` — Segment wrapper `.c` files (`seg01..seg16_d`) and `segments.json`
- `resources/` — Non-code Classic Mac app resource fork (`Realmz_807_68k_resources.rsrc`) and `Realmz_Update_Gem_8.rsrc`
- `tools/` — Host C89 checker, headless THINK C 5.0.1 builder, Systemless boot & dual-res verification harness
- `build/` — Compiled outputs (`Realmz_8.0.7_68k_Music.rsrc`, `Realmz Update Gem 8.rsrc`, `sdl/bin/Realmz[.exe]`)

### Commands
```powershell
# 1. Host C89 syntax & duplicate-symbol check (MSVC / GCC / Clang)
python tools/check_c89_host.py 807

# 2. Headless 68k build in THINK C 5.0.1 (18 CODE segments, m68020=False)
python tools/build_unified_app.py 807_final --out build/Realmz_8.0.7_68k_Music.rsrc

# 3. Automated dual-resolution (800x600 & 640x480) + PlayerPRO 5 verification in Systemless
python tools/verify_807_68k.py --mode all
```

---

## License

Realmz, copyright © 1994 by Tim Phillips. Realmz and its associated software, in both source code and binary formats, its game assets, and its documentation are distributed under the terms of the **Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International (CC BY-NC-SA 4.0)** license. See [LICENSE](LICENSE).
