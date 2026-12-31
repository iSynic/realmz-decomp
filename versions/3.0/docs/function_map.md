# Realmz 3.0 Function Map (`CODE 1..16`)

- `belowA5`: 230,952 B
- `aboveA5`: 2,576 B
- Jump Table Entries: 318
- Strings (`DATA 0`): 589

## CODE 2 (`0xA0020000`, 31,320 B, 1620 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 920 | `actionpicker` | 17 |
| `0x039C` | 3440 | `attack` | 10 |
| `0x110C` | 9022 | `attack2` | 11 |
| `0x344A` | 370 | `bodyfield` | 12 |
| `0x35BC` | 346 | `bodyground` | 13 |
| `0x3716` | 11070 | `booty` | 14 |
| `0x6254` | 254 | `updatebootymoney` | - |
| `0x6352` | 5686 | `buttonchoice` | 15 |
| `0x7988` | 208 | `checkcomputer` | 16 |

## CODE 3 (`0xA0030000`, 32,084 B, 2490 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 6532 | `castspell` | 35 |
| `0x1988` | 120 | `drawquickslot` | - |
| `0x1A00` | 2498 | `spellanim` | 18 |
| `0x23C2` | 750 | `centerfield` | 19 |
| `0x26B0` | 2034 | `centerpict` | 20 |
| `0x2EA2` | 328 | `nexttarget` | 21 |
| `0x2FEA` | 1084 | `change` | 22 |
| `0x3426` | 1656 | `checkforenemy` | 23 |
| `0x3A9E` | 626 | `checkforsecret` | 24 |
| `0x3D10` | 128 | `checkfortype` | 25 |
| `0x415E` | 150 | `checkmoney` | 27 |
| `0x41F4` | 342 | `checkrange` | 28 |
| `0x434A` | 274 | `checkforitem` | 29 |
| `0x445C` | 4184 | `shopchoice` | 30 |
| `0x54B4` | 594 | `chooseclass` | 31 |
| `0x5706` | 516 | `collide` | 32 |
| `0x590A` | 9078 | `combat` | 33 |
| `0x7C80` | 212 | `combaterror` | 34 |

## CODE 4 (`0xA0040000`, 28,400 B, 2112 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 328 | `combatinfo` | 43 |
| `0x014C` | 56 | `checkdelay` | 44 |
| `0x0184` | 18142 | `combatchoice` | 45 |
| `0x4862` | 306 | `compactitems` | 36 |
| `0x4994` | 48 | `delay` | 37 |
| `0x49C4` | 534 | `Display` | 38 |
| `0x4BDA` | 618 | `drawbody` | 39 |
| `0x4E44` | 2652 | `thiefenc` | 40 |
| `0x58A0` | 622 | `encounter` | 41 |
| `0x5B0E` | 5090 | `encounter2` | 42 |

## CODE 5 (`0xA0050000`, 28,902 B, 2074 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 3514 | `combatmap` | 65 |
| `0x0DBE` | 290 | `combatupdate` | 46 |
| `0x0EE0` | 2276 | `combatupdate2` | 47 |
| `0x17C4` | 344 | `fastplot` | 48 |
| `0x191C` | 2212 | `fileprep` | 49 |
| `0x21C0` | 150 | `loaddoor` | - |
| `0x2256` | 158 | `loaddoor2` | 50 |
| `0x22F4` | 102 | `savedoor2` | - |
| `0x235A` | 502 | `flashmessage` | 51 |
| `0x2550` | 760 | `getbattleorder` | 52 |
| `0x2848` | 992 | `getchoice` | 53 |
| `0x2C28` | 746 | `getnumspells` | 54 |
| `0x2F12` | 804 | `getrange` | 55 |
| `0x3236` | 2198 | `getscroll` | 56 |
| `0x3ACC` | 28 | `getselection` | 57 |
| `0x3AE8` | 4464 | `getup` | 58 |
| `0x4C58` | 224 | `getword` | 59 |
| `0x4D38` | 652 | `Gender` | 60 |
| `0x4FC4` | 6318 | `HandleMenuChoice` | 64 |
| `0x6872` | 398 | `heal` | 61 |
| `0x6A00` | 1636 | `iconselect` | 62 |
| `0x7064` | 130 | `inwindow` | 63 |

