/* Realmz 3.3 -- seg10_a.c (CODE 10) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "showresults_seg10.c"
#include "showspellinfo.c"
#include "showstats.c"
#include "showtargets_seg10.c"
#include "spelllist.c"
#include "temple.c"
#include "spelleffect.c"
