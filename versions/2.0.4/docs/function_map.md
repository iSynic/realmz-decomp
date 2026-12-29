# Realmz 2.0.4 — Verified Function Map

Complete verified function map across all game CODE segments in Realmz 2.0.4, generated from versions/2.0.4/docs/match_progress.json.

| Segment | Base VAddr | Size (B) | Functions | Exact 100% | PC-rel / SANE | Semantic |
|---:|---|---:|---:|---:|---:|---:|
| CODE 2 | 0xA0020000 | 27,072 | 10 | 5 | 1 | 4 |
| CODE 3 | 0xA0030000 | 32,302 | 20 | 5 | 1 | 14 |
| CODE 4 | 0xA0040000 | 31,150 | 14 | 9 | 2 | 3 |
| CODE 5 | 0xA0050000 | 21,576 | 20 | 16 | 0 | 4 |
| CODE 6 | 0xA0060000 | 23,842 | 16 | 10 | 0 | 6 |
| CODE 7 | 0xA0070000 | 30,720 | 30 | 20 | 4 | 6 |
| CODE 8 | 0xA0080000 | 19,158 | 22 | 18 | 2 | 2 |
| CODE 9 | 0xA0090000 | 15,048 | 27 | 12 | 1 | 14 |
| CODE 10 | 0xA00A0000 | 27,500 | 25 | 11 | 4 | 10 |
| CODE 11 | 0xA00B0000 | 13,040 | 26 | 21 | 2 | 3 |
| CODE 12 | 0xA00C0000 | 10,194 | 26 | 17 | 2 | 7 |
| CODE 17 | 0xA0110000 | 7,286 | 5 | 4 | 0 | 1 |
| **Total** | — | **258,888** | **241** | **148** | **19** | **74** |

## CODE 2 (0xA0020000, 27,072 bytes, 10 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | actionpicker | 0xa0020004 | 0x0004 | 922 | exact | versions/2.0.4/src/code02_a_segment.c + versions/2.0.4/src/code02_a_part2.c |
| 2 | attack | 0xa002039e | 0x039E | 2520 | exact | versions/2.0.4/src/code02_a_segment.c + versions/2.0.4/src/code02_a_part2.c |
| 3 | attack2 | 0xa0020d76 | 0x0D76 | 6996 | pcrel_exact | versions/2.0.4/src/code02_a_segment.c + versions/2.0.4/src/code02_a_part2.c |
| 4 | beast | 0xa00228ca | 0x28CA | 2036 | exact | versions/2.0.4/src/code02_a_segment.c + versions/2.0.4/src/code02_a_part2.c |
| 5 | bodyfield | 0xa00230be | 0x30BE | 256 | semantic_exact | versions/2.0.4/src/code02_a_segment.c + versions/2.0.4/src/code02_a_part2.c |
| 6 | bodyground | 0xa00231be | 0x31BE | 344 | semantic_exact | versions/2.0.4/src/code02_a_segment.c + versions/2.0.4/src/code02_a_part2.c |
| 7 | booty | 0xa0023316 | 0x3316 | 8488 | semantic_exact | versions/2.0.4/src/code02_b_segment.c + versions/2.0.4/src/code02_b_part2.c |
| 8 | updatebootymoney | 0xa002543e | 0x543E | 254 | exact | versions/2.0.4/src/code02_b_segment.c + versions/2.0.4/src/code02_b_part2.c |
| 9 | buttonchoice | 0xa002553c | 0x553C | 4622 | semantic_exact | versions/2.0.4/src/code02_b_segment.c + versions/2.0.4/src/code02_b_part2.c |
| 10 | cansee | 0xa002674a | 0x674A | 630 | exact | versions/2.0.4/src/code02_b_segment.c + versions/2.0.4/src/code02_b_part2.c |

