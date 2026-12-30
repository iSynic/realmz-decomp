# Realmz 1.5.4 — Verified Function Map

Complete function map across all 11 game CODE segments in Realmz 1.5.4 (THINK C 5.0.x, 15 CODE resources: CODE 0 jump table, CODE 1 startup, CODE 17 ANSI, CODE 18 MacTraps, plus 11 game segments).

| Segment | Base VAddr | Size (B) | Functions | Exact (1.2.2/2.0.4) | Near (>=90%) | Modified/New |
|---:|---|---:|---:|---:|---:|---:|
| CODE 2 | 0xA0020000 | 26,818 | 9 | 4 | 5 | 0 |
| CODE 3 | 0xA0030000 | 28,170 | 18 | 6 | 9 | 3 |
| CODE 5 | 0xA0050000 | 31,118 | 15 | 8 | 7 | 0 |
| CODE 6 | 0xA0060000 | 28,508 | 22 | 15 | 5 | 2 |
| CODE 8 | 0xA0080000 | 11,308 | 14 | 7 | 2 | 5 |
| CODE 9 | 0xA0090000 | 26,894 | 25 | 13 | 11 | 1 |
| CODE 10 | 0xA00A0000 | 15,702 | 18 | 9 | 9 | 0 |
| CODE 11 | 0xA00B0000 | 11,164 | 23 | 17 | 5 | 1 |
| CODE 12 | 0xA00C0000 | 27,394 | 26 | 13 | 11 | 2 |
| CODE 14 | 0xA00E0000 | 11,524 | 24 | 13 | 7 | 4 |
| CODE 16 | 0xA0100000 | 14,860 | 30 | 10 | 10 | 10 |
| **Total** | — | **233,460** | **224** | **115** | **81** | **28** |

## CODE 2 (0xA0020000, 26,818 bytes, 9 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | actionpicker | 0xa0020004 | 0x0004 | 922 | EXACT_204 | actionpicker (90.5%) | actionpicker (100.0%) |
| 2 | attack | 0xa002039e | 0x039E | 2430 | NEAR_204 | attack (93.4%) | attack (95.3%) |
| 3 | attack2 | 0xa0020d1c | 0x0D1C | 6850 | NEAR_204 | attack2 (96.5%) | attack2 (97.4%) |
| 4 | beast | 0xa00227de | 0x27DE | 1954 | NEAR_204 | beast (80.4%) | beast (96.2%) |
| 5 | bodyfield | 0xa0022f80 | 0x2F80 | 256 | EXACT_204 | bodyfield (99.6%) | bodyfield (100.0%) |
| 6 | bodyground | 0xa0023080 | 0x3080 | 344 | EXACT_204 | bodyground (99.4%) | bodyground (100.0%) |
| 7 | booty | 0xa00231d8 | 0x31D8 | 9024 | NEAR_204 | booty (76.0%) | booty (92.3%) |
| 8 | buttonchoice | 0xa0025518 | 0x5518 | 4404 | NEAR_204 | buttonchoice (90.9%) | buttonchoice (95.5%) |
| 9 | cansee | 0xa002664c | 0x664C | 630 | EXACT_122 | cansee (100.0%) | cansee (100.0%) |

## CODE 3 (0xA0030000, 28,170 bytes, 18 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | castspell | 0xa0030004 | 0x0004 | 5196 | NEAR_204 | castspell (80.9%) | castspell (93.1%) |
| 2 | centerpict | 0xa0031450 | 0x1450 | 2474 | NEAR_204 | centerpict (99.2%) | centerpict (99.4%) |
| 3 | centerfield | 0xa0031dfa | 0x1DFA | 642 | NEAR_204 | centerfield (96.4%) | centerfield (98.8%) |
| 4 | centerpict | 0xa003207c | 0x207C | 1630 | NEAR_122 | centerpict (99.2%) | centerpict (97.2%) |
| 5 | nexttarget | 0xa00326da | 0x26DA | 286 | EXACT_204 | nexttarget (89.8%) | nexttarget (100.0%) |
| 6 | change | 0xa00327f8 | 0x27F8 | 1200 | MODIFIED/NEW | change (82.4%) | change (87.7%) |
| 7 | checkforenemy | 0xa0032ca8 | 0x2CA8 | 1670 | EXACT_204 | checkforenemy (95.5%) | checkforenemy (100.0%) |
| 8 | checkforsecret | 0xa003332e | 0x332E | 590 | NEAR_122 | checkforsecret (95.6%) | checkforsecret (95.3%) |
| 9 | checkfortype | 0xa003357c | 0x357C | 128 | EXACT_122 | checkfortype (100.0%) | checkfortype (98.4%) |
| 10 | checkkeypad | 0xa00335fc | 0x35FC | 380 | MODIFIED/NEW | checkkeypad (83.7%) | showtargets_10 (30.4%) |
| 11 | checkmoney | 0xa0033778 | 0x3778 | 78 | EXACT_122 | checkmoney (100.0%) | checkmoney (100.0%) |
| 12 | checkrange | 0xa00337c6 | 0x37C6 | 356 | EXACT_122 | checkrange (100.0%) | checkrange (100.0%) |
| 13 | checkforitem | 0xa003392a | 0x392A | 280 | NEAR_204 | checkforitem (97.9%) | checkforitem (99.3%) |
| 14 | shopchoice | 0xa0033a42 | 0x3A42 | 4290 | NEAR_122 | shopchoice (96.5%) | shopchoice (84.7%) |
| 15 | chooseclass | 0xa0034b04 | 0x4B04 | 696 | NEAR_122 | chooseclass (96.6%) | chooseclass (91.9%) |
| 16 | collide | 0xa0034dbc | 0x4DBC | 470 | NEAR_122 | collide (99.8%) | collide (93.0%) |
| 17 | combat | 0xa0034f92 | 0x4F92 | 7588 | MODIFIED/NEW | combat (63.0%) | combat (86.0%) |
| 18 | combaterror | 0xa0036d36 | 0x6D36 | 212 | EXACT_204 | combaterror (97.2%) | combaterror (100.0%) |