## CODE 6 (`0xA0060000`, 24,282 B, 1601 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 10640 | `items` | 79 |
| `0x2994` | 1726 | `killbody` | 66 |
| `0x3052` | 1960 | `levelup` | 67 |
| `0x37FA` | 4242 | `loadsavedgame` | 68 |
| `0x488C` | 156 | `loadlog` | 69 |
| `0x4928` | 300 | `savelog` | 70 |
| `0x4A54` | 252 | `loaditem` | 71 |
| `0x4B50` | 308 | `loadland` | 72 |
| `0x4C84` | 370 | `loadpixmap` | 73 |
| `0x4DF6` | 140 | `loadspell2` | 74 |
| `0x4E82` | 66 | `loadspell` | 75 |
| `0x4EC4` | 2106 | `makescroll` | 76 |
| `0x56FE` | 404 | `fastplotmap` | - |
| `0x5892` | 264 | `setspellsmenu` | 77 |
| `0x599A` | 1344 | `showmap` | 78 |

## CODE 7 (`0xA0070000`, 24,252 B, 1815 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 346 | `modify` | 84 |
| `0x015E` | 156 | `cancast` | 85 |
| `0x01FA` | 338 | `itemcost` | - |
| `0x034C` | 5966 | `moveicon` | 80 |
| `0x1A9A` | 364 | `moveparty` | 81 |
| `0x1C06` | 658 | `scrolltext` | 82 |
| `0x1E98` | 16420 | `newland` | 83 |

## CODE 8 (`0xA0080000`, 26,454 B, 1896 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 1616 | `movemonster` | 109 |
| `0x0654` | 986 | `Name` | 86 |
| `0x16CE` | 86 | `number` | 88 |
| `0x1724` | 5744 | `partyselect` | 89 |
| `0x2D94` | 590 | `partyloss` | 90 |
| `0x2FE2` | 302 | `placemonster` | 91 |
| `0x3110` | 86 | `ploticon` | 92 |
| `0x3166` | 56 | `ploticon3` | 93 |
| `0x319E` | 468 | `plotitem` | 94 |
| `0x3372` | 326 | `plotportrait` | 95 |
| `0x34B8` | 280 | `updateport` | 96 |
| `0x35D0` | 206 | `addcharlist` | 97 |
| `0x369E` | 304 | `deletechar` | 98 |
| `0x37CE` | 222 | `poolmoney` | 99 |
| `0x38AC` | 1636 | `pickportrait` | 100 |
| `0x3F10` | 826 | `picklock` | 101 |
| `0x424A` | 468 | `yesno` | 102 |
| `0x441E` | 570 | `choice2` | 103 |
| `0x4658` | 736 | `pickrace` | 104 |
| `0x4938` | 956 | `reduce` | 105 |
| `0x4CF4` | 722 | `pickclass` | 106 |
| `0x4FC6` | 898 | `removeitem` | 107 |
| `0x5348` | 1090 | `resist` | - |
| `0x578A` | 4044 | `resolvespell` | 108 |

