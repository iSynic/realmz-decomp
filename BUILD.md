# Building Realmz (`realmz-decomp`)

This guide explains how to syntax-check, build, boot-test, and byte-verify **Realmz 1.2.2**, **Realmz 2.0.4**, and **Realmz 3.3** from [`https://github.com/iSynic/realmz-decomp`](https://github.com/iSynic/realmz-decomp), as well as how to reuse the standalone 68k **PlayerPRO 4 / MADLibrary** tracker music engine under `libs/playerpro4/`.

---

## Table of Contents

1. [Fast Host C89 Syntax & Symbol Pre-Check (< 1 Second)](#1-fast-host-c89-syntax--symbol-pre-check--1-second)
2. [Headless Unified Classic Mac Build (THINK C 5.0.1 + Systemless)](#2-headless-unified-classic-mac-build-think-c-501--systemless)
3. [Boot-Testing a Rebuilt Application (`boot_realmz.py`)](#3-boot-testing-a-rebuilt-application-boot_realmzpy)
4. [Manual Builds in Classic Mac IDEs & Cross-Compilers](#4-manual-builds-in-classic-mac-ides--cross-compilers)
   - [THINK C 5.0.1 / 6 / 7](#think-c-501--6--7)
   - [Metrowerks CodeWarrior Pro (Mac OS 9 / 68k)](#metrowerks-codewarrior-pro-mac-os-9--68k)
   - [Retro68 (GCC 68k)](#retro68-gcc-68k)
5. [Full 52-Test Byte-Matching Regression Suite](#5-full-52-test-byte-matching-regression-suite)
6. [Standalone 68k PlayerPRO 4 / MADLibrary (`libs/playerpro4/`)](#6-standalone-68k-playerpro-4--madlibrary-libsplayerpro4)

---

## 1. Fast Host C89 Syntax & Symbol Pre-Check (< 1 Second)

Before launching a Classic Mac 68k compiler, you can validate C89 syntax, types, duplicate globals, and cross-translation-unit symbol resolution natively on **Windows, macOS, or Linux** in under a second per version—with **no THINK C installation or emulator required**:

```bash
# Check all three versions (1.2.2, 2.0.4, 3.3)
python tools/check_c89_host.py --all

# Or check a single version
python tools/check_c89_host.py 1.2.2
python tools/check_c89_host.py 2.0.4
python tools/check_c89_host.py 3.3
```

### How It Works
- **Auto-detected host compiler**: Searches `PATH` (and standard Windows install directories) for `clang`, `gcc`, MSVC `cl.exe` (preferring `Hostx64\x86` for 32-bit pointers matching Classic Mac 68k), `tcc`, or `zig`.
- **Line-number-preserving Classic Mac preprocessing**: Rewrites THINK C Pascal string literals (`"\p..."`) and inline 68k `asm { ... }` blocks into valid host C89 while preserving exact line numbers, compiling against lightweight Classic Mac Toolbox stubs in `tools/mac_stubs/`.
- **Cross-TU symbol check**: Compiles every unified translation unit (`globals_1..3.c`, `mactraps_glue.c` where present, and `versions/<ver>/project/seg*.c`) in parallel and inspects the resulting object files for duplicate definitions or unresolved non-Toolbox symbols.

### Useful Flags
- `--show-toolbox`: Also print all resolved Classic Mac Toolbox external symbols.
- `--raw`: Show un-deduplicated compiler diagnostic lines across translation units.

---

## 2. Headless Unified Classic Mac Build (THINK C 5.0.1 + Systemless)

To compile and link a complete, bootable Classic 68020 Macintosh **Realmz** application resource fork (`.rsrc`) headlessly without a GUI VM or Macintosh ROM, use `tools/build_unified_app.py`.

### Prerequisites
1. **Python 3.10+**
2. **THINK C 5.0.1** placed under `Ref/THINKC/` (excluded from git via `.gitignore`):
   - `Ref/THINKC/Think C/THINK C 5.0.rsrc`
   - `Ref/THINKC/Think C/C Libraries/ANSI.rsrc`
   - `Ref/THINKC/Think C/C Libraries/headers/` & `Mac #includes/`
   - `Ref/THINKC/Think C/THINK Demos/OOP Demos/LearnOOP Folder/` (used as a clean APPL project template; `Ref/` is never modified)
3. **[Systemless](https://github.com/benletchford/systemless) CLI oracle** (`centurions-oracle.exe` / `centurions-oracle`), pointed to via the `SYSTEMLESS_ORACLE` environment variable (default on Windows: `D:\systemless-oracle\target\fast\centurions-oracle.exe`).

### Building
```bash
# Build Realmz 1.2.2 -> build/Realmz_1.2.2_rebuilt.rsrc
python tools/build_unified_app.py 1.2.2

# Build Realmz 2.0.4 or 3.3 (or specify a custom output path)
python tools/build_unified_app.py 2.0.4 --out build/Realmz_2.0.4_rebuilt.rsrc
python tools/build_unified_app.py 3.3   --out build/Realmz_3.3_rebuilt.rsrc
```

### What `build_unified_app.py` Does
1. **Packs all sources into 10 game CODE segments (< 28 KB each)**: Combines `versions/<ver>/src/{variables.h, prototypes.h, globals_1..3.c}` (plus `mactraps_glue.c` on 1.2.2 / 2.0.4) and `versions/<ver>/project/seg*.c` into 10 clean C translation units, pre-inlining C standard headers to stay within THINK C's internal project dependency table limits.
2. **Compiles & links headlessly in THINK C 5.0.1**: Patches a temporary copy of THINK C 5.0.1's `SIZE` resource to 8 MB, creates an 11-segment project (10 game `CODE` segments + `ANSI`), compiles all segments, and links a standalone 68020 `APPL` binary inside Systemless.
3. **Merges Classic Mac UI/art/audio resources**: Takes the newly linked `CODE`, `CREL`, `DATA`, `DREL`, `ZERO`, and `STRS` resources and merges them with the version's build-ready non-code resource fork:
   - `versions/1.2.2/resources/Realmz_1.2.2_resources.rsrc` (1,321 resources)
   - `versions/2.0.4/resources/Realmz_2.0.4_resources.rsrc` (1,552 resources)
   - `versions/3.3/resources/Realmz_3.3_resources.rsrc` (1,750 resources, including `'BGGB' 128` for PlayerPRO)

   All non-code resource forks under `versions/*/resources/` are distributed under **CC BY-NC-SA 4.0** (matching Fantasoft's Realmz license) and have all original `CODE`/`CREL`/`DATA`/`DREL` resources stripped (documented in each version's `manifest.json`).

---

## 3. Boot-Testing a Rebuilt Application (`boot_realmz.py`)

Once you have a built `.rsrc` file, you can boot-test it headlessly inside Systemless and capture a PNG screenshot:

```bash
python tools/boot_realmz.py build/Realmz_1.2.2_rebuilt.rsrc \
  --data-dir "Ref/Realmz 1.2.2" \
  --ticks 240 \
  --screenshot build/_boot_test/boot_122.png
```

### Options
| Flag | Default | Description |
|---|---|---|
| `app_rsrc` | *(required)* | Path to the built Realmz `.rsrc` (raw resource fork or AppleDouble) |
| `--data-dir` | `Ref/Realmz 1.2.2` | Directory containing runtime data (`Data Files/`, `Scenarios/`, etc.) |
| `--work-dir` | `build/_boot_test` | Temporary staging directory for the virtual HFS/AppleDouble `.zip` |
| `--ticks` | `240` | Number of 60 Hz Classic Mac ticks to simulate |
| `--screenshot` | `<work-dir>/boot.png` | Output PNG screenshot path |
| `--oracle` | `$SYSTEMLESS_ORACLE` | Path to the Systemless oracle executable |
| `--app-name` | `Realmz 1.2.2` | Application filename inside the virtual volume |

`boot_realmz.py` wraps the `.rsrc` in an AppleDouble header (`APPL` / `Rlmz`), packages it alongside the game's runtime data files into a temporary `.zip`, launches it headlessly in Systemless, and never modifies anything under `Ref/`.

To run the rebuilt `.rsrc` in a full Classic Mac emulator (**Basilisk II**, **SheepShaver**, or **Mini vMac II**) or on real 68020+ hardware, attach the `.rsrc` as the resource fork of a file with Mac Finder type `APPL` and creator `Rlmz` inside your Realmz game folder.

---

## 4. Manual Builds in Classic Mac IDEs & Cross-Compilers

Every version (`1.2.2`, `2.0.4`, `3.3`) ships a clean, self-contained unified project layout:

| Path | Purpose |
|---|---|
| `versions/<ver>/src/variables.h` | Defines `REALMZ_UNIFIED_BUILD 1`, shared structs, Mac Toolbox headers, and `extern` declarations for all globals |
| `versions/<ver>/src/prototypes.h` | Cross-segment C89 function prototypes |
| `versions/<ver>/src/realmz_globals.h` | Core game record types and constants included by `variables.h` |
| `versions/<ver>/src/globals_1.c`, `globals_2.c`, `globals_3.c` | Unified global variable definitions, split into 3 files to stay under THINK C's 32 KB editor/TU limit |
| `versions/<ver>/src/mactraps_glue.c` | *(1.2.2 & 2.0.4 only)* Pure-C / inline-trap implementations of the 9 `MacTraps` glue routines (`CtoPstr`, `PtoCstr`, `GetIndString`, `NumToString`, `StringToNum`, `GetFInfo`, `SetFInfo`, `SetSoundVol`, `HandToHand`). Link `MacTraps` instead if you prefer. *(In 3.3, `CODE 15` already embeds these routines.)* |
| `versions/<ver>/project/seg*.c` & `segments.json` | Thin segment wrapper translation units that `#include` the modular 8.x-named `versions/<ver>/src/*.c` files in their original `CODE` segment groupings |
| `versions/<ver>/resources/Realmz_<ver>_resources.rsrc` | All Classic Mac UI, PICT, DLOG, DITL, MENU, STR#, `snd `, and table resources |

### Important Classic 68k Constraints
- **32 KB per-segment & per-file limits**: Classic 68k PC-relative branches and jump tables cap each `CODE` segment at 32 KB (all `seg*.c` wrappers keep each segment under ~28 KB). THINK C also enforces a 32 KB text-editor/file limit, which is why globals are split across `globals_1..3.c` and large segments across `segXX_a.c`, `segXX_b.c`, etc.
- **`REALMZ_UNIFIED_BUILD`**: `variables.h` defines `#define REALMZ_UNIFIED_BUILD 1`. Individual `src/*.c` files check this macro so the same sources work both in a unified multi-segment application build and in the isolated per-segment byte-matching harnesses under `versions/<ver>/harness/`.
- **Large `belowA5` globals (Far DATA)**: Global data exceeds 32 KB in all three versions (`72,292 B` in 1.2.2, `179,248 B` in 2.0.4, `234,658 B` in 3.3), so **Far DATA / 32-bit A5 addressing** must be enabled.

### THINK C 5.0.1 / 6 / 7
1. Create a new Application (`APPL`, creator `Rlmz`) project and add `versions/<ver>/src/` to the project folder / search path.
2. Add `globals_1.c`, `globals_2.c`, `globals_3.c`, `mactraps_glue.c` (1.2.2 / 2.0.4), and all `versions/<ver>/project/seg*.c` files to the project.
3. Partition the files into separate **segments** following `versions/<ver>/project/segments.json` (keeping every segment below 32 KB of generated code).
4. Add `ANSI` (and `MacTraps` if you omit `mactraps_glue.c`) in its own segment.
5. Configure **Project Options → Code Generation**:
   - **Generate 68020 instructions**: **ON**
   - **Generate 68881 instructions**: **OFF** (uses SANE `_FP68K`)
   - **Far DATA**: **ON**
   - **Far CODE**: **OFF**
   - **Honor `register` first**: **ON**
6. Attach `versions/<ver>/resources/Realmz_<ver>_resources.rsrc` as the project's `<ProjectName>.π.rsrc` resource file (or merge it into the built application with ResEdit).
7. **Bring Up To Date** (`Cmd+U`) and **Build Application…** (`Cmd+B`).

### Metrowerks CodeWarrior Pro (Mac OS 9 / 68k)
1. Create a **Mac OS 68K Application** target (`APPL`, creator `Rlmz`).
2. Add `versions/<ver>/src` and `versions/<ver>/project` to **Target Settings → Access Paths** (User Paths).
3. Add `globals_1.c`, `globals_2.c`, `globals_3.c`, `mactraps_glue.c` (optional if linking `MacOS.lib`), and `versions/<ver>/project/seg*.c` to the project, grouping them into 68k segments (< 32 KB each) matching `segments.json`.
4. Add `versions/<ver>/resources/Realmz_<ver>_resources.rsrc` directly to the project so the linker copies all resources into the output application.
5. In **68K Processor** settings:
   - Enable **68020 Codegen**.
   - Set **Code Model**: Small/Smart; **Data Model**: **Far (32-bit A5 globals)** to accommodate the 72–234 KB globals block.
   - Set **2-Byte Ints** (`short` = `int` = 16-bit, matching THINK C).
   - Enable **Map newlines to CR** / Classic Mac Pascal string literals (`\p`).
6. Link against `MacOS.lib` and `ANSI (2i) C.68K.Lib` (2-byte int ANSI library).

### Retro68 (GCC 68k)
1. Pass `-Iversions/<ver>/src -DREALMZ_UNIFIED_BUILD=1` to `m68k-apple-macos-gcc`.
2. Compile `globals_1.c`, `globals_2.c`, `globals_3.c`, and `versions/<ver>/project/seg*.c` (note: Retro68 uses 32-bit `int` by default unless `-mshort` is used, and Universal Interfaces headers use standard traps rather than THINK C's inline `asm { ... }` / `= { 0x.... }` syntax—check `prototypes.h` and `fade.c` / `sound_hw.c` for any THINK C-specific inline traps).
3. Merge `versions/<ver>/resources/Realmz_<ver>_resources.rsrc` into the output application bundle using Retro68's `Rez` / resource-merging step.

> **Tip:** If you only want the 68k music engine for a Retro68 project, [`libs/playerpro4/`](libs/playerpro4/README.md) already includes full Retro68 / Universal Interfaces `#ifdef` compatibility out of the box!

---

## 5. Full 52-Test Byte-Matching Regression Suite

The repository includes a **52-test** automated regression suite covering all **845 / 845** decompiled functions across Realmz **1.2.2**, **2.0.4**, and **3.3**:

| Test Module | Version | Tests | Coverage |
|---|---:|---:|---|
| `tools/test_pipeline.py` | 1.2.2 | 22 | All 11 game `CODE` segments + `CODE 1` (`__Startup__`), C89 & 32 KB checks |
| `tools/test_v204.py` | 2.0.4 | 14 | All 12 game `CODE` segments + `CODE 1` (`__Startup__`), C89 & 32 KB checks |
| `tools/test_v33.py` | 3.3 | 16 | All 14 game `CODE` segments + C89 & 32 KB checks |
| **Total** | **3 versions** | **52** | **845 / 845 functions** |

### Running the Full Suite
Place your reference Realmz binaries, THINK C 5.0.1 (`Ref/THINKC/`), and Systemless oracle in their configured paths, unpack the reference segments, and run:

```bash
python tools/thinkc_unpack.py
python -m unittest discover -s tools -p "test_*.py" -v
```

### Compiling & Diffing a Single Segment
You can also compile and byte-diff any individual segment harness (for example, Realmz 3.3 `CODE 9`):

```bash
python tools/match_segment.py --extracted-dir extracted_33 --seg 9 \
  --src versions/3.3/harness/code09_segment.c \
  --src2 versions/3.3/harness/code09_part2.c \
  --stubs versions/3.3/harness/code09_stubs.c \
  --spec versions/3.3/harness/code09_spec.json \
  --out build/v33/code09_out.rsrc
```

---

## 6. Standalone 68k PlayerPRO 4 / MADLibrary (`libs/playerpro4/`)

While later PowerPC / macOS versions of **PlayerPRO / MADLibrary** (5.x / 6.x) were open-sourced by Antoine Rosset, the original Classic 68k Macintosh **PlayerPRO 4** source code was historically lost.

Because Realmz 3.3 (`CODE 16`) statically linked the complete 68k PlayerPRO 4 engine, we extracted and isolated it as a **zero-dependency standalone C89 library** under [`libs/playerpro4/`](libs/playerpro4/README.md) for the **Retro68K / Classic Mac** community:

- **94 functions** across **8 modular `.c` files** (every file `< 32 KB`, pure C89 `/* ... */` comments) + **`include/PlayerPRO4.h`**:
  - `src/globals.c` — Engine state & 64-entry vibrato sine table
  - `src/driver.c` — Driver lifecycle, volume/frequency/period tables, mix buffers, one-shot SFX override (19 functions)
  - `src/effects.c` — ProTracker/MAD effects, note reader, tick sequencer, offline renderer (8 functions)
  - `src/mixer_pan.c` — Panned 8-bit/16-bit stereo mixers & anti-aliasing filters (11 functions)
  - `src/mixer_16.c` — 16-bit mono/stereo/multi-channel mixers (9 functions)
  - `src/mixer_8.c` — 8-bit mono/stereo/multi-channel mixers (9 functions)
  - `src/sound_hw.c` — Sound Manager double-buffer, Apple Sound Chip (ASC) + VBL, Quadra AV AWAC 16-bit DMA, Apple MIDI Manager (25 functions)
  - `src/loader.c` — `MADF`/`MADG` loaders, `MAD1` RLE compression, MACE 1:6 decompression, 4–32-channel Amiga `MOD` ↔ `MAD` converter (13 functions)
- **Zero Realmz dependencies**: Drop `include/PlayerPRO4.h` and `libs/playerpro4/src/*.c` straight into **THINK C 5/6/7**, **CodeWarrior 68k**, or **Retro68 (GCC 68k)**.
- **Required resource**: Include a 2,816-byte `'BGGB'` resource ID `128` (Amiga period lookup table) in your application's resource fork, or populate `gPeriodTable[88][16]` before calling `RInitMusic()`.

See [`libs/playerpro4/README.md`](libs/playerpro4/README.md) for the complete API, module table, and compiler-specific instructions.
