# Realmz 1.6.2 — Verified Function Map

Complete function map across all 11 game CODE segments (CODE 2..12) in Realmz 1.6.2 (`vers#1: 1.6.2`, THINK C 5.0.x, 14 CODE resources, `belowA5 = 177,478` bytes, 257 jump-table entries).

| Segment | Base VAddr | Size (B) | Functions | vs 2.0.4 |
|---:|---|---:|---:|---|
| CODE 2 | 0xA0020000 | 26,822 | 9 | -250 B |
| CODE 3 | 0xA0030000 | 31,230 | 19 | -1,072 B |
| CODE 4 | 0xA0040000 | 31,504 | 14 | +354 B |
| CODE 5 | 0xA0050000 | 21,010 | 20 | -566 B |
| CODE 6 | 0xA0060000 | 23,332 | 16 | -510 B |
| CODE 7 | 0xA0070000 | 30,468 | 28 | -252 B |
| CODE 8 | 0xA0080000 | 19,728 | 22 | +570 B |
| CODE 9 | 0xA0090000 | 15,244 | 28 | +196 B |
| CODE 10 | 0xA00A0000 | 26,466 | 25 | -1,034 B |
| CODE 11 | 0xA00B0000 | 12,770 | 23 | -270 B |
| CODE 12 | 0xA00C0000 | 10,016 | 22 | -178 B |
| **Total** | — | **248,590** | **226** | **No CODE 17** |

## CODE 2 (0xA0020000, 26,822 bytes, 9 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | actionpicker | 0xa0020004 | 0x0004 | 922 | vs 2.0.4: 922B vs 922B (sim=1.000) |
| 2 | attack | 0xa002039e | 0x039E | 2502 | vs 2.0.4: 2502B vs 2520B (sim=0.993) |
| 3 | attack2 | 0xa0020d64 | 0x0D64 | 6928 | vs 2.0.4: 6928B vs 6996B (sim=0.993) |
| 4 | beast | 0xa0022874 | 0x2874 | 2028 | vs 2.0.4: 2028B vs 2036B (sim=0.998) |
| 5 | bodyfield | 0xa0023060 | 0x3060 | 268 | vs 2.0.4: 268B vs 256B (sim=0.450) |
| 6 | bodyground | 0xa002316c | 0x316C | 352 | vs 2.0.4: 352B vs 344B (sim=0.509) |
| 7 | booty | 0xa00232cc | 0x32CC | 8716 | vs 2.0.4: 8716B vs 8488B (sim=0.978) |
| 8 | buttonchoice | 0xa00254d8 | 0x54D8 | 4486 | vs 2.0.4: 4486B vs 4622B (sim=0.963) |
| 9 | cansee | 0xa002665e | 0x665E | 616 | vs 2.0.4: 616B vs 630B (sim=0.652) |

## CODE 3 (0xA0030000, 31,230 bytes, 19 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | castspell | 0xa0030004 | 0x0004 | 5250 | vs 2.0.4: 5250B vs 5022B (sim=0.945) |
| 2 | centerpict | 0xa0031486 | 0x1486 | 2468 | vs 2.0.4: 2468B vs 2468B (sim=1.000) |
| 3 | centerfield | 0xa0031e2a | 0x1E2A | 666 | vs 2.0.4: 666B vs 658B (sim=0.728) |
| 4 | centerpict | 0xa00320c4 | 0x20C4 | 1672 | vs 2.0.4: 1672B vs 1718B (sim=0.882) |
| 5 | nexttarget | 0xa003274c | 0x274C | 308 | vs 2.0.4: 308B vs 286B (sim=0.505) |
| 6 | change | 0xa0032880 | 0x2880 | 1060 | vs 2.0.4: 1060B vs 1082B (sim=0.898) |
| 7 | checkforenemy | 0xa0032ca4 | 0x2CA4 | 1670 | vs 2.0.4: 1670B vs 1670B (sim=1.000) |
| 8 | checkforsecret | 0xa003332a | 0x332A | 682 | vs 2.0.4: 682B vs 610B (sim=0.664) |
| 9 | checkfortype | 0xa00335d4 | 0x35D4 | 138 | vs 2.0.4: 138B vs 128B (sim=0.714) |
| 10 | checkkeypad | 0xa003365e | 0x365E | 522 | vs 2.0.4: 522B vs 972B (sim=0.578) |
| 11 | checkmoney | 0xa0033868 | 0x3868 | 78 | vs 2.0.4: 78B vs 78B (sim=1.000) |
| 12 | checkrange | 0xa00338b6 | 0x38B6 | 366 | vs 2.0.4: 366B vs 356B (sim=0.898) |
| 13 | checkforitem | 0xa0033a24 | 0x3A24 | 280 | vs 2.0.4: 280B vs 280B (sim=1.000) |
| 14 | shopchoice | 0xa0033b3c | 0x3B3C | 3870 | vs 2.0.4: 3870B vs 4056B (sim=0.963) |
| 15 | chooseclass | 0xa0034a5a | 0x4A5A | 594 | vs 2.0.4: 594B vs 594B (sim=1.000) |
| 16 | collide | 0xa0034cac | 0x4CAC | 532 | vs 2.0.4: 532B vs 476B (sim=0.542) |
| 17 | combat | 0xa0034ec0 | 0x4EC0 | 7844 | vs 2.0.4: 7844B vs 8296B (sim=0.948) |
| 18 | combaterror | 0xa0036d64 | 0x6D64 | 212 | vs 2.0.4: 212B vs 212B (sim=1.000) |
| 19 | combatmap | 0xa0036e38 | 0x6E38 | 3014 | vs 2.0.4: 3014B vs 3014B (sim=1.000) |

