# Realmz 2.5 Segment-to-Source Mapping

Generated from `extracted_25/manifest.json` against `versions\2.5\src`.

| Segment | Base VAddr | Size | CREL | JT Entries | String Refs | Top Candidate Source Files |
|---:|---|---:|---:|---:|---:|---|
| `CODE 1` | `0xA0010000` | 1,234 | 0 | 10 | 0 | _(no string matches — runtime/helper/pure logic)_ |
| `CODE 2` | `0xA0020000` | 32,106 | 1683 | 8 | 11 | `beast.c` (9), `code07_b_part2.h` (2), `combatinfo-combatchoice.c` (2), `combatsetup.c` (2), `encounters.c` (2), `handlemenuchoice.c` (2) |
| `CODE 3` | `0xA0030000` | 31,420 | 2437 | 18 | 10 | `combat.c` (2), `combaterrors.c` (2), `combatsetup.c` (1) |
| `CODE 4` | `0xA0040000` | 28,388 | 2104 | 10 | 32 | `encounters.c` (26), `setupnewgame.c` (7), `code07_b_part1.h` (5), `loadsavedgame_seg06.c` (5), `quitgame.c` (5), `save-direction-order.c` (5) |
| `CODE 5` | `0xA0050000` | 27,858 | 2009 | 21 | 38 | `fileprep.c` (18), `loadsavedgame_seg06.c` (18), `save-direction-order.c` (18), `setupnewgame.c` (7), `quitgame.c` (6), `centercursor.c` (5) |
| `CODE 6` | `0xA0060000` | 23,952 | 1588 | 14 | 53 | `loadsavedgame_seg06.c` (28), `save-direction-order.c` (23), `setupnewgame.c` (15), `quitgame.c` (14), `fileprep.c` (12), `loadland-loadpixmap.c` (11) |
| `CODE 7` | `0xA0070000` | 23,600 | 1808 | 5 | 24 | `centercursor.c` (7), `combat.c` (7), `getscroll.c` (7), `items.c` (7), `realmz_globals.h` (7), `variables.h` (7) |
| `CODE 8` | `0xA0080000` | 26,388 | 1892 | 24 | 37 | `addcharlist.c` (14), `name.c` (14), `partyselect_seg08.c` (14), `files.c` (5), `modify-cancast.c` (5), `ploticon.c` (4) |
| `CODE 9` | `0xA0090000` | 15,940 | 1008 | 28 | 64 | `save-direction-order.c` (34), `loadsavedgame_seg06.c` (33), `setupnewgame.c` (33), `quitgame.c` (21), `fileprep.c` (12), `code07_b_part1.h` (10) |
| `CODE 10` | `0xA00A0000` | 30,820 | 1988 | 25 | 94 | `showresults_seg10.c` (36), `textbox-time.c` (4), `encounters.c` (2), `menuinit.c` (2), `beast.c` (1), `code07_b_part1.h` (1) |
| `CODE 11` | `0xA00B0000` | 22,942 | 1444 | 38 | 44 | `menuinit.c` (12), `centercursor.c` (3), `loadsavedgame_seg06.c` (2), `misc_seg11.c` (2), `openscenario.c` (2), `addcharlist.c` (1) |
| `CODE 12` | `0xA00C0000` | 11,292 | 839 | 19 | 36 | `centercursor.c` (21), `loadsavedgame_seg06.c` (12), `quitgame.c` (10), `setupnewgame.c` (9), `save-direction-order.c` (8), `code07_b_part1.h` (4) |
| `CODE 13` | `0xA00D0000` | 25,266 | 0 | 29 | 0 | _(no string matches — runtime/helper/pure logic)_ |
| `CODE 14` | `0xA00E0000` | 27,694 | 900 | 19 | 11 | `MacrocosmMain.c` (4), `orderform.c` (4), `music.c` (2), `pref_seg14.c` (1) |
| `CODE 15` | `0xA00F0000` | 11,924 | 589 | 30 | 3 | `combatsetup.c` (2), `beast.c` (1), `code07_b_part2.h` (1), `combat.c` (1), `combatinfo-combatchoice.c` (1), `encounters.c` (1) |

