/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 5 Unit B (0xA0052294..0xA0055448, 7 functions).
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
MenuHandle gGame;
long dunglevel;
long lookx;
long looky;
long landlevel;
long partyx;
long partyy;
long fieldx;
long fieldy;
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
CharRecord c[2];
unsigned char nummon;
Str255 tempstr;
short field[90][90];

/* Additional CODE 5 Unit B 2.0.4 globals */
typedef struct {
	char pad[210];
} MonsterRecord204;

typedef struct {
	char pad[20];
} QueRecord;

typedef struct {
	Str255 string;
	long id;
	Boolean isdung;
	unsigned char wasdark;
	short x;
	short y;
	short level;
} NoteRecord204;

typedef struct {
	short sec, min, hour, mday, mon, year, wday, yday, isdst;
} Tyme204;

MonsterRecord204 monster204[2];
QueRecord que[20];
NoteRecord204 note204;
Tyme204 tyme204;
long menuChoice;
short theMenu, theItem;
MenuHandle gApple, gFile, gParty, gBeast, gSpeed, gSound, gScenario, gMusic;
short oldspeed, volume, resetvolume, musicvol;
short lastshown;
short midi_vol[32];
char music_off, music_on;
short track_disable[10];
short journal_idx;
char journal_seen[3000];
char flag_5197;
MonsterRecord204 custom_mon[2];
char up, aimindex, monsterup;
short monsterturn204;
char blankround, combatround, numenemy;
char usescroll, infocombat;
short canundo204, memoryspell204, itemused204;
short inspell204, incombat204, gStop204, key_g, poss204, didattack204, nospell204, reply204;
short damage;
short poisoned204, regenerate204;
char undox204, undoy204;
char numchannel;
char showbleedmessage, shownextroundmessage;
char reducesound, needdungeonupdate, revertgame, viewtype;
char journalindex2;
short defaultfont;
short GlobalLeft, GlobalTop;
char pref[40];
long freemem;
char gotword[256];
PicHandle on, non, gen, pic203;
PixPatHandle greyPat;
GrafPtr thePort;
char partyicon;
DialogPtr info2;
WindowPtr screen;
char innotes;
long floorx204, floory204;
char lastspell[6][2];

/* Toolbox / ANSI stubs */
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index)
{
	(void)theString; (void)strListID; (void)index;
}
void stub_SetSoundVol(short level);
void stub_SetSoundVol(short level) { (void)level; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Cross-segment game function stubs */
void sound(short id);
void quiet(short chan);
void delay(short ticks);
void pict(short id, Rect r);
void ploticon3(short id, Rect r);
void plotportrait(short id, Rect r, short caste);
void DialogStr(short item, Str255 str);
void DialogNum(short item, short val);
void downbutton(short mode);
void upbutton(short mode);
void loadland(long lvl, short mode);
void loaddark(short lvl);
void updatetorch(void);
void timeclick(short a, short b);
short selectscenario(char *name, short mode);
void setupnewgame(void);
short doreg(void);
void scratch(short code);
void updatecharshort(short who, short mode);
void updatepictbox(short who, short flag);
void updatecontrols(void);
void updatemain(short a, short b);
void UpdateWindow(short flag);
void updatelight(short who, short mode);
void centerpict(void);
void centerstage(short a);
void centerfield(short fx, short fy);
void combatupdate2(short who);
void drawline(void);
void cleartarget(void);
void in_func(void);
void out_func(void);
void preference(void);
void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
void saveland(long lvl);
void savegame(short mode);
short loadsavedgame(void);
void savecharacter(short who, short mode);
void quitrealmz(void);
void order(void);
void modify(short mode);
void CharacterGen(void);
void partyselect(short mode);
void beast(short id, short mode, short pict_id);
void aboutrealmz(void);
void register_dlg(void);
void show_help(short id, short a, short b);
void saveprefs(void);
short inrange(short val, short lo, short hi);
void set_sound_vol(short vol);
void stop_music(short a, short b);
void music_init(void);
void music_start(void);
void music_play(void);
void makepath(char *name);
short GetDialogNum(short item);
void showmap(short id);
void mainscreeninit(short a);
void partyloss(short mode);
void killbody(short who, short mode);
void spelleffect(short who);
void booty(short mode);
void reduce(void);
void collide(short who, short mode);
void showresults(short who, short code);
void movecalc(short who);
void bodyground(short who, short mode);
void bodyfield(short who);
short Rand(short max);
short question(short id);
void warn(short id);

void sound(short id) { (void)id; }
void quiet(short chan) { (void)chan; }
void delay(short ticks) { (void)ticks; }
void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void loaddark(short lvl) { (void)lvl; }
void updatetorch(void) {}
void timeclick(short a, short b) { (void)a; (void)b; }
short selectscenario(char *name, short mode) { (void)name; (void)mode; return 0; }
void setupnewgame(void) {}
short doreg(void) { return 1; }
void scratch(short code) { (void)code; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void updatepictbox(short who, short flag) { (void)who; (void)flag; }
void updatecontrols(void) {}
void updatemain(short a, short b) { (void)a; (void)b; }
void UpdateWindow(short flag) { (void)flag; }
void updatelight(short who, short mode) { (void)who; (void)mode; }
void centerpict(void) {}
void centerstage(short a) { (void)a; }
void centerfield(short fx, short fy) { (void)fx; (void)fy; }
void combatupdate2(short who) { (void)who; }
void drawline(void) {}
void cleartarget(void) {}
void in_func(void) {}
void out_func(void) {}
void preference(void) {}
void flashmessage(Str255 strc, short x, short y, short duration, short toplay) { (void)strc; (void)x; (void)y; (void)duration; (void)toplay; }
void saveland(long lvl) { (void)lvl; }
void savegame(short mode) { (void)mode; }
short loadsavedgame(void) { return 0; }
void savecharacter(short who, short mode) { (void)who; (void)mode; }
void quitrealmz(void) {}
void order(void) {}
void modify(short mode) { (void)mode; }
void CharacterGen(void) {}
void partyselect(short mode) { (void)mode; }
void beast(short id, short mode, short pict_id) { (void)id; (void)mode; (void)pict_id; }
void aboutrealmz(void) {}
void register_dlg(void) {}
void show_help(short id, short a, short b) { (void)id; (void)a; (void)b; }
void saveprefs(void) {}
short inrange(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
void set_sound_vol(short vol) { (void)vol; }
void stop_music(short a, short b) { (void)a; (void)b; }
void music_init(void) {}
void music_start(void) {}
void music_play(void) {}
void makepath(char *name) { (void)name; }
short GetDialogNum(short item) { (void)item; return 0; }
void showmap(short id) { (void)id; }
void mainscreeninit(short a) { (void)a; }
void partyloss(short mode) { (void)mode; }
void killbody(short who, short mode) { (void)who; (void)mode; }
void spelleffect(short who) { (void)who; }
void booty(short mode) { (void)mode; }
void reduce(void) {}
void collide(short who, short mode) { (void)who; (void)mode; }
void showresults(short who, short code) { (void)who; (void)code; }
void movecalc(short who) { (void)who; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void bodyfield(short who) { (void)who; }
short Rand(short max) { return max; }
short question(short id) { (void)id; return 0; }
void warn(short id) { (void)id; }

/* Forward declarations for CODE 5 Unit B functions */
extern void getword(void);
extern void Gender(void);
extern short HandleMenuChoice(void);
extern void heal();
extern void iconselect(short mode);
extern short inwindow();

void main(void)
{
	getword();
	Gender();
	HandleMenuChoice();
	heal(0, 10, 0);
	iconselect(0);
	inwindow(0);
}
