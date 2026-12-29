/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 5 Unit B (0xA00531A8..0xA00578A2, 7 functions).
 */

#include "realmz_globals.h"

/* Standard globals from realmz_globals.h */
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

/* Additional CODE 5 Unit B globals */
long menuChoice;
short theMenu, theItem, thePart;
MenuHandle gApple, gFile, gParty, gBeast, gSpeed, gSound, gScenario;
short oldspeed, volume, resetvolume;
char up, aimindex, monsterturn, monsterup;
char blankround, coward, canundo, cleanup, cycle, physical;
char infocombat, usescroll, memoryspell, nospell, didattack, poss;
short key_g, itemused, combatround, numenemy, maxmon;
short undox, undoy;
short damage;
char poisoned, regenerate;
char collidecheck[60];
char track[8];
char encountflag;
Handle copywright;
ControlHandle theControl;
DialogPtr dummy;
char hide;
DialogPtr info2;
char innotes;
short floorx, floory;
char lastspell[6][2];
char monsterset;

/* Toolbox / ANSI stubs */
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index)
{
	(void)theString; (void)strListID; (void)index;
}
pascal void stub_SetSoundVol(short level);
pascal void stub_SetSoundVol(short level) { (void)level; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Cross-segment game function stubs */
void sound(short id);
void delay(short ticks);
void loadland(long lvl, short mode);
void loaddark(short lvl);
void updatetorch(void);
void timeclick(short a, short b);
short selectscenario(char *name, short mode);
void setupnewgame(void);
short doreg(void);
void scratch(void);
void pict(short id, Rect r);
void ploticon2(short id);
void ploticon3(short id, Rect r);
void updatecharshort(short who, short mode);
void updatechar(short who, short mode);
void updatecharinfo(void);
void updateitems(short a, short b);
void updatepictbox(short who, short flag, short mode);
void updatecontrols(void);
void updatemain(short a, short b);
void updatelight(short who, short mode);
void centerpict(void);
void centerstage(short a);
void centerfield(short fx, short fy);
void combatupdate2(short who);
void viewcharacter(short who, short mode);
void cleartarget(void);
void in_func(void);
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
void loaddoor2(short id);
void saveland(long lvl);
void savegame(void);
short loadsavedgame(void);
void savecharacter(short who);
void order(void);
void modify(short mode);
void CharacterGen(void);
void partyselect(short mode);
void beast(short id, short mode);
void aboutrealmz(void);
void showmap(short id);
void mainscreeninit(short a, short b);
void partyloss(void);
void killbody(short who);
void spelleffect(short who);
void booty(short mode);
void emptyque(void);
void reduce(void);
void collide(short who, short mode);
void showresults(short who, short code, short extra);
void movecalc(short who);
void bodyground(short who, short mode);
void bodyfield(short who);
void newland(long a, long b, short c, short d, short e);
short Rand(short max);
short question(short id);
void warn(short id);
short getselection(short tid);
void compactitems(short who);
void calcw(short who);
short showcondition(short a, short b, short c, short d, short e);
void dropitem(short who, short id, short slot, short mode);
short wear(short who, short slot, short mode);
short removeitem(short who, short slot, short a, short b);
void castspell(void);
void tradeitem(void);
void payidentify(void);
void castidentify(void);

void sound(short id) { (void)id; }
void delay(short ticks) { (void)ticks; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void loaddark(short lvl) { (void)lvl; }
void updatetorch(void) {}
void timeclick(short a, short b) { (void)a; (void)b; }
short selectscenario(char *name, short mode) { (void)name; (void)mode; return 0; }
void setupnewgame(void) {}
short doreg(void) { return 1; }
void scratch(void) {}
void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon2(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void updatechar(short who, short mode) { (void)who; (void)mode; }
void updatecharinfo(void) {}
void updateitems(short a, short b) { (void)a; (void)b; }
void updatepictbox(short who, short flag, short mode) { (void)who; (void)flag; (void)mode; }
void updatecontrols(void) {}
void updatemain(short a, short b) { (void)a; (void)b; }
void updatelight(short who, short mode) { (void)who; (void)mode; }
void centerpict(void) {}
void centerstage(short a) { (void)a; }
void centerfield(short fx, short fy) { (void)fx; (void)fy; }
void combatupdate2(short who) { (void)who; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void cleartarget(void) {}
void in_func(void) {}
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
void loaddoor2(short id) { (void)id; }
void saveland(long lvl) { (void)lvl; }
void savegame(void) {}
short loadsavedgame(void) { return 0; }
void savecharacter(short who) { (void)who; }
void order(void) {}
void modify(short mode) { (void)mode; }
void CharacterGen(void) {}
void partyselect(short mode) { (void)mode; }
void beast(short id, short mode) { (void)id; (void)mode; }
void aboutrealmz(void) {}
void showmap(short id) { (void)id; }
void mainscreeninit(short a, short b) { (void)a; (void)b; }
void partyloss(void) {}
void killbody(short who) { (void)who; }
void spelleffect(short who) { (void)who; }
void booty(short mode) { (void)mode; }
void emptyque(void) {}
void reduce(void) {}
void collide(short who, short mode) { (void)who; (void)mode; }
void showresults(short who, short code, short extra) { (void)who; (void)code; (void)extra; }
void movecalc(short who) { (void)who; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void bodyfield(short who) { (void)who; }
void newland(long a, long b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; }
short Rand(short max) { return max; }
short question(short id) { (void)id; return 0; }
void warn(short id) { (void)id; }
short getselection(short tid) { return (tid / 200) * 200; }
void compactitems(short who) { (void)who; }
void calcw(short who) { (void)who; }
short showcondition(short a, short b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; return 0; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
short wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; return 0; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 0; }
void castspell(void) {}
void tradeitem(void) {}
void payidentify(void) {}
void castidentify(void) {}

/* Forward declarations for CODE 5 Unit B functions */
extern void HandleMenuChoice(void);
extern void heal();
extern void iconselect(void);
extern short inwindow();
extern void getup(short skip);

void main(void)
{
	HandleMenuChoice();
	heal(0, 10, 0);
	iconselect();
	inwindow(0);
	getup(0);
}
