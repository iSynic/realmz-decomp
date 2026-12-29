# PlayerPRO 4 / MADLibrary (Classic 68k Macintosh)

Standalone, reusable C89 reconstruction of the **68k PlayerPRO 4 / MADLibrary** tracker music engine originally written by **Antoine Rosset**.

## Provenance

Later PowerPC and macOS versions of PlayerPRO / MADLibrary (PlayerPRO 5.x / 6.x) were open-sourced by Antoine Rosset, while the early Classic 68k Macintosh **PlayerPRO 4** codebase was historically lost.

This library was reconstructed directly from the 68k binary of **Realmz 3.3 (`CODE 16`)**, which statically embedded the full 68k PlayerPRO 4 / MADLibrary engine (94 functions covering 8-bit/16-bit software mixing, Sound Manager double-buffering, Apple Sound Chip / VBL playback, Quadra AV AWAC 16-bit DMA, Apple MIDI Manager output, ProTracker/MAD effects, MAD1 pattern compression, MACE 1:6 decompression, and Amiga MOD ↔ MAD conversion). All Realmz-specific dependencies have been removed so the engine can be dropped into any Classic 68k Macintosh project.

## Features

- **Formats**: `MADF` (legacy 64-row MAD), `MADG` (general MAD with optional `MAD1` RLE-compressed patterns), and 4-to-32-channel Amiga ProTracker/SoundTracker `MOD` (`M.K.`, `M!K!`, `FLT4`, `5CHN`–`32CH`, plus 15-instrument SoundTracker MODs).
- **Audio Backends (10 driver modes)**:
  - Modes `1` / `2`: 22 kHz 8-bit mono / stereo via direct Apple Sound Chip (ASC) + VBL interrupt.
  - Modes `3` / `4` / `5`: 22 kHz 8-bit mono / stereo and 44 kHz 16-bit stereo via Sound Manager `SndPlayDoubleBuffer`.
  - Mode `6`: Multi-channel offline rendering (`MADDirectSave`).
  - Mode `7`: Apple MIDI Manager output + VBL clock.
  - Mode `8`: 44 kHz 16-bit stereo via Quadra AV AWAC DMA interrupt.
  - Modes `9` / `10`: 44 kHz 16-bit and 22 kHz 8-bit panned stereo via Sound Manager double-buffer with per-track stereo panning and clipping table.
- **Sequencer & Effects**: Up to 32 tracks, 64 instruments (8-bit or 16-bit samples), 200 patterns, 128-entry order list, ProTracker effects (`0` Arpeggio, `1`/`2` Slide Up/Down, `3` Tone Portamento, `4` Vibrato, `5`/`6` Combined Slide+VolSlide, `9` Sample Offset, `A` Volume Slide, `B` Position Jump, `C` Set Volume, `D` Pattern Break, `E1`/`E2`/`E5`/`EA`/`EB` Extended Effects, `F` Speed/Tempo), plus one-shot SFX channel override (`MADPlaySoundData`).
- **Compiler Portability**: Pure C89 (`/* ... */` comments only, every file `< 32 KB`) for **THINK C 5/6/7**, **Metrowerks CodeWarrior 68k**, and **Retro68 (GCC 68k)**.

## Module Inventory (94 Functions)

