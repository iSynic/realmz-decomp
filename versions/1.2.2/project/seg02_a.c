/* Realmz 1.2.2 -- seg02_a.c (CODE 2) */
#define DEFINING_BODYGROUND
#include "variables.h"
#include "prototypes.h"

#include "actionpicker.c"
#include "attack.c"
#define monpick (*(MonRec2 *)&monpick)
#include "beast.c"
#undef monpick
#include "bodyfield.c"
#include "bodyground.c"
