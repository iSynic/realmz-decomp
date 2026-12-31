/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 10 Part B (0xA00A4296..0xA00A6B6B, 14 functions).
 */

#include "realmz_globals.h"

WindowPtr mainwin, look;
DialogPtr gCurrent, templewindow;
GrafPtr thePort;
PixMapHandle gthePixels;
BitMap **gbuff2;
short field[90][90];
char editon, indung, charnum, charselectnew;
char incamp, intemple, inshop, logloaded, currentlog, templeavail;
char inbooty, lastpix;
Boolean inspell;
short font, fat;
short t, tt, itemType, itemHit;
short partycondition[20];
long moneypool[3];
long landlevel, dunglevel, lookx, looky, partyx, partyy;
char tyme[18];
char filename[256];
char deltax, deltay;
RandLevelRecord randlevel;
RGBColor greycolor, darkgrey, lightgrey;
Rect buttonrect, itemRect, textrect, backrect, box, spell, icon;
Rect tiny[20];
Str255 tempstr;
CharRecord characterl;
CharRecord c[2];
ItemRecord item;
CIconHandle iconhand;
CCrsrHandle sword, mouse;
EventRecord gTheEvent;
Handle itemHandle;
ControlHandle torch, gCurCtrl;
char head, spelllook1, flamestage;
unsigned long oldflametick;
char pos[10][2];
char monpos[40][2];
short templecost;
short stringindex;
long floorx, floory;
short dotime[6];
char reply;
short battlenum;
char curdir, lastdir;
short key;
Point point;
char suspended;
short thePart;
long menuChoice;
char commandkey;
char stepdx, stepdy;

/* 2.0.4 additions */
short textfont204;
char use3d;
short dung3d_mode;
BitMap **gbuff3d;
short soundon;
char reducesound;
short GlobalLeft, GlobalTop;
char quest[100];
char revertgame;
short dotime204[20];
char needdungeonupdate;
short viewtype;
char multiview;
ControlHandle tradebut, shopbut, itemsbut, swapbut, viewspellsbut, overviewbut, campbut, castspellsbut, barbut, rest;
char shopavail;
CCrsrHandle nokeys;
char reRender;
WindowPtr gWindow;
DialogPtr dummy;
/* Added in 3.3: PixPat handles for button bevels */
PixPatHandle darkgrey_ppat;
PixPatHandle lightgrey_ppat;
PixPatHandle grey_ppat;
char spellinfo[30];
/* Added in 3.3: pending money, cursor flag, NPC list, random encounter toggle */
char swap_pending_flag;
long swap_pending[3];
char alt_cursor_flag;
char rand_enabled;
short numnpcs;
typedef struct {
	unsigned char hd;      /* +0x00 */
	char pad01[0x63];      /* +0x01..+0x63 */
	short sp;              /* +0x64 */
	short pad66;           /* +0x66 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	char pad6c[0x3C];      /* +0x6C..+0xA7 */
	short maxsp_33;        /* +0xA8 */
	char pad_aa[0x28];     /* +0xAA..+0xD1 (total 0xD2 = 210) */
} NpcRecord33;
NpcRecord33 npc33[2];
CCrsrHandle altcursor;
CCrsrHandle dir_cursor;

pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void in(void) {}
void sound(short id) { (void)id; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogNumLong(short item, long val) { (void)item; (void)val; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void ploticon2(short id) { (void)id; }
short Rand(short max) { return max; }
short randrange(short lo, short hi) { (void)lo; return hi; }
void heal(short who, short amt, short mode) { (void)who; (void)amt; (void)mode; }
void warn(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
short question(short id) { return id; }
void pool(void) {}
void share(void) {}
short showcondition(short a, short b, short c, short d) { (void)a; (void)b; (void)c; return d; }
void getfilename(char *name) { (void)name; }
void scratch(short code) { (void)code; }
void delay(short ticks) { (void)ticks; }
void reduce(void) {}
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
short checkforitem(short id, short a, short b) { (void)id; (void)a; (void)b; return 0; }
void string(short val) { (void)val; }
void saveland(long lvl) { (void)lvl; }
void moveparty(short mode) { (void)mode; }
void updatecontrols(void) {}
short newland(long x, long y, short a, short b, short c) { (void)x; (void)y; (void)a; (void)b; (void)c; return 0; }
short question2(short a, short b) { (void)a; (void)b; return 0; }
void combat(short surprise, short indoor) { (void)surprise; (void)indoor; }
void booty(short mode) { (void)mode; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
short checkforsecret(short mode) { return mode; }
void HandleMenuChoice(short mode) { (void)mode; }
void buttonchoice(void) {}
void check_067_seg03(void) {}
void xy(short mode) { (void)mode; }
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
void loaditem(short id) { (void)id; }
short wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; return 0; }
short checkforenemy(short mode) { return mode; }
short direction(dx, dy) float dx, dy; { (void)dx; (void)dy; return 0; }
void ShowStats(void) {}
void spelllist(short who, short special) { (void)who; (void)special; }
void swap(void) {}
void seg17_219(void) {}
void seg17_220(short a) { (void)a; }
void seg17_221(void) {}
void seg17_222(void) {}
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void flashmessage(StringPtr s, short a, short b, short c, short d) { (void)s; (void)a; (void)b; (void)c; (void)d; }
short checkfortype(short who, short t, short m) { (void)who; (void)t; return m; }
void compactheap(void) {}
short buttonchoice204(short r) { return r; }
void loadspell(short id) { (void)id; }
void stopmusic(short a, short b) { (void)a; (void)b; }

extern short temple(void);
extern void textbox(short cls, short index, short click, short different, Rect newrect);
extern short timeclick();
extern void updatewalls(long x, long y);
extern short plotwall(short id);
extern short threed();
extern void tickcheck(void);
extern void updatetorch(void);
extern void downbutton();
extern short upbutton();
extern void finddxdy();
extern short toweap();
extern short tomissle();
extern void missileset();

void main(void)
{
	Rect r;
	temple();
	textbox(1, 1, 0, 0, r);
	timeclick(1, 1);
	updatewalls(0L, 0L);
	plotwall(0);
	threed(0L, 0, 0, 1);
	tickcheck();
	updatetorch();
	downbutton(0);
	upbutton(0);
	finddxdy(0, 10);
	toweap(0);
	tomissle(0);
	missileset(0.0, 0.0);
}
