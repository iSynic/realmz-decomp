/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 2.0.4 CODE 4 Part B (13 functions).
 */

#include "realmz_globals.h"

/* 2.0.4 210-byte MonsterRecord */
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
	char pad6[6];
	char monname[40];
} MonsterRecord204;

/* Compact global definitions (under THINK C 5.0.1 32 KB data limit) */
short font;
char charnum;
char indung;
char shopequip;
short tempid;
short temp;
short t;
short tt;
short itemType;
short itemHit;
Rect itemRect;
Handle itemHandle;
Rect buttonrect;
Rect box;
Rect icon;
Rect infosmall;
Rect textrect;
char size;
char charup;
char charselectnew;
char reply;
short reply204;
Boolean inspell;
short inspell204;
char lg;
short lg204;
char incombat;
short incombat204;
char undead;
short undead204;
Point point;
short delayspeed;
char q[60];
char lightthresh;
unsigned char incr;
char incr204;
char monpos[40][2];
char pos[10][2];
CIconHandle iconhand;
CCrsrHandle sword;
WindowPtr mainwin;
WindowPtr look;
WindowPtr gshop;
DialogPtr gCurrent;
DialogPtr templewindow;
RGBColor greycolor;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
CharRecord c204[2];
MonsterRecord204 monster204[2];
ItemRecord item;
unsigned char nummon;
short nummon204;
Str255 tempstr;
char filename[256];
long lookx, looky, partyx, partyy, fieldx, fieldy;
long dunglevel, landlevel, x, y;
short field[90][90];
short shopitems[10];
char treasure_buf[0x76];
char enc_buf[0x6A];
char str_buf[9][256];
char enc2_buf[0xA0];
char spellinfo[30];
char powerlevel;
char scribing;
short scribing204;
char castcaste;
char castlevel;
char castnum;

/* CODE 4 specific globals */
short infocombat;
long oldtime;
short oldspeed;
short mapshiftx, mapshifty;
unsigned char land_solid_max;
short battlenum;
short messageafter;
char numenemy;
short numfoes;
short howhard;
char track[10];
MenuHandle gFile;
short lastshown;
Rect buttons;
Rect info;
ControlHandle melee;
ControlHandle combatitem;
ControlHandle gCurCtrl;
ControlHandle charitemsvert;
ControlHandle shopitemsvert;
short curControlValue;
char displaytag;
short gshopitem;
char cl, cr;
short shop;
short shopselection;
short skiptest, skip;
Rect bodyrect;
BitMap **gthePixels_bm;
BitMap **gbuff1;
long freemem;
short tyme_yday;
char gotword[256];
short defaultfont;
short GlobalLeft, GlobalTop;
char needdungeonupdate;
char encountflag;
short itemused;
short actiontaken[8];

/* Cross-segment stubs */
void bodyground(short who, short mode) { (void)who; (void)mode; }
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
short Rand(short max) { (void)max; return 1; }
void getfilename(char *name) { (void)name; }
void scratch(short code) { (void)code; }
void placemonster(short x, short y, short num) { (void)x; (void)y; (void)num; }
void bodyfield(short who) { (void)who; }
void loaditem(short id) { (void)id; }
void movecalc(short who) { (void)who; }
void getbattleorder(short suprise) { (void)suprise; }
void updatelight(short who, short mode) { (void)who; (void)mode; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void centercombat(short x, short y) { (void)x; (void)y; }
void getup(short mode) { (void)mode; }
void string(short val) { (void)val; }
void pict(short id, Rect r) { (void)id; (void)r; }
void number(void) {}
void flashrange(short a, short b) { (void)a; (void)b; }
short cansee(short x1, short y1, short x2, short y2) { (void)x1; (void)y1; (void)x2; (void)y2; return 1; }
void upbutton(short mode) { (void)mode; }
void downbutton(short mode) { (void)mode; }
short getselection(short id) { return id; }
void sound(short id) { (void)id; }
void removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void updateshop(void) {}
void ploticon(short id, short mode) { (void)id; (void)mode; }
void showcharge2(short ch) { (void)ch; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void updatemain(short a, short b) { (void)a; (void)b; }
void centerpict(void) {}
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void in_func(void) {}
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void textbox(short a, short b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
short picklock(short who, short type) { (void)who; (void)type; return 0; }
void loadspell2(short id) { (void)id; }
void resolvespell(void) {}
short checkfortype(short who, short type, short mode) { (void)who; (void)type; (void)mode; return 0; }
void heal(short who, short amt, short mode) { (void)who; (void)amt; (void)mode; }
short getscroll(void) { return 0; }
void getword(void) {}
short castspell(void) { return 0; }
void updatecontrols(void) {}
void updatecharshort(short who) { (void)who; }
void cleartarget(void) {}
void tickcheck(void) {}
short items_func(void) { return 0; }
short actionpicker(short mode) { (void)mode; return 0; }
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
void saveland(long lvl) { (void)lvl; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Part B functions in CODE 2 */
extern void combatinfo(short tempold);
extern short checkdelay();
extern short combatsetup(short mode, short suprise, short combatmode);
extern void combatupdate(short body);
extern void combatupdate2();
extern void compactitems();
extern void delay(short timedelay);
extern void Display(short mode);
extern void drawbody();
extern void dropitem();
extern short thiefenc(void);
extern short encounter(short id, short mode);
extern short encounter2(short mode);

void main(void)
{
	combatinfo(0);
	checkdelay(1);
	combatsetup(0, 0, 0);
	combatupdate(0);
	combatupdate2(0);
	compactitems(0);
	delay(1);
	Display(0);
	drawbody(0, 0, 0);
	dropitem(0, 1, 0, 0);
	thiefenc();
	encounter(0, 1);
	encounter2(0);
}