## CODE 3 (0xA0030000, 32,302 bytes, 20 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | castspell | 0xa0030004 | 0x0004 | 5022 | semantic_exact | versions/2.0.4/src/code03_a_segment.c |
| 2 | showspelllist | 0xa00313a2 | 0x13A2 | 322 | exact | versions/2.0.4/src/code03_a_segment.c |
| 3 | centerpict | 0xa00314e4 | 0x14E4 | 2468 | semantic_exact | versions/2.0.4/src/code03_a_segment.c |
| 4 | centerfield | 0xa0031e88 | 0x1E88 | 658 | semantic_exact | versions/2.0.4/src/code03_a_segment.c |
| 5 | centerpict | 0xa003211a | 0x211A | 1718 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 6 | nexttarget | 0xa00327d0 | 0x27D0 | 286 | pcrel_exact | versions/2.0.4/src/code03_b_segment.c |
| 7 | change | 0xa00328ee | 0x28EE | 1082 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 8 | checkforenemy | 0xa0032d28 | 0x2D28 | 1670 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 9 | checkforsecret | 0xa00333ae | 0x33AE | 610 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 10 | checkfortype | 0xa0033610 | 0x3610 | 128 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 11 | checkkeypad | 0xa0033690 | 0x3690 | 972 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 12 | checkmoney | 0xa0033a5c | 0x3A5C | 78 | exact | versions/2.0.4/src/code03_b_segment.c |
| 13 | checkrange | 0xa0033aaa | 0x3AAA | 356 | exact | versions/2.0.4/src/code03_b_segment.c |
| 14 | checkforitem | 0xa0033c0e | 0x3C0E | 280 | semantic_exact | versions/2.0.4/src/code03_b_segment.c |
| 15 | shopchoice | 0xa0033d26 | 0x3D26 | 4056 | semantic_exact | versions/2.0.4/src/code03_c_segment.c |
| 16 | chooseclass | 0xa0034cfe | 0x4CFE | 594 | exact | versions/2.0.4/src/code03_c_segment.c |
| 17 | collide | 0xa0034f50 | 0x4F50 | 476 | semantic_exact | versions/2.0.4/src/code03_c_segment.c |
| 18 | combat | 0xa003512c | 0x512C | 8296 | semantic_exact | versions/2.0.4/src/code03_d_segment.c |
| 19 | combaterror | 0xa0037194 | 0x7194 | 212 | exact | versions/2.0.4/src/code03_c_segment.c |
| 20 | combatmap | 0xa0037268 | 0x7268 | 3014 | semantic_exact | versions/2.0.4/src/code03_c_segment.c |

## CODE 4 (0xA0040000, 31,150 bytes, 14 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | combatinfo | 0xa0040004 | 0x0004 | 328 | pcrel_exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 2 | checkdelay | 0xa004014c | 0x014C | 56 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 3 | combatchoice | 0xa0040184 | 0x0184 | 17108 | pcrel_exact | versions/2.0.4/src/code04_a_segment.c |
| 4 | combatsetup | 0xa0044458 | 0x4458 | 3972 | semantic_exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 5 | combatupdate | 0xa00453dc | 0x53DC | 198 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 6 | combatupdate2 | 0xa00454a2 | 0x54A2 | 2092 | semantic_exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 7 | compactitems | 0xa0045cce | 0x5CCE | 306 | semantic_exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 8 | delay | 0xa0045e00 | 0x5E00 | 48 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 9 | Display | 0xa0045e30 | 0x5E30 | 518 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 10 | drawbody | 0xa0046036 | 0x6036 | 618 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 11 | dropitem | 0xa00462a0 | 0x62A0 | 234 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 12 | thiefenc | 0xa004638a | 0x638A | 2458 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 13 | encounter | 0xa0046d24 | 0x6D24 | 614 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |
| 14 | encounter2 | 0xa0046f8a | 0x6F8A | 2596 | exact | versions/2.0.4/src/code04_b_segment.c + versions/2.0.4/src/code04_b_part2.c |

