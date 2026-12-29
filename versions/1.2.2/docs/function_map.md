# Realmz 1.2.2 — Verified Function Map

Complete verified function map across all game CODE segments in Realmz 1.2.2, generated from versions/1.2.2/docs/match_progress.json.

| Segment | Base VAddr | Size (B) | Functions | Exact 100% | PC-rel / SANE | Semantic |
|---:|---|---:|---:|---:|---:|---:|
| CODE 2 | 0xA0020000 | 32,228 | 14 | 6 | 2 | 6 |
| CODE 3 | 0xA0030000 | 13,856 | 14 | 7 | 1 | 6 |
| CODE 4 | 0xA0040000 | 25,058 | 12 | 5 | 2 | 5 |
| CODE 5 | 0xA0050000 | 30,882 | 25 | 13 | 1 | 11 |
| CODE 6 | 0xA0060000 | 10,342 | 14 | 11 | 0 | 3 |
| CODE 7 | 0xA0070000 | 23,164 | 25 | 17 | 1 | 7 |
| CODE 8 | 0xA0080000 | 14,638 | 18 | 10 | 5 | 3 |
| CODE 9 | 0xA0090000 | 13,258 | 25 | 14 | 2 | 9 |
| CODE 10 | 0xA00A0000 | 20,166 | 24 | 9 | 3 | 12 |
| CODE 11 | 0xA00B0000 | 10,298 | 25 | 20 | 3 | 2 |
| CODE 15 | 0xA00F0000 | 14,366 | 31 | 19 | 7 | 5 |
| **Total** | — | **208,256** | **227** | **131** | **27** | **69** |

## CODE 2 (0xA0020000, 32,228 bytes, 14 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | actionpicker | 0xa0020004 | 0x0004 | 870 | matched_100 | versions/1.2.2/src/code02_a_segment.c |
| 2 | attack | 0xa002036a | 0x036A | 2344 | matched_100 | versions/1.2.2/src/code02_a_segment.c |
| 3 | attack2 | 0xa0020c92 | 0x0C92 | 6680 | pc_rel_exact | versions/1.2.2/src/code02_a_segment.c |
| 4 | beast | 0xa00226ea | 0x26EA | 1802 | matched_100 | versions/1.2.2/src/code02_a_segment.c |
| 5 | bodyfield | 0xa0022df4 | 0x2DF4 | 256 | compiler_opt_diff | versions/1.2.2/src/code02_a_segment.c |
| 6 | bodyground | 0xa0022ef4 | 0x2EF4 | 344 | compiler_opt_diff | versions/1.2.2/src/code02_a_segment.c |
| 7 | booty | 0xa002304c | 0x304C | 7462 | compiler_opt_diff | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 8 | updatebootymoney | 0xa0024d9c | 0x4D9C | 242 | matched_100 | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 9 | buttonchoice | 0xa0024e8e | 0x4E8E | 3916 | compiler_opt_diff | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 10 | cansee | 0xa0025dda | 0x5DDA | 630 | matched_100 | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 11 | castspell | 0xa0026050 | 0x6050 | 4158 | compiler_opt_diff | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 12 | showspelllist | 0xa002708e | 0x708E | 322 | matched_100 | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 13 | centerfield | 0xa00271d0 | 0x71D0 | 634 | compiler_opt_diff | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |
| 14 | centerpict | 0xa002744a | 0x744A | 2458 | pc_rel_exact | versions/1.2.2/src/code02_b_segment.c + src/code02_b_part2.c |

## CODE 3 (0xA0030000, 13,856 bytes, 14 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | centerpict | 0xa0030004 | 0x0004 | 1634 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 2 | nexttarget | 0xa0030666 | 0x0666 | 302 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 3 | change | 0xa0030794 | 0x0794 | 934 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 4 | checkforenemy | 0xa0030b3a | 0x0B3A | 1640 | compiler_opt_diff | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 5 | checkforsecret | 0xa00311a2 | 0x11A2 | 600 | compiler_opt_diff | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 6 | checkfortype | 0xa00313fa | 0x13FA | 128 | compiler_opt_diff | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 7 | checkkeypad | 0xa003147a | 0x147A | 418 | pc_rel_exact | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 8 | checkmoney | 0xa003161c | 0x161C | 78 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 9 | checkrange | 0xa003166a | 0x166A | 356 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 10 | checkforitem | 0xa00317ce | 0x17CE | 278 | compiler_opt_diff | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 11 | chooseclass | 0xa00318e4 | 0x18E4 | 656 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 12 | collide | 0xa0031b74 | 0x1B74 | 470 | compiler_opt_diff | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 13 | combat | 0xa0031d4a | 0x1D4A | 6110 | compiler_opt_diff | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |
| 14 | combaterror | 0xa0033548 | 0x3548 | 216 | matched_100 | versions/1.2.2/src/code03_segment.c + src/code03_part2.c |

