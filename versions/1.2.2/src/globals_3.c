/* Realmz 1.2.2 -- globals_3.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"

char door[4000];
char enc2_buf[0xA0];
char enc_buf[0x6A];
#ifdef REALMZ_UNIFIED_BUILD
LogDataBuf *logdata_ptr;
#else
char logdata[3002];
#endif
WindowPtr look;
unsigned char monrec[0xAA];
char note_buf[0x104];
char shop;
char str_buf[9][256];
MapRecord themap;
char treasure_buf[0x76];
RandLevelRecord randlevel;
SpellField spellfield[20];
