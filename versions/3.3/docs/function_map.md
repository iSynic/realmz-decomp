# Realmz 3.3 — Verified Function Map

Complete verified function map across all 14 game CODE segments in Realmz 3.3, generated from `versions/3.3/docs/match_progress.json`.

| Segment | Base VAddr | Size (B) | Functions | Exact 100% | PC-rel Exact | Semantic |
|---:|---|---:|---:|---:|---:|---:|
| CODE 2 | 0xA0020000 | 30,478 | 10 | 4 | 0 | 6 |
| CODE 3 | 0xA0030000 | 24,868 | 19 | 5 | 1 | 13 |
| CODE 4 | 0xA0040000 | 30,492 | 9 | 5 | 1 | 3 |
| CODE 5 | 0xA0050000 | 29,384 | 23 | 16 | 1 | 6 |
| CODE 6 | 0xA0060000 | 24,384 | 15 | 10 | 0 | 5 |
| CODE 7 | 0xA0070000 | 24,286 | 7 | 6 | 0 | 1 |
| CODE 8 | 0xA0080000 | 27,252 | 25 | 15 | 3 | 7 |
| CODE 9 | 0xA0090000 | 16,624 | 28 | 13 | 1 | 14 |
| CODE 10 | 0xA00A0000 | 30,266 | 25 | 11 | 4 | 10 |
| CODE 11 | 0xA00B0000 | 22,728 | 53 | 25 | 17 | 11 |
| CODE 12 | 0xA00C0000 | 11,548 | 18 | 6 | 4 | 8 |
| CODE 14 | 0xA00E0000 | 18,548 | 19 | 10 | 1 | 8 |
| CODE 15 | 0xA00F0000 | 16,906 | 35 | 4 | 0 | 31 |
| CODE 16 | 0xA0100000 | 27,148 | 91 | 9 | 9 | 73 |
| **Total** | — | **334,912** | **377** | **139** | **42** | **196** |

## CODE 2 (0xA0020000, 30,478 bytes, 10 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | actionpicker | 0xa0020004 | 0x0004 | 940 | exact | versions/3.3/src/code02_a_segment.c + versions/3.3/src/code02_a_part2.c |
| 2 | attack | 0xa00203b0 | 0x03B0 | 3440 | semantic_exact | versions/3.3/src/code02_a_segment.c + versions/3.3/src/code02_a_part2.c |
| 3 | attack2 | 0xa0021120 | 0x1120 | 9022 | semantic_exact | versions/3.3/src/code02_a_segment.c + versions/3.3/src/code02_a_part2.c |
| 4 | bodyfield | 0xa002345e | 0x345E | 370 | exact | versions/3.3/src/code02_a_segment.c + versions/3.3/src/code02_a_part2.c |
| 5 | bodyground | 0xa00235d0 | 0x35D0 | 346 | semantic_exact | versions/3.3/src/code02_a_segment.c + versions/3.3/src/code02_a_part2.c |
| 6 | updatebootymoney | 0xa002372a | 0x372A | 254 | exact | versions/3.3/src/code02_b_segment.c + versions/3.3/src/code02_b_part2.c |
| 7 | booty | 0xa0023828 | 0x3828 | 12952 | semantic_exact | versions/3.3/src/code02_b_segment.c + versions/3.3/src/code02_b_part2.c |
| 8 | checkpirate | 0xa0026ac0 | 0x6AC0 | 616 | exact | versions/3.3/src/code02_b_segment.c + versions/3.3/src/code02_b_part2.c |
| 9 | checkpiratename | 0xa0026d28 | 0x6D28 | 1228 | semantic_exact | versions/3.3/src/code02_b_segment.c + versions/3.3/src/code02_b_part2.c |
| 10 | registergame | 0xa00271f4 | 0x71F4 | 1306 | semantic_exact | versions/3.3/src/code02_b_segment.c + versions/3.3/src/code02_b_part2.c |

## CODE 3 (0xA0030000, 24,868 bytes, 19 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | castspell | 0xa0030004 | 0x0004 | 6976 | semantic_exact | versions/3.3/src/code03_a1_segment.c |
| 2 | showspelllist | 0xa0031b44 | 0x1B44 | 324 | exact | versions/3.3/src/code03_a1_segment.c |
| 3 | drawquickslot | 0xa0031c88 | 0x1C88 | 120 | exact | versions/3.3/src/code03_a1_segment.c |
| 4 | spellanim | 0xa0031d00 | 0x1D00 | 2498 | semantic_exact | versions/3.3/src/code03_a2_segment.c |
| 5 | centerfield | 0xa00326c2 | 0x26C2 | 750 | semantic_exact | versions/3.3/src/code03_a2_segment.c |
| 6 | centerpict | 0xa00329b0 | 0x29B0 | 2044 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 7 | nexttarget | 0xa00331ac | 0x31AC | 328 | pcrel_exact | versions/3.3/src/code03_b_segment.c |
| 8 | change | 0xa00332f4 | 0x32F4 | 1070 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 9 | checkforenemy | 0xa0033722 | 0x3722 | 1656 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 10 | checkforsecret | 0xa0033d9a | 0x3D9A | 626 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 11 | checkfortype | 0xa003400c | 0x400C | 128 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 12 | checkkeypad | 0xa003408c | 0x408C | 1966 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 13 | checkmoney | 0xa003483a | 0x483A | 150 | exact | versions/3.3/src/code03_b_segment.c |
| 14 | checkrange | 0xa00348d0 | 0x48D0 | 342 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 15 | checkforitem | 0xa0034a26 | 0x4A26 | 274 | semantic_exact | versions/3.3/src/code03_b_segment.c |
| 16 | shopchoice | 0xa0034b38 | 0x4B38 | 4270 | semantic_exact | versions/3.3/src/code03_c_segment.c |
| 17 | chooseclass | 0xa0035be6 | 0x5BE6 | 614 | exact | versions/3.3/src/code03_c_segment.c |
| 18 | collide | 0xa0035e4c | 0x5E4C | 516 | semantic_exact | versions/3.3/src/code03_c_segment.c |
| 19 | combaterror | 0xa0036050 | 0x6050 | 212 | exact | versions/3.3/src/code03_c_segment.c |

