# Realmz 2.4 — Function Map

Segment and function map for **Realmz 2.4** (`belowA5 = 201,422 B`, `DATA 0 = 16,964 B`, `292` JT entries, `15` CODE segments).

| Segment | Base VAddr | Size (B) | JT Entries | CRELs | Mapped Funcs | Notes |
|---:|---|---:|---:|---:|---:|---|
| CODE 2 | 0xA0020000 | 30,554 | 8 | 1616 | 10 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 3 | 0xA0030000 | 29,996 | 18 | 2329 | 20 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 4 | 0xA0040000 | 32,562 | 11 | 2435 | 14 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 5 | 0xA0050000 | 27,404 | 21 | 1989 | 20 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 6 | 0xA0060000 | 23,176 | 14 | 1529 | 16 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 7 | 0xA0070000 | 32,252 | 23 | 2307 | 30 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 8 | 0xA0080000 | 22,824 | 23 | 1625 | 22 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 9 | 0xA0090000 | 15,788 | 28 | 1002 | 27 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 10 | 0xA00A0000 | 30,036 | 25 | 1950 | 25 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 11 | 0xA00B0000 | 13,810 | 19 | 960 | 26 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 12 | 0xA00C0000 | 10,976 | 19 | 830 | 26 | Core game segment (1:1 with 2.0.4 layout + 2.4 updates) |
| CODE 14 | 0xA00E0000 | 26,984 | 18 | 857 | 1 | PlayerPRO / MAD1 music driver (new in 2.4) |
| CODE 15 | 0xA00F0000 | 4,660 | 26 | 155 | 5 | 3D GWorld renderer (from 2.0.4 CODE 17) + MacTraps glue |
| **Total** | — | **301,022** | **253** | **19584** | **242** | Excludes CODE 1 (1,234 B) & CODE 13 ANSI (25,500 B) |

## CODE 2 (0xA0020000, 30,554 bytes, 10 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `actionpicker` | exact | versions/2.4/src/code02_a_segment.c + versions/2.4/src/code02_a_part2.c |
| 2 | `attack` | exact | versions/2.4/src/code02_a_segment.c + versions/2.4/src/code02_a_part2.c |
| 3 | `attack2` | pcrel_exact | versions/2.4/src/code02_a_segment.c + versions/2.4/src/code02_a_part2.c |
| 4 | `beast` | exact | versions/2.4/src/code02_a_segment.c + versions/2.4/src/code02_a_part2.c |
| 5 | `bodyfield` | semantic_exact | versions/2.4/src/code02_a_segment.c + versions/2.4/src/code02_a_part2.c |
| 6 | `bodyground` | semantic_exact | versions/2.4/src/code02_a_segment.c + versions/2.4/src/code02_a_part2.c |
| 7 | `booty` | semantic_exact | versions/2.4/src/code02_b_segment.c + versions/2.4/src/code02_b_part2.c |
| 8 | `updatebootymoney` | exact | versions/2.4/src/code02_b_segment.c + versions/2.4/src/code02_b_part2.c |
| 9 | `buttonchoice` | semantic_exact | versions/2.4/src/code02_b_segment.c + versions/2.4/src/code02_b_part2.c |
| 10 | `cansee` | exact | versions/2.4/src/code02_b_segment.c + versions/2.4/src/code02_b_part2.c |

## CODE 3 (0xA0030000, 29,996 bytes, 20 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `castspell` | semantic_exact | versions/2.4/src/code03_a_segment.c |
| 2 | `showspelllist` | exact | versions/2.4/src/code03_a_segment.c |
| 3 | `centerpict` | semantic_exact | versions/2.4/src/code03_a_segment.c |
| 4 | `centerfield` | semantic_exact | versions/2.4/src/code03_a_segment.c |
| 5 | `centerpict` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 6 | `nexttarget` | pcrel_exact | versions/2.4/src/code03_b_segment.c |
| 7 | `change` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 8 | `checkforenemy` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 9 | `checkforsecret` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 10 | `checkfortype` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 11 | `checkkeypad` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 12 | `checkmoney` | exact | versions/2.4/src/code03_b_segment.c |
| 13 | `checkrange` | exact | versions/2.4/src/code03_b_segment.c |
| 14 | `checkforitem` | semantic_exact | versions/2.4/src/code03_b_segment.c |
| 15 | `shopchoice` | semantic_exact | versions/2.4/src/code03_c_segment.c |
| 16 | `chooseclass` | exact | versions/2.4/src/code03_c_segment.c |
| 17 | `collide` | semantic_exact | versions/2.4/src/code03_c_segment.c |
| 18 | `combat` | semantic_exact | versions/2.4/src/code03_d_segment.c |
| 19 | `combaterror` | exact | versions/2.4/src/code03_c_segment.c |
| 20 | `combatmap` | semantic_exact | versions/2.4/src/code03_c_segment.c |