## CODE 5 (0xA0050000, 21,576 bytes, 20 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | fastplot | 0xa0050004 | 0x0004 | 216 | exact | versions/2.0.4/src/code05_a_segment.c |
| 2 | fileprep | 0xa00500dc | 0x00DC | 1996 | exact | versions/2.0.4/src/code05_a_segment.c |
| 3 | flashrange | 0xa00508a8 | 0x08A8 | 224 | exact | versions/2.0.4/src/code05_a_segment.c |
| 4 | loaddoor | 0xa0050988 | 0x0988 | 150 | exact | versions/2.0.4/src/code05_a_segment.c |
| 5 | loaddoor2 | 0xa0050a1e | 0x0A1E | 158 | exact | versions/2.0.4/src/code05_a_segment.c |
| 6 | savedoor2 | 0xa0050abc | 0x0ABC | 102 | exact | versions/2.0.4/src/code05_a_segment.c |
| 7 | flashmessage | 0xa0050b22 | 0x0B22 | 484 | exact | versions/2.0.4/src/code05_a_segment.c |
| 8 | getbattleorder | 0xa0050d06 | 0x0D06 | 752 | exact | versions/2.0.4/src/code05_a_segment.c |
| 9 | getchoice | 0xa0050ff6 | 0x0FF6 | 992 | exact | versions/2.0.4/src/code05_a_segment.c |
| 10 | getnumspells | 0xa00513d6 | 0x13D6 | 744 | semantic_exact | versions/2.0.4/src/code05_a_segment.c |
| 11 | getrange | 0xa00516be | 0x16BE | 804 | semantic_exact | versions/2.0.4/src/code05_a_segment.c |
| 12 | getscroll | 0xa00519e2 | 0x19E2 | 2198 | exact | versions/2.0.4/src/code05_a_segment.c |
| 13 | getselection | 0xa0052278 | 0x2278 | 28 | exact | versions/2.0.4/src/code05_a_segment.c |
| 14 | getup | 0xa0052294 | 0x2294 | 4088 | semantic_exact | versions/2.0.4/src/code05_b_segment.c |
| 15 | getword | 0xa005328c | 0x328C | 224 | exact | versions/2.0.4/src/code05_c_segment.c |
| 16 | Gender | 0xa005336c | 0x336C | 652 | exact | versions/2.0.4/src/code05_c_segment.c |
| 17 | HandleMenuChoice | 0xa00535f8 | 0x35F8 | 5622 | semantic_exact | versions/2.0.4/src/code05_c_segment.c |
| 18 | heal | 0xa0054bee | 0x4BEE | 372 | exact | versions/2.0.4/src/code05_c_segment.c |
| 19 | iconselect | 0xa0054d62 | 0x4D62 | 1636 | exact | versions/2.0.4/src/code05_c_segment.c |
| 20 | inwindow | 0xa00553c6 | 0x53C6 | 130 | exact | versions/2.0.4/src/code05_c_segment.c |

## CODE 6 (0xA0060000, 23,842 bytes, 16 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | items | 0xa0060004 | 0x0004 | 10412 | semantic_exact | versions/2.0.4/src/code06_a_segment.c |
| 2 | iteminfo | 0xa00628b0 | 0x28B0 | 1006 | semantic_exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 3 | killbody | 0xa0062c9e | 0x2C9E | 1110 | semantic_exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 4 | levelup | 0xa00630f4 | 0x30F4 | 1984 | semantic_exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 5 | loadsavedgame | 0xa00638b4 | 0x38B4 | 3788 | semantic_exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 6 | loadlog | 0xa0064780 | 0x4780 | 156 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 7 | savelog | 0xa006481c | 0x481C | 300 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 8 | loaditem | 0xa0064948 | 0x4948 | 252 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 9 | loadland | 0xa0064a44 | 0x4A44 | 226 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 10 | loadpixmap | 0xa0064b26 | 0x4B26 | 316 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 11 | loadspell2 | 0xa0064c62 | 0x4C62 | 210 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 12 | loadspell | 0xa0064d34 | 0x4D34 | 130 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 13 | makescroll | 0xa0064db6 | 0x4DB6 | 2106 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 14 | fastplotmap | 0xa00655f0 | 0x55F0 | 278 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 15 | setspellsmenu | 0xa0065706 | 0x5706 | 268 | exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |
| 16 | showmap | 0xa0065812 | 0x5812 | 1296 | semantic_exact | versions/2.0.4/src/code06_b_segment.c + versions/2.0.4/src/code06_b_part2.c |

