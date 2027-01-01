/* Realmz 3.3 -- seg04_c.c (CODE 4) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "combatinfo.c"
#include "compactitems.c"
#include "delay.c"
#include "Display.c"
#include "drawbody.c"
#include "dropitem.c"