## CODE 2 (`0xA0020000`, 32,106 bytes)
- **beast.c** (9 string hits): `Data MD`; `Data DES`; `Vs. Sm/Md`
- **code07_b_part2.h** (2 string hits): `Data MD`; `Data MD`
- **combatinfo-combatchoice.c** (2 string hits): `Data MD`; `Data MD`
- **combatsetup.c** (2 string hits): `Data MD`; `Data MD`
- **encounters.c** (2 string hits): `Data MD`; `Data MD`
- **handlemenuchoice.c** (2 string hits): `Data MD`; `Data MD`
- **mapstuff.c** (2 string hits): `Data MD`; `Data MD`
- **menuinit.c** (2 string hits): `Data MD`; `Data MD`
- **spellselect.c** (2 string hits): `Data MD`; `Data MD`
- **booty.c** (1 string hits): `Detecting magical items.`
- **combat.c** (1 string hits): `Weapon`
- **showresults_seg10.c** (1 string hits): `Weapon`

## CODE 3 (`0xA0030000`, 31,420 bytes)
- **combat.c** (2 string hits): `Data BD`; `Select character to bandage.`
- **combaterrors.c** (2 string hits): `Need To Select Target`; `Target Is Blocked`
- **combatsetup.c** (1 string hits): `Data BD`

## CODE 4 (`0xA0040000`, 28,388 bytes)
- **encounters.c** (26 string hits): `Data MD`; `:Data Files:CT`; `:Data Files:CT`
- **setupnewgame.c** (7 string hits): `:Data Files:CT`; `:Data Files:CT`; `Data DDD`
- **code07_b_part1.h** (5 string hits): `:Data Files:CT`; `:Data Files:CT`; `:Data Files:CTD3`
- **loadsavedgame_seg06.c** (5 string hits): `:Data Files:CT`; `:Data Files:CT`; `:Data Files:CTD3`
- **quitgame.c** (5 string hits): `:Data Files:CT`; `:Data Files:CT`; `:Data Files:CTD3`
- **save-direction-order.c** (5 string hits): `:Data Files:CT`; `:Data Files:CT`; `:Data Files:CTD3`
- **textbox-time.c** (5 string hits): `:Data Files:CT`; `:Data Files:CT`; `:Data Files:CTD3`
- **encounters_seg16.c** (4 string hits): `:Data Files:CT`; `:Data Files:CT`; `:Data Files Data:CE`
- **combatinfo-combatchoice.c** (3 string hits): `Bandaging wounded character.`; `Data MD`; `Data MD`
- **beast.c** (2 string hits): `Data MD`; `Data MD`
- **code07_b_part2.h** (2 string hits): `Data MD`; `Data MD`
- **combatsetup.c** (2 string hits): `Data MD`; `Data MD`

## CODE 5 (`0xA0050000`, 27,858 bytes)
- **fileprep.c** (18 string hits): `:Save:Game Descriptions`; `No Game Description`; `:Save:Game Descriptions`
- **loadsavedgame_seg06.c** (18 string hits): `:Save:Game `; `Data I1`; `Data A1`
- **save-direction-order.c** (18 string hits): `:Save:Game `; `Data I1`; `Data A1`
- **setupnewgame.c** (7 string hits): `Data TD3`; `:Data Files:CD`; `:Data Files:CL`
- **quitgame.c** (6 string hits): `:Data Files:CD`; `:Data Files:CL`; `:Data Files:DN`
- **centercursor.c** (5 string hits): `:Save:Game Descriptions`; `:Save:Game Descriptions`; `:Save:Game Descriptions`
- **flashrange-loaddoor.c** (5 string hits): `Range = `; `:Data Files:CD`; `:Data Files:CL`
- **handlemenuchoice.c** (4 string hits): `:Data Files:DN`; `:Data Files:WN`; `:Data Files:DN`
- **loadland-loadpixmap.c** (4 string hits): `Data I1`; `Data I1`; `:Data Files:CD`
- **combaterrors.c** (2 string hits): ` Blocked`; ` Blocked`
- **combatupdate-2.c** (2 string hits): ` Blocked`; ` Blocked`
- **getup.c** (2 string hits): `Your friend has bled to death!`; `Next round...`

## CODE 6 (`0xA0060000`, 23,952 bytes)
- **loadsavedgame_seg06.c** (28 string hits): `Data I1`; `Data I1`; `:Scenarios:City of Bywater:`
- **save-direction-order.c** (23 string hits): `Data I1`; `Data I1`; `Journal`
- **setupnewgame.c** (15 string hits): `:Data Files:CT`; `Data TD3`; `:Data Files:CTD3`
- **quitgame.c** (14 string hits): `:Data Files:CT`; `:Data Files:CTD3`; `:Data Files:CE`
- **fileprep.c** (12 string hits): `Data I1`; `Data I1`; `Data H1`
- **loadland-loadpixmap.c** (11 string hits): `Data I1`; `Data I1`; `:Data Files:CD`
- **centercursor.c** (4 string hits): `:Scenarios:City of Bywater:`; `:Scenarios:City of Bywater:`; `:Data Files:Data ID`
- **code07_b_part1.h** (4 string hits): `:Data Files:CT`; `:Data Files:CTD3`; `:Data Files:CE`
- **flashrange-loaddoor.c** (4 string hits): `:Data Files:CD`; `:Data Files:CL`; `:Data Files:CD`
- **loadsavedgame.c** (4 string hits): `:Data Files:CS`; `:Data Files:CS`; `:Data Files:CS`
- **textbox-time.c** (4 string hits): `Journal`; `:Data Files:Journal`; `:Data Files:CT`
- **handlemenuchoice.c** (3 string hits): `Journal`; `:Data Files:DN`; `:Data Files:WN`

