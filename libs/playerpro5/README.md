# PlayerPRO 5 / MADLibrary 5 (Classic 68k Macintosh)

Standalone, reusable C89 reconstruction of the **68k PlayerPRO 5 / MADLibrary 5 (`MADH`)** tracker music engine originally written by **Antoine Rosset**.

## Provenance

This library was reconstructed directly from the 68k binary of **Realmz 6.1.2 (`CODE 1`, `0x0834A..0x116E4`)**, which statically linked Metrowerks CodeWarrior 68k PlayerPRO 5 / MADLibrary 5 (**145 functions** after separating the 8 preceding CodeWarrior 64-bit integer runtime helpers at `0x08178..0x08349`). All Realmz-specific dependencies have been removed so the engine can be dropped into any Classic 68k Macintosh project.

## Architecture Diff vs PlayerPRO 4 (`MADG`)

| Area | PlayerPRO 4 (`libs/playerpro4/`) | PlayerPRO 5 (`libs/playerpro5/`) |
|---|---|---|
| **Song Format** | `MADF` / `MADG` (`3,496 B` header, 4-byte `Cmd`, 64 single-sample instruments) | **`MADH`** (`16,044 B` header, 6-byte `Cmd` with volume column, 64 multi-sample instruments × up to 25 `sData` samples + 96-note map) |
| **Envelopes & Fadeout** | None | 12-point volume & panning envelopes (`EnvRec`) with sustain, loop, and key-off `volFade` |
| **Format Extensibility** | Built-in Amiga `MOD` converter | External `'CODE'` / `'STR#'` **Plug-in Manager** (`Plugs` folder + app resource fork, up to 40 plugs) |
| **Period Table** | Required external `'BGGB' 128` resource | Built-in 12-semitone octave-0 table (`gMADNoteTab`) + per-sample `c2spd` & `relNote` (zero external resources required) |
| **Driver Architecture** | Global singleton state | Re-entrant `MADLibrary` + `MADDriverRec` (`MADDriverSettings`, `MADGetBestDriver`, `MADCreateDriver`) |
| **Audio DSP & Mixing** | 8/16-bit mono, stereo, panned stereo, anti-aliasing | Adds **linear sample interpolation**, **MicroDelay** stereo widening, **phase-inverted Surround**, **feedback Reverb**, and **16-bit anti-click de-clicking** |
| **Playback Status** | Pattern/row counters only | Full song duration & time-based seeking (`MADGetMusicStatus`, `MADSetMusicStatus` in 1/60s ticks) |

## Realmz 6.1.2 Public API Entry Points (16 Functions)

All 16 entry points invoked by `ToolBoxInit`, `quitgame`, `HandleMenuChoice`, and `music` in Realmz 6.1.2 are preserved:

1. `MADGetBestDriver` (`0x08CDC`) — Hardware/Sound Manager capability detection
2. `MADInitLibrary` (`0x0960E`) — Initialize `MADLibrary` and scan plug-ins
3. `MADCreateDriver` (`0x09050`) — Validate settings, allocate buffers/tables, open audio backend
4. `MADDisposeDriver` (`0x09536`) — Stop hardware, free buffers/tables, dispose driver
5. `MADDisposeLibrary` (`0x096A0`) — Unload plug-ins and dispose `MADLibrary`
6. `MADMusicIdentifyCString` (`0x0978C`) — Identify `MADH` or plug-in music file format
7. `MADPlugAvailable` (`0x0CE9A`) — Check whether `MADH` or a given plug-in type is loaded
8. `MADLoadMusicFileCString` (`0x097BC`) — Load `MADH` natively or via matching format plug-in
9. `MADAttachDriverToMusic` (`0x096D2`) — Bind loaded `MADMusic` to driver and adjust track count
10. `MADStartDriver` (`0x0A98A`) — Start audio hardware (Sound Manager DB / ASC / AWAC / MIDI)
11. `MADSetMusicStatus` (`0x09814`) — Seek playback position proportionally across song duration
12. `MADPlayMusic` (`0x0A930`) — Enable sequencer note reading
13. `MADGetMusicStatus` (`0x09B5A`) — Compute total song duration and current playback time
14. `MADStopMusic` (`0x0A95E`) — Pause sequencer note reading
15. `MADStopDriver` (`0x0AA18`) — Silence and halt audio hardware
16. `MADDisposeMusic` (`0x0AAF6`) — Free patterns, instruments, samples, and `MADMusic`

## Module Inventory (145 Functions)