## CODE 4 (0xA0040000, 32,562 bytes, 14 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `combatinfo` | pcrel_exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 2 | `checkdelay` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 3 | `combatchoice` | pcrel_exact | versions/2.4/src/code04_a_segment.c |
| 4 | `combatsetup` | semantic_exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 5 | `combatupdate` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 6 | `combatupdate2` | semantic_exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 7 | `compactitems` | semantic_exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 8 | `delay` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 9 | `Display` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 10 | `drawbody` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 11 | `dropitem` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 12 | `thiefenc` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 13 | `encounter` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |
| 14 | `encounter2` | exact | versions/2.4/src/code04_b_segment.c + versions/2.4/src/code04_b_part2.c |

## CODE 5 (0xA0050000, 27,404 bytes, 20 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `fastplot` | exact | versions/2.4/src/code05_a_segment.c |
| 2 | `fileprep` | exact | versions/2.4/src/code05_a_segment.c |
| 3 | `flashrange` | exact | versions/2.4/src/code05_a_segment.c |
| 4 | `loaddoor` | exact | versions/2.4/src/code05_a_segment.c |
| 5 | `loaddoor2` | exact | versions/2.4/src/code05_a_segment.c |
| 6 | `savedoor2` | exact | versions/2.4/src/code05_a_segment.c |
| 7 | `flashmessage` | exact | versions/2.4/src/code05_a_segment.c |
| 8 | `getbattleorder` | exact | versions/2.4/src/code05_a_segment.c |
| 9 | `getchoice` | exact | versions/2.4/src/code05_a_segment.c |
| 10 | `getnumspells` | semantic_exact | versions/2.4/src/code05_a_segment.c |
| 11 | `getrange` | semantic_exact | versions/2.4/src/code05_a_segment.c |
| 12 | `getscroll` | exact | versions/2.4/src/code05_a_segment.c |
| 13 | `getselection` | exact | versions/2.4/src/code05_a_segment.c |
| 14 | `getup` | semantic_exact | versions/2.4/src/code05_b_segment.c |
| 15 | `getword` | exact | versions/2.4/src/code05_c_segment.c |
| 16 | `Gender` | exact | versions/2.4/src/code05_c_segment.c |
| 17 | `HandleMenuChoice` | semantic_exact | versions/2.4/src/code05_c_segment.c |
| 18 | `heal` | exact | versions/2.4/src/code05_c_segment.c |
| 19 | `iconselect` | exact | versions/2.4/src/code05_c_segment.c |
| 20 | `inwindow` | exact | versions/2.4/src/code05_c_segment.c |

## CODE 6 (0xA0060000, 23,176 bytes, 16 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `items` | semantic_exact | versions/2.4/src/code06_a_segment.c |
| 2 | `iteminfo` | semantic_exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 3 | `killbody` | semantic_exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 4 | `levelup` | semantic_exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 5 | `loadsavedgame` | semantic_exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 6 | `loadlog` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 7 | `savelog` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 8 | `loaditem` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 9 | `loadland` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 10 | `loadpixmap` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 11 | `loadspell2` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 12 | `loadspell` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 13 | `makescroll` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 14 | `fastplotmap` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 15 | `setspellsmenu` | exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |
| 16 | `showmap` | semantic_exact | versions/2.4/src/code06_b_segment.c + versions/2.4/src/code06_b_part2.c |

