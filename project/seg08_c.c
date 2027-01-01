/* Realmz 3.3 -- seg08_c.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "race.c"
#include "reduce.c"
#include "pickclass.c"
#include "removeitem.c"
#include "resist.c"
#include "pickrace_dialog.c"
