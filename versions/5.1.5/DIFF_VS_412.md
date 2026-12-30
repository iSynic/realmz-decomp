# Realmz 5.1.5 vs Realmz 4.1.2 Binary & Function Diff Manifest

Generated from `build\realmz_515_stage\Realmz 5.1.5ƒ\Realmz 5.1.5.rsrc` (`extracted_515/`) against `extracted_412/` and `versions/4.1.2/docs/diff_vs_33.json`.

## 1. Executive Summary

| Metric | Realmz 4.1.2 | Realmz 5.1.5 | Delta |
|---|---:|---:|---:|
| **Compiler / ABI** | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | THINK C 6 / Symantec C 7 (`CODE 1` = 1,234 B) | **Identical compiler & startup** |
| **`CODE` Resources** | 17 (`CODE 0` + `CODE 1..16`) | 18 (`CODE 0` + `CODE 1..17`) | +1 |
| **Game `CODE` Segments** | 14 (`CODE 2..12`, `CODE 14..16`) | 15 (`CODE 2..11`, `CODE 13..17`) | +1 (`CODE 12` is now ANSI runtime) |
| **Total Game Code Size** | 339,086 B | 371,182 B | +32,096 B |
| **`belowA5` Globals** | 234,480 B | 253,236 B | +18,756 B |
| **Jump Table Entries (`CODE 0`)** | 326 | 339 | +13 |
| **CREL Fixups** | 21,781 | 24,024 | +2,243 |
| **Game Functions** | 382 | **418** | +36 |
| **Resources Exported** | `Realmz_4.1.2_resources.rsrc` (1,746 rsrcs, 4,884,252 B) | `Realmz_5.1.5_resources.rsrc` (1,698 rsrcs, 5,445,565 B) | 35 types |
| **Ghidra Project** | `build/ghidra_projects/Realmz412` | `build/ghidra_projects/Realmz515` (998 funcs, 5,662 A-traps) | Analyzed |

### Function Classification (418 Game Functions)

- **(a) Byte-identical to 4.1.2 (reloc/JT/BSR-masked):** **184** / 418 (44.0%) — including **99** raw byte-for-byte identical.
- **(b) Modified from 4.1.2:** **182** / 418 (43.5%).
- **(c) Brand new in 5.1.5:** **52** / 418 (12.4%).
- **Removed from 4.1.2:** **16**.

---

## 2. Per-Segment Breakdown

| Segment | Base VAddr | 4.1.2 Size | 5.1.5 Size | Delta | 5.1.5 Funcs | Identical | Modified | New |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `CODE 02` | `0xA0020000` | 27,390 | 19,862 | -7,528 | 61 | 17 | 30 | 14 |
| `CODE 03` | `0xA0030000` | 24,908 | 22,330 | -2,578 | 24 | 5 | 13 | 6 |
| `CODE 04` | `0xA0040000` | 21,244 | 31,888 | +10,644 | 9 | 2 | 7 | 0 |
| `CODE 05` | `0xA0050000` | 28,926 | 28,580 | -346 | 23 | 7 | 14 | 2 |
| `CODE 06` | `0xA0060000` | 23,896 | 31,266 | +7,370 | 18 | 5 | 11 | 2 |
| `CODE 07` | `0xA0070000` | 24,332 | 31,148 | +6,816 | 7 | 1 | 6 | 0 |
| `CODE 08` | `0xA0080000` | 27,050 | 32,474 | +5,424 | 29 | 7 | 16 | 6 |
| `CODE 09` | `0xA0090000` | 16,672 | 32,560 | +15,888 | 29 | 10 | 15 | 4 |
| `CODE 10` | `0xA00A0000` | 28,656 | 30,372 | +1,716 | 28 | 8 | 20 | 0 |
| `CODE 11` | `0xA00B0000` | 28,402 | 20,112 | -8,290 | 17 | 1 | 14 | 2 |
| `CODE 13` | `0xA00D0000` | 26,872 | 17,230 | -9,642 | 11 | 1 | 3 | 7 |
| `CODE 14` | `0xA00E0000` | 18,526 | 18,778 | +252 | 20 | 13 | 6 | 1 |
| `CODE 15` | `0xA00F0000` | 17,258 | 17,636 | +378 | 37 | 26 | 10 | 1 |
| `CODE 16` | `0xA0100000` | 30,552 | 29,934 | -618 | 99 | 79 | 13 | 7 |
| `CODE 17` | `0xA0110000` | 0 | 7,012 | +7,012 | 6 | 2 | 4 | 0 |

---

## 3. Brand-New Functions in 5.1.5 (52 total)