## CODE 7 (0xA0070000, 30,720 bytes, 30 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | getexp | 0xa0070004 | 0x0004 | 116 | semantic_exact | versions/2.0.4/src/code07_a_segment.c |
| 2 | cleartarget | 0xa0070078 | 0x0078 | 68 | exact | versions/2.0.4/src/code07_a_segment.c |
| 3 | pict | 0xa00700bc | 0x00BC | 30 | exact | versions/2.0.4/src/code07_a_segment.c |
| 4 | string | 0xa00700da | 0x00DA | 32 | exact | versions/2.0.4/src/code07_a_segment.c |
| 5 | loadextracode | 0xa00700fa | 0x00FA | 102 | pcrel_exact | versions/2.0.4/src/code07_a_segment.c |
| 6 | tween | 0xa0070160 | 0x0160 | 30 | exact | versions/2.0.4/src/code07_a_segment.c |
| 7 | twixt | 0xa007017e | 0x017E | 48 | exact | versions/2.0.4/src/code07_a_segment.c |
| 8 | randrange | 0xa00701ae | 0x01AE | 30 | exact | versions/2.0.4/src/code07_a_segment.c |
| 9 | updateprep | 0xa00701cc | 0x01CC | 236 | exact | versions/2.0.4/src/code07_a_segment.c |
| 10 | movecalc | 0xa00702b8 | 0x02B8 | 752 | exact | versions/2.0.4/src/code07_a_segment.c |
| 11 | strength | 0xa00705a8 | 0x05A8 | 308 | exact | versions/2.0.4/src/code07_a_segment.c |
| 12 | getcharrange | 0xa00706dc | 0x06DC | 210 | semantic_exact | versions/2.0.4/src/code07_a_segment.c |
| 13 | GetDialogNum | 0xa00707ae | 0x07AE | 74 | exact | versions/2.0.4/src/code07_a_segment.c |
| 14 | xy | 0xa00707f8 | 0x07F8 | 334 | exact | versions/2.0.4/src/code07_a_segment.c |
| 15 | preferences | 0xa0070946 | 0x0946 | 2118 | pcrel_exact | versions/2.0.4/src/code07_a_segment.c |
| 16 | savechar | 0xa007118c | 0x118C | 414 | semantic_exact | versions/2.0.4/src/code07_a_segment.c |
| 17 | setfiletype | 0xa007132a | 0x132A | 82 | exact | versions/2.0.4/src/code07_a_segment.c |
| 18 | setfilekind | 0xa007137c | 0x137C | 184 | exact | versions/2.0.4/src/code07_a_segment.c |
| 19 | calcw | 0xa0071434 | 0x1434 | 146 | semantic_exact | versions/2.0.4/src/code07_a_segment.c |
| 20 | scrollitems | 0xa00714c6 | 0x14C6 | 1774 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 21 | scratch | 0xa0071bb4 | 0x1BB4 | 200 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 22 | modify | 0xa0071c7c | 0x1C7C | 346 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 23 | cancast | 0xa0071dd6 | 0x1DD6 | 156 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 24 | itemcost | 0xa0071e72 | 0x1E72 | 338 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 25 | moveicon | 0xa0071fc4 | 0x1FC4 | 6002 | pcrel_exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 26 | movemonster | 0xa0073736 | 0x3736 | 1536 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 27 | moveparty | 0xa0073d36 | 0x3D36 | 286 | exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 28 | Name | 0xa0073e54 | 0x3E54 | 974 | pcrel_exact | versions/2.0.4/src/code07_b_segment.c + versions/2.0.4/src/code07_b_part2.c |
| 29 | newcharacter | 0xa0074222 | 0x4222 | 3082 | semantic_exact | versions/2.0.4/src/code07_c_segment.c + versions/2.0.4/src/code07_c_part2.c |
| 30 | newland | 0xa0074e2c | 0x4E2C | 10708 | semantic_exact | versions/2.0.4/src/code07_c_segment.c + versions/2.0.4/src/code07_c_part2.c |