## CODE 4 (0xA0040000, 31,504 bytes, 14 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | combatinfo | 0xa0040004 | 0x0004 | 328 | vs 2.0.4: 328B vs 328B (sim=0.899) |
| 2 | checkdelay | 0xa004014c | 0x014C | 56 | vs 2.0.4: 56B vs 56B (sim=1.000) |
| 3 | combatchoice | 0xa0040184 | 0x0184 | 17012 | vs 2.0.4: 17012B vs 17108B (sim=0.985) |
| 4 | combatsetup | 0xa00443f8 | 0x43F8 | 3948 | vs 2.0.4: 3948B vs 3972B (sim=0.992) |
| 5 | combatupdate | 0xa0045364 | 0x5364 | 212 | vs 2.0.4: 212B vs 198B (sim=0.815) |
| 6 | combatupdate2 | 0xa0045438 | 0x5438 | 2310 | vs 2.0.4: 2310B vs 2092B (sim=0.715) |
| 7 | compactitems | 0xa0045d3e | 0x5D3E | 488 | vs 2.0.4: 488B vs 306B (sim=0.264) |
| 8 | delay | 0xa0045f26 | 0x5F26 | 48 | vs 2.0.4: 48B vs 48B (sim=0.979) |
| 9 | Display | 0xa0045f56 | 0x5F56 | 606 | vs 2.0.4: 606B vs 518B (sim=0.705) |
| 10 | drawbody | 0xa00461b4 | 0x61B4 | 710 | vs 2.0.4: 710B vs 618B (sim=0.765) |
| 11 | dropitem | 0xa004647a | 0x647A | 326 | vs 2.0.4: 326B vs 234B (sim=0.429) |
| 12 | thiefenc | 0xa00465c0 | 0x65C0 | 2428 | vs 2.0.4: 2428B vs 2458B (sim=0.981) |
| 13 | encounter | 0xa0046f3c | 0x6F3C | 606 | vs 2.0.4: 606B vs 614B (sim=0.989) |
| 14 | encounter2 | 0xa004719a | 0x719A | 2422 | vs 2.0.4: 2422B vs 2596B (sim=0.931) |

