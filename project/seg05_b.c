/* Realmz 3.3 -- seg05_b.c (CODE 5) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "fastplot.c"
#include "fileprep.c"
#include "flashrange-loaddoor.c"
#include "flashmessage.c"
#include "getbattleorder.c"
#include "getchoice.c"
#include "getnumspells.c"
#include "getrange.c"
#include "getscroll.c"
#include "getselection.c"
#include "pref.c"
