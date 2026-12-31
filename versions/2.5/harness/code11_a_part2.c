/*
 * Realmz 3.3 -- CODE 11 Slice A Part 2 (0xA00B1E60 .. 0xA00B2559, function 23: scrollitems).
 *
 * Control action callback for scrolling shop and character inventory item lists.
 */

#include "realmz_globals.h"

extern char cr;
extern short shop;
extern short skip;
extern short curControlValue, maxControlValue, minControlValue;
extern short shopselection;
extern short identified;
extern short theshop_id[1000];
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert, shopitemsvert;

extern void loaditem(short id);
extern void ploticon(short id, short mode);
extern void showcharge2(short chg, short ident);

pascal void scrollitems(ControlHandle dummycontrol, short theCode);

#include "main_seg11.c"