## CODE 5 (0xA0050000, 21,010 bytes, 20 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | fastplot | 0xa0050004 | 0x0004 | 216 | vs 2.0.4: 216B vs 216B (sim=0.991) |
| 2 | fileprep | 0xa00500dc | 0x00DC | 1982 | vs 2.0.4: 1982B vs 1996B (sim=0.987) |
| 3 | flashrange | 0xa005089a | 0x089A | 234 | vs 2.0.4: 234B vs 224B (sim=0.769) |
| 4 | loaddoor | 0xa0050984 | 0x0984 | 150 | vs 2.0.4: 150B vs 150B (sim=1.000) |
| 5 | loaddoor2 | 0xa0050a1a | 0x0A1A | 158 | vs 2.0.4: 158B vs 158B (sim=1.000) |
| 6 | savedoor2 | 0xa0050ab8 | 0x0AB8 | 102 | vs 2.0.4: 102B vs 102B (sim=1.000) |
| 7 | flashmessage | 0xa0050b1e | 0x0B1E | 484 | vs 2.0.4: 484B vs 484B (sim=1.000) |
| 8 | getbattleorder | 0xa0050d02 | 0x0D02 | 752 | vs 2.0.4: 752B vs 752B (sim=1.000) |
| 9 | getchoice | 0xa0050ff2 | 0x0FF2 | 992 | vs 2.0.4: 992B vs 992B (sim=1.000) |
| 10 | getnumspells | 0xa00513d2 | 0x13D2 | 774 | vs 2.0.4: 774B vs 744B (sim=0.372) |
| 11 | getrange | 0xa00516d8 | 0x16D8 | 896 | vs 2.0.4: 896B vs 804B (sim=0.524) |
| 12 | getscroll | 0xa0051a58 | 0x1A58 | 2150 | vs 2.0.4: 2150B vs 2198B (sim=0.967) |
| 13 | getselection | 0xa00522be | 0x22BE | 28 | vs 2.0.4: 28B vs 28B (sim=1.000) |
| 14 | getup | 0xa00522da | 0x22DA | 4130 | vs 2.0.4: 4130B vs 4088B (sim=0.974) |
| 15 | getword | 0xa00532fc | 0x32FC | 228 | vs 2.0.4: 228B vs 224B (sim=0.960) |
| 16 | Gender | 0xa00533e0 | 0x33E0 | 652 | vs 2.0.4: 652B vs 652B (sim=1.000) |
| 17 | HandleMenuChoice | 0xa005366c | 0x366C | 4854 | vs 2.0.4: 4854B vs 5622B (sim=0.783) |
| 18 | heal | 0xa0054962 | 0x4962 | 442 | vs 2.0.4: 442B vs 372B (sim=0.496) |
| 19 | iconselect | 0xa0054b1c | 0x4B1C | 1644 | vs 2.0.4: 1644B vs 1636B (sim=0.927) |
| 20 | inwindow | 0xa0055188 | 0x5188 | 138 | vs 2.0.4: 138B vs 130B (sim=0.739) |

## CODE 6 (0xA0060000, 23,332 bytes, 16 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | killbody | 0xa0060004 | 0x0004 | 1156 | vs 2.0.4: 1156B vs 1110B (sim=0.288) |
| 2 | levelup | 0xa0060488 | 0x0488 | 2050 | vs 2.0.4: 2050B vs 1984B (sim=0.749) |
| 3 | loadsavedgame | 0xa0060c8a | 0x0C8A | 3354 | vs 2.0.4: 3354B vs 3788B (sim=0.689) |
| 4 | loadlog | 0xa00619a4 | 0x19A4 | 156 | vs 2.0.4: 156B vs 156B (sim=1.000) |
| 5 | savelog | 0xa0061a40 | 0x1A40 | 300 | vs 2.0.4: 300B vs 300B (sim=1.000) |
| 6 | loaditem | 0xa0061b6c | 0x1B6C | 252 | vs 2.0.4: 252B vs 252B (sim=1.000) |
| 7 | loadland | 0xa0061c68 | 0x1C68 | 226 | vs 2.0.4: 226B vs 226B (sim=1.000) |
| 8 | loadpixmap | 0xa0061d4a | 0x1D4A | 316 | vs 2.0.4: 316B vs 316B (sim=1.000) |
| 9 | loadspell2 | 0xa0061e86 | 0x1E86 | 210 | vs 2.0.4: 210B vs 210B (sim=1.000) |
| 10 | loadspell | 0xa0061f58 | 0x1F58 | 130 | vs 2.0.4: 130B vs 130B (sim=1.000) |
| 11 | makescroll | 0xa0061fda | 0x1FDA | 2076 | vs 2.0.4: 2076B vs 2106B (sim=0.972) |
| 12 | fastplotmap | 0xa00627f6 | 0x27F6 | 278 | vs 2.0.4: 278B vs 278B (sim=1.000) |
| 13 | setspellsmenu | 0xa006290c | 0x290C | 280 | vs 2.0.4: 280B vs 268B (sim=0.843) |
| 14 | showmap | 0xa0062a24 | 0x2A24 | 1244 | vs 2.0.4: 1244B vs 1296B (sim=0.842) |
| 15 | items | 0xa0062f00 | 0x2F00 | 10294 | vs 2.0.4: 10294B vs 10412B (sim=0.972) |
| 16 | iteminfo | 0xa0065736 | 0x5736 | 1006 | vs 2.0.4: 1006B vs 1006B (sim=0.996) |

