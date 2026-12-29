/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 5 Unit C (0xA00550F4..0xA00578A2, 2 functions: items, iteminfo).
 */

#include "realmz_globals.h"

short font;
char lastpix;
char killparty;
char charnum;
char currentlog;
char charselectnew;
char inscroll;
char incamp;
char initems;
char inswap;
char inbooty;
char shopavail;
char campavail;
char intemple;
char inshop;
char templeavail;
char canshop;
char shopequip;
short fat;
short partycondition[20];
long moneypool[3];
char select[10];
char haveitem[32];
char indung;
char editon;
char logloaded;
short currentscenario;
float percent;
char deltax;
char scenarioname[50];
long x;
char tyme[18];
char treasure_buf[0x76];
char enc_buf[0x6A];
char str_buf[9][256];
char enc2_buf[0xA0];
char note_buf[0x104];
MenuHandle gGame;
long dunglevel;
long lookx;
long looky;
long landlevel;
long partyx;
long partyy;
long fieldx;
long fieldy;
SpellField spellfield[20];
char filename[256];
long templong;
char needupdate;
CTabHandle gClut;
CTabHandle gOrigClut;
Handle gTempHandle;
char demodata[40];
DialogPtr scroll;
DialogPtr spellwindow;
DialogPtr templewindow;
MapRecord themap;
Rect buttonrect;
char mapstats[0x2C];
WindowPtr itemswindow;
RandLevelRecord randlevel;
BitMap **gbuff2;
RGBColor greycolor;
RGBColor cyancolor;
PicHandle grey;
CCrsrHandle sword;
CCrsrHandle mouse;
PixMapHandle gthePixels;
double currange;
short tempid;
short temp;
short t;
short tt;
short itemType;
short itemHit;
Rect itemRect;
Handle itemHandle;
char powerlevel;
char scribing;
char gStop;
char gQuit;
char castcaste;
char castlevel;
char castnum;
char size;
char spellrange;
char numoftar;
char targetnum;
char charselectold;
char charup;
PicHandle picLightGreen;
PicHandle picLightYellow;
PicHandle picLightRed;
PicHandle marker;
Rect spellrect;
char killmon;
char spellinfo[30];
char monpos[40][2];
char pos[10][2];
MonsterRecord monster[2];
short delayspeed;
char q[60];
char lightthresh;
unsigned char incr;
char spellx;
char spelly;
char itemselectnew;
Rect box3;
Rect box;
char curdir;
char lastdir;
Rect textrect;
CIconHandle iconhand;
DialogPtr gCurrent;
DialogPtr gGeneration;
DialogPtr background;
DialogPtr charstat;
DialogPtr gswap;
ControlHandle shopbut;
ControlHandle overviewbut;
ControlHandle viewspellsbut;
ControlHandle rest;
MenuHandle gSpellMenu;
short tempselection;
char reply;
Boolean inspell;
char lg;
char incombat;
char undead;
Point point;
Rect icon;
Rect selectrect;
WindowPtr gshop;
WindowPtr mainwin;
WindowPtr look;
WindowPtr bootywindow;
EventRecord gTheEvent;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
ItemRecord item;
unsigned char nummon;
Str255 tempstr;
short field[90][90];
char door[4000];
char logdata[3002];

/* Additional CODE 5 Unit C globals */
long menuChoice;
short thePart;
char usescroll, memoryspell;
short itemused;
char track[8];
char encountflag;
Handle copywright;
ControlHandle theControl;
DialogPtr dummy;
char hide;
RGBColor greencolor;
char up;
char cl, cr;
char numitems_g;
char cleanage;

pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index)
{
	(void)theString; (void)strListID; (void)index;
}
pascal short stub_DIBadMount(Point where, long evtMessage);
pascal short stub_DIBadMount(Point where, long evtMessage)
{
	(void)where; (void)evtMessage; return 0;
}
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void sound(short id);
void delay(short ticks);
void pict(short id, Rect r);
void ploticon2(short id);
void ploticon3(short id, Rect r);
void updatecharinfo(void);
void updateitems(short a, short b);
void updatecanlist(void);
void updatemain(short a, short b);
void viewcharacter(short who, short mode);
void downbutton(short mode);
void upbutton(short mode);
void DialogStr(short item, Str255 str);
void DialogNum(short item, short val);
void DialogNumLong(short item, long val);
void textbox(short a, short b, short c, short d, Rect r);
void plotportrait(short id, Rect r, short caste, short mode);
void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
void loaditem(short id);
void loadspell2(short id);
void cleartarget(void);
void resolvespell(void);
void shortupdate(short mode);
short getchoice(short num, short in_items, short candead);
short getscroll(void);
short canuse(short a, short race, short caste);
short cancast(short who, short mode);
short checkforenemy(short mode);
short takegold(short amt, short mode);
short Rand(short max);
void warn(short id);
short getselection(short tid);
void compactitems(short who);
void calcw(short who);
short showcondition(short a, short b, short c, short d, short e);
void dropitem(short who, short id, short slot, short mode);
short wear(short who, short slot, short mode);
short removeitem(short who, short slot, short a, short b);
void threed(long lvl, short fx, short fy, short mode);
void out_func(void);

void sound(short id) { (void)id; }
void delay(short ticks) { (void)ticks; }
void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon2(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void updatecharinfo(void) {}
void updateitems(short a, short b) { (void)a; (void)b; }
void updatecanlist(void) {}
void updatemain(short a, short b) { (void)a; (void)b; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogNumLong(short item, long val) { (void)item; (void)val; }
void textbox(short a, short b, short c, short d, Rect r) { (void)a; (void)b; (void)c; (void)d; (void)r; }
void plotportrait(short id, Rect r, short caste, short mode) { (void)id; (void)r; (void)caste; (void)mode; }
void flashmessage(Str255 strc, short x, short y, short duration, short toplay) { (void)strc; (void)x; (void)y; (void)duration; (void)toplay; }
void loaditem(short id) { (void)id; }
void loadspell2(short id) { (void)id; }
void cleartarget(void) {}
void resolvespell(void) {}
void shortupdate(short mode) { (void)mode; }
short getchoice(short num, short in_items, short candead) { (void)num; (void)in_items; (void)candead; return 0; }
short getscroll(void) { return 0; }
short canuse(short a, short race, short caste) { (void)a; (void)race; (void)caste; return 1; }
short cancast(short who, short mode) { (void)who; (void)mode; return 1; }
short checkforenemy(short mode) { (void)mode; return 0; }
short takegold(short amt, short mode) { (void)amt; (void)mode; return 1; }
short Rand(short max) { return max; }
void warn(short id) { (void)id; }
short getselection(short tid) { return (tid / 200) * 200; }
void compactitems(short who) { (void)who; }
void calcw(short who) { (void)who; }
short showcondition(short a, short b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; return 0; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
short wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; return 0; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 0; }
void threed(long lvl, short fx, short fy, short mode) { (void)lvl; (void)fx; (void)fy; (void)mode; }
void out_func(void) {}

extern short items(void);
extern void iteminfo(short id, short ident, short charge);

void main(void)
{
	items();
	iteminfo(1, 1, 0);
}