## CODE 5 (0xA0050000, 31,118 bytes, 15 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | combatinfo | 0xa0050004 | 0x0004 | 328 | EXACT_204 | combatinfo (98.8%) | combatinfo (100.0%) |
| 2 | checkdelay | 0xa005014c | 0x014C | 56 | EXACT_122 | checkdelay (100.0%) | checkdelay (100.0%) |
| 3 | combatchoice | 0xa0050184 | 0x0184 | 14532 | NEAR_122 | combatchoice (93.6%) | combatchoice (88.7%) |
| 4 | combatmap | 0xa0053a48 | 0x3A48 | 2944 | NEAR_204 | combatmap (89.8%) | combatmap (98.3%) |
| 5 | combatsetup | 0xa00545c8 | 0x45C8 | 3876 | NEAR_204 | combatsetup (86.2%) | combatsetup (97.0%) |
| 6 | combatupdate | 0xa00554ec | 0x54EC | 198 | EXACT_204 | combatupdate (95.8%) | combatupdate (100.0%) |
| 7 | combatupdate2 | 0xa00555b2 | 0x55B2 | 2092 | EXACT_204 | combatupdate2 (83.8%) | combatupdate2 (100.0%) |
| 8 | compactitems | 0xa0055dde | 0x5DDE | 306 | EXACT_204 | compactitems (79.5%) | compactitems (100.0%) |
| 9 | delay | 0xa0055f10 | 0x5F10 | 48 | EXACT_122 | delay (100.0%) | delay (100.0%) |
| 10 | Display | 0xa0055f40 | 0x5F40 | 542 | NEAR_204 | Display (63.4%) | Display (96.6%) |
| 11 | drawbody | 0xa005615e | 0x615E | 618 | EXACT_204 | drawbody (99.7%) | drawbody (100.0%) |
| 12 | dropitem | 0xa00563c8 | 0x63C8 | 234 | EXACT_122 | dropitem (100.0%) | dropitem (100.0%) |
| 13 | thiefenc | 0xa00564b2 | 0x64B2 | 2326 | NEAR_122 | thiefenc (95.7%) | thiefenc (92.6%) |
| 14 | encounter | 0xa0056dc8 | 0x6DC8 | 606 | NEAR_204 | encounter (92.5%) | encounter (99.2%) |
| 15 | encounter2 | 0xa0057026 | 0x7026 | 2408 | NEAR_204 | encounter2 (75.5%) | encounter2 (92.5%) |

