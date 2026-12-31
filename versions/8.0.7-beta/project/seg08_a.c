/* Realmz 3.3 -- seg08_a.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "movemonster.c"
#include "name.c"
#include "newcharacter.c"