## CODE 7 (0xA0070000, 30,468 bytes, 28 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | getexp | 0xa0070004 | 0x0004 | 116 | vs 2.0.4: 116B vs 116B (sim=0.983) |
| 2 | cleartarget | 0xa0070078 | 0x0078 | 74 | vs 2.0.4: 74B vs 68B (sim=0.648) |
| 3 | pict | 0xa00700c2 | 0x00C2 | 30 | vs 2.0.4: 30B vs 30B (sim=1.000) |
| 4 | string | 0xa00700e0 | 0x00E0 | 32 | vs 2.0.4: 32B vs 32B (sim=1.000) |
| 5 | loadextracode | 0xa0070100 | 0x0100 | 102 | vs 2.0.4: 102B vs 102B (sim=0.980) |
| 6 | tween | 0xa0070166 | 0x0166 | 30 | vs 2.0.4: 30B vs 30B (sim=1.000) |
| 7 | twixt | 0xa0070184 | 0x0184 | 48 | vs 2.0.4: 48B vs 48B (sim=1.000) |
| 8 | randrange | 0xa00701b4 | 0x01B4 | 30 | vs 2.0.4: 30B vs 30B (sim=1.000) |
| 9 | updateprep | 0xa00701d2 | 0x01D2 | 250 | vs 2.0.4: 250B vs 236B (sim=0.823) |
| 10 | movecalc | 0xa00702cc | 0x02CC | 1310 | vs 2.0.4: 1310B vs 752B (sim=0.729) |
| 11 | GetDialogNum | 0xa00707ea | 0x07EA | 74 | vs 2.0.4: 74B vs 74B (sim=1.000) |
| 12 | xy | 0xa0070834 | 0x0834 | 326 | vs 2.0.4: 326B vs 334B (sim=0.988) |
| 13 | preferences | 0xa007097a | 0x097A | 1958 | vs 2.0.4: 1958B vs 2118B (sim=0.948) |
| 14 | savechar | 0xa0071120 | 0x1120 | 454 | vs 2.0.4: 454B vs 414B (sim=0.751) |
| 15 | setfiletype | 0xa00712e6 | 0x12E6 | 82 | vs 2.0.4: 82B vs 82B (sim=0.976) |
| 16 | setfilekind | 0xa0071338 | 0x1338 | 184 | vs 2.0.4: 184B vs 184B (sim=1.000) |
| 17 | calcw | 0xa00713f0 | 0x13F0 | 238 | vs 2.0.4: 238B vs 146B (sim=0.349) |
| 18 | scrollitems | 0xa00714de | 0x14DE | 2192 | vs 2.0.4: 2192B vs 1774B (sim=0.628) |
| 19 | scratch | 0xa0071d6e | 0x1D6E | 186 | vs 2.0.4: 186B vs 200B (sim=0.948) |
| 20 | modify | 0xa0071e28 | 0x1E28 | 346 | vs 2.0.4: 346B vs 346B (sim=0.994) |
| 21 | cancast | 0xa0071f82 | 0x1F82 | 216 | vs 2.0.4: 216B vs 156B (sim=0.522) |
| 22 | itemcost | 0xa007205a | 0x205A | 338 | vs 2.0.4: 338B vs 338B (sim=1.000) |
| 23 | moveicon | 0xa00721ac | 0x21AC | 5982 | vs 2.0.4: 5982B vs 6002B (sim=0.993) |
| 24 | movemonster | 0xa007390a | 0x390A | 1536 | vs 2.0.4: 1536B vs 1536B (sim=1.000) |
| 25 | moveparty | 0xa0073f0a | 0x3F0A | 288 | vs 2.0.4: 288B vs 286B (sim=0.794) |
| 26 | Name | 0xa007402a | 0x402A | 982 | vs 2.0.4: 982B vs 974B (sim=0.995) |
| 27 | newcharacter | 0xa0074400 | 0x4400 | 3072 | vs 2.0.4: 3072B vs 3082B (sim=0.986) |
| 28 | newland | 0xa0075000 | 0x5000 | 9988 | vs 2.0.4: 9988B vs 10708B (sim=0.892) |