## CODE 6 (0xA0060000, 28,508 bytes, 22 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | fastplot | 0xa0060004 | 0x0004 | 216 | EXACT_122 | fastplot (100.0%) | fastplot (100.0%) |
| 2 | fileprep | 0xa00600dc | 0x00DC | 1256 | MODIFIED/NEW | fileprep (73.0%) | fileprep (74.1%) |
| 3 | flashrange | 0xa00605c4 | 0x05C4 | 224 | EXACT_122 | flashrange (100.0%) | flashrange (100.0%) |
| 4 | loaddoor | 0xa00606a4 | 0x06A4 | 150 | EXACT_204 | loaddoor (92.3%) | loaddoor (100.0%) |
| 5 | loaddoor2 | 0xa006073a | 0x073A | 158 | EXACT_204 | loaddoor2 (96.8%) | loaddoor2 (100.0%) |
| 6 | savedoor2 | 0xa00607d8 | 0x07D8 | 102 | EXACT_204 | savedoor2 (94.9%) | savedoor2 (100.0%) |
| 7 | flashmessage | 0xa006083e | 0x083E | 484 | EXACT_204 | flashmessage (93.7%) | flashmessage (100.0%) |
| 8 | getbattleorder | 0xa0060a22 | 0x0A22 | 752 | EXACT_204 | getbattleorder (95.7%) | getbattleorder (100.0%) |
| 9 | getchoice | 0xa0060d12 | 0x0D12 | 992 | EXACT_204 | getchoice (99.7%) | getchoice (100.0%) |
| 10 | getnumspells | 0xa00610f2 | 0x10F2 | 744 | EXACT_204 | getnumspells (98.0%) | getnumspells (100.0%) |
| 11 | getrange | 0xa00613da | 0x13DA | 804 | EXACT_204 | getrange (99.0%) | getrange (100.0%) |
| 12 | getscroll | 0xa00616fe | 0x16FE | 2244 | NEAR_204 | getscroll (89.4%) | getscroll (96.7%) |
| 13 | getselection | 0xa0061fc2 | 0x1FC2 | 28 | EXACT_122 | getselection (100.0%) | getselection (100.0%) |
| 14 | getup | 0xa0061fde | 0x1FDE | 3984 | NEAR_122 | getup (93.7%) | getup (92.7%) |
| 15 | getword | 0xa0062f6e | 0x2F6E | 224 | EXACT_204 | getword (74.6%) | getword (100.0%) |
| 16 | Gender | 0xa006304e | 0x304E | 652 | EXACT_204 | Gender (96.5%) | Gender (100.0%) |
| 17 | HandleMenuChoice | 0xa00632da | 0x32DA | 3248 | MODIFIED/NEW | HandleMenuChoice (73.9%) | thiefenc (20.6%) |
| 18 | heal | 0xa0063f8a | 0x3F8A | 372 | EXACT_204 | heal (98.9%) | heal (100.0%) |
| 19 | iconselect | 0xa00640fe | 0x40FE | 562 | NEAR_122 | iconselect (96.3%) | selectportrait (44.4%) |
| 20 | inwindow | 0xa0064330 | 0x4330 | 130 | EXACT_122 | inwindow (100.0%) | inwindow (100.0%) |
| 21 | items | 0xa00643b2 | 0x43B2 | 10212 | NEAR_204 | combatchoice (16.3%) | items (92.3%) |
| 22 | iteminfo | 0xa0066b96 | 0x6B96 | 966 | NEAR_204 | iteminfo (86.8%) | iteminfo (95.4%) |

## CODE 8 (0xA0080000, 11,308 bytes, 14 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | killbody | 0xa0080004 | 0x0004 | 988 | MODIFIED/NEW | viewcharacter (25.4%) | killbody (87.9%) |
| 2 | levelup | 0xa00803e0 | 0x03E0 | 1860 | MODIFIED/NEW | beast (20.6%) | levelup (81.6%) |
| 3 | loadsavedgame | 0xa0080b24 | 0x0B24 | 3216 | MODIFIED/NEW | savegame (35.9%) | loadsavedgame (84.9%) |
| 4 | loadlog | 0xa00817b4 | 0x17B4 | 156 | EXACT_204 | seg09_2396 (63.8%) | loadlog (100.0%) |
| 5 | savelog | 0xa0081850 | 0x1850 | 300 | EXACT_204 | save_0b38 (57.4%) | savelog (100.0%) |
| 6 | savedoor2 | 0xa008197c | 0x197C | 134 | MODIFIED/NEW | loadextracode (73.7%) | savedoor2 (78.0%) |
| 7 | loadland | 0xa0081a02 | 0x1A02 | 226 | EXACT_204 | saveland (77.8%) | loadland (100.0%) |
| 8 | loadpixmap | 0xa0081ae4 | 0x1AE4 | 316 | EXACT_204 | loadmonstermenu (32.1%) | loadpixmap (100.0%) |
| 9 | loadspell2 | 0xa0081c20 | 0x1C20 | 210 | EXACT_204 | loadmonstermenu (51.6%) | loadspell2 (100.0%) |
| 10 | loadspell | 0xa0081cf2 | 0x1CF2 | 130 | EXACT_204 | loadextracode (77.7%) | loadspell (100.0%) |
| 11 | makescroll | 0xa0081d74 | 0x1D74 | 2162 | NEAR_204 | getscroll (48.1%) | makescroll (97.5%) |
| 12 | fastplotmap | 0xa00825e6 | 0x25E6 | 278 | EXACT_204 | fastplot (57.5%) | fastplotmap (100.0%) |
| 13 | setspellsmenu | 0xa00826fc | 0x26FC | 114 | MODIFIED/NEW | setfiletype (44.9%) | setspellsmenu (59.2%) |
| 14 | showmap | 0xa008276e | 0x276E | 1214 | NEAR_204 | timeclick (24.4%) | showmap (94.2%) |

