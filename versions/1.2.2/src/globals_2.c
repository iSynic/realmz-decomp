/* Realmz 1.2.2 -- globals_2.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"

CharRecord c[6];
#ifdef REALMZ_UNIFIED_BUILD
FieldGrid90 *field_ptr;
MonArr40 *monster_ptr;
#else
short field[90][90];
MonsterRecord monster[40];
#endif
