/* Realmz 3.3 -- seg10_a_p2.c (CODE 10) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecord10 *)(*monster_ptr))
#else
#define monster ((MonsterRecord10 *)monster)
#endif
#define monpick (*(MonsterRecord10 *)&monpick)
#define phase active2

#include "spellselect.c"
#include "spelltargets.c"
#include "swap.c"
#include "takegold.c"
