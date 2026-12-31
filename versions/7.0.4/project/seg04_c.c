/* Realmz 3.3 -- seg04_c.c (CODE 4) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "combatinfo-combatchoice_seg04.c"
#include "compactitems.c"
#include "delay.c"
#include "Display.c"
#include "drawbody.c"
#include "dropitem.c"