| Segment | Offset | VAddr | Size (B) | JT | Sample Strings |
|---|---:|---:|---:|:---:|---|
| `CODE 02` | `0x0C4E` | `0xA0020C4E` | 914 | Yes |  |
| `CODE 02` | `0x1348` | `0xA0021348` | 88 | Yes |  |
| `CODE 02` | `0x3256` | `0xA0023256` | 70 | Yes |  |
| `CODE 02` | `0x329C` | `0xA002329C` | 132 | Yes |  |
| `CODE 02` | `0x3320` | `0xA0023320` | 338 | No |  |
| `CODE 02` | `0x3472` | `0xA0023472` | 144 | No |  |
| `CODE 02` | `0x3502` | `0xA0023502` | 90 | No |  |
| `CODE 02` | `0x355C` | `0xA002355C` | 152 | Yes |  |
| `CODE 02` | `0x35F4` | `0xA00235F4` | 326 | Yes |  |
| `CODE 02` | `0x373A` | `0xA002373A` | 338 | Yes |  |
| `CODE 02` | `0x388C` | `0xA002388C` | 130 | No |  |
| `CODE 02` | `0x3F00` | `0xA0023F00` | 192 | Yes |  |
| `CODE 02` | `0x4D1A` | `0xA0024D1A` | 62 | Yes |  |
| `CODE 02` | `0x4D58` | `0xA0024D58` | 62 | No |  |
| `CODE 03` | `0x2748` | `0xA0032748` | 326 | No |  |
| `CODE 03` | `0x3472` | `0xA0033472` | 102 | Yes |  |
| `CODE 03` | `0x4598` | `0xA0034598` | 1,844 | Yes |  |
| `CODE 03` | `0x4FC4` | `0xA0034FC4` | 168 | Yes |  |
| `CODE 03` | `0x506C` | `0xA003506C` | 750 | Yes |  |
| `CODE 03` | `0x535A` | `0xA003535A` | 282 | Yes |  |
| `CODE 05` | `0x0004` | `0xA0050004` | 2,258 | Yes |  |
| `CODE 05` | `0x2710` | `0xA0052710` | 152 | Yes |  |
| `CODE 06` | `0x6478` | `0xA0066478` | 270 | Yes |  |
| `CODE 06` | `0x6798` | `0xA0066798` | 570 | No |  |
| `CODE 08` | `0x0A96` | `0xA0080A96` | 38 | Yes |  |
| `CODE 08` | `0x0ABC` | `0xA0080ABC` | 232 | No |  |
| `CODE 08` | `0x0BA4` | `0xA0080BA4` | 3,436 | No |  |
| `CODE 08` | `0x36C6` | `0xA00836C6` | 366 | No |  |
| `CODE 08` | `0x3F56` | `0xA0083F56` | 972 | Yes |  |
| `CODE 08` | `0x5A9E` | `0xA0085A9E` | 2,008 | Yes |  |
| `CODE 09` | `0x566C` | `0xA009566C` | 80 | Yes |  |
| `CODE 09` | `0x5E56` | `0xA0095E56` | 132 | No |  |
| `CODE 09` | `0x6950` | `0xA0096950` | 454 | Yes |  |
| `CODE 09` | `0x6B16` | `0xA0096B16` | 4,128 | Yes |  |
| `CODE 11` | `0x0004` | `0xA00B0004` | 70 | No |  |
| `CODE 11` | `0x3E34` | `0xA00B3E34` | 4,188 | Yes |  |
| `CODE 13` | `0x0004` | `0xA00D0004` | 134 | Yes |  |
| `CODE 13` | `0x008A` | `0xA00D008A` | 108 | No |  |
| `CODE 13` | `0x00F6` | `0xA00D00F6` | 630 | Yes |  |
| `CODE 13` | `0x036C` | `0xA00D036C` | 282 | Yes |  |
| `CODE 13` | `0x0486` | `0xA00D0486` | 110 | Yes |  |
| `CODE 13` | `0x04F4` | `0xA00D04F4` | 138 | No |  |
| `CODE 13` | `0x057E` | `0xA00D057E` | 204 | No |  |
| `CODE 14` | `0x28A6` | `0xA00E28A6` | 70 | Yes |  |
| `CODE 15` | `0x42F6` | `0xA00F42F6` | 8 | No |  |
| `CODE 16` | `0x4308` | `0xA0104308` | 58 | No |  |
| `CODE 16` | `0x445A` | `0xA010445A` | 12 | No |  |
| `CODE 16` | `0x4AB0` | `0xA0104AB0` | 38 | No |  |
| `CODE 16` | `0x4AD6` | `0xA0104AD6` | 16 | No |  |
| `CODE 16` | `0x4AE6` | `0xA0104AE6` | 22 | No |  |
| `CODE 16` | `0x539E` | `0xA010539E` | 2 | No |  |
| `CODE 16` | `0x6516` | `0xA0106516` | 262 | Yes |  |

---

## 4. Removed / Unmatched Functions from 4.1.2 (16 total)

