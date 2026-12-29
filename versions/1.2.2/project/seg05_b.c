/* Realmz 1.2.2 -- seg05_b.c (CODE 5) */
#include "variables.h"
#include "prototypes.h"

#define note (*(NoteRecord *)note_buf)
#include "handlemenuchoice.c"
#undef note
#include "heal.c"
#include "partyselect.c"
#include "inwindow.c"
#include "getup.c"
