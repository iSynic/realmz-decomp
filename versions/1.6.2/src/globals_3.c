/* Realmz 2.0.4 -- globals_3.c (unified global definitions) */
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
char note_buf[0x104];
char note_buf204[0x10C];
short shop;
#ifdef REALMZ_UNIFIED_BUILD
TempFieldGrid90 *tempfield_ptr;
#else
short tempfield[90][90];
#endif
#ifdef REALMZ_UNIFIED_BUILD
MapRecord *themap_ptr;
#else
MapRecord themap;
#endif
char treasure_buf[0x76];
