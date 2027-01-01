/* Realmz 3.3 -- seg08_a.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "movemonster.c"
#include "name.c"
#include "newcharacter.c"