## CODE 9 (`0xA0090000`, 16,432 B, 1040 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 2992 | `savegame` | 134 |
| `0x0BB4` | 278 | `saveland` | 135 |
| `0x0CCA` | 488 | `direction` | 136 |
| `0x0EB2` | 200 | `order` | 137 |
| `0x0F7A` | 188 | `save_0b38` | 110 |
| `0x1036` | 736 | `shoploop` | 111 |
| `0x1316` | 2684 | `initscenario` | 112 |
| `0x1D92` | 288 | `dividemoney` | 113 |
| `0x1EB2` | 56 | `Rand` | 114 |
| `0x1EEA` | 78 | `DialogNumLong` | 115 |
| `0x1F38` | 80 | `DialogNum` | 116 |
| `0x1F88` | 50 | `DialogStr` | 117 |
| `0x1FBA` | 202 | `seg09_15ae` | 118 |
| `0x2084` | 410 | `scatter` | 119 |
| `0x221E` | 70 | `checkdemo` | 120 |
| `0x2264` | 1364 | `shareware` | 121 |
| `0x27B8` | 138 | `checkscenarios` | 122 |
| `0x2842` | 100 | `showcharge2` | 123 |
| `0x28A6` | 982 | `showpartyinfo` | 124 |
| `0x2C7C` | 476 | `showmoninfo` | 125 |
| `0x2E58` | 448 | `showresult` | 126 |
| `0x3018` | 106 | `seg09_2396` | 127 |
| `0x3082` | 924 | `openshop` | 128 |
| `0x341E` | 268 | `showspecial` | 129 |
| `0x352A` | 1270 | `iteminfo` | 130 |
| `0x3A20` | 326 | `drawspellfields` | 131 |
| `0x3B66` | 590 | `showtargets` | 132 |
| `0x3DB4` | 636 | `warn` | 133 |

## CODE 10 (`0xA00A0000`, 31,276 B, 2068 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0516` | 2944 | `showresults` | 140 |
| `0x1096` | 520 | `showspellinfo` | 141 |
| `0x129E` | 834 | `spellinfoupdate` | 142 |
| `0x15E0` | 1354 | `ShowStats` | 143 |
| `0x1B2A` | 446 | `showtargets_10` | 144 |
| `0x1CE8` | 1772 | `spelllist` | 145 |
| `0x23D4` | 606 | `spelleffect` | 146 |
| `0x2632` | 5582 | `Spellselect` | 147 |
| `0x3C00` | 1428 | `spelltargets` | 148 |
| `0x4194` | 2604 | `swap` | 149 |
| `0x4BC0` | 226 | `takegold` | 150 |
| `0x4CA2` | 2598 | `temple` | 151 |
| `0x56C8` | 660 | `textbox` | 152 |
| `0x595C` | 2246 | `timeclick` | 153 |
| `0x6222` | 512 | `updatewalls` | 154 |
| `0x6422` | 124 | `plotwall` | - |
| `0x649E` | 3766 | `threed` | 155 |
| `0x7354` | 316 | `tickcheck` | 156 |
| `0x7490` | 288 | `updatetorch` | 157 |
| `0x75B0` | 120 | `downbutton` | 159 |
| `0x7628` | 136 | `upbutton` | 158 |
| `0x76B0` | 274 | `finddxdy` | 160 |
| `0x77C2` | 258 | `toweap` | 162 |
| `0x78C4` | 66 | `tomissle` | 163 |
| `0x7906` | 294 | `missileset` | 161 |