## CODE 9 (0xA0090000, 26,894 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | MenuInit | 0xa0090004 | 0x0004 | 520 | NEAR_204 | MenuInit (72.5%) | MenuInit (90.5%) |
| 2 | updatemonstermenu | 0xa009020c | 0x020C | 938 | EXACT_204 | shareware (32.0%) | updatemonstermenu (100.0%) |
| 3 | picklock | 0xa00905b6 | 0x05B6 | 854 | NEAR_122 | picklock (97.4%) | picklock (97.3%) |
| 4 | getexp | 0xa009090c | 0x090C | 116 | EXACT_204 | getexp (94.7%) | getexp (100.0%) |
| 5 | cleartarget | 0xa0090980 | 0x0980 | 68 | EXACT_122 | cleartarget (100.0%) | cleartarget (100.0%) |
| 6 | pict | 0xa00909c4 | 0x09C4 | 30 | EXACT_122 | pict (100.0%) | pict (100.0%) |
| 7 | string | 0xa00909e2 | 0x09E2 | 32 | EXACT_122 | string (100.0%) | string (100.0%) |
| 8 | loadextracode | 0xa0090a02 | 0x0A02 | 102 | NEAR_204 | loadextracode (94.9%) | loadextracode (99.0%) |
| 9 | tween | 0xa0090a68 | 0x0A68 | 30 | EXACT_122 | tween (100.0%) | tween (100.0%) |
| 10 | twixt | 0xa0090a86 | 0x0A86 | 48 | EXACT_204 | twixt (91.8%) | twixt (100.0%) |
| 11 | randrange | 0xa0090ab6 | 0x0AB6 | 30 | EXACT_122 | randrange (100.0%) | randrange (100.0%) |
| 12 | updateprep | 0xa0090ad4 | 0x0AD4 | 236 | EXACT_122 | updateprep (100.0%) | updateprep (100.0%) |
| 13 | movecalc | 0xa0090bc0 | 0x0BC0 | 1270 | MODIFIED/NEW | movecalc (71.5%) | movecalc (74.4%) |
| 14 | GetDialogNum | 0xa00910b6 | 0x10B6 | 74 | EXACT_122 | GetDialogNum (100.0%) | GetDialogNum (100.0%) |
| 15 | xy | 0xa0091100 | 0x1100 | 326 | NEAR_204 | xy (98.8%) | xy (98.8%) |
| 16 | modify | 0xa0091246 | 0x1246 | 316 | NEAR_122 | modify (97.1%) | modify (87.0%) |
| 17 | cancast | 0xa0091382 | 0x1382 | 134 | NEAR_122 | cancast (99.2%) | cancast (85.5%) |
| 18 | itemcost | 0xa0091408 | 0x1408 | 338 | EXACT_204 | itemcost (75.5%) | itemcost (100.0%) |
| 19 | moveicon | 0xa009155a | 0x155A | 5684 | NEAR_204 | moveicon (83.5%) | moveicon (92.8%) |
| 20 | movemonster | 0xa0092b8e | 0x2B8E | 1536 | EXACT_204 | movemonster (99.2%) | movemonster (100.0%) |
| 21 | moveparty | 0xa009318e | 0x318E | 286 | EXACT_122 | moveparty (100.0%) | moveparty (100.0%) |
| 22 | Name | 0xa00932ac | 0x32AC | 976 | NEAR_204 | Name (89.8%) | Name (99.0%) |
| 23 | newcharacter | 0xa009367c | 0x367C | 2966 | NEAR_204 | newcharacter (95.2%) | newcharacter (95.7%) |
| 24 | newland | 0xa0094212 | 0x4212 | 9894 | NEAR_204 | newland (84.1%) | newland (90.5%) |
| 25 | number | 0xa00968b8 | 0x68B8 | 86 | NEAR_204 | number (97.7%) | number (98.8%) |

