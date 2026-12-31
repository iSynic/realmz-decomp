/* Realmz 3.3 -- globals_3.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"


#ifdef REALMZ_UNIFIED_BUILD
HB_allarmor_T *allarmor_ptr;
#else
ItemRecord allarmor[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allarmor33_T *allarmor33_ptr;
#else
char allarmor33[20000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allhelms_T *allhelms_ptr;
#else
ItemRecord allhelms[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allhelms33_T *allhelms33_ptr;
#else
char allhelms33[20000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allmagic_T *allmagic_ptr;
#else
ItemRecord allmagic[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allmagic33_T *allmagic33_ptr;
#else
char allmagic33[20000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allspells_T *allspells_ptr;
#else
SpellRec allspells[4][7][15];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allsupply_T *allsupply_ptr;
#else
ItemRecord allsupply[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allweapons_T *allweapons_ptr;
#else
ItemRecord allweapons[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_allweapons33_T *allweapons33_ptr;
#else
char allweapons33[20000];
#endif
char door[4000];
#ifdef REALMZ_UNIFIED_BUILD
HB_doorlist_T *doorlist_ptr;
#else
DoorRec doorlist[100];
#endif
char enc2_buf[0xA0];
char enc_buf[0x6A];
#ifdef REALMZ_UNIFIED_BUILD
HB_logdata_T *logdata_ptr;
#else
char logdata[3002];
#endif
WindowPtr look;
#ifdef REALMZ_UNIFIED_BUILD
HB_note_buf_T *note_buf_ptr;
#else
char note_buf[0x104];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_save_buf_3000_T *save_buf_3000_ptr;
#else
char save_buf_3000[3000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_shop_counts_T *shop_counts_ptr;
#else
char shop_counts[1000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_shop_items_T *shop_items_ptr;
#else
short shop_items[1000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_shopitems_T *shopitems_ptr;
#else
short shopitems[1000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_spelldata33_T *spelldata33_ptr;
#else
char spelldata33[12600];
#endif
#ifdef REALMZ_UNIFIED_BUILD
char *str_buf[9];
#else
char str_buf[9][256];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_themap_T *themap_ptr;
#else
MapRecord themap;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_theshop_num_T *theshop_num_ptr;
#else
char theshop_num[1000];
#endif
char treasure_buf[0x76];

#ifndef REALMZ_UNIFIED_BUILD
short shop;
DoorRecord stackdoor[20];
short stackcounter[20];
short stackindex;
#endif