## CODE 4 (0xA0040000, 30,492 bytes, 9 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | combat | 0xa0040004 | 0x0004 | 10062 | semantic_exact | versions/3.3/src/code04_a_segment.c |
| 2 | combatinfo | 0xa0042752 | 0x2752 | 328 | pcrel_exact | versions/3.3/src/code04_c_segment.c |
| 3 | checkdelay | 0xa004289a | 0x289A | 56 | exact | versions/3.3/src/code04_c_segment.c |
| 4 | combatchoice | 0xa00428d2 | 0x28D2 | 18290 | semantic_exact | versions/3.3/src/code04_b_segment.c |
| 5 | compactitems | 0xa0047044 | 0x7044 | 306 | semantic_exact | versions/3.3/src/code04_c_segment.c |
| 6 | delay | 0xa0047176 | 0x7176 | 48 | exact | versions/3.3/src/code04_c_segment.c |
| 7 | Display | 0xa00471a6 | 0x71A6 | 534 | exact | versions/3.3/src/code04_c_segment.c |
| 8 | drawbody | 0xa00473bc | 0x73BC | 618 | exact | versions/3.3/src/code04_c_segment.c |
| 9 | dropitem | 0xa0047626 | 0x7626 | 246 | exact | versions/3.3/src/code04_c_segment.c |

## CODE 5 (0xA0050000, 29,384 bytes, 23 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | combatmap | 0xa0050004 | 0x0004 | 3514 | semantic_exact | versions/3.3/src/code05_a_segment.c |
| 2 | combatupdate | 0xa0050dbe | 0x0DBE | 290 | exact | versions/3.3/src/code05_a_segment.c |
| 3 | combatupdate2 | 0xa0050ee0 | 0x0EE0 | 2276 | semantic_exact | versions/3.3/src/code05_a_segment.c |
| 4 | fastplot | 0xa00517c4 | 0x17C4 | 344 | exact | versions/3.3/src/code05_b_segment.c |
| 5 | fileprep | 0xa005191c | 0x191C | 2008 | exact | versions/3.3/src/code05_b_segment.c |
| 6 | flashrange | 0xa00520f4 | 0x20F4 | 224 | exact | versions/3.3/src/code05_b_segment.c |
| 7 | loaddoor | 0xa00521d4 | 0x21D4 | 150 | exact | versions/3.3/src/code05_b_segment.c |
| 8 | loaddoor2 | 0xa005226a | 0x226A | 158 | exact | versions/3.3/src/code05_b_segment.c |
| 9 | savedoor2 | 0xa0052308 | 0x2308 | 102 | exact | versions/3.3/src/code05_b_segment.c |
| 10 | flashmessage | 0xa005236e | 0x236E | 522 | exact | versions/3.3/src/code05_b_segment.c |
| 11 | getbattleorder | 0xa0052578 | 0x2578 | 760 | exact | versions/3.3/src/code05_b_segment.c |
| 12 | getchoice | 0xa0052870 | 0x2870 | 992 | exact | versions/3.3/src/code05_b_segment.c |
| 13 | getnumspells | 0xa0052c50 | 0x2C50 | 746 | semantic_exact | versions/3.3/src/code05_b_segment.c |
| 14 | getrange | 0xa0052f3a | 0x2F3A | 804 | semantic_exact | versions/3.3/src/code05_b_segment.c |
| 15 | getscroll | 0xa005325e | 0x325E | 2238 | pcrel_exact | versions/3.3/src/code05_b_segment.c |
| 16 | getselection | 0xa0053b1c | 0x3B1C | 28 | exact | versions/3.3/src/code05_b_segment.c |
| 17 | getup | 0xa0053b38 | 0x3B38 | 4464 | semantic_exact | versions/3.3/src/code05_c_segment.c |
| 18 | getword | 0xa0054ca8 | 0x4CA8 | 244 | exact | versions/3.3/src/code05_d_segment.c |
| 19 | Gender | 0xa0054d9c | 0x4D9C | 672 | exact | versions/3.3/src/code05_d_segment.c |
| 20 | HandleMenuChoice | 0xa005503c | 0x503C | 6402 | semantic_exact | versions/3.3/src/code05_d_segment.c |
| 21 | heal | 0xa005693e | 0x693E | 398 | exact | versions/3.3/src/code05_d_segment.c |
| 22 | iconselect | 0xa0056acc | 0x6ACC | 1914 | exact | versions/3.3/src/code05_d_segment.c |
| 23 | inwindow | 0xa0057246 | 0x7246 | 130 | exact | versions/3.3/src/code05_d_segment.c |

