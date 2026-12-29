/*
 * Stubs and global storage for Realmz 2.0.4 CODE 7 Part B (0x14C6..0x3E54).
 *
 * Kept under THINK C 5.0.1's 32 KB global data limit (small c[2]/monster204[2]/field[2][90]).
 */

#include "realmz_globals.h"

/* 2.0.4 MonsterRecord is 210 bytes (0xD2), 40 bytes larger than 1.2.2's 170 bytes */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord204;

/* ---- Core belowA5 globals (subset referenced by CODE 7 Part B) ---- */
short font;
char charnum;
char currentlog;
char charselectnew;
char campavail;
char intemple;
char inshop;
char templeavail;
char canshop;
char shopequip;
long moneypool[3];
char indung;
char logloaded;
char deltax;
char deltay;
long lookx;
long looky;
long fieldx;
long fieldy;
char filename[256];
char demodata[40];
Rect buttonrect;
RGBColor greycolor;
RGBColor cyancolor;
RGBColor greencolor;
CCrsrHandle sword;
CCrsrHandle stop;
short tempid;
short temp;
short t;
short tt;
short itemType;
short itemHit;
Rect itemRect;
Handle itemHandle;
short gStop_w;
char size;
short tempselection;
char reply;
char lg;
short incombat_w;
Point point;
Rect icon;
WindowPtr mainwin;
EventRecord gTheEvent;
DialogPtr gCurrent;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
MonsterRecord204 monster204[2];
ItemRecord item;
Str255 tempstr;
short field[90][90];
char q[60];
char lightthresh;
short delayspeed;
char monpos[40][2];
char pos[10][2];

/* ---- CODE 7 Part B specific globals ---- */
char monsterup;
unsigned char f710_base, f70f_solid, f70d_solid2;
short shop_inflation;
short defaultfont;
short GlobalLeft, GlobalTop;
char in_scratch;
long scratch_flag;
short ischar;
char cl, cr;
short shop;
short skip;
char displaytag;
short skiptest;
char autojoin;
char autocash;
char shopdir;
char shopavail;
short middle;
short curControlValue, maxControlValue, minControlValue;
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

/* ---- Standard Mac toolbox / glue stubs ---- */
pascal void stub_NumToString(long theNum, Str255 theString) {}
pascal void stub_GetIndString(Str255 theString, short strListID, short index) {}
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
char *my_strncat(char *dst, char *src, short n) { return dst; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }

/* ---- Cross-segment function stubs ---- */
void sound(short id) {}
void flashmessage(char *msg, short x, short y, short a, short b) {}
short question(short id) { return 0; }
void savegame(short mode) {}
void myexit(void) {}
void in(void) {}
void portrait(short mode) {}
void iconpicture(short mode) {}
void updatemain(short a, short b) {}
void warn(short id) {}
void checkforenemy(short mode) {}
void bodyground(short who, short mode) {}
void bodyfield(short who) {}
void placemonster(short x, short y, short who) {}
void drawbody(short who, short a, short b) {}
void collide(short who, short mode) {}
void delay(short ticks) {}
void centerfield(short x, short y) {}
char getmovecost(short tile) { return 0; }
void shift(short x, short y, short target) {}
void swap(void) {}
void updatecontrols(void) {}
void centerpict(short mode) {}
void ploticon3(short id, Rect r) {}
void loaditem(short id) {}
void ploticon(short id, short mode) {}
void ploticon2(short id) {}
void showcharge2(short chg) {}
short twixt(short val, short left, short right) { return 0; }
void string(short number) {}
short getselection(short id) { return 0; }
short canuse(short a, short race, short caste) { return 0; }
void showiteminfo(short id, short ident, short chg, short equip) {}
void Showitems(short mode) {}
void movecalc(short who) {}
void updateshop(void) {}
short checkforitem(short id, short mode, short who) { return 0; }
void Display(short mode) {}
void ScrollProc(short code) {}
void eraseshopname(short side) {}
void eraseshopstats(short mode) {}
void updateshopwings(short a, short b) {}
short lookupicon(short id, short ident) { return 0; }

extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);
extern void scratch(short location);
extern void modify(short mode);
extern short cancast(short who);
extern void itemcost(short mode);
extern void moveicon(void);
extern short movemonster(void);
extern void moveparty();
extern short Name(short mode);

void main(void)
{
	scrollitems(0L, 0);
	scratch(0);
	modify(0);
	cancast(0);
	itemcost(0);
	moveicon();
	movemonster();
	moveparty(0);
	Name(0);
}
