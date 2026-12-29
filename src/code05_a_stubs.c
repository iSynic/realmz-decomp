/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 5 Unit A (0xA0050004..0xA00531A8, 18 functions).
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

/* Additional CODE 5 Unit A globals */
typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

DoorRecord infodoor;
BitMap **gbuff;
BitMap screenBits;
Rect infosmall;
char lastgame;
PicHandle on, non, gen;
char putup;
DialogPtr flashwindow;
char up;
char aimindex;
char track[8];
char nspells[7];
char range[62];
char usescroll;
char encountflag;
char gotword[256];

/* Toolbox / ANSI stubs */
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index)
{
	(void)theString; (void)strListID; (void)index;
}
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Cross-segment game function stubs */
void scratch(void);
void sound(short id);
void delay(short ticks);
void pict(short id, Rect r);
void string(short val);
void getfilename(char *name);
short checkrange(short who, short x, short y);
short cansee(short fx, short fy, short tx, short ty);
short Rand(short max);
short randrange(short lo, short hi);
void warn(short id);
void ploticon2(short id);
void ploticon3(short id, Rect r);
void updatepictbox(short who, short flag, short mode);
void updatecontrols(void);
void updatemain(short a, short b);
void centerpict(void);
void centerstage(short a);
void combatupdate2(short who);
void viewcharacter(short who, short mode);
void cleartarget(void);
void in_func(void);
void downbutton(short mode);
void upbutton(short mode);
void DialogStr(short item, Str255 str);
void DialogNum(short item, short val);
void textbox(short a, short b, short c, short d, short e);
void plotportrait(short id, Rect r, short caste, short mode);
short picklock(short who, short type);
void loadspell(short caste, short level, short num);
void loadspell2(short id);
void resolvespell(void);
short checkfortype(short who, short type, short mode);
short question(short id);
void castspell(void);
short spelllist(short mode);
short items_func(short mode);
void heal(short who, short amt, short mode);

void scratch(void) {}
void sound(short id) { (void)id; }
void delay(short ticks) { (void)ticks; }
void pict(short id, Rect r) { (void)id; (void)r; }
void string(short val) { (void)val; }
void getfilename(char *name) { (void)name; }
short checkrange(short who, short x, short y) { (void)who; (void)x; (void)y; return 0; }
short cansee(short fx, short fy, short tx, short ty) { (void)fx; (void)fy; (void)tx; (void)ty; return 1; }
short Rand(short max) { return max; }
short randrange(short lo, short hi) { (void)hi; return lo; }
void warn(short id) { (void)id; }
void ploticon2(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void updatepictbox(short who, short flag, short mode) { (void)who; (void)flag; (void)mode; }
void updatecontrols(void) {}
void updatemain(short a, short b) { (void)a; (void)b; }
void centerpict(void) {}
void centerstage(short a) { (void)a; }
void combatupdate2(short who) { (void)who; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void cleartarget(void) {}
void in_func(void) {}
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void textbox(short a, short b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; }
void plotportrait(short id, Rect r, short caste, short mode) { (void)id; (void)r; (void)caste; (void)mode; }
short picklock(short who, short type) { (void)who; (void)type; return 0; }
void loadspell(short caste, short level, short num) { (void)caste; (void)level; (void)num; }
void loadspell2(short id) { (void)id; }
void resolvespell(void) {}
short checkfortype(short who, short type, short mode) { (void)who; (void)type; (void)mode; return 0; }
short question(short id) { (void)id; return 0; }
void castspell(void) {}
short spelllist(short mode) { (void)mode; return 0; }
short items_func(short mode) { (void)mode; return 0; }
void heal(short who, short amt, short mode) { (void)who; (void)amt; (void)mode; }

/* Forward declarations for CODE 5 Unit A functions */
extern short thiefenc(void);
extern short encounter(short id, short mode);
extern short encounter2(void);
extern void fastplot();
extern short fileprep(short mode);
extern void flashrange();
extern void loaddoor(long id, short index);
extern void loaddoor2(short id);
extern void savedoor2(short id);
extern void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void getbattleorder(short suprise);
extern short getchoice(short number, short in_items, short candead);
extern void getnumspells(short caste, short level);
extern short getrange();
extern short getscroll(void);
extern short getselection(short tid);
extern void getword(void);
extern void Gender(void);

void main(void)
{
	Rect r;
	SetRect(&r, 0, 0, 32, 32);
	thiefenc();
	encounter(0, 1);
	encounter2();
	fastplot(1, r, 0, 0);
	fileprep(0);
	flashrange(0, 0);
	loaddoor(0L, 0);
	loaddoor2(0);
	savedoor2(0);
	flashmessage("\p", 0, 0, 0, 0);
	getbattleorder(0);
	getchoice(1, 0, 0);
	getnumspells(6, 1);
	getrange(0, 0, 0);
	getscroll();
	getselection(200);
	getword();
	Gender();
}