## CODE 7 (`0xA0070000`, 23,600 bytes)
- **centercursor.c** (7 string hits): `           `; `           `; `           `
- **combat.c** (7 string hits): `           `; `           `; `           `
- **getscroll.c** (7 string hits): `           `; `           `; `           `
- **items.c** (7 string hits): `           `; `           `; `           `
- **realmz_globals.h** (7 string hits): `           `; `           `; `           `
- **variables.h** (7 string hits): `           `; `           `; `           `
- **code07_b_part1.h** (6 string hits): `:Data Files:CE`; `:Data Files:CE2`; `Data TD`
- **loadsavedgame_seg06.c** (6 string hits): `:Data Files:CE`; `:Data Files:CE2`; `Data TD`
- **save-direction-order.c** (6 string hits): `:Data Files:CE`; `:Data Files:CE2`; `Data TD`
- **setupnewgame.c** (6 string hits): `:Data Files:CE`; `:Data Files:CE2`; `Data TD`
- **quitgame.c** (4 string hits): `:Data Files:CE`; `:Data Files:CE2`; `:Data Files:CE`
- **encounters.c** (2 string hits): `Data MD`; `:Data Files:CTD3`

## CODE 8 (`0xA0080000`, 26,388 bytes)
- **addcharlist.c** (14 string hits): `:Character Files:`; `:Character Files:Data CD`; `:Character Files:Data CD`
- **name.c** (14 string hits): `:Character Files:`; `:Character Files:Data CD`; `:Character Files:Data CD`
- **partyselect_seg08.c** (14 string hits): `:Character Files:`; `:Character Files:Data CD`; `:Character Files:Data CD`
- **files.c** (5 string hits): `:Character Files:`; `:Character Files:`; `:Character Files:`
- **modify-cancast.c** (5 string hits): `:Character Files:`; `:Character Files:`; `:Character Files:`
- **ploticon.c** (4 string hits): `Fighter`; `Paladin`; `Ranger`
- **levelup.c** (2 string hits): `Fighter`; `Enchan`
- **reduce.c** (2 string hits): `Disease takes it's toll!`; `Poison takes it's toll!`
- **number.c** (1 string hits): `Enemies Left`
- **portrait-picklock.c** (1 string hits): `Select Character Portrait`
- **question.c** (1 string hits): `Data OD`

## CODE 9 (`0xA0090000`, 15,940 bytes)
- **save-direction-order.c** (34 string hits): `:Save:Game `; `Saving Game ~ Please Wait.`; `Data D1`
- **loadsavedgame_seg06.c** (33 string hits): `:Save:Game `; `Data D1`; `:Data Files:DN`
- **setupnewgame.c** (33 string hits): `:Data Files:DN`; `:Data Files:WN`; `Data TD3`
- **quitgame.c** (21 string hits): `:Data Files:DN`; `:Data Files:WN`; `:Data Files:CTD3`
- **fileprep.c** (12 string hits): `:Save:Game `; `Data D1`; `Data C1`
- **code07_b_part1.h** (10 string hits): `:Data Files:CTD3`; `:Data Files:CT`; `:Data Files:CE`
- **flashrange-loaddoor.c** (7 string hits): `:Data Files:CD`; `:Data Files:CL`; `:Data Files:CD`
- **loadland-loadpixmap.c** (7 string hits): `Data I1`; `:Data Files:CD`; `:Data Files:CL`
- **textbox-time.c** (7 string hits): `:Data Files:CTD3`; `Journal`; `:Data Files:Journal`
- **encounters.c** (6 string hits): `:Data Files:CTD3`; `:Data Files:CT`; `Data DD`
- **encounters_seg16.c** (5 string hits): `:Data Files:CT`; `:Data Files:CE`; `:Data Files:CE`
- **handlemenuchoice.c** (5 string hits): `:Data Files:DN`; `:Data Files:WN`; `Journal`