## CODE 6 (0xA0060000, 24,384 bytes, 15 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | items | 0xa0060004 | 0x0004 | 10712 | semantic_exact | versions/3.3/src/code06_a_segment.c |
| 2 | killbody | 0xa00629dc | 0x29DC | 1750 | semantic_exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 3 | levelup | 0xa00630b2 | 0x30B2 | 1962 | semantic_exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 4 | loadsavedgame | 0xa006385c | 0x385C | 4192 | semantic_exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 5 | loadlog | 0xa00648bc | 0x48BC | 156 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 6 | savelog | 0xa0064958 | 0x4958 | 300 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 7 | loaditem | 0xa0064a84 | 0x4A84 | 252 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 8 | loadland | 0xa0064b80 | 0x4B80 | 308 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 9 | loadpixmap | 0xa0064cb4 | 0x4CB4 | 370 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 10 | loadspell2 | 0xa0064e26 | 0x4E26 | 140 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 11 | loadspell | 0xa0064eb2 | 0x4EB2 | 66 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 12 | makescroll | 0xa0064ef4 | 0x4EF4 | 2134 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 13 | fastplotmap | 0xa006574a | 0x574A | 404 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 14 | setspellsmenu | 0xa00658de | 0x58DE | 264 | exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |
| 15 | showmap | 0xa00659e6 | 0x59E6 | 1370 | semantic_exact | versions/3.3/src/code06_b_segment.c + versions/3.3/src/code06_b_part2.c |

## CODE 7 (0xA0070000, 24,286 bytes, 7 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | modify | 0xa0070004 | 0x0004 | 346 | exact | versions/3.3/src/code07_a_segment.c + versions/3.3/src/code07_a_part2.c |
| 2 | cancast | 0xa007015e | 0x015E | 156 | exact | versions/3.3/src/code07_a_segment.c + versions/3.3/src/code07_a_part2.c |
| 3 | itemcost | 0xa00701fa | 0x01FA | 338 | exact | versions/3.3/src/code07_a_segment.c + versions/3.3/src/code07_a_part2.c |
| 4 | moveicon | 0xa007034c | 0x034C | 5720 | exact | versions/3.3/src/code07_a_segment.c + versions/3.3/src/code07_a_part2.c |
| 5 | moveparty | 0xa00719a4 | 0x19A4 | 384 | exact | versions/3.3/src/code07_a_segment.c + versions/3.3/src/code07_a_part2.c |
| 6 | scrolltext | 0xa0071b24 | 0x1B24 | 658 | exact | versions/3.3/src/code07_a_segment.c + versions/3.3/src/code07_a_part2.c |
| 7 | newland | 0xa0071db6 | 0x1DB6 | 16680 | semantic_exact | versions/3.3/src/code07_b_segment.c |

## CODE 8 (0xA0080000, 27,252 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | movemonster | 0xa0080004 | 0x0004 | 1616 | semantic_exact | versions/3.3/src/code08_a_segment.c + versions/3.3/src/code08_a_part2.c |
| 2 | Name | 0xa0080654 | 0x0654 | 1006 | pcrel_exact | versions/3.3/src/code08_a_segment.c + versions/3.3/src/code08_a_part2.c |
| 3 | newcharacter | 0xa0080a42 | 0x0A42 | 3244 | semantic_exact | versions/3.3/src/code08_a_segment.c + versions/3.3/src/code08_a_part2.c |
| 4 | number | 0xa00816ee | 0x16EE | 86 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 5 | partyselect | 0xa0081744 | 0x1744 | 5780 | semantic_exact | versions/3.3/src/code08_a_segment.c + versions/3.3/src/code08_a_part2.c |
| 6 | partyloss | 0xa0082dd8 | 0x2DD8 | 600 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 7 | placemonster | 0xa0083030 | 0x3030 | 302 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 8 | ploticon | 0xa008315e | 0x315E | 86 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 9 | ploticon3 | 0xa00831b4 | 0x31B4 | 56 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 10 | plotitem | 0xa00831ec | 0x31EC | 476 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 11 | plotportrait | 0xa00833c8 | 0x33C8 | 326 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 12 | updateport | 0xa008350e | 0x350E | 296 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 13 | addcharlist | 0xa0083636 | 0x3636 | 206 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 14 | deletechar | 0xa0083704 | 0x3704 | 304 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 15 | poolmoney | 0xa0083834 | 0x3834 | 222 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 16 | pickportrait | 0xa0083912 | 0x3912 | 1656 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 17 | picklock | 0xa0083f8a | 0x3F8A | 846 | semantic_exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 18 | yesno | 0xa00842d8 | 0x42D8 | 488 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 19 | choice2 | 0xa00844c0 | 0x44C0 | 624 | exact | versions/3.3/src/code08_b_segment.c + versions/3.3/src/code08_b_part2.c |
| 20 | pickrace | 0xa0084730 | 0x4730 | 756 | pcrel_exact | versions/3.3/src/code08_c_segment.c + versions/3.3/src/code08_c_part2.c |
| 21 | reduce | 0xa0084a24 | 0x4A24 | 978 | semantic_exact | versions/3.3/src/code08_c_segment.c + versions/3.3/src/code08_c_part2.c |
| 22 | pickclass | 0xa0084df6 | 0x4DF6 | 742 | pcrel_exact | versions/3.3/src/code08_c_segment.c + versions/3.3/src/code08_c_part2.c |
| 23 | removeitem | 0xa00850dc | 0x50DC | 898 | exact | versions/3.3/src/code08_c_segment.c + versions/3.3/src/code08_c_part2.c |
| 24 | resist | 0xa008545e | 0x545E | 1090 | semantic_exact | versions/3.3/src/code08_c_segment.c + versions/3.3/src/code08_c_part2.c |
| 25 | resolvespell | 0xa00858a0 | 0x58A0 | 4564 | semantic_exact | versions/3.3/src/code08_c_segment.c + versions/3.3/src/code08_c_part2.c |