## CODE 4 (0xA0040000, 25,058 bytes, 12 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | combatinfo | 0xa0040004 | 0x0004 | 328 | pc_rel_exact | versions/1.2.2/src/code04_b_segment.c |
| 2 | checkdelay | 0xa004014c | 0x014C | 56 | matched_100 | versions/1.2.2/src/code04_b_segment.c |
| 3 | combatchoice | 0xa0040184 | 0x0184 | 14094 | compiler_opt_diff | versions/1.2.2/src/code04_a_segment.c |
| 4 | combatmap | 0xa00438a0 | 0x38A0 | 2850 | compiler_opt_diff | versions/1.2.2/src/code04_b_segment.c |
| 5 | combatsetup | 0xa00443c2 | 0x43C2 | 3692 | compiler_opt_diff | versions/1.2.2/src/code04_b_segment.c |
| 6 | combatupdate | 0xa0045232 | 0x5232 | 184 | matched_100 | versions/1.2.2/src/code04_b_segment.c |
| 7 | combatupdate2 | 0xa00452ea | 0x52EA | 1834 | compiler_opt_diff | versions/1.2.2/src/code04_b_segment.c |
| 8 | compactitems | 0xa0045a14 | 0x5A14 | 240 | compiler_opt_diff | versions/1.2.2/src/code04_b_segment.c |
| 9 | delay | 0xa0045b04 | 0x5B04 | 48 | matched_100 | versions/1.2.2/src/code04_b_segment.c |
| 10 | Display | 0xa0045b34 | 0x5B34 | 858 | pc_rel_exact | versions/1.2.2/src/code04_b_segment.c |
| 11 | drawbody | 0xa0045e8e | 0x5E8E | 618 | matched_100 | versions/1.2.2/src/code04_b_segment.c |
| 12 | dropitem | 0xa00460f8 | 0x60F8 | 234 | matched_100 | versions/1.2.2/src/code04_b_segment.c |

## CODE 5 (0xA0050000, 30,882 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | thiefenc | 0xa0050004 | 0x0004 | 2224 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 2 | encounter | 0xa00508b4 | 0x08B4 | 568 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 3 | encounter2 | 0xa0050aec | 0x0AEC | 1620 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 4 | fastplot | 0xa0051140 | 0x1140 | 216 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 5 | fileprep | 0xa0051218 | 0x1218 | 886 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 6 | flashrange | 0xa005158e | 0x158E | 224 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 7 | loaddoor | 0xa005166e | 0x166E | 136 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 8 | loaddoor2 | 0xa00516f6 | 0x16F6 | 150 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 9 | savedoor2 | 0xa005178c | 0x178C | 94 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 10 | flashmessage | 0xa00517ea | 0x17EA | 432 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 11 | getbattleorder | 0xa005199a | 0x199A | 768 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 12 | getchoice | 0xa0051c9a | 0x1C9A | 992 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 13 | getnumspells | 0xa005207a | 0x207A | 744 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 14 | getrange | 0xa0052362 | 0x2362 | 808 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 15 | getscroll | 0xa005268a | 0x268A | 2060 | compiler_opt_diff | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 16 | getselection | 0xa0052e96 | 0x2E96 | 28 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 17 | getword | 0xa0052eb2 | 0x2EB2 | 146 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 18 | Gender | 0xa0052f44 | 0x2F44 | 612 | matched_100 | versions/1.2.2/src/code05_a_segment.c + src/code05_a_part2.c |
| 19 | HandleMenuChoice | 0xa00531a8 | 0x31A8 | 3206 | compiler_opt_diff | versions/1.2.2/src/code05_b_segment.c |
| 20 | heal | 0xa0053e52 | 0x3E52 | 368 | matched_100 | versions/1.2.2/src/code05_b_segment.c |
| 21 | iconselect | 0xa0053fc2 | 0x3FC2 | 528 | matched_100 | versions/1.2.2/src/code05_b_segment.c |
| 22 | inwindow | 0xa00541d2 | 0x41D2 | 130 | matched_100 | versions/1.2.2/src/code05_b_segment.c |
| 23 | getup | 0xa0054254 | 0x4254 | 3740 | compiler_opt_diff | versions/1.2.2/src/code05_b_segment.c |
| 24 | items | 0xa00550f4 | 0x50F4 | 1690 | compiler_opt_diff | versions/1.2.2/src/code05_c_segment.c |
| 25 | iteminfo | 0xa00574fa | 0x74FA | 936 | pc_rel_exact | versions/1.2.2/src/code05_c_segment.c |

