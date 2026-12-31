/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 5 Unit A (0xA0050004..0xA0052294, 13 functions).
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

/* Additional CODE 5 Unit A 2.0.4 globals */
typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

typedef struct {
	char pad[210];
} MonsterRecord204;

MonsterRecord204 monster204[2];
DoorRecord infodoor;
BitMap **gbuff;
BitMap screenBits;
GrafPtr thePort;
Rect infosmall;
char lastgame;
char needdungeonupdate;
char reducesound;
short defaultfont;
short GlobalLeft, GlobalTop;
char pref[40];
char numchannel;
long freemem;
short gStop204;
short inspell204;
short incombat204;
short nummon204;
PicHandle on, non;
PixPatHandle greyPat;
PixMapHandle gthePixels2;
char putup;
DialogPtr flashwindow;
char up;
char aimindex;
char track[8];
char nspells[7];
char range[112];
char q33[110];
char usescroll;
char encountflag;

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
void scratch(short code);
void sound(short id);
void quiet(short chan);
void delay(short ticks);
void pict(short id, Rect r);
void string(short val);
void getfilename(char *name);
short checkrange(short who, short x, short y);
short cansee(short fx, short fy, short tx, short ty);
short Rand(short max);
void warn(short id);
void ploticon2(short id);
void ploticon3(short id, Rect r);
void updatepictbox(short who, short flag);
void updatecontrols(void);
void updatemain(short a, short b);
void centerstage(short a);
void combatupdate2(short who);
void viewcharacter(short who);
void cleartarget(void);
void in_func(void);
void DialogStr(short item, Str255 str);
void plotportrait(short id, Rect r, short caste);
void loadspell(short caste, short level, short num);
short checkfortype(short who, short type, short mode);
short question(short id);
void setfiletype(char *name, char *type);
void saveprefs(void);

void scratch(short code) { (void)code; }
void sound(short id) { (void)id; }
void quiet(short chan) { (void)chan; }
void delay(short ticks) { (void)ticks; }
void pict(short id, Rect r) { (void)id; (void)r; }
void string(short val) { (void)val; }
void getfilename(char *name) { (void)name; }
short checkrange(short who, short x, short y) { (void)who; (void)x; (void)y; return 0; }
short cansee(short fx, short fy, short tx, short ty) { (void)fx; (void)fy; (void)tx; (void)ty; return 1; }
short Rand(short max) { return max; }
void warn(short id) { (void)id; }
void ploticon2(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void updatepictbox(short who, short flag) { (void)who; (void)flag; }
void updatecontrols(void) {}
void updatemain(short a, short b) { (void)a; (void)b; }
void centerstage(short a) { (void)a; }
void combatupdate2(short who) { (void)who; }
void viewcharacter(short who) { (void)who; }
void cleartarget(void) {}
void in_func(void) {}
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void loadspell(short caste, short level, short num) { (void)caste; (void)level; (void)num; }
short checkfortype(short who, short type, short mode) { (void)who; (void)type; (void)mode; return 0; }
short question(short id) { (void)id; return 0; }
void setfiletype(char *name, char *type) { (void)name; (void)type; }
void saveprefs(void) {}

/* Forward declarations for CODE 5 Unit A functions */
extern void fastplot();
extern short fileprep(short mode);
extern void flashrange();
extern void loaddoor(long id, short index);
extern void loaddoor2(short id);
extern void savedoor2(short id);
extern short flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void getbattleorder(short suprise);
extern short getchoice(short number, short in_items, short candead);
extern void getnumspells(short caste, short level);
extern short getrange();
extern short getscroll(void);
extern short getselection(short tid);

void main(void)
{
	Rect r;
	SetRect(&r, 0, 0, 32, 32);
	fastplot(1, r, 0, 0, 0);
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
}
