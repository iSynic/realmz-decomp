# Realmz 6.1.2 vs Realmz 5.1.5 Binary & Function Diff Manifest

Generated from `build\realmz_612_stage\Realmz 6.1.2\Realmz 6.1.2.rsrc` (`extracted_612/`) against `versions/5.1.5/src/` and `Ref/realmz-orig-47b4d099/src/realmz_orig/` (read-only).

## 1. Executive Summary

| Metric | Realmz 5.1.5 | Realmz 6.1.2 | Delta / Notes |
|---|---:|---:|---|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (Near/Far Data) | **Metrowerks CodeWarrior 68k Far-Model** | Full compiler switch; single flat `CODE 1` |
| **`CODE` Resources** | 18 (`CODE 0` + `CODE 1..17`) | 2 (`CODE 0` + `CODE 1`) | Flat 32-bit everything model |
| **Total `CODE 1` Size** | 371,182 B (game segs) | **469,956 B** (`CODE 1`, incl. MSL/PlayerPRO) | Game region `0x116E4..0x72BC4` = **398,560 B** |
| **Globals (`A5`)** | `belowA5` = 253,236 B | `belowA5` = **8,008 B** (`0x1F48`), `aboveA5` = **258,024 B** (`0x3EFE8`) | Far globals moved above `A5` |
| **Relocations** | 24,024 CREL fixups | **26,519** CW relocs (`26,093` code->A5, `391` code->CODE1, `35` data) | Exact 100% `DATA 0` decode (50,881 / 50,881 B) |
| **MacsBug Symbols** | None (stripped) | **316** (**308** game + **8** SANE/math) | 100% original Tim Phillips symbol names! |
| **Resources Exported** | 1,698 rsrcs (5.44 MB) | **107** rsrcs (`Realmz_6.1.2_resources.rsrc`) | Media moved to `Data Files/The Family Jewels` |
| **Ghidra Project** | `build/ghidra_projects/Realmz515` | **`build/ghidra_projects/Realmz612`** (671 funcs, 5,938 A-traps) | Warm bridge on port `18427`, 316/316 MacsBug labeled |

## 2. Function Classification & Closeness to `Ref/realmz-orig`

Because 6.1.2 was recompiled with Metrowerks CodeWarrior 68k, every game function has newly generated 68k machine code. All **308** game functions (`0x116E4..0x72BC4`) are delimited by `LINK A6` + `UNLK A6; RTS` + MacsBug symbol with **0 untagged functions**:

- **Exact name match in `versions/5.1.5/src/`:** **189**
- **Case-insensitive name match in `versions/5.1.5/src/`:** **3** (`NewCharacter`, `hideMenuBar`, `showMenuBar`)
- **Mapped to existing `versions/5.1.5/src/*.c` file (renamed/new helper):** **79**
- **Brand-new `.c` modules in 6.1.2:** **37** functions across 14 new `.c` files
- **Closeness to `Ref/realmz-orig-47b4d099/src/realmz_orig/` (read-only):** **293 / 308 (95.1%)** of 6.1.2's MacsBug symbols match `Ref/realmz-orig`!

### Major New Features / Modules in 6.1.2

- **Character Aging (`age.c`):** `age`, `showageupdate`, `applyage`
- **Contact Info (`contactinfo.c`):** `showcontactinfo`, `showcontact`, `loadcontact`
- **ColorGamma Monitor Fading (`gammafade.c`):** 18 functions (`ISCOLORGAMMAAVAILABLE` .. `ColorGamma_memset`)
- **QuickTime Movie Playback (`movie.c`):** `movie`
- **Race/Caste Editor (`editspellnames.c`):** `editracecaste`
- **Scenario Availability & Selection (`misc.c`):** `updatescenarioavail`, `selectscenario`, `opencaste`, `adddelscen`, `SCROLLPROC`
- **Icon/Picture & UI helpers:** `iconpicture.c`, `centerstage.c`, `plus-minus.c`, `setfree.c`, `shift.c`, `showcondition.c`, `showcondition2.c`, `showque.c`, `showrange.c`

## 3. New `.c` Modules in 6.1.2

| New `.c` File | Functions | Total Size (B) |
|---|---|---:|
| `age.c` | `age`, `showageupdate`, `applyage` | 1,560 |
| `centerstage.c` | `centerstage` | 358 |
| `contactinfo.c` | `showcontactinfo`, `showcontact`, `loadcontact` | 544 |
| `editspellnames.c` | `editracecaste` | 682 |
| `gammafade.c` | `ISCOLORGAMMAAVAILABLE`, `STARTFADING`, `STOPFADING`, `GETMONITORSTATE`, `GET1MONITORSTATE`, `SETMONITORSTATE`, `DISPOSEGAMMAREF`, `FADETOGAMMA`, `FADETOBLACK`, `XHighLevelFade`, `FADEFROMGAMMATOCOLOR`, `FADEFROMGAMMATOGAMMA`, `XCalcFadeToColor`, `XCalcFadeToGamma`, `GetDeviceGammaTable`, `SetDeviceGammaTable`, `ColorGamma_TrapAvailable`, `ColorGamma_memset` | 2,698 |
| `iconpicture.c` | `iconpicture` | 2,634 |
| `movie.c` | `movie` | 774 |
| `plus-minus.c` | `plus`, `minus` | 632 |
| `setfree.c` | `setfree`, `setfree2` | 1,802 |
| `shift.c` | `shift` | 434 |
| `showcondition.c` | `showcondition` | 1,766 |
| `showcondition2.c` | `showcondition2` | 522 |
| `showque.c` | `showque` | 378 |
| `showrange.c` | `showrange` | 794 |
