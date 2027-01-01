/* Realmz 3.3 -- seg08_c_p2.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#define lastspell lastspell33
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "resolvespell.c"