## CODE 10 (0xA00A0000, 15,702 bytes, 18 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | partyselect | 0xa00a0004 | 0x0004 | 4954 | NEAR_122 | partyselect (95.0%) | partyselect (90.0%) |
| 2 | partyloss | 0xa00a135e | 0x135E | 570 | NEAR_204 | partyloss (74.1%) | partyloss (95.8%) |
| 3 | placemonster | 0xa00a1598 | 0x1598 | 302 | EXACT_204 | placemonster (98.7%) | placemonster (100.0%) |
| 4 | ploticon | 0xa00a16c6 | 0x16C6 | 86 | EXACT_122 | ploticon (100.0%) | ploticon (100.0%) |
| 5 | ploticon3 | 0xa00a171c | 0x171C | 56 | EXACT_122 | ploticon3 (100.0%) | ploticon3 (100.0%) |
| 6 | plotitem | 0xa00a1754 | 0x1754 | 380 | NEAR_204 | plotitem (90.4%) | plotitem (97.7%) |
| 7 | addcharlist | 0xa00a18d0 | 0x18D0 | 204 | EXACT_204 | addcharlist (98.0%) | addcharlist (100.0%) |
| 8 | deletechar | 0xa00a199c | 0x199C | 296 | EXACT_204 | deletechar (98.6%) | deletechar (100.0%) |
| 9 | poolmoney | 0xa00a1ac4 | 0x1AC4 | 222 | EXACT_204 | poolmoney (92.1%) | poolmoney (100.0%) |
| 10 | pickportrait | 0xa00a1ba2 | 0x1BA2 | 530 | NEAR_122 | pickportrait (91.8%) | pickrace (46.0%) |
| 11 | yesno | 0xa00a1db4 | 0x1DB4 | 468 | EXACT_204 | yesno (78.1%) | yesno (100.0%) |
| 12 | choice2 | 0xa00a1f88 | 0x1F88 | 570 | EXACT_204 | choice2 (72.3%) | choice2 (100.0%) |
| 13 | pickrace | 0xa00a21c2 | 0x21C2 | 736 | NEAR_204 | pickrace (96.8%) | pickrace (99.9%) |
| 14 | reduce | 0xa00a24a2 | 0x24A2 | 816 | NEAR_122 | reduce (96.3%) | reduce (90.1%) |
| 15 | pickclass | 0xa00a27d2 | 0x27D2 | 722 | EXACT_204 | pickclass (96.7%) | pickclass (100.0%) |
| 16 | removeitem | 0xa00a2aa4 | 0x2AA4 | 858 | NEAR_204 | removeitem (89.9%) | removeitem (97.9%) |
| 17 | resist | 0xa00a2dfe | 0x2DFE | 928 | NEAR_204 | resist (93.0%) | resist (93.9%) |
| 18 | resolvespell | 0xa00a319e | 0x319E | 3000 | NEAR_122 | resolvespell (94.3%) | resolvespell (91.6%) |

## CODE 11 (0xA00B0000, 11,164 bytes, 23 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | savegame | 0xa00b0004 | 0x0004 | 2364 | MODIFIED/NEW | savegame (70.5%) | loadsavedgame (36.8%) |
| 2 | saveland | 0xa00b0940 | 0x0940 | 182 | EXACT_204 | saveland (89.8%) | saveland (100.0%) |
| 3 | direction | 0xa00b09f6 | 0x09F6 | 488 | EXACT_204 | direction (80.4%) | direction (100.0%) |
| 4 | order | 0xa00b0bde | 0x0BDE | 200 | EXACT_122 | order (100.0%) | order (100.0%) |
| 5 | save_0b38 | 0xa00b0ca6 | 0x0CA6 | 188 | EXACT_204 | save_0b38 (93.9%) | save_0b38 (100.0%) |
| 6 | initscenario | 0xa00b0d62 | 0x0D62 | 2492 | EXACT_204 | initscenario (82.8%) | initscenario (100.0%) |
| 7 | dividemoney | 0xa00b171e | 0x171E | 288 | EXACT_122 | dividemoney (100.0%) | dividemoney (100.0%) |
| 8 | Rand | 0xa00b183e | 0x183E | 56 | EXACT_122 | Rand (100.0%) | Rand (100.0%) |
| 9 | DialogNumLong | 0xa00b1876 | 0x1876 | 78 | EXACT_122 | DialogNumLong (100.0%) | DialogNumLong (100.0%) |
| 10 | DialogNum | 0xa00b18c4 | 0x18C4 | 80 | EXACT_122 | DialogNum (100.0%) | DialogNum (100.0%) |
| 11 | DialogStr | 0xa00b1914 | 0x1914 | 50 | EXACT_122 | DialogStr (100.0%) | DialogStr (100.0%) |
| 12 | seg09_15ae | 0xa00b1946 | 0x1946 | 192 | EXACT_204 | seg09_15ae (91.9%) | seg09_15ae (100.0%) |
| 13 | scatter | 0xa00b1a06 | 0x1A06 | 410 | EXACT_122 | scatter (100.0%) | scatter (100.0%) |
| 14 | showcharge | 0xa00b1ba0 | 0x1BA0 | 140 | EXACT_204 | showcharge (73.6%) | showcharge (100.0%) |
| 15 | showcharge2 | 0xa00b1c2c | 0x1C2C | 56 | EXACT_204 | showcharge2 (76.0%) | showcharge2 (100.0%) |
| 16 | showpartyinfo | 0xa00b1c64 | 0x1C64 | 734 | NEAR_122 | showpartyinfo (94.3%) | showpartyinfo (84.9%) |
| 17 | showmoninfo | 0xa00b1f42 | 0x1F42 | 472 | NEAR_204 | showmoninfo (88.7%) | showmoninfo (98.1%) |
| 18 | showresult | 0xa00b211a | 0x211A | 434 | EXACT_204 | showresult (98.4%) | showresult (100.0%) |
| 19 | seg09_2396 | 0xa00b22cc | 0x22CC | 106 | EXACT_204 | seg09_2396 (95.1%) | seg09_2396 (100.0%) |
| 20 | openshop | 0xa00b2336 | 0x2336 | 896 | NEAR_122 | openshop (92.0%) | openshop (91.5%) |
| 21 | showspecial | 0xa00b26b6 | 0x26B6 | 276 | NEAR_204 | showspecial (88.6%) | showspecial (97.1%) |
| 22 | drawspellfields | 0xa00b27ca | 0x27CA | 388 | NEAR_204 | drawspellfields (98.7%) | drawspellfields (99.7%) |
| 23 | showtargets | 0xa00b294e | 0x294E | 590 | EXACT_204 | showtargets (98.0%) | showtargets (100.0%) |