## CODE 7 (0xA0070000, 32,252 bytes, 30 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `getexp` | semantic_exact | versions/2.4/src/code07_a_segment.c |
| 2 | `cleartarget` | exact | versions/2.4/src/code07_a_segment.c |
| 3 | `pict` | exact | versions/2.4/src/code07_a_segment.c |
| 4 | `string` | exact | versions/2.4/src/code07_a_segment.c |
| 5 | `loadextracode` | pcrel_exact | versions/2.4/src/code07_a_segment.c |
| 6 | `tween` | exact | versions/2.4/src/code07_a_segment.c |
| 7 | `twixt` | exact | versions/2.4/src/code07_a_segment.c |
| 8 | `randrange` | exact | versions/2.4/src/code07_a_segment.c |
| 9 | `updateprep` | exact | versions/2.4/src/code07_a_segment.c |
| 10 | `movecalc` | exact | versions/2.4/src/code07_a_segment.c |
| 11 | `strength` | exact | versions/2.4/src/code07_a_segment.c |
| 12 | `getcharrange` | semantic_exact | versions/2.4/src/code07_a_segment.c |
| 13 | `GetDialogNum` | exact | versions/2.4/src/code07_a_segment.c |
| 14 | `xy` | exact | versions/2.4/src/code07_a_segment.c |
| 15 | `preferences` | pcrel_exact | versions/2.4/src/code07_a_segment.c |
| 16 | `savechar` | semantic_exact | versions/2.4/src/code07_a_segment.c |
| 17 | `setfiletype` | exact | versions/2.4/src/code07_a_segment.c |
| 18 | `setfilekind` | exact | versions/2.4/src/code07_a_segment.c |
| 19 | `calcw` | semantic_exact | versions/2.4/src/code07_a_segment.c |
| 20 | `scrollitems` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 21 | `scratch` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 22 | `modify` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 23 | `cancast` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 24 | `itemcost` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 25 | `moveicon` | pcrel_exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 26 | `movemonster` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 27 | `moveparty` | exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 28 | `Name` | pcrel_exact | versions/2.4/src/code07_b_segment.c + versions/2.4/src/code07_b_part2.c |
| 29 | `newcharacter` | semantic_exact | versions/2.4/src/code07_c_segment.c + versions/2.4/src/code07_c_part2.c |
| 30 | `newland` | semantic_exact | versions/2.4/src/code07_c_segment.c + versions/2.4/src/code07_c_part2.c |

## CODE 8 (0xA0080000, 22,824 bytes, 22 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `number` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 2 | `partyselect` | pcrel_exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 3 | `partyloss` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 4 | `placemonster` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 5 | `ploticon` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 6 | `ploticon3` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 7 | `plotitem` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 8 | `plotportrait` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 9 | `updateport` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 10 | `addcharlist` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 11 | `deletechar` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 12 | `poolmoney` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 13 | `pickportrait` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 14 | `picklock` | semantic_exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 15 | `yesno` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 16 | `choice2` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 17 | `pickrace` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 18 | `reduce` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 19 | `pickclass` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 20 | `removeitem` | exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 21 | `resist` | semantic_exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |
| 22 | `resolvespell` | pcrel_exact | versions/2.4/src/code08_segment.c + versions/2.4/src/code08_part2.c |

## CODE 9 (0xA0090000, 15,788 bytes, 27 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `savegame` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 2 | `saveland` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 3 | `direction` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 4 | `order` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 5 | `save_0b38` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 6 | `shoploop` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 7 | `initscenario` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 8 | `dividemoney` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 9 | `Rand` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 10 | `DialogNumLong` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 11 | `DialogNum` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 12 | `DialogStr` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 13 | `seg09_15ae` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 14 | `scatter` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 15 | `checkdemo` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 16 | `shareware` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 17 | `showcharge` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 18 | `showcharge2` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 19 | `showpartyinfo` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 20 | `showmoninfo` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 21 | `showresult` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 22 | `seg09_2396` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 23 | `openshop` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 24 | `showspecial` | pcrel_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 25 | `drawspellfields` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 26 | `showtargets` | semantic_exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |
| 27 | `warn` | exact | versions/2.4/src/code09_segment.c + versions/2.4/src/code09_part2.c |

## CODE 10 (0xA00A0000, 30,036 bytes, 25 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `showresults` | exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 2 | `showspellinfo` | exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 3 | `spellinfoupdate` | exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 4 | `ShowStats` | exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 5 | `showtargets_10` | semantic_exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 6 | `spelllist` | pcrel_exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 7 | `spelleffect` | exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 8 | `Spellselect` | semantic_exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 9 | `spelltargets` | exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 10 | `swap` | pcrel_exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 11 | `takegold` | semantic_exact | versions/2.4/src/code10_a_segment.c + versions/2.4/src/code10_a_part2.c |
| 12 | `temple` | pcrel_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 13 | `textbox` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 14 | `timeclick` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 15 | `updatewalls` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 16 | `plotwall` | exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 17 | `threed` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 18 | `tickcheck` | exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 19 | `updatetorch` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 20 | `downbutton` | exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 21 | `upbutton` | exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 22 | `finddxdy` | pcrel_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 23 | `toweap` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 24 | `tomissle` | semantic_exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |
| 25 | `missileset` | exact | versions/2.4/src/code10_b_segment.c + versions/2.4/src/code10_b_part2.c |