| 4.1.2 Seg | Offset | Size (B) | Name | Source |
|---|---:|---:|---|---|
| `CODE 03` | `0x5BF2` | 614 | `chooseclass` | `versions/5.1.5/src/class.c` |
| `CODE 05` | `0x0004` | 3,500 | `combatmap` | `versions/5.1.5/src/combatmap.c` |
| `CODE 05` | `0x2C42` | 230 | `getnumspells` | `versions/5.1.5/src/getnumspells.c` |
| `CODE 06` | `0x4AC6` | 370 | `loadpixmap` | `versions/5.1.5/src/loadland-loadpixmap.c` |
| `CODE 08` | `0x0A42` | 3,278 | `newcharacter` | `versions/5.1.5/src/newcharacter.c` |
| `CODE 08` | `0x33F2` | 274 | `plotportrait` | `versions/5.1.5/src/code08_b_segment.c + versions/5.1.5/src/code08_b_part2.c` |
| `CODE 08` | `0x48F2` | 756 | `pickrace` | `versions/5.1.5/src/race.c` |
| `CODE 09` | `0x1FCC` | 202 | `seg09_15ae` | `versions/5.1.5/src/share-movecost-dialog_seg09.c` |
| `CODE 09` | `0x35FE` | 1,284 | `iteminfo` | `versions/5.1.5/src/code09_segment.c + versions/5.1.5/src/code09_part2.c` |
| `CODE 11` | `0x0A34` | 116 | `getexp` | `versions/5.1.5/src/code11_a_segment.c + versions/5.1.5/src/code11_a_part2.c` |
| `CODE 11` | `0x1044` | 312 | `strength` | `versions/5.1.5/src/misc_seg11.c` |
| `CODE 11` | `0x602E` | 1,744 | `viewcharacter` | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 12` | `0x2A22` | 94 | `selectmusic` | `versions/5.1.5/src/selectmusic.c` |
| `CODE 16` | `0x0A94` | 682 | `convert_old_char_412` | `versions/5.1.5/src/code16_a_segment.c` |
| `CODE 16` | `0x4350` | 68 | `MADLoadMusicRsrc` | `versions/5.1.5/src/playerpro_seg16.c` |
| `CODE 16` | `0x5584` | 46 | `SetSoundVector` | `versions/5.1.5/src/SetSoundVector.c` |

---

## 5. Modified Functions (182 total)

| Segment | 5.1.5 Offset | Function | 4.1.2 Size | 5.1.5 Size | Delta | Similarity | Source |
|---|---:|---|---:|---:|---:|---:|---|
| `CODE 02` | `0x004A` | `MenuInit` | 1,584 | 2,122 | +538 | 0.7609 | `versions/5.1.5/src/menuinit.c` |
| `CODE 02` | `0x0FE0` | `drawline` | 158 | 154 | -4 | 0.9487 | `versions/5.1.5/src/GWorldInit.c` |
| `CODE 02` | `0x107A` | `movecalc` | 752 | 718 | -34 | 0.6939 | `versions/5.1.5/src/code11_a_segment.c + versions/5.1.5/src/code11_a_part2.c` |
| `CODE 02` | `0x1488` | `tween` | 40 | 46 | +6 | 0.8372 | `versions/5.1.5/src/misc_seg11.c` |
| `CODE 02` | `0x150E` | `updateprep` | 324 | 242 | -82 | 0.7562 | `versions/5.1.5/src/misc_seg11.c` |
| `CODE 02` | `0x1600` | `getcharrange` | 210 | 576 | +366 | 0.5191 | `versions/5.1.5/src/code11_a_segment.c + versions/5.1.5/src/code11_a_part2.c` |
| `CODE 02` | `0x188A` | `xy` | 336 | 408 | +72 | 0.8871 | `versions/5.1.5/src/misc_seg11.c` |
| `CODE 02` | `0x1A22` | `scratch` | 1,088 | 714 | -374 | 0.7747 | `versions/5.1.5/src/misc_seg11.c` |
| `CODE 02` | `0x1CEC` | `scratch2` | 862 | 606 | -256 | 0.8093 | `versions/5.1.5/src/misc_seg11.c` |
| `CODE 02` | `0x1F4A` | `savechar` | 402 | 396 | -6 | 0.7018 | `versions/5.1.5/src/code11_a_segment.c + versions/5.1.5/src/code11_a_part2.c` |
| `CODE 02` | `0x20D6` | `setfiletype` | 82 | 92 | +10 | 0.7586 | `versions/5.1.5/src/files.c` |
| `CODE 02` | `0x2132` | `setfilekind` | 184 | 176 | -8 | 0.7667 | `versions/5.1.5/src/code11_a_segment.c + versions/5.1.5/src/code11_a_part2.c` |
| `CODE 02` | `0x21E2` | `calcw` | 146 | 142 | -4 | 0.9028 | `versions/5.1.5/src/calcw.c` |
| `CODE 02` | `0x2270` | `scrollitems` | 1,786 | 1,774 | -12 | 0.9674 | `versions/5.1.5/src/code11_a_segment.c + versions/5.1.5/src/code11_a_part2.c` |
| `CODE 02` | `0x2AB4` | `clearshoptext` | 108 | 108 | +0 | 0.9630 | `versions/5.1.5/src/clearshoptext.c` |
| `CODE 02` | `0x2B20` | `drawparty` | 72 | 72 | +0 | 0.9722 | `versions/5.1.5/src/code11_b_segment.c` |
| `CODE 02` | `0x2B68` | `updatepartyselect` | 104 | 92 | -12 | 0.6327 | `versions/5.1.5/src/partyselect_seg11.c` |
| `CODE 02` | `0x2CA2` | `checksave` | 274 | 274 | +0 | 0.9781 | `versions/5.1.5/src/files_seg11.c` |
| `CODE 02` | `0x2DB4` | `checkstat` | 220 | 208 | -12 | 0.7103 | `versions/5.1.5/src/checkstat.c` |
| `CODE 02` | `0x2E84` | `quitgame` | 442 | 452 | +10 | 0.9530 | `versions/5.1.5/src/quitgame.c` |
| `CODE 02` | `0x3174` | `checkcomputer` | 208 | 226 | +18 | 0.8203 | `versions/5.1.5/src/checkcomputer.c` |
| `CODE 02` | `0x390E` | `setspellsmenu` | 264 | 226 | -38 | 0.6612 | `versions/5.1.5/src/mapstuff.c` |
| `CODE 02` | `0x39F0` | `selectportrait` | 480 | 472 | -8 | 0.8277 | `versions/5.1.5/src/partyselect_seg12.c` |
| `CODE 02` | `0x3BFA` | `initbuffers` | 868 | 700 | -168 | 0.8903 | `versions/5.1.5/src/initbuffers.c` |
| `CODE 02` | `0x3FC0` | `sound` | 332 | 298 | -34 | 0.7619 | `versions/5.1.5/src/sound.c` |
| `CODE 02` | `0x40EA` | `updatemain` | 210 | 210 | +0 | 0.9333 | `versions/5.1.5/src/code12_segment.c + versions/5.1.5/src/code12_part2.c` |
| `CODE 02` | `0x41BC` | `allocbuffers` | 428 | 308 | -120 | 0.8370 | `versions/5.1.5/src/GWorldInit_seg12.c` |
| `CODE 02` | `0x42F0` | `mainloop2` | 1,146 | 1,142 | -4 | 0.9808 | `versions/5.1.5/src/code12_segment.c + versions/5.1.5/src/code12_part2.c` |
| `CODE 02` | `0x4766` | `openmain` | 888 | 852 | -36 | 0.9770 | `versions/5.1.5/src/openmain.c` |
| `CODE 02` | `0x4ABA` | `openscenario` | 362 | 608 | +246 | 0.6474 | `versions/5.1.5/src/code11_b_segment.c` |
| `CODE 03` | `0x03B0` | `spellanim` | 2,498 | 2,488 | -10 | 0.9755 | `versions/5.1.5/src/code03_a2_segment.c` |
| `CODE 03` | `0x0D68` | `centerfield` | 750 | 666 | -84 | 0.7655 | `versions/5.1.5/src/code03_a2_segment.c` |
| `CODE 03` | `0x1002` | `centerpict` | 2,044 | 2,102 | +58 | 0.9233 | `versions/5.1.5/src/centerpict.c` |
| `CODE 03` | `0x1838` | `nexttarget` | 328 | 328 | +0 | 0.9939 | `versions/5.1.5/src/code03_b_segment.c` |
| `CODE 03` | `0x1980` | `change` | 1,070 | 1,072 | +2 | 0.8945 | `versions/5.1.5/src/change.c` |
| `CODE 03` | `0x1DB0` | `checkforenemy` | 1,672 | 1,706 | +34 | 0.8976 | `versions/5.1.5/src/code03_b_segment.c` |
| `CODE 03` | `0x245A` | `checkforsecret` | 626 | 622 | -4 | 0.9776 | `versions/5.1.5/src/code03_b_segment.c` |
| `CODE 03` | `0x26C8` | `checkfortype` | 128 | 128 | +0 | 0.9375 | `versions/5.1.5/src/code03_b_segment.c` |
| `CODE 03` | `0x288E` | `checkkeypad` | 1,966 | 2,264 | +298 | 0.8946 | `versions/5.1.5/src/checkkeypad.c` |
| `CODE 03` | `0x3352` | `checkforitem` | 274 | 288 | +14 | 0.7402 | `versions/5.1.5/src/checkrange-checkforitem.c` |
| `CODE 03` | `0x34D8` | `shopchoice` | 4,266 | 4,288 | +22 | 0.9591 | `versions/5.1.5/src/main.c` |
| `CODE 03` | `0x4CCC` | `collide` | 544 | 548 | +4 | 0.9670 | `versions/5.1.5/src/code03_c_segment.c` |
| `CODE 03` | `0x55E6` | `bodyground` | 346 | 340 | -6 | 0.9329 | `versions/5.1.5/src/code02_a_segment.c + versions/5.1.5/src/code02_a_part2.c` |
| `CODE 04` | `0x0004` | `combat` | 10,062 | 10,512 | +450 | 0.8879 | `versions/5.1.5/src/combat.c` |
| `CODE 04` | `0x2914` | `combatinfo` | 328 | 334 | +6 | 0.9547 | `versions/5.1.5/src/combatinfo-combatchoice_seg04.c` |
| `CODE 04` | `0x2A9A` | `combatchoice` | 19,104 | 19,234 | +130 | 0.8970 | `versions/5.1.5/src/combatinfo-combatchoice.c` |
| `CODE 04` | `0x75BC` | `compactitems` | 306 | 302 | -4 | 0.8684 | `versions/5.1.5/src/code04_c_segment.c` |
| `CODE 04` | `0x771A` | `Display` | 534 | 530 | -4 | 0.9586 | `versions/5.1.5/src/Display.c` |
| `CODE 04` | `0x792C` | `drawbody` | 618 | 628 | +10 | 0.9502 | `versions/5.1.5/src/code04_c_segment.c` |
| `CODE 04` | `0x7BA0` | `dropitem` | 246 | 240 | -6 | 0.8395 | `versions/5.1.5/src/code04_c_segment.c` |
| `CODE 05` | `0x08D6` | `combatupdate` | 290 | 286 | -4 | 0.9236 | `versions/5.1.5/src/combatupdate-2.c` |
| `CODE 05` | `0x09F4` | `combatupdate2` | 2,276 | 2,274 | -2 | 0.9547 | `versions/5.1.5/src/code05_a_segment.c` |
| `CODE 05` | `0x12D6` | `fastplot` | 344 | 232 | -112 | 0.7153 | `versions/5.1.5/src/code05_b_segment.c` |
| `CODE 05` | `0x13BE` | `fileprep` | 2,008 | 2,020 | +12 | 0.9801 | `versions/5.1.5/src/fileprep.c` |
| `CODE 05` | `0x1E1C` | `flashmessage` | 522 | 536 | +14 | 0.9830 | `versions/5.1.5/src/flashmessage.c` |
| `CODE 05` | `0x2034` | `getbattleorder` | 760 | 760 | +0 | 0.9816 | `versions/5.1.5/src/getbattleorder.c` |
| `CODE 05` | `0x232C` | `getchoice` | 992 | 996 | +4 | 0.9698 | `versions/5.1.5/src/getchoice.c` |
| `CODE 05` | `0x27A8` | `getrange` | 804 | 820 | +16 | 0.8325 | `versions/5.1.5/src/code05_b_segment.c` |
| `CODE 05` | `0x2ADC` | `getscroll` | 1,980 | 1,980 | +0 | 0.9747 | `versions/5.1.5/src/getscroll.c` |
| `CODE 05` | `0x32B4` | `getup` | 4,524 | 4,622 | +98 | 0.9316 | `versions/5.1.5/src/getup.c` |
| `CODE 05` | `0x45B6` | `Gender` | 672 | 630 | -42 | 0.8848 | `versions/5.1.5/src/getword-gender.c` |
| `CODE 05` | `0x482C` | `HandleMenuChoice` | 6,672 | 7,042 | +370 | 0.9173 | `versions/5.1.5/src/handlemenuchoice.c` |
| `CODE 05` | `0x63AE` | `heal` | 398 | 410 | +12 | 0.9109 | `versions/5.1.5/src/code05_d_segment.c` |
| `CODE 05` | `0x6548` | `iconselect` | 1,914 | 2,522 | +608 | 0.6718 | `versions/5.1.5/src/partyselect.c` |
| `CODE 06` | `0x0004` | `castspell` | 6,976 | 6,902 | -74 | 0.9367 | `versions/5.1.5/src/castspell.c` |
| `CODE 06` | `0x1AFA` | `showspelllist` | 324 | 314 | -10 | 0.9530 | `versions/5.1.5/src/showspelllist.c` |
| `CODE 06` | `0x1CAC` | `items` | 10,392 | 10,412 | +20 | 0.8623 | `versions/5.1.5/src/items.c` |
| `CODE 06` | `0x4558` | `killbody` | 1,750 | 1,782 | +32 | 0.9343 | `versions/5.1.5/src/killbody.c` |
| `CODE 06` | `0x4C4E` | `levelup` | 1,802 | 1,412 | -390 | 0.5065 | `versions/5.1.5/src/code06_b_segment.c + versions/5.1.5/src/code06_b_part2.c` |
| `CODE 06` | `0x51D2` | `loadsavedgame` | 4,196 | 4,318 | +122 | 0.8255 | `versions/5.1.5/src/loadsavedgame_seg06.c` |
| `CODE 06` | `0x634C` | `savelog` | 300 | 300 | +0 | 0.9800 | `versions/5.1.5/src/code06_b_segment.c + versions/5.1.5/src/code06_b_part2.c` |
| `CODE 06` | `0x6682` | `loadland` | 290 | 278 | -12 | 0.9648 | `versions/5.1.5/src/code06_b_segment.c + versions/5.1.5/src/code06_b_part2.c` |
| `CODE 06` | `0x6AA0` | `makescroll` | 2,140 | 2,140 | +0 | 0.9514 | `versions/5.1.5/src/makescroll.c` |
| `CODE 06` | `0x72FC` | `fastplotmap` | 404 | 344 | -60 | 0.8128 | `versions/5.1.5/src/mapstuff.c` |
| `CODE 06` | `0x7454` | `showmap` | 1,370 | 1,486 | +116 | 0.9510 | `versions/5.1.5/src/mapstuff.c` |
| `CODE 07` | `0x0004` | `modify` | 346 | 346 | +0 | 0.9595 | `versions/5.1.5/src/code07_a_segment.c + versions/5.1.5/src/code07_a_part2.c` |
| `CODE 07` | `0x015E` | `cancast` | 156 | 188 | +32 | 0.4884 | `versions/5.1.5/src/modify-cancast.c` |
| `CODE 07` | `0x036C` | `moveicon` | 5,760 | 5,708 | -52 | 0.9348 | `versions/5.1.5/src/moveicon.c` |
| `CODE 07` | `0x19B8` | `moveparty` | 384 | 620 | +236 | 0.6972 | `versions/5.1.5/src/code07_a_segment.c + versions/5.1.5/src/code07_a_part2.c` |
| `CODE 07` | `0x1C24` | `scrolltext` | 658 | 686 | +28 | 0.9792 | `versions/5.1.5/src/scrolltext.c` |
| `CODE 07` | `0x1ED2` | `newland` | 16,686 | 23,258 | +6,572 | 0.7195 | `versions/5.1.5/src/newland.c` |
| `CODE 08` | `0x0004` | `movemonster` | 1,616 | 1,700 | +84 | 0.9361 | `versions/5.1.5/src/movemonster.c` |
| `CODE 08` | `0x06A8` | `Name` | 1,006 | 1,006 | +0 | 0.9662 | `versions/5.1.5/src/name.c` |
| `CODE 08` | `0x1B06` | `newcharacter` | 322 | 330 | +8 | 0.8160 | `versions/5.1.5/src/newcharacter.c` |
| `CODE 08` | `0x1CA6` | `partyselect` | 5,784 | 6,688 | +904 | 0.8621 | `versions/5.1.5/src/partyselect_seg08.c` |
| `CODE 08` | `0x3C48` | `plotitem` | 480 | 486 | +6 | 0.9896 | `versions/5.1.5/src/ploticon.c` |
| `CODE 08` | `0x3E2E` | `updateport` | 296 | 296 | +0 | 0.9865 | `versions/5.1.5/src/ploticon.c` |
| `CODE 08` | `0x4322` | `addcharlist` | 206 | 230 | +24 | 0.9358 | `versions/5.1.5/src/addcharlist.c` |
| `CODE 08` | `0x4408` | `deletechar` | 304 | 328 | +24 | 0.9557 | `versions/5.1.5/src/code08_b_segment.c + versions/5.1.5/src/code08_b_part2.c` |
| `CODE 08` | `0x4550` | `poolmoney` | 222 | 224 | +2 | 0.8700 | `versions/5.1.5/src/pool.c` |
| `CODE 08` | `0x4630` | `pickportrait` | 1,656 | 2,596 | +940 | 0.6961 | `versions/5.1.5/src/portrait-picklock.c` |
| `CODE 08` | `0x5054` | `picklock` | 846 | 862 | +16 | 0.9415 | `versions/5.1.5/src/portrait-picklock.c` |
| `CODE 08` | `0x559A` | `choice2` | 624 | 780 | +156 | 0.8860 | `versions/5.1.5/src/question.c` |
| `CODE 08` | `0x58A6` | `pickclass` | 460 | 504 | +44 | 0.9212 | `versions/5.1.5/src/class_seg08.c` |
| `CODE 08` | `0x6276` | `reduce` | 978 | 1,018 | +40 | 0.7856 | `versions/5.1.5/src/reduce.c` |
| `CODE 08` | `0x6670` | `removeitem` | 928 | 1,020 | +92 | 0.7084 | `versions/5.1.5/src/code08_c_segment.c + versions/5.1.5/src/code08_c_part2.c` |
| `CODE 08` | `0x6A6C` | `resolvespell` | 4,624 | 5,230 | +606 | 0.7185 | `versions/5.1.5/src/resolvespell.c` |
| `CODE 09` | `0x0004` | `attack` | 3,718 | 3,808 | +90 | 0.8052 | `versions/5.1.5/src/attack_seg02.c` |
| `CODE 09` | `0x0EE4` | `attack2` | 9,298 | 9,710 | +412 | 0.8754 | `versions/5.1.5/src/code02_a_segment.c + versions/5.1.5/src/code02_a_part2.c` |
| `CODE 09` | `0x34D2` | `savegame` | 2,876 | 3,030 | +154 | 0.9509 | `versions/5.1.5/src/save-direction-order.c` |
| `CODE 09` | `0x40A8` | `saveland` | 278 | 278 | +0 | 0.9928 | `versions/5.1.5/src/save-direction-order.c` |
| `CODE 09` | `0x43A6` | `order` | 270 | 394 | +124 | 0.5482 | `versions/5.1.5/src/code09_segment.c + versions/5.1.5/src/code09_part2.c` |
| `CODE 09` | `0x45EC` | `shoploop` | 736 | 736 | +0 | 0.9973 | `versions/5.1.5/src/shoploop.c` |
| `CODE 09` | `0x48CC` | `initscenario` | 2,748 | 2,812 | +64 | 0.9856 | `versions/5.1.5/src/setupnewgame.c` |
| `CODE 09` | `0x5440` | `dividemoney` | 288 | 292 | +4 | 0.8828 | `versions/5.1.5/src/save-direction-order_seg09.c` |
| `CODE 09` | `0x5856` | `showcharge2` | 58 | 58 | +0 | 0.9655 | `versions/5.1.5/src/showcharge.c` |
| `CODE 09` | `0x5890` | `showpartyinfo` | 986 | 1,478 | +492 | 0.5130 | `versions/5.1.5/src/code09_segment.c + versions/5.1.5/src/code09_part2.c` |
| `CODE 09` | `0x60B6` | `showresult` | 448 | 466 | +18 | 0.9365 | `versions/5.1.5/src/showresults_seg09.c` |
| `CODE 09` | `0x62F2` | `showitemstats` | 368 | 400 | +32 | 0.9479 | `versions/5.1.5/src/showitems-showspecial_seg12.c` |
| `CODE 09` | `0x6482` | `openshop` | 940 | 932 | -8 | 0.9850 | `versions/5.1.5/src/code09_segment.c + versions/5.1.5/src/code09_part2.c` |
| `CODE 09` | `0x6826` | `showspecial` | 302 | 298 | -4 | 0.9000 | `versions/5.1.5/src/showitems-showspecial.c` |
| `CODE 09` | `0x7B36` | `resist` | 1,090 | 1,018 | -72 | 0.7590 | `versions/5.1.5/src/code08_c_segment.c + versions/5.1.5/src/code08_c_part2.c` |
| `CODE 10` | `0x0004` | `checkpirate` | 656 | 218 | -438 | 0.4577 | `versions/5.1.5/src/checkpirate.c` |
| `CODE 10` | `0x00DE` | `checkpiratename` | 1,204 | 1,470 | +266 | 0.8123 | `versions/5.1.5/src/checkpiratename.c` |
| `CODE 10` | `0x069C` | `showresults` | 3,250 | 3,496 | +246 | 0.8847 | `versions/5.1.5/src/showresults_seg10.c` |
| `CODE 10` | `0x198E` | `ShowStats` | 1,634 | 2,148 | +514 | 0.6832 | `versions/5.1.5/src/showstats.c` |
| `CODE 10` | `0x21F2` | `showtargets_10` | 446 | 442 | -4 | 0.9685 | `versions/5.1.5/src/code10_a_segment.c + versions/5.1.5/src/code10_a_part2.c` |
| `CODE 10` | `0x23AC` | `spelllist` | 2,056 | 2,104 | +48 | 0.7740 | `versions/5.1.5/src/code10_a_segment.c + versions/5.1.5/src/code10_a_part2.c` |
| `CODE 10` | `0x2BE4` | `spelleffect` | 606 | 1,174 | +568 | 0.6135 | `versions/5.1.5/src/spelleffect.c` |
| `CODE 10` | `0x307A` | `spelltargets` | 1,428 | 1,454 | +26 | 0.9702 | `versions/5.1.5/src/spelltargets.c` |
| `CODE 10` | `0x3628` | `swap` | 2,624 | 2,620 | -4 | 0.9794 | `versions/5.1.5/src/swap.c` |
| `CODE 10` | `0x4064` | `takegold` | 226 | 230 | +4 | 0.8070 | `versions/5.1.5/src/takegold.c` |
| `CODE 10` | `0x414A` | `temple` | 2,640 | 2,692 | +52 | 0.9370 | `versions/5.1.5/src/temple.c` |
| `CODE 10` | `0x4E6A` | `timeclick` | 2,358 | 2,610 | +252 | 0.8728 | `versions/5.1.5/src/code10_b_segment.c + versions/5.1.5/src/code10_b_part2.c` |
| `CODE 10` | `0x589C` | `updatewalls` | 512 | 556 | +44 | 0.9588 | `versions/5.1.5/src/threed.c` |
| `CODE 10` | `0x5B44` | `threed` | 3,766 | 3,766 | +0 | 0.9979 | `versions/5.1.5/src/code10_b_segment.c + versions/5.1.5/src/code10_b_part2.c` |
| `CODE 10` | `0x69FA` | `tickcheck` | 344 | 338 | -6 | 0.9091 | `versions/5.1.5/src/tickcheck.c-updatetorch_seg10.c` |
| `CODE 10` | `0x6E06` | `toweap` | 248 | 232 | -16 | 0.6583 | `versions/5.1.5/src/code10_b_segment.c + versions/5.1.5/src/code10_b_part2.c` |
| `CODE 10` | `0x6EEE` | `tomissle` | 90 | 90 | +0 | 0.9778 | `versions/5.1.5/src/code10_b_segment.c + versions/5.1.5/src/code10_b_part2.c` |
| `CODE 10` | `0x6F48` | `missileset` | 294 | 296 | +2 | 0.9763 | `versions/5.1.5/src/code10_b_segment.c + versions/5.1.5/src/code10_b_part2.c` |
| `CODE 10` | `0x72FA` | `showtargets` | 590 | 602 | +12 | 0.9631 | `versions/5.1.5/src/showtargets.c` |
| `CODE 10` | `0x7554` | `drawspellfields` | 326 | 336 | +10 | 0.6949 | `versions/5.1.5/src/showitems-showspecial.c` |
| `CODE 11` | `0x004A` | `Spellselect` | 5,322 | 6,726 | +1,404 | 0.7872 | `versions/5.1.5/src/spellselect.c` |
| `CODE 11` | `0x1A90` | `updatemoney` | 244 | 240 | -4 | 0.9174 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x1C92` | `updatebooty` | 332 | 322 | -10 | 0.9174 | `versions/5.1.5/src/updatebooty.c` |
| `CODE 11` | `0x1DD4` | `updatechar` | 1,156 | 1,052 | -104 | 0.5924 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x21F0` | `updatecharinfo` | 1,190 | 1,184 | -6 | 0.8391 | `versions/5.1.5/src/updatecharinfo.c` |
| `CODE 11` | `0x2690` | `updatecharshort` | 590 | 600 | +10 | 0.9042 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x28E8` | `updatecontrols` | 890 | 890 | +0 | 0.8629 | `versions/5.1.5/src/updatecontrols.c` |
| `CODE 11` | `0x2C62` | `updatefat` | 414 | 412 | -2 | 0.9298 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x2DFE` | `updateitems` | 428 | 478 | +50 | 0.8918 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x2FDC` | `updatelight` | 142 | 146 | +4 | 0.9028 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x306E` | `updatepictbox` | 338 | 386 | +48 | 0.7845 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x31F0` | `updatespec` | 748 | 612 | -136 | 0.4441 | `versions/5.1.5/src/updatespec.c` |
| `CODE 11` | `0x3454` | `updatespell` | 304 | 304 | +0 | 0.9868 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 11` | `0x3584` | `wear` | 2,036 | 2,224 | +188 | 0.7427 | `versions/5.1.5/src/code11_c_segment.c + versions/5.1.5/src/code11_c_part2.c` |
| `CODE 13` | `0x064A` | `checkscenarios` | 138 | 138 | +0 | 0.9855 | `versions/5.1.5/src/checkscenarios.c` |
| `CODE 13` | `0x06D4` | `shareware` | 1,546 | 1,606 | +60 | 0.8058 | `versions/5.1.5/src/share-movecost-dialog.c` |
| `CODE 13` | `0x0E18` | `booty` | 12,460 | 13,620 | +1,160 | 0.7571 | `versions/5.1.5/src/code02_b_segment.c + versions/5.1.5/src/code02_b_part2.c` |
| `CODE 14` | `0x29D8` | `orderform` | 2,740 | 3,166 | +426 | 0.7348 | `versions/5.1.5/src/orderform.c` |
| `CODE 14` | `0x3658` | `savepref` | 608 | 616 | +8 | 0.9837 | `versions/5.1.5/src/pref.c` |
| `CODE 14` | `0x38C0` | `getpref` | 638 | 668 | +30 | 0.9617 | `versions/5.1.5/src/pref.c` |
| `CODE 14` | `0x3B5C` | `checkserial` | 274 | 260 | -14 | 0.9139 | `versions/5.1.5/src/checkserial.c` |
| `CODE 14` | `0x3D22` | `openpref` | 448 | 214 | -234 | 0.5015 | `versions/5.1.5/src/pref_seg14.c` |
| `CODE 14` | `0x3DF8` | `preferences` | 2,948 | 2,914 | -34 | 0.9628 | `versions/5.1.5/src/preferences.c` |
| `CODE 15` | `0x0004` | `bodycount` | 2,080 | 2,114 | +34 | 0.7630 | `versions/5.1.5/src/bodycount.c` |
| `CODE 15` | `0x099A` | `updatenpcmenu` | 208 | 198 | -10 | 0.8670 | `versions/5.1.5/src/bodycount.c` |
| `CODE 15` | `0x0A60` | `buttonchoice` | 6,042 | 5,850 | -192 | 0.7582 | `versions/5.1.5/src/buttonchoice.c` |
| `CODE 15` | `0x213A` | `cansee` | 614 | 602 | -12 | 0.9539 | `versions/5.1.5/src/cansee.c` |
| `CODE 15` | `0x2394` | `cansee2` | 592 | 608 | +16 | 0.4767 | `versions/5.1.5/src/cansee.c` |
| `CODE 15` | `0x25F4` | `combatsetup` | 4,982 | 5,646 | +664 | 0.8517 | `versions/5.1.5/src/combatsetup.c` |
| `CODE 15` | `0x3C02` | `destroymonster` | 356 | 372 | +16 | 0.9615 | `versions/5.1.5/src/destroymonster.c` |
| `CODE 15` | `0x3DCC` | `checkdemo` | 70 | 70 | +0 | 0.9429 | `versions/5.1.5/src/warn_seg09.c` |
| `CODE 15` | `0x42D2` | `SetSoundVol_glue` | 44 | 36 | -8 | 0.9000 | `versions/5.1.5/src/SetSoundVol_glue.c` |
| `CODE 15` | `0x4386` | `FindFolder_glue` | 350 | 348 | -2 | 0.9971 | `versions/5.1.5/src/FindFolder_glue.c` |
| `CODE 16` | `0x070E` | `custom_dialog_412` | 534 | 660 | +126 | 0.6365 | `versions/5.1.5/src/code16_a_segment.c` |
| `CODE 16` | `0x09A2` | `thiefenc` | 2,450 | 2,578 | +128 | 0.8878 | `versions/5.1.5/src/encounters_seg16.c` |
| `CODE 16` | `0x1636` | `encounter2` | 5,114 | 5,300 | +186 | 0.9422 | `versions/5.1.5/src/encounters.c` |
| `CODE 16` | `0x3A68` | `RInitMusic` | 1,670 | 1,738 | +68 | 0.9800 | `versions/5.1.5/src/playerpro.c` |
| `CODE 16` | `0x423E` | `MADInitLibrary_helper3` | 260 | 202 | -58 | 0.8745 | `versions/5.1.5/src/code16_c_segment.c` |
| `CODE 16` | `0x441A` | `MIDINoteOn` | 76 | 64 | -12 | 0.9143 | `versions/5.1.5/src/MIDINoteOn.c` |
| `CODE 16` | `0x4838` | `MADReadNote` | 708 | 632 | -76 | 0.9433 | `versions/5.1.5/src/MADPlaySoundData.c` |
| `CODE 16` | `0x5176` | `MADDirectSave` | 428 | 474 | +46 | 0.9490 | `versions/5.1.5/src/MADDirectSave.c` |
| `CODE 16` | `0x537C` | `InitVBLTask0` | 36 | 34 | -2 | 0.9714 | `versions/5.1.5/src/code16_d_segment.c` |
| `CODE 16` | `0x53A0` | `InitVBLTask` | 52 | 52 | +0 | 0.9615 | `versions/5.1.5/src/InitVBLTask.c` |
| `CODE 16` | `0x61AE` | `StartDoubleBuffer` | 266 | 266 | +0 | 0.9925 | `versions/5.1.5/src/StartDoubleBuffer.c` |
| `CODE 16` | `0x661C` | `MyDoubleBackProc` | 1,230 | 968 | -262 | 0.8808 | `versions/5.1.5/src/code16_e_segment.c` |
| `CODE 16` | `0x739E` | `show_splash` | 286 | 278 | -8 | 0.9716 | `versions/5.1.5/src/show_splash.c` |
| `CODE 17` | `0x0034` | `ToolBoxInit` | 4,264 | 4,044 | -220 | 0.7800 | `versions/5.1.5/src/centercursor.c` |
| `CODE 17` | `0x10CE` | `MainLoop` | 284 | 284 | +0 | 0.9648 | `versions/5.1.5/src/centercursor.c` |
| `CODE 17` | `0x11EA` | `music` | 1,012 | 1,024 | +12 | 0.9116 | `versions/5.1.5/src/music.c` |
| `CODE 17` | `0x15EA` | `registergame` | 1,306 | 1,402 | +96 | 0.8804 | `versions/5.1.5/src/registergame.c` |