## CODE 12 (0xA00C0000, 27,394 bytes, 26 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | shareware | 0xa00c0004 | 0x0004 | 1828 | NEAR_204 | shareware (69.1%) | shareware (97.6%) |
| 2 | showresults | 0xa00c0728 | 0x0728 | 2344 | MODIFIED/NEW | showresults (81.8%) | showresults (84.9%) |
| 3 | showspellinfo | 0xa00c1050 | 0x1050 | 414 | NEAR_122 | showspellinfo (97.8%) | showspellinfo (86.5%) |
| 4 | spellinfoupdate | 0xa00c11ee | 0x11EE | 834 | EXACT_204 | spellinfoupdate (92.0%) | spellinfoupdate (100.0%) |
| 5 | ShowStats | 0xa00c1530 | 0x1530 | 1286 | EXACT_122 | ShowStats (100.0%) | ShowStats (97.0%) |
| 6 | showtargets_10 | 0xa00c1a36 | 0x1A36 | 442 | EXACT_204 | showtargets_10 (99.8%) | showtargets_10 (100.0%) |
| 7 | spelllist | 0xa00c1bf0 | 0x1BF0 | 1704 | NEAR_122 | spelllist (97.7%) | spelllist (95.6%) |
| 8 | spelleffect | 0xa00c2298 | 0x2298 | 604 | EXACT_204 | spelleffect (94.7%) | spelleffect (100.0%) |
| 9 | Spellselect | 0xa00c24f4 | 0x24F4 | 4776 | NEAR_204 | Spellselect (42.3%) | Spellselect (98.5%) |
| 10 | spelltargets | 0xa00c379c | 0x379C | 1124 | NEAR_122 | spelltargets (96.7%) | spelltargets (81.6%) |
| 11 | swap | 0xa00c3c00 | 0x3C00 | 2592 | NEAR_204 | swap (95.6%) | swap (96.1%) |
| 12 | takegold | 0xa00c4620 | 0x4620 | 224 | NEAR_204 | takegold (59.6%) | takegold (98.7%) |
| 13 | temple | 0xa00c4700 | 0x4700 | 2370 | NEAR_122 | temple (98.0%) | temple (96.9%) |
| 14 | textbox | 0xa00c5042 | 0x5042 | 524 | NEAR_122 | textbox (97.5%) | textbox (88.9%) |
| 15 | timeclick | 0xa00c524e | 0x524E | 1876 | NEAR_204 | timeclick (81.8%) | timeclick (96.9%) |
| 16 | threed | 0xa00c59a2 | 0x59A2 | 2208 | MODIFIED/NEW | threed (88.7%) | threed (61.1%) |
| 17 | updatewalls | 0xa00c6242 | 0x6242 | 352 | EXACT_122 | updatewalls (100.0%) | updatewalls (80.8%) |
| 18 | plotwall | 0xa00c63a2 | 0x63A2 | 120 | EXACT_122 | plotwall (100.0%) | plotwall (100.0%) |
| 19 | tickcheck | 0xa00c641a | 0x641A | 298 | EXACT_122 | tickcheck (100.0%) | tickcheck (100.0%) |
| 20 | updatetorch | 0xa00c6544 | 0x6544 | 288 | EXACT_122 | updatetorch (100.0%) | updatetorch (100.0%) |
| 21 | downbutton | 0xa00c6664 | 0x6664 | 120 | EXACT_122 | downbutton (100.0%) | downbutton (100.0%) |
| 22 | upbutton | 0xa00c66dc | 0x66DC | 134 | EXACT_122 | upbutton (100.0%) | upbutton (100.0%) |
| 23 | finddxdy | 0xa00c6762 | 0x6762 | 274 | EXACT_122 | finddxdy (100.0%) | finddxdy (100.0%) |
| 24 | toweap | 0xa00c6874 | 0x6874 | 242 | NEAR_122 | toweap (95.8%) | toweap (95.5%) |
| 25 | tomissle | 0xa00c6966 | 0x6966 | 118 | EXACT_122 | tomissle (100.0%) | tomissle (100.0%) |
| 26 | missileset | 0xa00c69dc | 0x69DC | 294 | EXACT_122 | missileset (100.0%) | missileset (100.0%) |

