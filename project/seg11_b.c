/* Realmz 3.3 -- seg11_b.c (CODE 11) */
#include "variables.h"
#include "prototypes.h"

#undef mon33
#define mon33 ((Monster33 *)(*mon33_ptr))

#include "showgold.c"
#include "cleargoldboxes.c"
#include "clearshoptext.c"
#include "drawparty.c"
#include "updatepartyselect.c"
#include "centeronwho.c"
#include "checksave.c"
#include "checkstat.c"
#include "GWorldInit.c"
#include "quitgame.c"
#include "makepath.c"
#include "backbuffer.c"
#include "openscenario.c"