## CODE 10 (`0xA00A0000`, 30,820 bytes)
- **showresults_seg10.c** (36 string hits): ` Points Damage`; ` Points Healing`; `Frightened!`
- **textbox-time.c** (4 string hits): `Data SD2`; `:Data Files:Journal`; `:Data Files:CTD3`
- **encounters.c** (2 string hits): `Data MD`; `:Data Files:CTD3`
- **menuinit.c** (2 string hits): `:Realmz PC Editor`; `Data MD`
- **beast.c** (1 string hits): `Data MD`
- **code07_b_part1.h** (1 string hits): `:Data Files:CTD3`
- **code07_b_part2.h** (1 string hits): `Data MD`
- **combatinfo-combatchoice.c** (1 string hits): `Data MD`
- **combatsetup.c** (1 string hits): `Data MD`
- **getword-gender.c** (1 string hits): `Female`
- **handlemenuchoice.c** (1 string hits): `Data MD`
- **items.c** (1 string hits): `Female`

## CODE 11 (`0xA00B0000`, 22,942 bytes)
- **menuinit.c** (12 string hits): `:Realmz PC Editor`; `:Realmz PC Editor`; `------------`
- **centercursor.c** (3 string hits): `:Scenarios:`; `:Scenario`; `:Data Files:Data S`
- **loadsavedgame_seg06.c** (2 string hits): `:Scenarios:`; `:Scenario`
- **misc_seg11.c** (2 string hits): `:Realmz PC Editor`; `:Realmz PC Editor`
- **openscenario.c** (2 string hits): `:Scenarios:`; `:Scenario`
- **addcharlist.c** (1 string hits): `:Character Files:`
- **beast.c** (1 string hits): `Data MD`
- **code07_b_part2.h** (1 string hits): `Data MD`
- **combatinfo-combatchoice.c** (1 string hits): `Data MD`
- **combatsetup.c** (1 string hits): `Data MD`
- **encounters.c** (1 string hits): `Data MD`
- **files.c** (1 string hits): `:Character Files:`

## CODE 12 (`0xA00C0000`, 11,292 bytes)
- **centercursor.c** (21 string hits): `:Data Files:Data D`; `:Data Files:Data D`; `:Data Files:Data D`
- **loadsavedgame_seg06.c** (12 string hits): `Loading......Please wait.`; `:Data Files:CTD3`; `:Data Files:CE`
- **quitgame.c** (10 string hits): `:Data Files:CTD3`; `:Data Files:CE`; `:Data Files:CLD`
- **setupnewgame.c** (9 string hits): `:Data Files:CTD3`; `:Data Files:CE`; `:Data Files:CE2`
- **save-direction-order.c** (8 string hits): `:Data Files:CTD3`; `:Data Files:CE`; `:Data Files:CE2`
- **code07_b_part1.h** (4 string hits): `:Data Files:CTD3`; `:Data Files:CE`; `:Data Files:CE2`
- **encounters_seg16.c** (4 string hits): `          `; `          `; `:Data Files:CE`
- **loadland-loadpixmap.c** (3 string hits): `:Data Files:Data S`; `:Data Files:CL`; `:Data Files:CD`
- **menuinit.c** (3 string hits): `:Data Files:Data S`; `:Scenarios:`; `:Scenario`
- **textbox-time.c** (3 string hits): `:Data Files:CTD3`; `:Data Files:CT`; `:Data Files:Journal`
- **combat.c** (2 string hits): `          `; `          `
- **encounters.c** (2 string hits): `:Data Files:CTD3`; `:Data Files:CT`

## CODE 14 (`0xA00E0000`, 27,694 bytes)
- **MacrocosmMain.c** (4 string hits): `Space bar to toggle view.`; `       3D View Only.`; `Space bar to toggle view.`
- **orderform.c** (4 string hits): `   Overseas disk postage  $`; `Sales Tax`; `Exchange Rate`
- **music.c** (2 string hits): `:Realmz Music:Default Music`; `:Realmz Music:Default Music`
- **pref_seg14.c** (1 string hits): `C&N Prefs`

## CODE 15 (`0xA00F0000`, 11,924 bytes)
- **combatsetup.c** (2 string hits): `Data BD`; `Data MD`
- **beast.c** (1 string hits): `Data MD`
- **code07_b_part2.h** (1 string hits): `Data MD`
- **combat.c** (1 string hits): `Data BD`
- **combatinfo-combatchoice.c** (1 string hits): `Data MD`
- **encounters.c** (1 string hits): `Data MD`
- **handlemenuchoice.c** (1 string hits): `Data MD`
- **mapstuff.c** (1 string hits): `Data MD`
- **menuinit.c** (1 string hits): `Data MD`
- **spellselect.c** (1 string hits): `Data MD`
