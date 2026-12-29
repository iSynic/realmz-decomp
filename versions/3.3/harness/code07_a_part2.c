/*
 * Realmz 3.3 -- CODE 7 Part A2 (moveicon @ 0xA007034C, 5720B).
 *
 * Adapted from Realmz 2.0.4 CODE 7 Part B2 with 3.3 changes:
 * - Removed isneg/checkforitem duplicate-item check during drag.
 * - Unidentified sell value divided by 50 instead of unconditional /= 2.
 * - Uses eraseshopname/eraseshopstats/lookupicon helpers and BackPixPat(shopbgpat).
 * - showcharge2 takes (charge, identified) in 3.3.
 */

#include "realmz_globals.h"
#include <QDOffscreen.h>

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern short ischar;
extern char cl, cr;
extern short shop;
extern short skip;
extern char displaytag;
extern short skiptest;
extern char autojoin;
extern char autocash;
extern char shopdir;
extern short curControlValue;
extern short gshopitem;
extern short shopindex;
extern short shop_step;
extern short leftscroll;
extern short shopselection;
extern short identified;
extern short shop_inflation;
extern short GlobalLeft, GlobalTop;
extern short theshop_id[1000];
extern char theshop_num[1000];
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert, shopitemsvert;
extern RGBColor greencolor;
extern CCrsrHandle stop;
extern PixPatHandle shopbgpat;
extern char deltay;
extern char savemoneyflag;
extern long bankmoney[3];
extern char lastdeltax, lastdeltay;

extern void moveparty_hook(void);
extern short question(short id);
extern void in(void);
extern void swap(void);
extern void updatemain(short a, short b);
extern void updatecontrols(void);
extern void centerpict(short mode);

extern void loaditem(short id);
extern void itemcost(short mode);
extern void string(short number);
extern short getselection(short id);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void showiteminfo(short id, short ident, short charge, short mode);
extern void Showitems(short mode);
extern void warn(short id);
extern short twixt(short val, short left, short right);
extern void movecalc(short who);
extern void ploticon(short id, short mode);
extern void ploticon2(short id);
extern void showcharge2(short chg, short ident);
extern void updateshop(void);
extern void Display(short mode);
extern void ScrollProc(short code);
extern void eraseshopname(short side);
extern void eraseshopstats(short mode);
extern short lookupicon(short id, short ident);

short moveicon(void);
void moveparty();
void scrolltext(short textid, short patid, short align);

#include "moveicon.c"
#include "moveparty.c"
#include "scrolltext.c"