## CODE 8 (0xA0080000, 19,728 bytes, 22 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | partyselect | 0xa0080004 | 0x0004 | 5110 | vs 2.0.4: 5110B vs 5212B (sim=0.921) |
| 2 | partyloss | 0xa00813fa | 0x13FA | 588 | vs 2.0.4: 588B vs 560B (sim=0.725) |
| 3 | placemonster | 0xa0081646 | 0x1646 | 464 | vs 2.0.4: 464B vs 302B (sim=0.363) |
| 4 | ploticon | 0xa0081816 | 0x1816 | 86 | vs 2.0.4: 86B vs 86B (sim=1.000) |
| 5 | ploticon3 | 0xa008186c | 0x186C | 56 | vs 2.0.4: 56B vs 56B (sim=1.000) |
| 6 | plotitem | 0xa00818a4 | 0x18A4 | 396 | vs 2.0.4: 396B vs 396B (sim=0.995) |
| 7 | ploticon3 | 0xa0081a30 | 0x1A30 | 104 | vs 2.0.4: 104B vs 56B (sim=0.700) |
| 8 | updateport | 0xa0081a98 | 0x1A98 | 280 | vs 2.0.4: 280B vs 280B (sim=0.321) |
| 9 | addcharlist | 0xa0081bb0 | 0x1BB0 | 202 | vs 2.0.4: 202B vs 204B (sim=0.941) |
| 10 | deletechar | 0xa0081c7a | 0x1C7A | 298 | vs 2.0.4: 298B vs 296B (sim=0.939) |
| 11 | poolmoney | 0xa0081da4 | 0x1DA4 | 332 | vs 2.0.4: 332B vs 222B (sim=0.455) |
| 12 | pickportrait | 0xa0081ef0 | 0x1EF0 | 1644 | vs 2.0.4: 1644B vs 1636B (sim=0.921) |
| 13 | picklock | 0xa008255c | 0x255C | 826 | vs 2.0.4: 826B vs 826B (sim=1.000) |
| 14 | yesno | 0xa0082896 | 0x2896 | 468 | vs 2.0.4: 468B vs 468B (sim=0.991) |
| 15 | choice2 | 0xa0082a6a | 0x2A6A | 570 | vs 2.0.4: 570B vs 570B (sim=1.000) |
| 16 | pickrace | 0xa0082ca4 | 0x2CA4 | 736 | vs 2.0.4: 736B vs 736B (sim=0.997) |
| 17 | reduce | 0xa0082f84 | 0x2F84 | 1220 | vs 2.0.4: 1220B vs 906B (sim=0.467) |
| 18 | pickclass | 0xa0083448 | 0x3448 | 722 | vs 2.0.4: 722B vs 722B (sim=0.997) |
| 19 | removeitem | 0xa008371a | 0x371A | 1124 | vs 2.0.4: 1124B vs 886B (sim=0.474) |
| 20 | resist | 0xa0083b7e | 0x3B7E | 1024 | vs 2.0.4: 1024B vs 954B (sim=0.658) |
| 21 | resolvespell | 0xa0083f7e | 0x3F7E | 3388 | vs 2.0.4: 3388B vs 3424B (sim=0.985) |
| 22 | number | 0xa0084cba | 0x4CBA | 86 | vs 2.0.4: 86B vs 86B (sim=1.000) |