## CODE 11 (`0xA00B0000`, 19,638 B, 1332 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 70 | `getversion` | 199 |
| `0x004A` | 1488 | `MenuInit` | 197 |
| `0x061A` | 954 | `updatemonstermenu` | 198 |
| `0x09D4` | 116 | `getexp` | 164 |
| `0x0A48` | 68 | `cleartarget` | 165 |
| `0x0A8C` | 30 | `pict` | 166 |
| `0x0AAA` | 32 | `string` | 167 |
| `0x0ACA` | 102 | `loadextracode` | 168 |
| `0x0B30` | 40 | `tween` | - |
| `0x0B58` | 44 | `twixt` | 170 |
| `0x0B84` | 44 | `randrange` | 171 |
| `0x0BB0` | 292 | `updateprep` | 172 |
| `0x0CD4` | 752 | `movecalc` | 173 |
| `0x0FC4` | 522 | `getcharrange` | 174 |
| `0x11CE` | 74 | `GetDialogNum` | 175 |
| `0x1218` | 334 | `xy` | 176 |
| `0x1366` | 414 | `savechar` | 177 |
| `0x1504` | 82 | `setfiletype` | 178 |
| `0x1556` | 184 | `setfilekind` | - |
| `0x160E` | 146 | `calcw` | 179 |
| `0x16A0` | 1786 | `scrollitems` | 180 |
| `0x1D9A` | 968 | `scratch` | 169 |
| `0x2162` | 600 | `scratch2` | 181 |
| `0x23BA` | 238 | `updatemoney` | 182 |
| `0x24A8` | 274 | `updatearrow` | 183 |
| `0x25BA` | 322 | `updatebooty` | 184 |
| `0x26FC` | 1152 | `updatechar` | 196 |
| `0x2B7C` | 972 | `updatecharinfo` | 185 |
| `0x2F48` | 578 | `updatecharshort` | 186 |
| `0x318A` | 890 | `updatecontrols` | 187 |
| `0x3504` | 402 | `updatefat` | 188 |
| `0x3696` | 428 | `updateitems` | 189 |
| `0x3842` | 142 | `updatelight` | 190 |
| `0x38D0` | 338 | `updatepictbox` | 191 |
| `0x3A22` | 734 | `updatespec` | 192 |
| `0x3D00` | 304 | `updatespell` | 193 |
| `0x3E30` | 1740 | `viewcharacter` | 194 |
| `0x44FC` | 1978 | `wear` | 195 |

## CODE 12 (`0xA00C0000`, 12,028 B, 886 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 4026 | `ToolBoxInit` | 200 |
| `0x0FBE` | 206 | `realmz_main` | 202 |
| `0x108C` | 284 | `MainLoop` | 203 |
| `0x11A8` | 502 | `HandleEvent` | - |
| `0x139E` | 616 | `selectportrait` | 204 |
| `0x1606` | 350 | `newcharacter` | 205 |
| `0x1764` | 824 | `openmain` | 206 |
| `0x1A9C` | 1098 | `mainloop2` | 207 |
| `0x1EE6` | 210 | `updatemain` | 208 |
| `0x1FB8` | 428 | `allocbuffers` | - |
| `0x2324` | 274 | `checksave` | 213 |
| `0x2436` | 1108 | `initbuffers` | 214 |
| `0x288A` | 158 | `drawline` | 215 |
| `0x2928` | 424 | `quitgame` | 216 |
| `0x2AD0` | 38 | `makepath` | 217 |
| `0x2AF6` | 118 | `saveback` | 209 |
| `0x2B6C` | 144 | `restoreback` | 211 |
| `0x2BFC` | 362 | `openscenario` | 218 |
| `0x2D66` | 74 | `quiet` | 219 |
| `0x2DB0` | 332 | `sound` | 201 |

## CODE 14 (`0xA00E0000`, 19,036 B, 1167 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 2332 | `beast` | 271 |
| `0x0920` | 700 | `buildmonster` | 254 |
| `0x0BDC` | 1736 | `GWorldInit` | 255 |
| `0x12A4` | 108 | `HideMenuBar` | 256 |
| `0x1310` | 28 | `ShowMenuBar` | 257 |
| `0x132C` | 202 | `updatecompass` | 258 |
| `0x13F6` | 522 | `UpdateWindow` | 259 |
| `0x1600` | 1406 | `Render` | 261 |
| `0x1B7E` | 3398 | `SetViewVariables` | 260 |
| `0x28C4` | 998 | `music` | 262 |
| `0x2CAA` | 86 | `selectmusic` | 263 |
| `0x2D00` | 60 | `Copy_Part_Of_String` | - |
| `0x2D3C` | 176 | `printstat` | - |
| `0x2DEC` | 2712 | `orderform` | 264 |
| `0x3884` | 34 | `getappname` | 265 |
| `0x38A6` | 538 | `savepref` | 266 |
| `0x3AC0` | 548 | `getpref` | 268 |
| `0x3CE4` | 274 | `checkserial` | 269 |
| `0x3DF6` | 160 | `createpref` | - |
| `0x3E96` | 272 | `openpref` | 267 |
| `0x3FA6` | 2742 | `preferences` | 270 |

