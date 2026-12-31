/* Realmz 3.3 -- seg08_c_p2.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#define lastspell lastspell33
#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "resolvespell.c"
