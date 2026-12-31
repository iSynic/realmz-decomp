/* Realmz 4.1.2 -- seg16_a.c (CODE 16) */
#include "variables.h"
#include "prototypes.h"

#undef enc
#undef enc2
#define enc  (*(EncRecord *)enc_buf)
#define enc2 (*(Enc2Record *)enc2_buf)

#include "encounters_seg16.c"
#include "charconvert_412.c"