## CODE 8 (0xA0080000, 19,158 bytes, 22 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | number | 0xa0080004 | 0x0004 | 86 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 2 | partyselect | 0xa008005a | 0x005A | 5212 | pcrel_exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 3 | partyloss | 0xa00814b6 | 0x14B6 | 560 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 4 | placemonster | 0xa00816e6 | 0x16E6 | 302 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 5 | ploticon | 0xa0081814 | 0x1814 | 86 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 6 | ploticon3 | 0xa008186a | 0x186A | 56 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 7 | plotitem | 0xa00818a2 | 0x18A2 | 396 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 8 | plotportrait | 0xa0081a2e | 0x1A2E | 326 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 9 | updateport | 0xa0081b74 | 0x1B74 | 280 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 10 | addcharlist | 0xa0081c8c | 0x1C8C | 204 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 11 | deletechar | 0xa0081d58 | 0x1D58 | 296 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 12 | poolmoney | 0xa0081e80 | 0x1E80 | 222 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 13 | pickportrait | 0xa0081f5e | 0x1F5E | 1636 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 14 | picklock | 0xa00825c2 | 0x25C2 | 826 | semantic_exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 15 | yesno | 0xa00828fc | 0x28FC | 468 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 16 | choice2 | 0xa0082ad0 | 0x2AD0 | 570 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 17 | pickrace | 0xa0082d0a | 0x2D0A | 736 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 18 | reduce | 0xa0082fea | 0x2FEA | 906 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 19 | pickclass | 0xa0083374 | 0x3374 | 722 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 20 | removeitem | 0xa0083646 | 0x3646 | 886 | exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 21 | resist | 0xa00839bc | 0x39BC | 954 | semantic_exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |
| 22 | resolvespell | 0xa0083d76 | 0x3D76 | 3424 | pcrel_exact | versions/2.0.4/src/code08_segment.c + versions/2.0.4/src/code08_part2.c |

## CODE 9 (0xA0090000, 15,048 bytes, 27 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | savegame | 0xa0090004 | 0x0004 | 2718 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 2 | saveland | 0xa0090aa2 | 0x0AA2 | 182 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 3 | direction | 0xa0090b58 | 0x0B58 | 488 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 4 | order | 0xa0090d40 | 0x0D40 | 200 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 5 | save_0b38 | 0xa0090e08 | 0x0E08 | 188 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 6 | shoploop | 0xa0090ec4 | 0x0EC4 | 674 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 7 | initscenario | 0xa0091166 | 0x1166 | 2492 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 8 | dividemoney | 0xa0091b22 | 0x1B22 | 288 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 9 | Rand | 0xa0091c42 | 0x1C42 | 56 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 10 | DialogNumLong | 0xa0091c7a | 0x1C7A | 78 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 11 | DialogNum | 0xa0091cc8 | 0x1CC8 | 80 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 12 | DialogStr | 0xa0091d18 | 0x1D18 | 50 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 13 | seg09_15ae | 0xa0091d4a | 0x1D4A | 192 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 14 | scatter | 0xa0091e0a | 0x1E0A | 410 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 15 | checkdemo | 0xa0091fa4 | 0x1FA4 | 122 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 16 | shareware | 0xa009201e | 0x201E | 1872 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 17 | showcharge | 0xa009276e | 0x276E | 140 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 18 | showcharge2 | 0xa00927fa | 0x27FA | 56 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 19 | showpartyinfo | 0xa0092832 | 0x2832 | 956 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 20 | showmoninfo | 0xa0092bee | 0x2BEE | 466 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 21 | showresult | 0xa0092dc0 | 0x2DC0 | 434 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 22 | seg09_2396 | 0xa0092f72 | 0x2F72 | 106 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 23 | openshop | 0xa0092fdc | 0x2FDC | 924 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 24 | showspecial | 0xa0093378 | 0x3378 | 268 | pcrel_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 25 | drawspellfields | 0xa0093484 | 0x3484 | 388 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 26 | showtargets | 0xa0093608 | 0x3608 | 590 | semantic_exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |
| 27 | warn | 0xa0093856 | 0x3856 | 626 | exact | versions/2.0.4/src/code09_segment.c + versions/2.0.4/src/code09_part2.c |