## CODE 14 (0xA00E0000, 11,524 bytes, 24 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | SetupFade | 0xa00e0004 | 0x0004 | 80 | EXACT_122 | SetupFade (100.0%) | SetupFade (100.0%) |
| 2 | CalcFadeStep | 0xa00e0054 | 0x0054 | 114 | EXACT_122 | CalcFadeStep (100.0%) | CalcFadeStep (100.0%) |
| 3 | FadeOut | 0xa00e00c6 | 0x00C6 | 184 | EXACT_122 | FadeOut (100.0%) | FadeOut (100.0%) |
| 4 | FadeIn | 0xa00e017e | 0x017E | 428 | MODIFIED/NEW | FadeIn (67.1%) | FadeIn (67.1%) |
| 5 | FadeScreen | 0xa00e032a | 0x032A | 128 | EXACT_122 | FadeScreen (100.0%) | FadeScreen (100.0%) |
| 6 | getversion | 0xa00e03aa | 0x03AA | 68 | EXACT_122 | getversion (100.0%) | getversion (97.1%) |
| 7 | updatemoney | 0xa00e03ee | 0x03EE | 238 | EXACT_122 | updatemoney (100.0%) | updatemoney (100.0%) |
| 8 | updatearrow | 0xa00e04dc | 0x04DC | 274 | EXACT_122 | updatearrow (100.0%) | updatearrow (100.0%) |
| 9 | updatebooty | 0xa00e05ee | 0x05EE | 308 | NEAR_204 | updatebooty (97.4%) | updatebooty (97.8%) |
| 10 | updatechar | 0xa00e0722 | 0x0722 | 1114 | NEAR_204 | updatechar (97.9%) | updatechar (99.7%) |
| 11 | updatecharinfo | 0xa00e0b7c | 0x0B7C | 924 | EXACT_122 | updatecharinfo (100.0%) | updatecharinfo (100.0%) |
| 12 | updatecharshort | 0xa00e0f18 | 0x0F18 | 544 | NEAR_204 | updatecharshort (91.6%) | updatecharshort (99.3%) |
| 13 | updatecontrols | 0xa00e1138 | 0x1138 | 872 | EXACT_204 | updatecontrols (89.9%) | updatecontrols (100.0%) |
| 14 | updatefat | 0xa00e14a0 | 0x14A0 | 388 | NEAR_122 | updatefat (99.7%) | updatefat (98.2%) |
| 15 | updateitems | 0xa00e1624 | 0x1624 | 422 | EXACT_204 | updateitems (90.3%) | updateitems (100.0%) |
| 16 | updatelight | 0xa00e17ca | 0x17CA | 142 | EXACT_122 | updatelight (100.0%) | updatelight (100.0%) |
| 17 | updatepictbox | 0xa00e1858 | 0x1858 | 422 | MODIFIED/NEW | updatepictbox (82.5%) | updatepictbox (85.3%) |
| 18 | plotportrait | 0xa00e19fe | 0x19FE | 224 | MODIFIED/NEW | combaterror (46.4%) | plotportrait (71.3%) |
| 19 | updatespec | 0xa00e1ade | 0x1ADE | 626 | EXACT_122 | updatespec (100.0%) | updatespec (100.0%) |
| 20 | updatespell | 0xa00e1d50 | 0x1D50 | 304 | EXACT_122 | updatespell (100.0%) | updatespell (100.0%) |
| 21 | viewcharacter | 0xa00e1e80 | 0x1E80 | 1090 | MODIFIED/NEW | viewcharacter (70.4%) | viewcharacter (72.2%) |
| 22 | checkdemo | 0xa00e22c2 | 0x22C2 | 106 | NEAR_122 | checkdemo (99.1%) | checkdemo (85.1%) |
| 23 | warn | 0xa00e232c | 0x232C | 626 | NEAR_204 | warn (84.5%) | warn (99.5%) |
| 24 | wear | 0xa00e259e | 0x259E | 1894 | NEAR_204 | wear (85.8%) | wear (96.2%) |

## CODE 16 (0xA0100000, 14,860 bytes, 30 functions)

