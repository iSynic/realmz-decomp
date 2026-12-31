/*
 * Stubs and global storage for Realmz 3.3 CODE 7 Part A (funcs 0..5).
 */

#include "realmz_globals.h"

/* ---- Core belowA5 globals ---- */
char currentlog;
char charselectnew;
char campavail;
char intemple;
char inshop;
char templeavail;
char shopequip;
long moneypool[3];
char indung;
char logloaded;
char deltax;
char deltay;
long lookx;
long looky;
char filename[256];
RGBColor greycolor;
RGBColor cyancolor;
RGBColor greencolor;
CCrsrHandle sword;
CCrsrHandle stop;
short tempid;
short temp;
short t;
short tempselection;
short incombat_w;
Point point;
Rect icon;
Rect box;
WindowPtr mainwin;
EventRecord gTheEvent;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
ItemRecord item;
Str255 tempstr;

/* ---- CODE 7 Part A specific globals ---- */
short shop_inflation;
short GlobalLeft, GlobalTop;
char savemoneyflag;
long bankmoney[3];
char lastdeltax, lastdeltay;
short ischar;
char cl, cr;
short shop;
short skip;
char displaytag;
short skiptest;
char autojoin;
char autocash;
char shopdir;
short curControlValue;
short gshopitem;
short shopindex;
short shop_step;
short leftscroll;
short shopselection;
short identified;
short theshop_id[1000];
char theshop_num[1000];
ControlHandle gCurCtrl;
ControlHandle charitemsvert, shopitemsvert;
WindowPtr gshop;
BitMap **gbuff2;
BitMap screenBits;
PixPatHandle shopbgpat;

/* ---- Mac toolbox / glue stubs ---- */
pascal void stub_GetIndString(Str255 theString, short strListID, short index) {}
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }

/* ---- Cross-segment function stubs ---- */
void scratch(short location) {}
void in(void) {}
void portrait(short mode) {}
void iconpicture(short mode) {}
void updatemain(short a, short b) {}
void warn(short id) {}
void moveparty_hook(void) {}
short question(short id) { return 0; }
void swap(void) {}
void updatecontrols(void) {}
void centerpict(short mode) {}
void loaditem(short id) {}
void string(short number) {}
short getselection(short id) { return 0; }
void sound(short id) {}
void ploticon3(short id, Rect r) {}
void showiteminfo(short id, short ident, short charge, short mode) {}
void Showitems(short mode) {}
short twixt(short val, short left, short right) { return 0; }
void movecalc(short who) {}
void ploticon(short id, short mode) {}
void ploticon2(short id) {}
void showcharge2(short chg, short ident) {}
void updateshop(void) {}
void Display(short mode) {}
void ScrollProc(short code) {}
void eraseshopname(short side) {}
void eraseshopstats(short mode) {}
short lookupicon(short id, short ident) { return 0; }

extern void modify(short mode);
extern short cancast(short who);
extern void itemcost(short mode);
extern void moveparty();
extern void scrolltext(short textid, short patid, short align);
extern short moveicon(void);

void main(void)
{
	modify(0);
	cancast(0);
	itemcost(0);
	moveparty(0);
	scrolltext(0, 0, 0);
	moveicon();
}