## CODE 6 (0xA0060000, 10,342 bytes, 14 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | killbody | 0xA0060004 | 0x0004 | 1054 | compiler_opt_diff | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 2 | levelup | 0xA0060422 | 0x0422 | 1854 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 3 | savelog | 0xA0060B60 | 0x0B60 | 274 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 4 | loadlog | 0xA0060C72 | 0x0C72 | 148 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 5 | loadsavedgame | 0xA0060D06 | 0x0D06 | 2566 | compiler_opt_diff | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 6 | loaditem | 0xA006170C | 0x170C | 120 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 7 | loadland | 0xA0061784 | 0x1784 | 212 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 8 | loadpixmap | 0xA0061858 | 0x1858 | 282 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 9 | loadspell2 | 0xA0061972 | 0x1972 | 202 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 10 | loadspell | 0xA0061A3C | 0x1A3C | 122 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 11 | makescroll | 0xA0061AB6 | 0x1AB6 | 2028 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 12 | fastplotmap | 0xA00622A2 | 0x22A2 | 274 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 13 | showmap | 0xA00623B4 | 0x23B4 | 1084 | compiler_opt_diff | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |
| 14 | setspellsmenu | 0xA00627F0 | 0x27F0 | 118 | matched_100 | versions/1.2.2/src/code06_segment.c + src/code06_part2.c |

## CODE 7 (0xA0070000, 23,164 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | MenuInit | 0xa0070004 | 0x0004 | 656 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 2 | picklock | 0xa0070294 | 0x0294 | 836 | compiler_opt_diff | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 3 | getexp | 0xa00705d8 | 0x05D8 | 112 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 4 | cleartarget | 0xa0070648 | 0x0648 | 68 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 5 | pict | 0xa007068c | 0x068C | 30 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 6 | string | 0xa00706aa | 0x06AA | 32 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 7 | loadextracode | 0xa00706ca | 0x06CA | 94 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 8 | tween | 0xa0070728 | 0x0728 | 30 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 9 | twixt | 0xa0070746 | 0x0746 | 50 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 10 | randrange | 0xa0070778 | 0x0778 | 30 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 11 | updateprep | 0xa0070796 | 0x0796 | 236 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 12 | movecalc | 0xa0070882 | 0x0882 | 712 | matched_100 | versions/1.2.2/src/code07_b_segment.c + src/code07_b_part2.c |
| 13 | strength | 0xa0070b68 | 0x0B68 | 294 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 14 | GetDialogNum | 0xa0070d6c | 0x0D6C | 74 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 15 | xy | 0xa0070db6 | 0x0DB6 | 318 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 16 | modify | 0xa0070ef4 | 0x0EF4 | 302 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 17 | cancast | 0xa0071022 | 0x1022 | 134 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 18 | itemcost | 0xa00710a8 | 0x10A8 | 208 | matched_100 | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 19 | moveicon | 0xa0071180 | 0x1180 | 4400 | compiler_opt_diff | versions/1.2.2/src/code07_b_segment.c + src/code07_b_part2.c |
| 20 | movemonster | 0xa00722b0 | 0x22B0 | 1536 | compiler_opt_diff | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 21 | moveparty | 0xa00728b0 | 0x28B0 | 286 | compiler_opt_diff | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 22 | Name | 0xa00729ce | 0x29CE | 846 | compiler_opt_diff | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |
| 23 | newcharacter | 0xa0072d1c | 0x2D1C | 3014 | compiler_opt_diff | versions/1.2.2/src/code07_b_segment.c + src/code07_b_part2.c |
| 24 | newland | 0xa0073908 | 0x3908 | 8324 | compiler_opt_diff | versions/1.2.2/src/code07_b_segment.c + src/code07_b_part2.c |
| 25 | number | 0xa0075a26 | 0x5A26 | 86 | pc_rel_exact | versions/1.2.2/src/code07_a_segment.c + src/code07_a_part2.c |