| File | Role | Functions |
|---|---|---:|
| `include/PlayerPRO5.h` | Public C89 header: `MADLibrary`, `MADDriverSettings`, `MADDriverRec`, `MADMusic`, `MADSpec` (`MADH`), `PatHeader`, `InstrData`, `sData`, `Cmd`, `EnvRec`, `Channel`, `PlugInfo`, constants, 68k inline traps, prototypes | — |
| `src/globals.c` | Global pointers (`gMADLib`, `gPlugLib`, `gAWACProc`), constant tables (`gMADNoteTab`, `gMADVibTab`), file/string/memory helpers (`iFileOpenReadPermission`, `iFileGetLength`, `iFileRead`, `iFileSeek`, `iFileClose`, `MADDebugStr`, `MADDebugStr2`, `MADstrcpy`, `MADstrcmp`, `MADNewPtr`, `MADNewPtrClear`, `MADCopyPStr`) | 12 |
| `src/library.c` | Library & Plug-in Manager (`MADInitLibrary`, `MADDisposeLibrary`, `MADGetPlugFolder`, `MADMusicIdentifyCString`, `MADLoadMusicFileCString`, `MADFindPlugResource`, `MADCallPlug`, `MADPlugLoad`, `MADTestMADHFile`, `MADPlugIdentify`, `MADPlugAvailable`, `MADScanPlugFolder`, `MADSearchPlugFiles`, `MADLoadPlugResources`, `MADInitPlugs`, `MADClosePlugs`) | 16 |
| `src/driver.c` | Driver lifecycle, settings & tables (`MADGetBestDriver`, `MADCalcMicroDelay`, `MADCloseReverb`, `MADInitReverb`, `MADKillMixBuf`, `MADInitMixBuf`, `MADCalcBufSize`, `MADCreateDriver`, `MADDisposeDriver`, `MADAttachDriverToMusic`, `MADCleanCurrentMusic`, `MADClearCmd`, `MADScanSpeedTempo`, `MADPlayMusic`, `MADStopMusic`, `MADStartDriver`, `MADStopDriver`, `MADReset`, `MADKillTables`, `MADInitTables`, `MADChangeTracks`, `MADCheckTracks`, `MADInitVibTab`, `MADInitPanTables`, `MADKillPanTables`) | 25 |
| `src/loader.c` | `MADH` loader, `MAD1` RLE & song status (`GetMADCommand`, `DecompressMAD1`, `MADFreeInstrument`, `MADDisposeMusic`, `MADLoadMusicInternal`, `MADLoadMusicFileInternal`, `MADGetMusicStatus`, `MADSetMusicStatus`) | 8 |
| `src/effects.c` | Effects, envelopes, sequencer & tick driver (`DoVolCmd`, `DoEffect`, `SetUpEffect`, `DoVolEffect`, `MADCalcChanVol`, `MADResetChannels`, `MADInterpolateEnv`, `MADEvalEnvPoint`, `MADProcessFadeOut`, `MADProcessVolEnv`, `MADResetEnvelope`, `GetPeriod`, `MADReadNote`, `MADZeroBuf32`, `MADReverbMix8`, `MADReverbMix16`, `MADDirectSave`, `MADNoteTickUpdate`) | 18 |
| `src/sound_hw.c` | Sound Manager double-buffer, ASC/VBL, AWAC DMA & MIDI (`ASCSoundEnable`, `SetSoundVector`, `ClearSoundVector`, `InitAWACDriver`, `CloseAWACDriver`, `InitVBLTask`, `KillVBLTask`, `InstallVBLTask`, `CreateSndChannel`, `CloseSndChannel`, `OpenSndChannel`, `StartDoubleBuffer`, `StopDoubleBuffer`, `RestartDoubleBuffer`, `MyDoubleBackProc`, `CopyASCMono`, `CopyASCStereo`, `MIDINoteOff`, `MIDINoteOn`, `MADMIDISignInGlue`, `MADMIDIDispatchGlue`, `MADMIDIWriteGlue`) | 22 |
| `src/mixer_pan.c` | Deluxe panned stereo, MicroDelay, de-clicking & post-filters (`Interpolate8Mono`, `Interpolate8Stereo`, `Interpolate16Stereo`, `ApplyAntiAliasing`, `ApplySurround`, `DeclickTail`, `DeclickRamp`, `DeclickStart`, `DeclickLoop16`, `DeclickLoop8`, `SampleInt8Deluxe16`, `SampleInt16Deluxe16`, `SampleDeluxe16`, `DirectSaveDeluxe16`, `SampleInt8Deluxe8`, `SampleInt16Deluxe8`, `SampleDeluxe8`, `DirectSaveDeluxe8`, `SampleInt8Delay16`, `SampleInt16Delay16`, `SampleDelay16`, `DirectSaveDelay16`, `SampleInt8Delay8`, `SampleInt16Delay8`, `SampleDelay8`, `DirectSaveDelay8`) | 26 |
| `src/mixer_std.c` | Standard 8-bit & 16-bit mono/stereo/multi mixers (`SampleInt8Stereo`, `SampleInt16Stereo8`, `SampleInt8Multi`, `SampleInt16Multi8`, `Sample8Stereo`, `Sample8Multi`, `Sampler8Mono`, `Sampler8Stereo`, `Sampler8Multi`, `SampleInt8Stereo16`, `SampleInt16Stereo16`, `Sample16Stereo`, `Sampler16Stereo`, `SampleInt8Multi16`, `SampleInt16Multi16`, `Sample16Multi`, `Sampler16Multi`, `Sampler16Mono`) | 18 |
| **Total** | | **145** |

## Build Notes

### THINK C 5 / 6 / 7
1. Add `libs/playerpro5/include` to your project search paths.
2. Add all 8 `.c` files from `libs/playerpro5/src/` alongside `MacTraps`. Every `.c` file is well under THINK C's 32 KB text-editor limit.
3. No external `'BGGB'` period resource is needed; optionally place PlayerPRO 5 format plug-in files in a `"Plugs"` folder next to your application.

### Metrowerks CodeWarrior 68k
1. Add `libs/playerpro5/include` to **Access Paths** and add `libs/playerpro5/src/*.c` to your 68k target.
2. Link against `MacOS.lib` / `InterfaceLib` (68k).

### Retro68 (GCC 68k)
1. Pass `-Ilibs/playerpro5/include` and compile `libs/playerpro5/src/*.c` with `m68k-apple-macos-gcc`.
2. `PlayerPRO5.h` automatically maps inline 68k traps to Universal Interfaces (`<Sound.h>`, `<Resources.h>`, `<Files.h>`).
