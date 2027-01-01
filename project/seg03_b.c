/* Realmz 3.3 -- seg03_b.c (CODE 3) */
#include "variables.h"
#include "prototypes.h"

#undef monster
#define monster ((MonsterRecordOld *)(*monster_ptr))

#include "centerpict.c"
#include "change.c"
#include "checkforenemy.c"
#include "checkforsecret.c"
#include "checkfortype.c"
#include "checkkeypad.c"
#include "checkmoneypool.c"
#include "checkrange-checkforitem.c"