## CODE 9 (0xA0090000, 15,244 bytes, 28 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | savegame | 0xa0090004 | 0x0004 | 2484 | vs 2.0.4: 2484B vs 2718B (sim=0.526) |
| 2 | saveland | 0xa00909b8 | 0x09B8 | 182 | vs 2.0.4: 182B vs 182B (sim=1.000) |
| 3 | direction | 0xa0090a6e | 0x0A6E | 488 | vs 2.0.4: 488B vs 488B (sim=1.000) |
| 4 | order | 0xa0090c56 | 0x0C56 | 196 | vs 2.0.4: 196B vs 200B (sim=0.626) |
| 5 | save_0b38 | 0xa0090d1a | 0x0D1A | 188 | vs 2.0.4: 188B vs 188B (sim=1.000) |
| 6 | shoploop | 0xa0090dd6 | 0x0DD6 | 670 | vs 2.0.4: 670B vs 674B (sim=0.933) |
| 7 | initscenario | 0xa0091074 | 0x1074 | 2530 | vs 2.0.4: 2530B vs 2492B (sim=0.941) |
| 8 | dividemoney | 0xa0091a56 | 0x1A56 | 378 | vs 2.0.4: 378B vs 288B (sim=0.306) |
| 9 | Rand | 0xa0091bd0 | 0x1BD0 | 56 | vs 2.0.4: 56B vs 56B (sim=1.000) |
| 10 | DialogNumLong | 0xa0091c08 | 0x1C08 | 78 | vs 2.0.4: 78B vs 78B (sim=1.000) |
| 11 | DialogNum | 0xa0091c56 | 0x1C56 | 80 | vs 2.0.4: 80B vs 80B (sim=1.000) |
| 12 | DialogStr | 0xa0091ca6 | 0x1CA6 | 50 | vs 2.0.4: 50B vs 50B (sim=1.000) |
| 13 | seg09_15ae | 0xa0091cd8 | 0x1CD8 | 192 | vs 2.0.4: 192B vs 192B (sim=0.932) |
| 14 | scatter | 0xa0091d98 | 0x1D98 | 422 | vs 2.0.4: 422B vs 410B (sim=0.666) |
| 15 | shareware | 0xa0091f3e | 0x1F3E | 1872 | vs 2.0.4: 1872B vs 1872B (sim=0.993) |
| 16 | checkdemo | 0xa009268e | 0x268E | 122 | vs 2.0.4: 122B vs 122B (sim=1.000) |
| 17 | showcharge | 0xa0092708 | 0x2708 | 172 | vs 2.0.4: 172B vs 140B (sim=0.667) |
| 18 | showcharge2 | 0xa00927b4 | 0x27B4 | 56 | vs 2.0.4: 56B vs 56B (sim=0.964) |
| 19 | showpartyinfo | 0xa00927ec | 0x27EC | 1202 | vs 2.0.4: 1202B vs 956B (sim=0.414) |
| 20 | showmoninfo | 0xa0092c9e | 0x2C9E | 490 | vs 2.0.4: 490B vs 466B (sim=0.743) |
| 21 | showresult | 0xa0092e88 | 0x2E88 | 434 | vs 2.0.4: 434B vs 434B (sim=1.000) |
| 22 | seg09_2396 | 0xa009303a | 0x303A | 106 | vs 2.0.4: 106B vs 106B (sim=1.000) |
| 23 | openshop | 0xa00930a4 | 0x30A4 | 898 | vs 2.0.4: 898B vs 924B (sim=0.974) |
| 24 | showspecial | 0xa0093426 | 0x3426 | 268 | vs 2.0.4: 268B vs 268B (sim=0.985) |
| 25 | drawspellfields | 0xa0093532 | 0x3532 | 400 | vs 2.0.4: 400B vs 388B (sim=0.503) |
| 26 | showtargets | 0xa00936c2 | 0x36C2 | 590 | vs 2.0.4: 590B vs 590B (sim=1.000) |
| 27 | warn | 0xa0093910 | 0x3910 | 628 | vs 2.0.4: 628B vs 626B (sim=0.974) |
| 28 | DialogStr | 0xa0093b84 | 0x3B84 | 8 | vs 2.0.4: 8B vs 50B (sim=0.276) |

