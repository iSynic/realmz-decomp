/* Realmz 3.3 -- seg10_a.c (CODE 10) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "showresults_seg10.c"
#include "showspellinfo.c"
#include "showstats.c"
#include "showtargets_seg10.c"
#include "spelllist.c"
#include "spelleffect.c"