## CODE 8 (0xA0080000, 14,638 bytes, 18 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | partyselect | 0xa0080004 | 0x0004 | 4640 | pc_rel_exact | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 2 | partyloss | 0xa008123e | 0x123E | 426 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 3 | placemonster | 0xa00813e8 | 0x13E8 | 302 | compiler_opt_diff | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 4 | addcharlist | 0xa0081516 | 0x1516 | 198 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 5 | deletechar | 0xa00815dc | 0x15DC | 290 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 6 | poolmoney | 0xa00816fe | 0x16FE | 206 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 7 | pickportrait | 0xa00817cc | 0x17CC | 470 | pc_rel_exact | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 8 | yesno | 0xa00819a2 | 0x19A2 | 372 | pc_rel_exact | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 9 | choice2 | 0xa0081b16 | 0x1B16 | 368 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 10 | pickrace | 0xa0081c86 | 0x1C86 | 696 | pc_rel_exact | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 11 | reduce | 0xa0081f3e | 0x1F3E | 790 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 12 | pickclass | 0xa0082254 | 0x2254 | 682 | pc_rel_exact | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 13 | removeitem | 0xa00824fe | 0x24FE | 782 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 14 | resist | 0xa008280c | 0x280C | 922 | compiler_opt_diff | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 15 | resolvespell | 0xa0082ba6 | 0x2BA6 | 2994 | compiler_opt_diff | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 16 | ploticon | 0xa0083758 | 0x3758 | 86 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 17 | ploticon3 | 0xa00837ae | 0x37AE | 56 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |
| 18 | plotitem | 0xa00837e6 | 0x37E6 | 328 | matched_100 | versions/1.2.2/src/code08_segment.c + src/code08_part2.c |

## CODE 9 (0xA0090000, 13,258 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | savegame | 0xa0090004 | 0x0004 | 2028 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 2 | saveland | 0xa00907f0 | 0x07F0 | 152 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 3 | direction | 0xa0090888 | 0x0888 | 328 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 4 | order | 0xa0090a70 | 0x0A70 | 200 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 5 | save_0b38 | 0xa0090b38 | 0x0B38 | 174 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 6 | initscenario | 0xa0090be6 | 0x0BE6 | 1952 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 7 | dividemoney | 0xa0091386 | 0x1386 | 288 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 8 | Rand | 0xa00914a6 | 0x14A6 | 56 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 9 | DialogNumLong | 0xa00914de | 0x14DE | 78 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 10 | DialogNum | 0xa009152c | 0x152C | 80 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 11 | DialogStr | 0xa009157c | 0x157C | 50 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 12 | seg09_15ae | 0xa00915ae | 0x15AE | 226 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 13 | scatter | 0xa0091690 | 0x1690 | 410 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 14 | shareware | 0xa009182a | 0x182A | 1240 | pc_rel_exact | versions/1.2.2/src/code09_part2.c |
| 15 | showcharge | 0xa0091d02 | 0x1D02 | 110 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 16 | showcharge2 | 0xa0091d70 | 0x1D70 | 44 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 17 | showpartyinfo | 0xa0091d9c | 0x1D9C | 680 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 18 | showmoninfo | 0xa0092044 | 0x2044 | 416 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 19 | showresult | 0xa00921e4 | 0x21E4 | 422 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 20 | seg09_2396 | 0xa0092396 | 0x2396 | 98 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 21 | openshop | 0xa00923f8 | 0x23F8 | 796 | matched_100 | versions/1.2.2/src/code09_segment.c |
| 22 | showspecial | 0xa0092714 | 0x2714 | 232 | pc_rel_exact | versions/1.2.2/src/code09_segment.c |
| 23 | drawspellfields | 0xa00927fc | 0x27FC | 380 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 24 | showtargets | 0xa0092978 | 0x2978 | 594 | compiler_opt_diff | versions/1.2.2/src/code09_segment.c |
| 25 | showresults | 0xa0092bca | 0x2BCA | 1938 | compiler_opt_diff | versions/1.2.2/src/code09_part2.c |