## CODE 15 (`0xA00F0000`, 10,804 B, 559 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 1946 | `bodycount` | 302 |
| `0x079E` | 316 | `monsterupdate` | - |
| `0x08DA` | 176 | `updatenpcmenu` | 303 |
| `0x098A` | 614 | `cansee` | 272 |
| `0x0BF0` | 592 | `cansee2` | 273 |
| `0x0E40` | 4982 | `combatsetup` | 274 |
| `0x21B6` | 356 | `destroymonster` | 275 |
| `0x231A` | 86 | `emptyque` | 276 |
| `0x2370` | 74 | `lookupicon` | 277 |
| `0x23BA` | 28 | `CtoPstr_glue` | 300 |
| `0x23D6` | 26 | `PtoCstr_glue` | 299 |
| `0x23F0` | 526 | `Gestalt_glue` | 278 |
| `0x25FE` | 14 | `GetPtrSize_glue` | 279 |
| `0x260C` | 20 | `NGetTrapAddress_glue` | 280 |
| `0x2620` | 18 | `PBControl_glue` | 281 |
| `0x2632` | 18 | `PBStatus_glue` | 282 |
| `0x2644` | 64 | `FSOpen_glue` | 283 |
| `0x2684` | 26 | `FSClose_glue` | 284 |
| `0x269E` | 72 | `FSRead_glue` | 285 |
| `0x26E6` | 66 | `GetVInfo_glue` | 286 |
| `0x2728` | 54 | `GetFInfo_glue` | 287 |
| `0x275E` | 34 | `GetVol_glue` | 288 |
| `0x2780` | 32 | `SetVol_glue` | 289 |
| `0x27A0` | 58 | `SetFInfo_glue` | 290 |
| `0x27DA` | 34 | `GetEOF_glue` | 291 |
| `0x27FC` | 38 | `SetFPos_glue` | 292 |
| `0x2822` | 44 | `SetSoundVol_glue` | 293 |
| `0x284E` | 6 | `GetSoundVol_glue` | 294 |
| `0x2854` | 20 | `StringToNum_glue` | 295 |
| `0x2868` | 18 | `NumToString_glue` | 296 |
| `0x287A` | 22 | `HandToHand_glue` | 297 |
| `0x2890` | 70 | `GetIndString_glue` | 298 |
| `0x28D6` | 350 | `FindFolder_glue` | 301 |

## CODE 16 (`0xA0100000`, 18,932 B, 9 CRELs)