| File | Role | Functions |
|---|---|---:|
| `include/PlayerPRO4.h` | Public C89 header: structs (`MADSpec`, `MADMusic`, `PatHeader`, `InstrData`, `Cmd`, `Channel`, `MODFile`), constants, 68k inline traps, externs, prototypes | — |
| `src/globals.c` | Global engine state & 64-entry vibrato sine table (`gVibTab`) | — |
| `src/driver.c` | Driver lifecycle (`RInitMusic`, `CleanDriver`, `MADStartDriver`, `MADStopDriver`, `MADDisposeDriver`, `MADReset`, `MADDisposeMusic`, `MADAttachDriver`, `MADChangeTracks`, `MADPlaySoundData`), volume/frequency/period tables (`InitVolTable`, `KillVolTable`, `InitFreqTable`, `KillFreqTable`, `LoadPeriodTable`), mix buffers (`InitMixBuf`, `CloseMixBuf`, `MADIdentity`, `MADStubZero`) | 19 |
| `src/effects.c` | Pattern command lookup (`GetMADCommand`), ProTracker/MAD effects (`DoVolSlide`, `CheckPeriod`, `DoEffect`, `SetUpEffect`), note reader (`MADReadNote`), tick sequencer (`NoteTickUpdate`), offline renderer (`MADDirectSave`) | 8 |
| `src/mixer_pan.c` | Panned 8-bit/16-bit stereo mixers (`SampleInt8Stereo16`, `SampleInt16Stereo16`, `SampleStereo16`, `DirectSaveStereo16`, `SampleInt8Stereo8`, `SampleInt16Stereo8`, `SampleStereo8`, `DirectSaveStereo8`) and 2-point anti-aliasing filters (`Interpolate8Mono`, `Interpolate8Stereo`, `Interpolate16Stereo`) | 11 |
| `src/mixer_16.c` | 16-bit mono/stereo/multi-channel mixers (`SampleInt16_8`, `SampleInt16_16`, `SampleInt16`, `Sampler16Stereo`, `SampleInt16Multi_8`, `SampleInt16Multi_16`, `SampleInt16Multi`, `Sampler16Multi`, `Sampler16Mono`) | 9 |
| `src/mixer_8.c` | 8-bit mono/stereo/multi-channel mixers (`SampleInt8_8`, `SampleInt8_16`, `SampleInt8Multi_8`, `SampleInt8Multi_16`, `SampleInt8`, `SampleInt8Multi`, `Sampler8Mono`, `Sampler8Stereo`, `Sampler8Multi`) | 9 |
| `src/sound_hw.c` | Sound Manager double-buffer (`CreateSndChannel`, `CloseSndChannel`, `OpenSndChannel`, `GetSoundHeaderLen`, `StartDoubleBuffer`, `StopDoubleBuffer`, `RestartDoubleBuffer`, `MyDoubleBackProc`), ASC/VBL (`ASCSoundEnable`, `ASCSoundWait`, `ASCSoundClear`, `CopyASCMono`, `CopyASCStereo`, `SetSoundVector`, `ClearSoundVector`, `InitVBLTask0`, `RemoveVBLDummy`, `InitVBLTask`, `KillVBLTask`, `InstallVBLTask`, `VBLSoundProc`), AWAC DMA (`AWACReset`, `AWACInterrupt`), MIDI Manager (`MIDINoteOff`, `MIDINoteOn`) | 25 |
| `src/loader.c` | MADF/MADG loaders (`MADLoadMusicRsrc`, `MADLoadMusicPtr`, `MADLoadMusicFile`, `MADLoadMusic`), MAD1 pattern RLE (`DecompressMAD1`, `CompressMAD1`), MACE 1:6 (`MACEExpand`), MOD ↔ MAD converter (`TestMODFormat`, `FindNoteFromPeriod`, `LoadMODFile`, `GetMODCommandPtr`, `ConvertMODToMAD`, `ConvertMADToMOD`) | 13 |
| **Total** | | **94** |

## Required Resource

`LoadPeriodTable()` loads the 2,816-byte (`88 × 16` big-endian `short`) Amiga period lookup table from resource type `'BGGB'`, ID `128`. Include a `'BGGB' 128` resource in your application's resource fork (or populate `gPeriodTable[88][16]` before calling `RInitMusic`).

## Build Notes

### THINK C 5 / 6 / 7
1. Add `libs/playerpro4/include` to your project search paths (or copy `PlayerPRO4.h` into your project folder).
2. Add all `.c` files from `libs/playerpro4/src/` to your THINK C project alongside `MacTraps` (for `FSOpen`, `GetEOF`, `FSRead`, `FSClose`, `SetFPos`, `GetPtrSize`, `NumToString`).
3. Every source file is well under THINK C's 32 KB text-editor limit. Enable **68020** codegen if targeting Mac II / Quadra or leave standard 68000 for broad compatibility.

### Metrowerks CodeWarrior 68k
1. Add `libs/playerpro4/include` to **Access Paths** and add `libs/playerpro4/src/*.c` to your 68k target.
2. Link against `MacOS.lib` / `InterfaceLib` (68k).

### Retro68 (GCC 68k)
1. Pass `-Ilibs/playerpro4/include` and compile `libs/playerpro4/src/*.c` with `m68k-apple-macos-gcc`.
2. `PlayerPRO4.h` automatically maps the inline 68k traps to Universal Interfaces (`<Sound.h>`, `<Resources.h>`, `<MIDI.h>`, `<TextUtils.h>`), and `sound_hw.c` uses `SetCurrentA5()` / `SetA5()` instead of THINK C `asm { ... }` blocks.