## CODE 9 (0xA0090000, 16,624 bytes, 28 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | savegame | 0xa0090004 | 0x0004 | 2892 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 2 | saveland | 0xa0090b50 | 0x0B50 | 278 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 3 | direction | 0xa0090c66 | 0x0C66 | 488 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 4 | order | 0xa0090e4e | 0x0E4E | 270 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 5 | save_0b38 | 0xa0090f5c | 0x0F5C | 188 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 6 | shoploop | 0xa0091018 | 0x1018 | 736 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 7 | initscenario | 0xa00912f8 | 0x12F8 | 2694 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 8 | dividemoney | 0xa0091d7e | 0x1D7E | 288 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 9 | Rand | 0xa0091e9e | 0x1E9E | 56 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 10 | DialogNumLong | 0xa0091ed6 | 0x1ED6 | 78 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 11 | DialogNum | 0xa0091f24 | 0x1F24 | 80 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 12 | DialogStr | 0xa0091f74 | 0x1F74 | 50 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 13 | seg09_15ae | 0xa0091fa6 | 0x1FA6 | 202 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 14 | scatter | 0xa0092070 | 0x2070 | 410 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 15 | checkdemo | 0xa009220a | 0x220A | 70 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 16 | shareware | 0xa0092250 | 0x2250 | 1546 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 17 | checkscenarios | 0xa009285a | 0x285A | 138 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 18 | showcharge2 | 0xa00928e4 | 0x28E4 | 54 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 19 | showpartyinfo | 0xa009291a | 0x291A | 982 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 20 | showmoninfo | 0xa0092cf0 | 0x2CF0 | 476 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 21 | showresult | 0xa0092ecc | 0x2ECC | 448 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 22 | seg09_2396 | 0xa009308c | 0x308C | 106 | exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 23 | openshop | 0xa00930f6 | 0x30F6 | 940 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 24 | showspecial | 0xa00934a2 | 0x34A2 | 288 | pcrel_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 25 | iteminfo | 0xa00935c2 | 0x35C2 | 1290 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 26 | drawspellfields | 0xa0093acc | 0x3ACC | 326 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 27 | showtargets | 0xa0093c12 | 0x3C12 | 590 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |
| 28 | warn | 0xa0093e60 | 0x3E60 | 656 | semantic_exact | versions/3.3/src/code09_segment.c + versions/3.3/src/code09_part2.c |

## CODE 10 (0xA00A0000, 30,266 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | showresults | 0xa00a0004 | 0x0004 | 2980 | semantic_exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 2 | showspellinfo | 0xa00a0ba8 | 0x0BA8 | 520 | exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 3 | spellinfoupdate | 0xa00a0db0 | 0x0DB0 | 834 | exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 4 | ShowStats | 0xa00a10f2 | 0x10F2 | 1362 | exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 5 | showtargets_10 | 0xa00a1644 | 0x1644 | 446 | semantic_exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 6 | spelllist | 0xa00a1802 | 0x1802 | 1792 | pcrel_exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 7 | spelleffect | 0xa00a1f02 | 0x1F02 | 606 | exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 8 | Spellselect | 0xa00a2160 | 0x2160 | 5582 | semantic_exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 9 | spelltargets | 0xa00a372e | 0x372E | 1428 | exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 10 | swap | 0xa00a3cc2 | 0x3CC2 | 2624 | pcrel_exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 11 | takegold | 0xa00a4702 | 0x4702 | 226 | semantic_exact | versions/3.3/src/code10_a_segment.c + versions/3.3/src/code10_a_part2.c |
| 12 | temple | 0xa00a47e4 | 0x47E4 | 2640 | pcrel_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 13 | textbox | 0xa00a5234 | 0x5234 | 668 | semantic_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 14 | timeclick | 0xa00a54d0 | 0x54D0 | 2358 | semantic_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 15 | updatewalls | 0xa00a5e06 | 0x5E06 | 512 | semantic_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 16 | plotwall | 0xa00a6006 | 0x6006 | 124 | exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 17 | threed | 0xa00a6082 | 0x6082 | 3766 | semantic_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 18 | tickcheck | 0xa00a6f38 | 0x6F38 | 344 | exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 19 | updatetorch | 0xa00a7090 | 0x7090 | 288 | semantic_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 20 | downbutton | 0xa00a71b0 | 0x71B0 | 120 | exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 21 | upbutton | 0xa00a7228 | 0x7228 | 136 | exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 22 | finddxdy | 0xa00a72b0 | 0x72B0 | 274 | pcrel_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 23 | toweap | 0xa00a73c2 | 0x73C2 | 248 | semantic_exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 24 | tomissle | 0xa00a74ba | 0x74BA | 90 | exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |
| 25 | missileset | 0xa00a7514 | 0x7514 | 294 | exact | versions/3.3/src/code10_b_segment.c + versions/3.3/src/code10_b_part2.c |