## CODE 10 (0xA00A0000, 20,166 bytes, 24 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | showspellinfo | 0xa00a0004 | 0x0004 | 396 | matched_100 | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 2 | ShowStats | 0xa00a01a2 | 0x01A2 | 1286 | compiler_opt_diff | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 3 | showtargets_10 | 0xa00a06a8 | 0x06A8 | 442 | compiler_opt_diff | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 4 | spelllist | 0xa00a0862 | 0x0862 | 1690 | pc_rel_exact | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 5 | spelleffect | 0xa00a0efc | 0x0EFC | 556 | matched_100 | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 6 | spellinfoupdate | 0xa00a1128 | 0x1128 | 716 | matched_100 | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 7 | Spellselect | 0xa00a1406 | 0x1406 | 2818 | compiler_opt_diff | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 8 | spelltargets | 0xa00a1f08 | 0x1F08 | 1082 | matched_100 | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 9 | swap | 0xa00a2342 | 0x2342 | 2434 | pc_rel_exact | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 10 | takegold | 0xa00a2cc4 | 0x2CC4 | 202 | compiler_opt_diff | versions/1.2.2/src/code10_a_segment.c + src/code10_a_part2.c |
| 11 | temple | 0xa00a2d8e | 0x2D8E | 2294 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 12 | textbox | 0xa00a369a | 0x369A | 510 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 13 | timeclick | 0xa00a3898 | 0x3898 | 1448 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 14 | threed | 0xa00a3e40 | 0x3E40 | 1946 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 15 | updatewalls | 0xa00a460a | 0x460A | 352 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 16 | plotwall | 0xa00a476a | 0x476A | 120 | matched_100 | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 17 | tickcheck | 0xa00a47e2 | 0x47E2 | 298 | matched_100 | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 18 | updatetorch | 0xa00a490c | 0x490C | 288 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 19 | downbutton | 0xa00a4a2c | 0x4A2C | 120 | matched_100 | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 20 | upbutton | 0xa00a4aa4 | 0x4AA4 | 134 | matched_100 | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 21 | finddxdy | 0xa00a4b2a | 0x4B2A | 274 | pc_rel_exact | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 22 | toweap | 0xa00a4c3c | 0x4C3C | 238 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 23 | tomissle | 0xa00a4d2a | 0x4D2A | 118 | compiler_opt_diff | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |
| 24 | missileset | 0xa00a4da0 | 0x4DA0 | 294 | matched_100 | versions/1.2.2/src/code10_b_segment.c + src/code10_b_part2.c |

