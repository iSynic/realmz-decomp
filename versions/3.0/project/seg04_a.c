/* Realmz 3.3 -- seg04_a.c (CODE 4) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "combat.c"
