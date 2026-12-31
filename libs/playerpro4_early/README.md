# Early PlayerPRO 4 / MADLibrary (Pre-`'BGGB'`, Classic 68k Macintosh)

Standalone, reusable C89 reconstruction of the **Early 68k PlayerPRO 4 / MADLibrary** tracker music engine originally written by **Antoine Rosset**, captured before the `'BGGB'` period-table resource, Quadra AV AWAC DMA, and panned-stereo mixer overhaul.

## Provenance

This library was reconstructed directly from the 68k binary of **Realmz 2.2 (`CODE 18`, `0x0004..0x36DA`, 14,038 bytes)** and cross-verified against **Realmz 2.2.2 (`CODE 14`)**, **Realmz 2.4 (`CODE 14`, 14,038 bytes, 18 relocation-only byte diffs)**, and **Realmz 2.5 (`CODE 14`)**, which statically embedded this exact 64-function engine. All Realmz-specific dependencies have been removed so the engine can be dropped into any Classic 68k Macintosh project.

## Key Differences vs. Later PlayerPRO 4 (`libs/playerpro4/`, Realmz 3.0–5.1.5)

| Aspect | Early PlayerPRO 4 (`libs/playerpro4_early/`) | Later PlayerPRO 4 (`libs/playerpro4/`) |
|---|---|---|
| **Binary Footprint** | **14,038 bytes (~14.1 KB), 64 functions** | ~28 KB, 94 functions |
| **Originating Realmz Versions** | `2.2` (`CODE 18`), `2.2.2`–`2.5` (`CODE 14`) | `3.0`–`5.1.5` (`CODE 16`) |
| **Period Table** | **Static 85-entry 10× table (`gPeriodTable[85]`, `17161..142`) in `DATA 0`** — **no `'BGGB'` resource** | External `'BGGB'` ID `128` resource (`88 × 16` fine-tune table) loaded by `LoadPeriodTable()` |
| **Vibrato Table** | `gVibTab[64]` (`-511..+512`, 2× scale) in `DATA 0`, cumulative period modulation | `gVibTab[64]` (`-255..+255`), relative to `vibPeriod` |
| **Driver Modes** | **7 modes (`1..7`)**: ASC/VBL mono/stereo (`1..2`), Sound Manager DB 8-bit mono/stereo & 16-bit stereo (`3..5`), Multi direct-save (`6`), MIDI Manager (`7`) | 10 modes (`1..10`): adds Quadra AV AWAC 16-bit DMA (`8`) and panned stereo DB with clipping table (`9..10`) |
| **`RInitMusic` Signature** | `short RInitMusic(short mode, short tracks)` (`gSysHeap` global) | `short RInitMusic(short mode, short tracks, Boolean useSysHeap)` |
| **Mix Architecture** | Dual ping-pong planar buffers (`gIntDataPtr[2]`, `gCurBuf`), interleaved on output in `MyDoubleBackProc`; no anti-aliasing interpolators | Single interleaved mix buffer, stride mixers, optional 2-point anti-aliasing filters (`Interpolate*`) |
| **`Channel` Struct** | **70 bytes (`0x46`)** — no `fineTune`, `vibPeriod`, `samplePtr`, or `loopFlag` | 80 bytes (`0x50`) — adds fine-tune & one-shot SFX override (`MADPlaySoundData`) |
| **Loaders** | `MADF` / `MADG` (`MAD1` RLE) from file or partial resource (`MADLoadMusicFile`, `MADLoadMusicRsrc`) + 4–32 ch `MOD` ↔ `MAD` converter (no `MADLoadMusicPtr`, no `MACEExpand`) | Adds `MADLoadMusicPtr` and MACE 1:6 `MACEExpand` |

## Module Inventory (64 Functions)