## CODE 11 (0xA00B0000, 22,728 bytes, 53 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | getversion | 0xa00b0004 | 0x0004 | 70 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 2 | MenuInit | 0xa00b004a | 0x004A | 1488 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 3 | updatemonstermenu | 0xa00b061a | 0x061A | 954 | pcrel_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 4 | getexp | 0xa00b09d4 | 0x09D4 | 116 | semantic_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 5 | cleartarget | 0xa00b0a48 | 0x0A48 | 68 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 6 | pict | 0xa00b0a8c | 0x0A8C | 30 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 7 | string | 0xa00b0aaa | 0x0AAA | 32 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 8 | loadextracode | 0xa00b0aca | 0x0ACA | 102 | pcrel_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 9 | tween | 0xa00b0b30 | 0x0B30 | 40 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 10 | twixt | 0xa00b0b58 | 0x0B58 | 44 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 11 | randrange | 0xa00b0b84 | 0x0B84 | 44 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 12 | updateprep | 0xa00b0bb0 | 0x0BB0 | 324 | pcrel_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 13 | movecalc | 0xa00b0cf4 | 0x0CF4 | 752 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 14 | strength | 0xa00b0fe4 | 0x0FE4 | 312 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 15 | getcharrange | 0xa00b111c | 0x111C | 210 | semantic_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 16 | GetDialogNum | 0xa00b11ee | 0x11EE | 74 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 17 | xy | 0xa00b1238 | 0x1238 | 336 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 18 | scratch | 0xa00b1388 | 0x1388 | 1088 | pcrel_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 19 | scratch2 | 0xa00b17c8 | 0x17C8 | 862 | pcrel_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 20 | savechar | 0xa00b1b26 | 0x1B26 | 414 | semantic_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 21 | setfiletype | 0xa00b1cc4 | 0x1CC4 | 82 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 22 | setfilekind | 0xa00b1d16 | 0x1D16 | 184 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 23 | calcw | 0xa00b1dce | 0x1DCE | 146 | semantic_exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 24 | scrollitems | 0xa00b1e60 | 0x1E60 | 1786 | exact | versions/3.3/src/code11_a_segment.c + versions/3.3/src/code11_a_part2.c |
| 25 | showgold | 0xa00b255a | 0x255A | 220 | pcrel_exact | versions/3.3/src/code11_b_segment.c |
| 26 | cleargoldboxes | 0xa00b2636 | 0x2636 | 122 | semantic_exact | versions/3.3/src/code11_b_segment.c |
| 27 | clearshoptext | 0xa00b26b0 | 0x26B0 | 108 | exact | versions/3.3/src/code11_b_segment.c |
| 28 | drawparty | 0xa00b271c | 0x271C | 72 | pcrel_exact | versions/3.3/src/code11_b_segment.c |
| 29 | updatepartyselect | 0xa00b2764 | 0x2764 | 104 | pcrel_exact | versions/3.3/src/code11_b_segment.c |
| 30 | centeronwho | 0xa00b27cc | 0x27CC | 222 | pcrel_exact | versions/3.3/src/code11_b_segment.c |
| 31 | checksave | 0xa00b28aa | 0x28AA | 274 | semantic_exact | versions/3.3/src/code11_b_segment.c |
| 32 | checkstat | 0xa00b29bc | 0x29BC | 240 | exact | versions/3.3/src/code11_b_segment.c |
| 33 | drawline | 0xa00b2aac | 0x2AAC | 158 | exact | versions/3.3/src/code11_b_segment.c |
| 34 | quitgame | 0xa00b2b4a | 0x2B4A | 442 | pcrel_exact | versions/3.3/src/code11_b_segment.c |
| 35 | makepath | 0xa00b2d04 | 0x2D04 | 38 | exact | versions/3.3/src/code11_b_segment.c |
| 36 | saveback | 0xa00b2d2a | 0x2D2A | 118 | exact | versions/3.3/src/code11_b_segment.c |
| 37 | restoreback | 0xa00b2da0 | 0x2DA0 | 144 | exact | versions/3.3/src/code11_b_segment.c |
| 38 | openscenario | 0xa00b2e30 | 0x2E30 | 362 | semantic_exact | versions/3.3/src/code11_b_segment.c |
| 39 | updatemoney | 0xa00b2f9a | 0x2F9A | 238 | exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 40 | updatearrow | 0xa00b3088 | 0x3088 | 274 | exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 41 | updatebooty | 0xa00b319a | 0x319A | 332 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 42 | updatechar | 0xa00b32e6 | 0x32E6 | 1152 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 43 | updatecharinfo | 0xa00b3766 | 0x3766 | 972 | exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 44 | updatecharshort | 0xa00b3b32 | 0x3B32 | 586 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 45 | updatecontrols | 0xa00b3d7c | 0x3D7C | 890 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 46 | updatefat | 0xa00b40f6 | 0x40F6 | 414 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 47 | updateitems | 0xa00b4294 | 0x4294 | 428 | semantic_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 48 | updatelight | 0xa00b4440 | 0x4440 | 142 | exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 49 | updatepictbox | 0xa00b44ce | 0x44CE | 338 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 50 | updatespec | 0xa00b4620 | 0x4620 | 734 | semantic_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 51 | updatespell | 0xa00b48fe | 0x48FE | 304 | pcrel_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 52 | viewcharacter | 0xa00b4a2e | 0x4A2E | 1760 | semantic_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |
| 53 | wear | 0xa00b510e | 0x510E | 1978 | semantic_exact | versions/3.3/src/code11_c_segment.c + versions/3.3/src/code11_c_part2.c |

