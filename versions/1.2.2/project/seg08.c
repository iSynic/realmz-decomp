/* Realmz 1.2.2 -- seg08.c (CODE 8) */
#include "variables.h"
#include "prototypes.h"

#define reclevel (reclevel[0])
#include "partyselect_seg08.c"
#undef reclevel
#include "partyloss.c"
#include "placemonster.c"
#include "addcharlist.c"
#include "pool.c"
#include "portrait-picklock_seg08.c"
#include "question.c"
