/* Realmz 3.3 -- seg04_a.c (CODE 4) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "combat.c"
