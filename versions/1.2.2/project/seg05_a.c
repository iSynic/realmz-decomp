/* Realmz 1.2.2 -- seg05_a.c (CODE 5) */
#include "variables.h"
#include "prototypes.h"

#define enc2 (*(Enc2Record *)enc2_buf)
#include "encounters.c"
#undef enc2
#include "fastplot.c"
#include "fileprep.c"
#include "flashrange-loaddoor.c"
#include "flashmessage.c"
