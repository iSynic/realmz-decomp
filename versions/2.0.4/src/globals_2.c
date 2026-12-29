/* Realmz 2.0.4 -- globals_2.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"

CharRecord c[6];
#ifdef REALMZ_UNIFIED_BUILD
FieldGrid90 *field_ptr;
MonArr20 *monster_ptr;
Mon204Arr20 *monster204_ptr;
#else
short field[90][90];
MonsterRecord monster[20];
MonsterRecord204 monster204[20];
#endif