## CODE 11 (0xA00B0000, 13,810 bytes, 26 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `SetupFade` | exact | versions/2.4/src/code11_a_segment.c |
| 2 | `CalcFadeStep` | exact | versions/2.4/src/code11_a_segment.c |
| 3 | `FadeOut` | exact | versions/2.4/src/code11_a_segment.c |
| 4 | `FadeIn` | exact | versions/2.4/src/code11_a_segment.c |
| 5 | `FadeBlack` | exact | versions/2.4/src/code11_a_segment.c |
| 6 | `CleanupFade` | exact | versions/2.4/src/code11_a_segment.c |
| 7 | `FadeScreen` | exact | versions/2.4/src/code11_a_segment.c |
| 8 | `getversion` | exact | versions/2.4/src/code11_a_segment.c |
| 9 | `MenuInit` | exact | versions/2.4/src/code11_a_segment.c |
| 10 | `updatemonstermenu` | exact | versions/2.4/src/code11_a_segment.c |
| 11 | `updatemoney` | exact | versions/2.4/src/code11_a_segment.c |
| 12 | `updatearrow` | exact | versions/2.4/src/code11_a_segment.c |
| 13 | `updatebooty` | exact | versions/2.4/src/code11_a_segment.c |
| 14 | `updatechar` | pcrel_exact | versions/2.4/src/code11_b_segment.c |
| 15 | `updatecharinfo` | exact | versions/2.4/src/code11_b_segment.c |
| 16 | `updatecharshort` | pcrel_exact | versions/2.4/src/code11_b_segment.c |
| 17 | `updatecontrols` | exact | versions/2.4/src/code11_b_segment.c |
| 18 | `updatefat` | exact | versions/2.4/src/code11_b_segment.c |
| 19 | `updateitems` | semantic_exact | versions/2.4/src/code11_b_segment.c |
| 20 | `updatelight` | exact | versions/2.4/src/code11_b_segment.c |
| 21 | `updatepictbox` | exact | versions/2.4/src/code11_b_segment.c |
| 22 | `updatespec` | semantic_exact | versions/2.4/src/code11_b_segment.c |
| 23 | `updatespell` | exact | versions/2.4/src/code11_b_segment.c |
| 24 | `viewcharacter` | exact | versions/2.4/src/code11_b_segment.c |
| 25 | `wear` | semantic_exact | versions/2.4/src/code11_b_segment.c |
| 26 | `setfree` | exact | versions/2.4/src/code11_b_segment.c |

## CODE 12 (0xA00C0000, 10,976 bytes, 26 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `ToolBoxInit` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 2 | `realmz_main` | pcrel_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 3 | `MainLoop` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 4 | `HandleEvent` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 5 | `showgold` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 6 | `selectportrait` | pcrel_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 7 | `newcharacter` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 8 | `openmain` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 9 | `mainloop2` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 10 | `updatemain` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 11 | `allocbuffers` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 12 | `drawparty` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 13 | `updatepartyselect` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 14 | `centeronwho` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 15 | `memout` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 16 | `checksave` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 17 | `checkstat` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 18 | `initbuffers` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 19 | `drawline` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 20 | `quitgame` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 21 | `makepath` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 22 | `saveback` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 23 | `restoreback` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 24 | `openscenario` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 25 | `quiet` | exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |
| 26 | `sound` | semantic_exact | versions/2.4/src/code12_segment.c + versions/2.4/src/code12_part2.c |

## CODE 14 (0xA00E0000, 26,984 bytes, 1 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `PlayerPRO_MAD1_Driver` | library_identified | CODE 14 (PlayerPRO / MAD1 MOD music driver, 18 JT entries, 55 LINK.W frames) |

## CODE 15 (0xA00F0000, 4,660 bytes, 5 mapped entries)

| # | Function | Status | Source |
|---:|---|---|---|
| 1 | `updatecompass` | exact | versions/2.4/src/code17_segment.c |
| 2 | `UpdateWindow` | exact | versions/2.4/src/code17_segment.c |
| 3 | `Render` | exact | versions/2.4/src/code17_segment.c |
| 4 | `SetViewVariables` | semantic_exact | versions/2.4/src/code17_segment.c |
| 5 | `GWorldInit` | exact | versions/2.4/src/code17_segment.c |
