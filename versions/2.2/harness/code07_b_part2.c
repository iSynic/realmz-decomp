/*
 * Realmz 2.0.4 -- CODE 7 Part B2 (moveicon @ 0xA0071FC4, scrollitems @ 0xA00714C6).
 *
 * Interactive shop/inventory drag-and-drop item transfer and control scroll callback.
 */

#include "realmz_globals.h"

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
extern short middle;
extern short curControlValue, maxControlValue, minControlValue;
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
extern void showcharge2(short chg);
extern void updateshop(void);
extern void Display(short mode);
extern void ScrollProc(short code);
extern short checkforitem(short id, short mode, short who);

void moveicon(void);
pascal void scrollitems(ControlHandle dummycontrol, short theCode);

#include "moveicon.c"
#include "main_seg07.c"