| # | Function | Address | Offset | Size (B) | Class | Closest 1.2.2 | Closest 2.0.4 |
|---:|---|---|---|---:|---|---|---|
| 1 | ToolBoxInit | 0xa0100004 | 0x0004 | 2686 | NEAR_204 | ToolBoxInit (73.6%) | ToolBoxInit (90.4%) |
| 2 | realmz_main | 0xa0100a82 | 0x0A82 | 140 | MODIFIED/NEW | realmz_main (85.4%) | realmz_main (84.9%) |
| 3 | MainLoop | 0xa0100b0e | 0x0B0E | 60 | NEAR_204 | MainLoop (90.9%) | MainLoop (92.9%) |
| 4 | HandleEvent | 0xa0100b4a | 0x0B4A | 498 | NEAR_204 | HandleEvent (36.0%) | HandleEvent (95.2%) |
| 5 | selectportrait | 0xa0100d3c | 0x0D3C | 572 | MODIFIED/NEW | selectportrait (75.8%) | selectportrait (82.5%) |
| 6 | newcharacter | 0xa0100f78 | 0x0F78 | 384 | NEAR_122 | newcharacter (99.7%) | newcharacter (91.4%) |
| 7 | openmain | 0xa01010f8 | 0x10F8 | 714 | NEAR_204 | openmain (89.2%) | openmain (95.5%) |
| 8 | mainloop2 | 0xa01013c2 | 0x13C2 | 992 | MODIFIED/NEW | mainloop2 (54.8%) | mainloop2 (88.9%) |
| 9 | updatemain | 0xa01017a2 | 0x17A2 | 202 | NEAR_122 | updatemain (97.5%) | updatemain (95.5%) |
| 10 | allocbuffers | 0xa010186c | 0x186C | 308 | EXACT_122 | allocbuffers (100.0%) | allocbuffers (100.0%) |
| 11 | updatepartyselect | 0xa01019a0 | 0x19A0 | 176 | MODIFIED/NEW | updatepartyselect (74.3%) | updatepartyselect (74.3%) |
| 12 | centeronwho | 0xa0101a50 | 0x1A50 | 272 | MODIFIED/NEW | centeronwho (89.9%) | centeronwho (89.9%) |
| 13 | checksave | 0xa0101b60 | 0x1B60 | 218 | MODIFIED/NEW | checksave (80.1%) | checksave (81.5%) |
| 14 | initbuffers | 0xa0101c3a | 0x1C3A | 940 | MODIFIED/NEW | initbuffers (81.9%) | initbuffers (85.4%) |
| 15 | drawline | 0xa0101fe6 | 0x1FE6 | 146 | EXACT_122 | drawline (100.0%) | drawline (100.0%) |
| 16 | quitgame | 0xa0102078 | 0x2078 | 306 | NEAR_204 | quitgame (79.5%) | quitgame (94.3%) |
| 17 | makepath | 0xa01021aa | 0x21AA | 38 | EXACT_122 | makepath (100.0%) | makepath (100.0%) |
| 18 | saveback | 0xa01021d0 | 0x21D0 | 106 | EXACT_204 | saveback (96.1%) | saveback (100.0%) |
| 19 | restoreback | 0xa010223a | 0x223A | 106 | EXACT_204 | restoreback (96.1%) | restoreback (100.0%) |
| 20 | openscenario | 0xa01022a4 | 0x22A4 | 418 | MODIFIED/NEW | openscenario (89.0%) | openscenario (89.7%) |
| 21 | quiet | 0xa0102446 | 0x2446 | 74 | EXACT_204 | updatelight (38.9%) | quiet (100.0%) |
| 22 | sound | 0xa0102490 | 0x2490 | 256 | NEAR_204 | showspelllist (34.3%) | sound (93.2%) |
| 23 | savechar | 0xa0102590 | 0x2590 | 414 | EXACT_204 | savechar (77.7%) | savechar (100.0%) |
| 24 | setfiletype | 0xa010272e | 0x272E | 82 | EXACT_122 | setfiletype (100.0%) | setfiletype (100.0%) |
| 25 | setfilekind | 0xa0102780 | 0x2780 | 184 | EXACT_204 | setfilekind (94.9%) | setfilekind (100.0%) |
| 26 | calcw | 0xa0102838 | 0x2838 | 146 | EXACT_204 | cancast (45.0%) | calcw (100.0%) |
| 27 | preferences | 0xa01028ca | 0x28CA | 1742 | MODIFIED/NEW | change (16.4%) | preferences (88.8%) |
| 28 | shoploop | 0xa0102f98 | 0x2F98 | 746 | MODIFIED/NEW | mainloop2 (41.7%) | shoploop (87.5%) |
| 29 | scrollitems | 0xa0103282 | 0x3282 | 1744 | NEAR_204 | scrollitems (91.4%) | scrollitems (95.7%) |
| 30 | scratch | 0xa0103952 | 0x3952 | 186 | NEAR_204 | getword (44.6%) | scratch (94.3%) |