## CODE 10 (0xA00A0000, 26,466 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | showresults | 0xa00a0004 | 0x0004 | 2484 | vs 2.0.4: 2484B vs 2548B (sim=0.956) |
| 2 | showspellinfo | 0xa00a09b8 | 0x09B8 | 520 | vs 2.0.4: 520B vs 520B (sim=1.000) |
| 3 | spellinfoupdate | 0xa00a0bc0 | 0x0BC0 | 834 | vs 2.0.4: 834B vs 834B (sim=1.000) |
| 4 | ShowStats | 0xa00a0f02 | 0x0F02 | 1332 | vs 2.0.4: 1332B vs 1322B (sim=0.984) |
| 5 | showtargets_10 | 0xa00a1436 | 0x1436 | 536 | vs 2.0.4: 536B vs 442B (sim=0.626) |
| 6 | spelllist | 0xa00a164e | 0x164E | 1762 | vs 2.0.4: 1762B vs 1772B (sim=0.988) |
| 7 | spelleffect | 0xa00a1d30 | 0x1D30 | 604 | vs 2.0.4: 604B vs 604B (sim=0.944) |
| 8 | Spellselect | 0xa00a1f8c | 0x1F8C | 4832 | vs 2.0.4: 4832B vs 4832B (sim=0.999) |
| 9 | spelltargets | 0xa00a326c | 0x326C | 1402 | vs 2.0.4: 1402B vs 1402B (sim=1.000) |
| 10 | swap | 0xa00a37e6 | 0x37E6 | 2518 | vs 2.0.4: 2518B vs 2540B (sim=0.987) |
| 11 | takegold | 0xa00a41bc | 0x41BC | 254 | vs 2.0.4: 254B vs 226B (sim=0.433) |
| 12 | temple | 0xa00a42ba | 0x42BA | 2414 | vs 2.0.4: 2414B vs 2450B (sim=0.953) |
| 13 | textbox | 0xa00a4c28 | 0x4C28 | 524 | vs 2.0.4: 524B vs 646B (sim=0.885) |
| 14 | timeclick | 0xa00a4e34 | 0x4E34 | 1902 | vs 2.0.4: 1902B vs 1914B (sim=0.987) |
| 15 | threed | 0xa00a55a2 | 0x55A2 | 2236 | vs 2.0.4: 2236B vs 3036B (sim=0.588) |
| 16 | updatewalls | 0xa00a5e5e | 0x5E5E | 342 | vs 2.0.4: 342B vs 512B (sim=0.576) |
| 17 | plotwall | 0xa00a5fb4 | 0x5FB4 | 122 | vs 2.0.4: 122B vs 120B (sim=0.860) |
| 18 | tickcheck | 0xa00a602e | 0x602E | 296 | vs 2.0.4: 296B vs 298B (sim=0.892) |
| 19 | updatetorch | 0xa00a6156 | 0x6156 | 284 | vs 2.0.4: 284B vs 288B (sim=0.934) |
| 20 | downbutton | 0xa00a6272 | 0x6272 | 120 | vs 2.0.4: 120B vs 120B (sim=1.000) |
| 21 | upbutton | 0xa00a62ea | 0x62EA | 134 | vs 2.0.4: 134B vs 134B (sim=1.000) |
| 22 | finddxdy | 0xa00a6370 | 0x6370 | 306 | vs 2.0.4: 306B vs 274B (sim=0.355) |
| 23 | toweap | 0xa00a64a2 | 0x64A2 | 290 | vs 2.0.4: 290B vs 250B (sim=0.344) |
| 24 | tomissle | 0xa00a65c4 | 0x65C4 | 120 | vs 2.0.4: 120B vs 118B (sim=0.731) |
| 25 | missileset | 0xa00a663c | 0x663C | 294 | vs 2.0.4: 294B vs 294B (sim=1.000) |

## CODE 11 (0xA00B0000, 12,770 bytes, 23 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | SetupFade | 0xa00b0004 | 0x0004 | 86 | vs 2.0.4: 86B vs 80B (sim=0.831) |
| 2 | CalcFadeStep | 0xa00b005a | 0x005A | 100 | vs 2.0.4: 100B vs 114B (sim=0.430) |
| 3 | FadeOut | 0xa00b00be | 0x00BE | 178 | vs 2.0.4: 178B vs 184B (sim=0.646) |
| 4 | CleanupFade | 0xa00b0170 | 0x0170 | 398 | vs 2.0.4: 398B vs 130B (sim=0.379) |
| 5 | FadeScreen | 0xa00b02fe | 0x02FE | 128 | vs 2.0.4: 128B vs 128B (sim=0.953) |
| 6 | getversion | 0xa00b037e | 0x037E | 68 | vs 2.0.4: 68B vs 68B (sim=0.971) |
| 7 | updatemoney | 0xa00b03c2 | 0x03C2 | 284 | vs 2.0.4: 284B vs 238B (sim=0.789) |
| 8 | updatearrow | 0xa00b04de | 0x04DE | 330 | vs 2.0.4: 330B vs 274B (sim=0.387) |
| 9 | updatebooty | 0xa00b0628 | 0x0628 | 356 | vs 2.0.4: 356B vs 322B (sim=0.811) |
| 10 | updatechar | 0xa00b078c | 0x078C | 1120 | vs 2.0.4: 1120B vs 1120B (sim=0.998) |
| 11 | updatecharinfo | 0xa00b0bec | 0x0BEC | 924 | vs 2.0.4: 924B vs 924B (sim=1.000) |
| 12 | updatecharshort | 0xa00b0f88 | 0x0F88 | 606 | vs 2.0.4: 606B vs 550B (sim=0.758) |
| 13 | updatecontrols | 0xa00b11e6 | 0x11E6 | 878 | vs 2.0.4: 878B vs 872B (sim=0.957) |
| 14 | updatefat | 0xa00b1554 | 0x1554 | 388 | vs 2.0.4: 388B vs 402B (sim=0.977) |
| 15 | updateitems | 0xa00b16d8 | 0x16D8 | 448 | vs 2.0.4: 448B vs 422B (sim=0.878) |
| 16 | updatelight | 0xa00b1898 | 0x1898 | 154 | vs 2.0.4: 154B vs 142B (sim=0.899) |
| 17 | updatepictbox | 0xa00b1932 | 0x1932 | 348 | vs 2.0.4: 348B vs 338B (sim=0.813) |
| 18 | updatespec | 0xa00b1a8e | 0x1A8E | 646 | vs 2.0.4: 646B vs 626B (sim=0.467) |
| 19 | updatespell | 0xa00b1d14 | 0x1D14 | 304 | vs 2.0.4: 304B vs 304B (sim=1.000) |
| 20 | viewcharacter | 0xa00b1e44 | 0x1E44 | 1622 | vs 2.0.4: 1622B vs 1688B (sim=0.950) |
| 21 | wear | 0xa00b249a | 0x249A | 1954 | vs 2.0.4: 1954B vs 1954B (sim=1.000) |
| 22 | MenuInit | 0xa00b2c3c | 0x2C3C | 508 | vs 2.0.4: 508B vs 510B (sim=0.980) |
| 23 | updatemonstermenu | 0xa00b2e38 | 0x2E38 | 938 | vs 2.0.4: 938B vs 938B (sim=1.000) |