| File | Role | Functions |
|---|---|---:|
| `include/PlayerPRO4Early.h` | Public C89 header: structs (`MADSpec`, `MADMusic`, `PatHeader`, `InstrData`, `Cmd`, `Channel`, `MODFile`), constants, 68k inline traps, externs, prototypes | — |
| `src/globals.c` | Global engine state & static `DATA 0` tables (`gVibTab[64]`, `gPeriodTable[85]`, `gMODPeriodTable[65]`) | — |
| `src/driver.c` | Driver lifecycle (`UpdateTickRate`, `CleanDriver`, `RInitMusic`, `MADStartDriver`, `MADStopDriver`, `MADDisposeDriver`, `MADReset`, `MADDisposeMusic`, `MADAttachDriver`, `MADChangeTracks`), volume & frequency tables (`KillVolTable`, `InitVolTable`, `KillFreqTable`, `InitFreqTable`) | 14 |
| `src/effects.c` | Pattern command lookup (`GetMADCommand`), ProTracker/MAD effects (`DoVolSlide`, `CheckPeriod`, `DoEffect`, `SetUpEffect`), note reader (`MADReadNote`), tick sequencer (`NoteTickUpdate`), offline renderer (`MADDirectSave`) | 8 |
| `src/mixer_16.c` | 16-bit planar mixers (`SampleInt16_8`, `SampleInt16_16`, `SampleInt16`, `Sampler16Stereo`, `Sampler16Multi`, `Sampler16Mono`) | 6 |
| `src/mixer_8.c` | 8-bit planar mixers (`SampleInt8_8`, `SampleInt8_16`, `SampleInt8`, `Sampler8Mono`, `Sampler8Multi`, `Sampler8Stereo`) | 6 |
| `src/sound_hw.c` | Sound Manager double-buffer (`CreateSndChannel`, `CloseSndChannel`, `OpenSndChannel`, `GetSoundHeaderLen`, `StartDoubleBuffer`, `StopDoubleBuffer`, `RestartDoubleBuffer`, `MyDoubleBackProc`), ASC/VBL (`ASCSoundEnable`, `ASCSoundWait`, `ASCSoundClear`, `VBLSoundProc`, `InitVBLTask`, `KillVBLTask`, `InstallVBLTask`, `CopyASCMono`, `CopyASCStereo`), MIDI Manager (`MIDINoteOff`, `MIDINoteOn`) | 19 |
| `src/loader.c` | MADF/MADG loaders (`MADLoadMusicRsrc`, `MADLoadMusicFile`, `MADLoadMusic`), MAD1 pattern RLE (`DecompressMAD1`, `CompressMAD1`), MOD ↔ MAD converter (`FindNoteFromPeriod`, `LoadMODFile`, `GetMODCommandPtr`, `TestMODFormat`, `ConvertMODToMAD`, `ConvertMADToMOD`) | 11 |
| **Total** | | **64** |

## No External Resources Required

Unlike later PlayerPRO 4 (`libs/playerpro4/`), this engine embeds its 85-entry 10× Amiga period table (`gPeriodTable`), 64-entry vibrato sine table (`gVibTab`), and 65-entry MOD period table (`gMODPeriodTable`) directly in `src/globals.c` (`DATA 0`). No `'BGGB'` resource is needed.

## Build Notes

- **Compiler Portability**: Pure C89 (`/* ... */` comments only, every file `< 32 KB`) for **THINK C 5/6/7**, **Metrowerks CodeWarrior 68k**, **Retro68 (GCC 68k)**, and **MSVC `/TC`** (with `tools/mac_stubs/`).
- **THINK C 5 / 6 / 7**: Add `libs/playerpro4_early/include` to search paths and add `libs/playerpro4_early/src/*.c` alongside `MacTraps`.
- **Retro68 (GCC 68k)**: Compile `libs/playerpro4_early/src/*.c` with `-Ilibs/playerpro4_early/include`.
- **MSVC `/TC` Verification**:
  ```cmd
  cl /nologo /TC /W3 /c /Ilibs\playerpro4_early\include /Itools\mac_stubs libs\playerpro4_early\src\*.c
  ```