## CODE 12 (0xA00C0000, 11,548 bytes, 18 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | centercursor | 0xa00c0004 | 0x0004 | 48 | exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 2 | ToolBoxInit | 0xa00c0034 | 0x0034 | 4232 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 3 | realmz_main | 0xa00c10bc | 0x10BC | 206 | pcrel_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 4 | MainLoop | 0xa00c118a | 0x118A | 284 | pcrel_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 5 | HandleEvent | 0xa00c12a6 | 0x12A6 | 502 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 6 | selectportrait | 0xa00c149c | 0x149C | 466 | pcrel_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 7 | newcharacter | 0xa00c166e | 0x166E | 350 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 8 | openmain | 0xa00c17cc | 0x17CC | 888 | exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 9 | mainloop2 | 0xa00c1b44 | 0x1B44 | 1146 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 10 | updatemain | 0xa00c1fbe | 0x1FBE | 210 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 11 | allocbuffers | 0xa00c2090 | 0x2090 | 428 | exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 12 | memout | 0xa00c223c | 0x223C | 50 | exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 13 | initbuffers | 0xa00c226e | 0x226E | 868 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 14 | quiet | 0xa00c25d2 | 0x25D2 | 74 | exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 15 | music | 0xa00c261c | 0x261C | 1012 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 16 | selectmusic | 0xa00c2a10 | 0x2A10 | 94 | pcrel_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 17 | sound | 0xa00c2a6e | 0x2A6E | 332 | semantic_exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |
| 18 | showitemstats | 0xa00c2bba | 0x2BBA | 354 | exact | versions/3.3/src/code12_segment.c + versions/3.3/src/code12_part2.c |

## CODE 14 (0xA00E0000, 18,548 bytes, 19 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | beast | 0xa00e0004 | 0x0004 | 2352 | semantic_exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 2 | buildmonster | 0xa00e0934 | 0x0934 | 700 | semantic_exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 3 | GWorldInit | 0xa00e0bf0 | 0x0BF0 | 1736 | exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 4 | HideMenuBar | 0xa00e12b8 | 0x12B8 | 108 | exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 5 | ShowMenuBar | 0xa00e1324 | 0x1324 | 28 | exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 6 | updatecompass | 0xa00e1340 | 0x1340 | 202 | exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 7 | UpdateWindow | 0xa00e140a | 0x140A | 522 | exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 8 | Render | 0xa00e1614 | 0x1614 | 1406 | exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 9 | SetViewVariables | 0xa00e1b92 | 0x1B92 | 3398 | semantic_exact | versions/3.3/src/code14_a_segment.c + versions/3.3/src/code14_a_part2.c |
| 10 | Copy_Part_Of_String | 0xa00e28d8 | 0x28D8 | 60 | exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 11 | printstat | 0xa00e2914 | 0x2914 | 176 | exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 12 | orderform | 0xa00e29c4 | 0x29C4 | 2712 | semantic_exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 13 | getappname | 0xa00e345c | 0x345C | 34 | exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 14 | savepref | 0xa00e347e | 0x347E | 608 | pcrel_exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 15 | getpref | 0xa00e36de | 0x36DE | 638 | semantic_exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 16 | checkserial | 0xa00e395c | 0x395C | 274 | semantic_exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 17 | createpref | 0xa00e3a6e | 0x3A6E | 194 | exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 18 | openpref | 0xa00e3b30 | 0x3B30 | 448 | semantic_exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |
| 19 | preferences | 0xa00e3cf0 | 0x3CF0 | 2948 | semantic_exact | versions/3.3/src/code14_b_segment.c + versions/3.3/src/code14_b_part2.c |

## CODE 15 (0xA00F0000, 16,906 bytes, 35 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | bodycount | 0xa00f0004 | 0x0004 | 2080 | semantic_exact | versions/3.3/src/code15_a_segment.c + versions/3.3/src/code15_a_part2.c |
| 2 | monsterupdate | 0xa00f0824 | 0x0824 | 316 | exact | versions/3.3/src/code15_a_segment.c + versions/3.3/src/code15_a_part2.c |
| 3 | updatenpcmenu | 0xa00f0960 | 0x0960 | 208 | semantic_exact | versions/3.3/src/code15_a_segment.c + versions/3.3/src/code15_a_part2.c |
| 4 | buttonchoice | 0xa00f0a30 | 0x0A30 | 5728 | semantic_exact | versions/3.3/src/code15_a_segment.c + versions/3.3/src/code15_a_part2.c |
| 5 | checkcomputer | 0xa00f2090 | 0x2090 | 208 | semantic_exact | versions/3.3/src/code15_b_segment.c + versions/3.3/src/code15_b_part2.c |
| 6 | cansee | 0xa00f2160 | 0x2160 | 614 | exact | versions/3.3/src/code15_b_segment.c + versions/3.3/src/code15_b_part2.c |
| 7 | cansee2 | 0xa00f23c6 | 0x23C6 | 592 | semantic_exact | versions/3.3/src/code15_b_segment.c + versions/3.3/src/code15_b_part2.c |
| 8 | combatsetup | 0xa00f2616 | 0x2616 | 4982 | semantic_exact | versions/3.3/src/code15_b_segment.c + versions/3.3/src/code15_b_part2.c |
| 9 | destroymonster | 0xa00f398c | 0x398C | 356 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 10 | emptyque | 0xa00f3af0 | 0x3AF0 | 86 | exact | versions/3.3/src/code15_c_segment.c |
| 11 | lookupicon | 0xa00f3b46 | 0x3B46 | 74 | exact | versions/3.3/src/code15_c_segment.c |
| 12 | CtoPstr_glue | 0xa00f3b90 | 0x3B90 | 28 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 13 | PtoCstr_glue | 0xa00f3bac | 0x3BAC | 26 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 14 | Gestalt_glue | 0xa00f3bc6 | 0x3BC6 | 526 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 15 | GetPtrSize_glue | 0xa00f3dd4 | 0x3DD4 | 14 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 16 | NGetTrapAddress_glue | 0xa00f3de2 | 0x3DE2 | 20 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 17 | PBControl_glue | 0xa00f3df6 | 0x3DF6 | 18 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 18 | PBStatus_glue | 0xa00f3e08 | 0x3E08 | 18 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 19 | FSOpen_glue | 0xa00f3e1a | 0x3E1A | 64 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 20 | FSClose_glue | 0xa00f3e5a | 0x3E5A | 26 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 21 | FSRead_glue | 0xa00f3e74 | 0x3E74 | 72 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 22 | GetVInfo_glue | 0xa00f3ebc | 0x3EBC | 66 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 23 | GetFInfo_glue | 0xa00f3efe | 0x3EFE | 54 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 24 | GetVol_glue | 0xa00f3f34 | 0x3F34 | 34 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 25 | SetVol_glue | 0xa00f3f56 | 0x3F56 | 32 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 26 | SetFInfo_glue | 0xa00f3f76 | 0x3F76 | 58 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 27 | GetEOF_glue | 0xa00f3fb0 | 0x3FB0 | 34 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 28 | SetFPos_glue | 0xa00f3fd2 | 0x3FD2 | 38 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 29 | SetSoundVol_glue | 0xa00f3ff8 | 0x3FF8 | 44 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 30 | GetSoundVol_glue | 0xa00f4024 | 0x4024 | 6 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 31 | StringToNum_glue | 0xa00f402a | 0x402A | 20 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 32 | NumToString_glue | 0xa00f403e | 0x403E | 18 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 33 | HandToHand_glue | 0xa00f4050 | 0x4050 | 22 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 34 | GetIndString_glue | 0xa00f4066 | 0x4066 | 70 | semantic_exact | versions/3.3/src/code15_c_segment.c |
| 35 | FindFolder_glue | 0xa00f40ac | 0x40AC | 350 | semantic_exact | versions/3.3/src/code15_c_segment.c |

