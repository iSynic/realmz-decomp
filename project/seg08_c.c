/* Realmz 3.3 -- seg08_c.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "race.c"
#include "reduce.c"
#include "class_seg08.c"
#include "removeitem.c"
#include "resist.c"
#include "new_515_seg08.c"