## CODE 12 (0xA00C0000, 10,016 bytes, 22 functions)

| # | Function | Address | Offset | Size (B) | Notes |
|---:|---|---|---|---:|---|
| 1 | ToolBoxInit | 0xa00c0004 | 0x0004 | 2878 | vs 2.0.4: 2878B vs 2908B (sim=0.801) |
| 2 | realmz_main | 0xa00c0b42 | 0x0B42 | 140 | vs 2.0.4: 140B vs 190B (sim=0.842) |
| 3 | MainLoop | 0xa00c0bce | 0x0BCE | 60 | vs 2.0.4: 60B vs 52B (sim=0.929) |
| 4 | HandleEvent | 0xa00c0c0a | 0x0C0A | 498 | vs 2.0.4: 498B vs 506B (sim=0.918) |
| 5 | selectportrait | 0xa00c0dfc | 0x0DFC | 572 | vs 2.0.4: 572B vs 402B (sim=0.815) |
| 6 | newcharacter | 0xa00c1038 | 0x1038 | 378 | vs 2.0.4: 378B vs 382B (sim=0.900) |
| 7 | openmain | 0xa00c11b2 | 0x11B2 | 714 | vs 2.0.4: 714B vs 762B (sim=0.955) |
| 8 | mainloop2 | 0xa00c147c | 0x147C | 992 | vs 2.0.4: 992B vs 1098B (sim=0.852) |
| 9 | updatemain | 0xa00c185c | 0x185C | 202 | vs 2.0.4: 202B vs 202B (sim=0.891) |
| 10 | allocbuffers | 0xa00c1926 | 0x1926 | 312 | vs 2.0.4: 312B vs 308B (sim=0.835) |
| 11 | updatepartyselect | 0xa00c1a5e | 0x1A5E | 178 | vs 2.0.4: 178B vs 104B (sim=0.660) |
| 12 | drawline | 0xa00c1b10 | 0x1B10 | 286 | vs 2.0.4: 286B vs 146B (sim=0.315) |
| 13 | checksave | 0xa00c1c2e | 0x1C2E | 296 | vs 2.0.4: 296B vs 258B (sim=0.448) |
| 14 | initbuffers | 0xa00c1d56 | 0x1D56 | 954 | vs 2.0.4: 954B vs 700B (sim=0.816) |
| 15 | drawline | 0xa00c2110 | 0x2110 | 146 | vs 2.0.4: 146B vs 146B (sim=1.000) |
| 16 | quitgame | 0xa00c21a2 | 0x21A2 | 318 | vs 2.0.4: 318B vs 324B (sim=0.978) |
| 17 | makepath | 0xa00c22e0 | 0x22E0 | 38 | vs 2.0.4: 38B vs 38B (sim=1.000) |
| 18 | saveback | 0xa00c2306 | 0x2306 | 106 | vs 2.0.4: 106B vs 106B (sim=1.000) |
| 19 | restoreback | 0xa00c2370 | 0x2370 | 106 | vs 2.0.4: 106B vs 106B (sim=1.000) |
| 20 | openscenario | 0xa00c23da | 0x23DA | 488 | vs 2.0.4: 488B vs 496B (sim=0.984) |
| 21 | quiet | 0xa00c25c2 | 0x25C2 | 76 | vs 2.0.4: 76B vs 74B (sim=0.813) |
| 22 | sound | 0xa00c260e | 0x260E | 274 | vs 2.0.4: 274B vs 274B (sim=0.996) |