## CODE 10 (0xA00A0000, 27,500 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | showresults | 0xa00a0004 | 0x0004 | 2548 | exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 2 | showspellinfo | 0xa00a09f8 | 0x09F8 | 520 | exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 3 | spellinfoupdate | 0xa00a0c00 | 0x0C00 | 834 | exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 4 | ShowStats | 0xa00a0f42 | 0x0F42 | 1322 | exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 5 | showtargets_10 | 0xa00a146c | 0x146C | 442 | semantic_exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 6 | spelllist | 0xa00a1626 | 0x1626 | 1772 | pcrel_exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 7 | spelleffect | 0xa00a1d12 | 0x1D12 | 604 | exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 8 | Spellselect | 0xa00a1f6e | 0x1F6E | 4832 | semantic_exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 9 | spelltargets | 0xa00a324e | 0x324E | 1402 | exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 10 | swap | 0xa00a37c8 | 0x37C8 | 2540 | pcrel_exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 11 | takegold | 0xa00a41b4 | 0x41B4 | 226 | semantic_exact | versions/2.0.4/src/code10_a_segment.c + versions/2.0.4/src/code10_a_part2.c |
| 12 | temple | 0xa00a4296 | 0x4296 | 2450 | pcrel_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 13 | textbox | 0xa00a4c28 | 0x4C28 | 646 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 14 | timeclick | 0xa00a4eae | 0x4EAE | 1914 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 15 | updatewalls | 0xa00a5628 | 0x5628 | 512 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 16 | plotwall | 0xa00a5828 | 0x5828 | 120 | exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 17 | threed | 0xa00a58a0 | 0x58A0 | 3036 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 18 | tickcheck | 0xa00a647c | 0x647C | 298 | exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 19 | updatetorch | 0xa00a65a6 | 0x65A6 | 288 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 20 | downbutton | 0xa00a66c6 | 0x66C6 | 120 | exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 21 | upbutton | 0xa00a673e | 0x673E | 134 | exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 22 | finddxdy | 0xa00a67c4 | 0x67C4 | 274 | pcrel_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 23 | toweap | 0xa00a68d6 | 0x68D6 | 250 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 24 | tomissle | 0xa00a69d0 | 0x69D0 | 118 | semantic_exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |
| 25 | missileset | 0xa00a6a46 | 0x6A46 | 294 | exact | versions/2.0.4/src/code10_b_segment.c + versions/2.0.4/src/code10_b_part2.c |

## CODE 11 (0xA00B0000, 13,040 bytes, 26 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | SetupFade | 0xa00b0004 | 0x0004 | 80 | exact | versions/2.0.4/src/code11_a_segment.c |
| 2 | CalcFadeStep | 0xa00b0054 | 0x0054 | 114 | exact | versions/2.0.4/src/code11_a_segment.c |
| 3 | FadeOut | 0xa00b00c6 | 0x00C6 | 184 | exact | versions/2.0.4/src/code11_a_segment.c |
| 4 | FadeIn | 0xa00b017e | 0x017E | 216 | exact | versions/2.0.4/src/code11_a_segment.c |
| 5 | FadeBlack | 0xa00b0256 | 0x0256 | 82 | exact | versions/2.0.4/src/code11_a_segment.c |
| 6 | CleanupFade | 0xa00b02a8 | 0x02A8 | 130 | exact | versions/2.0.4/src/code11_a_segment.c |
| 7 | FadeScreen | 0xa00b032a | 0x032A | 128 | exact | versions/2.0.4/src/code11_a_segment.c |
| 8 | getversion | 0xa00b03aa | 0x03AA | 68 | exact | versions/2.0.4/src/code11_a_segment.c |
| 9 | MenuInit | 0xa00b03ee | 0x03EE | 510 | exact | versions/2.0.4/src/code11_a_segment.c |
| 10 | updatemonstermenu | 0xa00b05ec | 0x05EC | 938 | exact | versions/2.0.4/src/code11_a_segment.c |
| 11 | updatemoney | 0xa00b0996 | 0x0996 | 238 | exact | versions/2.0.4/src/code11_a_segment.c |
| 12 | updatearrow | 0xa00b0a84 | 0x0A84 | 274 | exact | versions/2.0.4/src/code11_a_segment.c |
| 13 | updatebooty | 0xa00b0b96 | 0x0B96 | 322 | exact | versions/2.0.4/src/code11_a_segment.c |
| 14 | updatechar | 0xa00b0cd8 | 0x0CD8 | 1120 | pcrel_exact | versions/2.0.4/src/code11_b_segment.c |
| 15 | updatecharinfo | 0xa00b1138 | 0x1138 | 924 | exact | versions/2.0.4/src/code11_b_segment.c |
| 16 | updatecharshort | 0xa00b14d4 | 0x14D4 | 550 | pcrel_exact | versions/2.0.4/src/code11_b_segment.c |
| 17 | updatecontrols | 0xa00b16fa | 0x16FA | 872 | exact | versions/2.0.4/src/code11_b_segment.c |
| 18 | updatefat | 0xa00b1a62 | 0x1A62 | 402 | exact | versions/2.0.4/src/code11_b_segment.c |
| 19 | updateitems | 0xa00b1bf4 | 0x1BF4 | 422 | semantic_exact | versions/2.0.4/src/code11_b_segment.c |
| 20 | updatelight | 0xa00b1d9a | 0x1D9A | 142 | exact | versions/2.0.4/src/code11_b_segment.c |
| 21 | updatepictbox | 0xa00b1e28 | 0x1E28 | 338 | exact | versions/2.0.4/src/code11_b_segment.c |
| 22 | updatespec | 0xa00b1f7a | 0x1F7A | 626 | semantic_exact | versions/2.0.4/src/code11_b_segment.c |
| 23 | updatespell | 0xa00b21ec | 0x21EC | 304 | exact | versions/2.0.4/src/code11_b_segment.c |
| 24 | viewcharacter | 0xa00b231c | 0x231C | 1688 | exact | versions/2.0.4/src/code11_b_segment.c |
| 25 | wear | 0xa00b29b4 | 0x29B4 | 1954 | semantic_exact | versions/2.0.4/src/code11_b_segment.c |
| 26 | setfree | 0xa00b3156 | 0x3156 | 410 | exact | versions/2.0.4/src/code11_b_segment.c |