| Offset | Size (B) | Function | JT |
|---|---:|---|---:|
| `0x0004` | 62 | `DoVolSlide` | - |
| `0x0042` | 106 | `CheckPeriod` | - |
| `0x00AC` | 1506 | `SetUpEffect` | - |
| `0x068E` | 168 | `InitMixBuf` | - |
| `0x0736` | 60 | `CloseMixBuf` | - |
| `0x0772` | 386 | `SampleInt8Stereo16` | - |
| `0x08F4` | 390 | `SampleInt16Stereo16` | - |
| `0x0A7A` | 152 | `DirectSaveStereo16` | - |
| `0x0B12` | 374 | `SampleInt8Stereo8` | - |
| `0x0C88` | 386 | `SampleInt16Stereo8` | - |
| `0x0E0A` | 130 | `DirectSaveStereo8` | - |
| `0x0E8C` | 64 | `GetMADCommand` | - |
| `0x0ECC` | 182 | `CleanDriver` | 314 |
| `0x0F82` | 1738 | `RInitMusic` | 306 |
| `0x164C` | 28 | `MADLoadMusicPtr` | - |
| `0x1668` | 92 | `MADLoadMusicFile_to_Reset` | 310 |
| `0x16C4` | 84 | `MADInitLibrary_helper1` | 307 |
| `0x1718` | 64 | `MADInitLibrary_helper2` | 308 |
| `0x1758` | 260 | `MADInitLibrary_helper3` | 309 |
| `0x185C` | 152 | `MADDisposeMusic` | 312 |
| `0x18F4` | 64 | `MIDINoteOff` | - |
| `0x1934` | 76 | `MIDINoteOn` | - |
| `0x1980` | 266 | `InitVolTable` | - |
| `0x1B6E` | 240 | `InitFreqTable` | - |
| `0x1C5E` | 244 | `MADPlaySoundData` | - |
| `0x1D52` | 708 | `MADReadNote` | - |
| `0x2016` | 70 | `MADAttachDriver` | 311 |
| `0x205C` | 194 | `DecompressMAD1` | - |
| `0x211E` | 174 | `CompressMAD1` | - |
| `0x21CC` | 110 | `MACEExpand` | - |
| `0x223A` | 12 | `MADIdentity` | - |
| `0x2246` | 814 | `MADLoadMusic` | - |
| `0x2574` | 192 | `AWACInterrupt` | - |
| `0x2634` | 92 | `VBLSoundProc` | 315 |
| `0x2690` | 474 | `MADDirectSave` | - |
| `0x286A` | 44 | `ClearSoundVector` | - |
| `0x2896` | 36 | `InitVBLTask0` | - |
| `0x28BA` | 52 | `InitVBLTask` | - |
| `0x28EE` | 34 | `KillVBLTask` | - |
| `0x2910` | 158 | `InstallVBLTask_CopyASCMono` | - |
| `0x29AE` | 288 | `SampleInt16_8` | - |
| `0x2ACE` | 332 | `SampleInt16_16` | - |
| `0x2C1A` | 140 | `Sampler16Stereo` | - |
| `0x2CA6` | 326 | `SampleInt16Multi_8` | - |
| `0x2DEC` | 364 | `SampleInt16Multi_16` | - |
| `0x303A` | 264 | `SampleInt8_8` | - |
| `0x3142` | 278 | `SampleInt8_16` | - |
| `0x3258` | 278 | `SampleInt8Multi_8` | - |
| `0x336E` | 290 | `SampleInt8Multi_16` | - |
| `0x3490` | 50 | `SampleInt8` | - |
| `0x3610` | 96 | `CloseSndChannel` | - |
| `0x3670` | 54 | `OpenSndChannel` | - |
| `0x36A6` | 34 | `GetSoundHeaderLen` | - |
| `0x36C8` | 266 | `StartDoubleBuffer` | - |
| `0x37D2` | 60 | `StopDoubleBuffer` | - |
| `0x380E` | 390 | `NoteTickUpdate` | - |
| `0x3994` | 54 | `Interpolate8Mono` | - |
| `0x39CA` | 54 | `Interpolate8Stereo` | - |
| `0x3A00` | 48 | `Interpolate16Stereo` | - |
| `0x3A30` | 1230 | `MyDoubleBackProc` | 304 |
| `0x3EFE` | 50 | `FindNoteFromPeriod` | - |
| `0x3F30` | 106 | `LoadMODFile` | - |
| `0x3F9A` | 68 | `GetMODCommandPtr` | - |
| `0x3FDE` | 1260 | `ConvertMODToMAD` | 305 |
| `0x44CA` | 928 | `ConvertMADToMOD` | - |
| `0x486A` | 78 | `fade_gamma` | 316 |
| `0x48B8` | 258 | `show_splash` | 317 |