## CODE 11 (0xA00B0000, 10,298 bytes, 25 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | wear | 0xa00b0004 | 0x0004 | 1562 | pc_rel_exact | versions/1.2.2/src/code11_segment.c |
| 2 | SetupFade | 0xa00b061e | 0x061E | 80 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 3 | CalcFadeStep | 0xa00b066e | 0x066E | 114 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 4 | FadeOut | 0xa00b06e0 | 0x06E0 | 184 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 5 | FadeIn | 0xa00b0798 | 0x0798 | 216 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 6 | FadeBlack | 0xa00b0870 | 0x0870 | 82 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 7 | CleanupFade | 0xa00b08c2 | 0x08C2 | 130 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 8 | FadeScreen | 0xa00b0944 | 0x0944 | 128 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 9 | getversion | 0xa00b09c4 | 0x09C4 | 68 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 10 | updatemoney | 0xa00b0a08 | 0x0A08 | 238 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 11 | updatearrow | 0xa00b0af6 | 0x0AF6 | 274 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 12 | updatebooty | 0xa00b0c08 | 0x0C08 | 300 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 13 | updatechar | 0xa00b0d34 | 0x0D34 | 1078 | pc_rel_exact | versions/1.2.2/src/code11_segment.c |
| 14 | updatecharinfo | 0xa00b116a | 0x116A | 924 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 15 | updatecharshort | 0xa00b1506 | 0x1506 | 506 | pc_rel_exact | versions/1.2.2/src/code11_segment.c |
| 16 | updatecontrols | 0xa00b1700 | 0x1700 | 866 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 17 | updatefat | 0xa00b1a62 | 0x1A62 | 388 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 18 | updateitems | 0xa00b1be6 | 0x1BE6 | 380 | compiler_opt_diff | versions/1.2.2/src/code11_segment.c |
| 19 | updatelight | 0xa00b1d62 | 0x1D62 | 142 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 20 | updatepictbox | 0xa00b1df0 | 0x1DF0 | 308 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 21 | updatespec | 0xa00b1f24 | 0x1F24 | 626 | compiler_opt_diff | versions/1.2.2/src/code11_segment.c |
| 22 | updatespell | 0xa00b2196 | 0x2196 | 304 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 23 | viewcharacter | 0xa00b22c6 | 0x22C6 | 746 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 24 | checkdemo | 0xa00b25b0 | 0x25B0 | 104 | matched_100 | versions/1.2.2/src/code11_segment.c |
| 25 | warn | 0xa00b2618 | 0x2618 | 546 | matched_100 | versions/1.2.2/src/code11_segment.c |

## CODE 15 (0xA00F0000, 14,366 bytes, 31 functions)

| # | Function | Address | Offset | Size (B) | Status | Source |
|---:|---|---|---|---:|---|---|
| 1 | ToolBoxInit | 0xa00f0004 | 0x0004 | 2098 | compiler_opt_diff | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 2 | realmz_main | 0xa00f0836 | 0x0836 | 106 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 3 | MainLoop | 0xa00f08a0 | 0x08A0 | 50 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 4 | HandleEvent | 0xa00f08d4 | 0x08D4 | 318 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 5 | showgold | 0xa00f0a12 | 0x0A12 | 122 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 6 | selectportrait | 0xa00f0a8c | 0x0A8C | 352 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 7 | newcharacter | 0xa00f0bec | 0x0BEC | 384 | compiler_opt_diff | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 8 | openmain | 0xa00f0d6c | 0x0D6C | 656 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 9 | mainloop2 | 0xa00f0ffc | 0x0FFC | 578 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 10 | updatemain | 0xa00f1264 | 0x1264 | 194 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 11 | allocbuffers | 0xa00f1326 | 0x1326 | 308 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 12 | saveback | 0xa00f145a | 0x145A | 98 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 13 | restoreback | 0xa00f14bc | 0x14BC | 98 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 14 | drawparty | 0xa00f151e | 0x151E | 72 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 15 | updatepartyselect | 0xa00f1566 | 0x1566 | 104 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 16 | centeronwho | 0xa00f15ce | 0x15CE | 222 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 17 | err_2e | 0xa00f16ac | 0x16AC | 16 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 18 | err_38 | 0xa00f16bc | 0x16BC | 18 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 19 | checksave | 0xa00f16ce | 0x16CE | 234 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 20 | initbuffers | 0xa00f17b8 | 0x17B8 | 652 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 21 | savechar | 0xa00f1a44 | 0x1A44 | 348 | compiler_opt_diff | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 22 | setfiletype | 0xa00f1ba0 | 0x1BA0 | 82 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 23 | setfilekind | 0xa00f1bf2 | 0x1BF2 | 166 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 24 | drawline | 0xa00f1caa | 0x1CAA | 146 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 25 | loadmonstermenu | 0xa00f1d3c | 0x1D3C | 232 | compiler_opt_diff | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 26 | quitgame | 0xa00f1e24 | 0x1E24 | 222 | pc_rel_exact | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 27 | makepath | 0xa00f1f02 | 0x1F02 | 38 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 28 | scrollitems | 0xa00f1f28 | 0x1F28 | 1664 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 29 | shopchoice | 0xa00f25a8 | 0x25A8 | 4206 | compiler_opt_diff | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 30 | openscenario | 0xa00f3616 | 0x3616 | 382 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
| 31 | sound | 0xa00f3796 | 0x3796 | 136 | matched_100 | versions/1.2.2/src/code15_segment.c + src/code15_part2.c |