## CODE 12 (0xA00C0000, 10,194 bytes, 26 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | ToolBoxInit | 0xa00c0004 | 0x0004 | 2908 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 2 | realmz_main | 0xa00c0b60 | 0x0B60 | 190 | pcrel_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 3 | MainLoop | 0xa00c0c1e | 0x0C1E | 52 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 4 | HandleEvent | 0xa00c0c52 | 0x0C52 | 506 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 5 | showgold | 0xa00c0e4c | 0x0E4C | 170 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 6 | selectportrait | 0xa00c0ef6 | 0x0EF6 | 402 | pcrel_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 7 | newcharacter | 0xa00c1088 | 0x1088 | 382 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 8 | openmain | 0xa00c1206 | 0x1206 | 762 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 9 | mainloop2 | 0xa00c1500 | 0x1500 | 1098 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 10 | updatemain | 0xa00c194a | 0x194A | 202 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 11 | allocbuffers | 0xa00c1a14 | 0x1A14 | 308 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 12 | drawparty | 0xa00c1b48 | 0x1B48 | 72 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 13 | updatepartyselect | 0xa00c1b90 | 0x1B90 | 104 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 14 | centeronwho | 0xa00c1bf8 | 0x1BF8 | 222 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 15 | memout | 0xa00c1cd6 | 0x1CD6 | 50 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 16 | checksave | 0xa00c1d08 | 0x1D08 | 258 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 17 | checkstat | 0xa00c1e0a | 0x1E0A | 240 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 18 | initbuffers | 0xa00c1efa | 0x1EFA | 700 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 19 | drawline | 0xa00c21b6 | 0x21B6 | 146 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 20 | quitgame | 0xa00c2248 | 0x2248 | 324 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 21 | makepath | 0xa00c238c | 0x238C | 38 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 22 | saveback | 0xa00c23b2 | 0x23B2 | 106 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 23 | restoreback | 0xa00c241c | 0x241C | 106 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 24 | openscenario | 0xa00c2486 | 0x2486 | 496 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 25 | quiet | 0xa00c2676 | 0x2676 | 74 | exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |
| 26 | sound | 0xa00c26c0 | 0x26C0 | 274 | semantic_exact | versions/2.0.4/src/code12_segment.c + versions/2.0.4/src/code12_part2.c |

## CODE 17 (0xA0110000, 7,286 bytes, 5 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | updatecompass | 0xa0110004 | 0x0004 | 202 | exact | versions/2.0.4/src/code17_segment.c |
| 2 | UpdateWindow | 0xa01100ce | 0x00CE | 522 | exact | versions/2.0.4/src/code17_segment.c |
| 3 | Render | 0xa01102d8 | 0x02D8 | 1406 | exact | versions/2.0.4/src/code17_segment.c |
| 4 | SetViewVariables | 0xa0110856 | 0x0856 | 3398 | semantic_exact | versions/2.0.4/src/code17_segment.c |
| 5 | GWorldInit | 0xa011159c | 0x159C | 1754 | exact | versions/2.0.4/src/code17_segment.c |
