/* Realmz 3.3 -- seg16_a_p2.c (CODE 16) */
#include "variables.h"
#include "prototypes.h"

#undef enc
#undef enc2
#define enc  (*(EncRecord *)enc_buf)
#define enc2 (*(Enc2Record *)enc2_buf)

#include "encounters.c"