## CODE 16 (0xA0100000, 27,148 bytes, 91 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | thiefenc | 0xa0100004 | 0x0004 | 2432 | exact | versions/3.3/src/code16_a_segment.c + versions/3.3/src/code16_a_part2.c |
| 2 | encounter | 0xa0100984 | 0x0984 | 642 | exact | versions/3.3/src/code16_a_segment.c + versions/3.3/src/code16_a_part2.c |
| 3 | encounter2 | 0xa0100c06 | 0x0C06 | 5114 | semantic_exact | versions/3.3/src/code16_a_segment.c + versions/3.3/src/code16_a_part2.c |
| 4 | fade_gamma | 0xa0102000 | 0x2000 | 78 | exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 5 | show_splash | 0xa010204e | 0x204E | 286 | exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 6 | delay | 0xa010216c | 0x216C | 58 | exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 7 | DoVolSlide | 0xa01021a6 | 0x21A6 | 62 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 8 | CheckPeriod | 0xa01021e4 | 0x21E4 | 106 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 9 | DoEffect | 0xa010224e | 0x224E | 690 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 10 | SetUpEffect | 0xa0102500 | 0x2500 | 816 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 11 | InitMixBuf | 0xa0102830 | 0x2830 | 168 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 12 | CloseMixBuf | 0xa01028d8 | 0x28D8 | 60 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 13 | SampleInt8Stereo16 | 0xa0102914 | 0x2914 | 386 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 14 | SampleInt16Stereo16 | 0xa0102a96 | 0x2A96 | 390 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 15 | SampleStereo16 | 0xa0102c1c | 0x2C1C | 50 | pcrel_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 16 | DirectSaveStereo16 | 0xa0102c4e | 0x2C4E | 102 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 17 | SampleInt8Stereo8 | 0xa0102cb4 | 0x2CB4 | 374 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 18 | SampleInt16Stereo8 | 0xa0102e2a | 0x2E2A | 386 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 19 | SampleStereo8 | 0xa0102fac | 0x2FAC | 50 | pcrel_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 20 | DirectSaveStereo8 | 0xa0102fde | 0x2FDE | 80 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 21 | GetMADCommand | 0xa010302e | 0x302E | 64 | exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 22 | CleanDriver | 0xa010306e | 0x306E | 182 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 23 | RInitMusic | 0xa0103124 | 0x3124 | 1670 | semantic_exact | versions/3.3/src/code16_b_segment.c + versions/3.3/src/code16_b_part2.c |
| 24 | MADLoadMusicRsrc | 0xa01037aa | 0x37AA | 68 | pcrel_exact | versions/3.3/src/code16_c_segment.c |
| 25 | MADLoadMusicPtr | 0xa01037ee | 0x37EE | 28 | pcrel_exact | versions/3.3/src/code16_c_segment.c |
| 26 | MADLoadMusicFile_to_Reset | 0xa010380a | 0x380A | 92 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 27 | MADInitLibrary_helper1 | 0xa0103866 | 0x3866 | 84 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 28 | MADInitLibrary_helper2 | 0xa01038ba | 0x38BA | 64 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 29 | MADInitLibrary_helper3 | 0xa01038fa | 0x38FA | 260 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 30 | MADDisposeMusic | 0xa01039fe | 0x39FE | 152 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 31 | MIDINoteOff | 0xa0103a96 | 0x3A96 | 64 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 32 | MIDINoteOn | 0xa0103ad6 | 0x3AD6 | 76 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 33 | InitVolTable | 0xa0103b22 | 0x3B22 | 266 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 34 | MADChangeTracks | 0xa0103c2c | 0x3C2C | 104 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 35 | KillFreqTable | 0xa0103c94 | 0x3C94 | 58 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 36 | LoadPeriodTable | 0xa0103cce | 0x3CCE | 66 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 37 | InitFreqTable | 0xa0103d10 | 0x3D10 | 240 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 38 | MADPlaySoundData | 0xa0103e00 | 0x3E00 | 244 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 39 | MADReadNote | 0xa0103ef4 | 0x3EF4 | 708 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 40 | MADAttachDriver | 0xa01041b8 | 0x41B8 | 70 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 41 | DecompressMAD1 | 0xa01041fe | 0x41FE | 194 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 42 | CompressMAD1 | 0xa01042c0 | 0x42C0 | 174 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 43 | MACEExpand | 0xa010436e | 0x436E | 110 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 44 | MADIdentity | 0xa01043dc | 0x43DC | 12 | exact | versions/3.3/src/code16_c_segment.c |
| 45 | MADLoadMusic | 0xa01043e8 | 0x43E8 | 814 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 46 | AWACInterrupt | 0xa0104716 | 0x4716 | 192 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 47 | VBLSoundProc | 0xa01047d6 | 0x47D6 | 92 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 48 | MADDirectSave | 0xa0104832 | 0x4832 | 428 | semantic_exact | versions/3.3/src/code16_c_segment.c |
| 49 | SetSoundVector | 0xa01049de | 0x49DE | 46 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 50 | ClearSoundVector | 0xa0104a0c | 0x4A0C | 44 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 51 | InitVBLTask0 | 0xa0104a38 | 0x4A38 | 36 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 52 | InitVBLTask | 0xa0104a5c | 0x4A5C | 52 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 53 | KillVBLTask | 0xa0104a90 | 0x4A90 | 34 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 54 | InstallVBLTask_CopyASCMono | 0xa0104ab2 | 0x4AB2 | 80 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 55 | MADDriver_helper_4b02 | 0xa0104b02 | 0x4B02 | 30 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 56 | CopyASCStereo | 0xa0104b20 | 0x4B20 | 48 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 57 | SampleInt16_8 | 0xa0104b50 | 0x4B50 | 288 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 58 | SampleInt16_16 | 0xa0104c70 | 0x4C70 | 332 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 59 | SampleInt16 | 0xa0104dbc | 0x4DBC | 50 | pcrel_exact | versions/3.3/src/code16_d_segment.c |
| 60 | Sampler16Stereo | 0xa0104dee | 0x4DEE | 90 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 61 | SampleInt16Multi_8 | 0xa0104e48 | 0x4E48 | 326 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 62 | SampleInt16Multi_16 | 0xa0104f8e | 0x4F8E | 364 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 63 | SampleInt16Multi | 0xa01050fa | 0x50FA | 62 | pcrel_exact | versions/3.3/src/code16_d_segment.c |
| 64 | Sampler16Multi | 0xa0105138 | 0x5138 | 90 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 65 | Sampler16Mono | 0xa0105192 | 0x5192 | 74 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 66 | SampleInt8_8 | 0xa01051dc | 0x51DC | 264 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 67 | SampleInt8_16 | 0xa01052e4 | 0x52E4 | 278 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 68 | SampleInt8Multi_8 | 0xa01053fa | 0x53FA | 278 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 69 | SampleInt8Multi_16 | 0xa0105510 | 0x5510 | 290 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 70 | SampleInt8 | 0xa0105632 | 0x5632 | 50 | pcrel_exact | versions/3.3/src/code16_d_segment.c |
| 71 | SampleInt8Multi | 0xa0105664 | 0x5664 | 62 | pcrel_exact | versions/3.3/src/code16_d_segment.c |
| 72 | Sampler8Mono | 0xa01056a2 | 0x56A2 | 84 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 73 | Sampler8Stereo | 0xa01056f6 | 0x56F6 | 102 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 74 | Sampler8Multi | 0xa010575c | 0x575C | 86 | semantic_exact | versions/3.3/src/code16_d_segment.c |
| 75 | CreateSndChannel | 0xa01057b2 | 0x57B2 | 38 | exact | versions/3.3/src/code16_e_segment.c |
| 76 | CloseSndChannel | 0xa01057d8 | 0x57D8 | 58 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 77 | OpenSndChannel | 0xa0105812 | 0x5812 | 54 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 78 | GetSoundHeaderLen | 0xa0105848 | 0x5848 | 34 | exact | versions/3.3/src/code16_e_segment.c |
| 79 | StartDoubleBuffer | 0xa010586a | 0x586A | 266 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 80 | StopDoubleBuffer | 0xa0105974 | 0x5974 | 60 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 81 | RestartDoubleBuffer | 0xa01059b0 | 0x59B0 | 54 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 82 | NoteTickUpdate | 0xa01059e6 | 0x59E6 | 336 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 83 | Interpolate8Mono | 0xa0105b36 | 0x5B36 | 54 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 84 | Interpolate8Stereo | 0xa0105b6c | 0x5B6C | 54 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 85 | Interpolate16Stereo | 0xa0105ba2 | 0x5BA2 | 48 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 86 | MyDoubleBackProc | 0xa0105bd2 | 0x5BD2 | 1230 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 87 | FindNoteFromPeriod | 0xa01060a0 | 0x60A0 | 50 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 88 | LoadMODFile | 0xa01060d2 | 0x60D2 | 106 | pcrel_exact | versions/3.3/src/code16_e_segment.c |
| 89 | GetMODCommandPtr | 0xa010613c | 0x613C | 68 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 90 | ConvertMODToMAD | 0xa0106180 | 0x6180 | 1260 | semantic_exact | versions/3.3/src/code16_e_segment.c |
| 91 | ConvertMADToMOD | 0xa010666c | 0x666C | 928 | semantic_exact | versions/3.3/src/code16_e_segment.c |
