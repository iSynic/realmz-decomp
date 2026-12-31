/* Realmz 3.3 -- seg11_b.c (CODE 11) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
#undef mon33
#define mon33 ((Monster33 *)(*mon33_ptr))
#else
#define mon33 ((Monster33 *)mon33)
#endif

#include "showgold.c"
#include "cleargoldboxes.c"
#include "clearshoptext.c"
#include "drawparty.c"
#include "partyselect_seg11.c"
#include "centeronwho.c"
#include "files_seg11.c"
#include "checkstat.c"
#include "GWorldInit.c"
#include "quitgame.c"
#include "makepath.c"
#include "GWorldInit_seg11.c"
#include "openscenario.c"
