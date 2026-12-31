/* Realmz 3.3 -- seg03_b.c (CODE 3) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))
#else
#define monster ((MonsterRecordOld *)monster)
#endif

#include "centerpict.c"
#include "change.c"
#include "checkforenemy.c"
#include "checkforsecret.c"
#include "checkfortype.c"
#include "checkkeypad.c"
#include "checkmoneypool.c"
#include "checkrange-checkforitem.c"
