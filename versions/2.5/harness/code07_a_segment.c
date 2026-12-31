/*
 * Realmz 3.3 -- CODE 7 Part A1 (modify, cancast, itemcost: 0x0004 .. 0x034B).
 */

#include "realmz_globals.h"

extern short incombat_w;
extern short shop_inflation;

extern void scratch(short location);
extern void in(void);
extern void portrait(short mode);
extern void iconpicture(short mode);
extern void updatemain(short a, short b);
extern void warn(short id);

void modify(short mode);
short cancast(short who);
void itemcost(short mode);

#include "modify-cancast.c"
#include "items_seg07.c"
