/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 6 (unit b: iteminfo..showmap, 15 functions).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0[0xD2];
} MonsterRecord204;

char filename[256];
char indung;
char editon;
char lastpix;
char currentlog;
char logloaded;
char castcaste;
char castlevel;
char castnum;
char incombat;
short incombat_w;
char killparty;
char charnum;
char killmon;
char numenemy;
char size;
unsigned char nummon;
short nummon_w;
char charselectnew;
char haveitem[32];
char q[60];
char pos[10][2];
char monpos[40][2];

CharRecord c[2];
MonsterRecord monster[2];
MonsterRecord204 monster204[2];

ItemRecord allweapons[2];
ItemRecord allarmor[2];
ItemRecord allhelms[2];
ItemRecord allmagic[2];
ItemRecord allsupply[2];
char numchannel;
char reducesound;
short GlobalLeft;
short GlobalTop;
short defaultfont;
char viewtype;
short scribing_w;
short gStop_w;
Boolean inscroll_b;
short inspell_w;
RGBColor greencolor;
RGBColor cyancolor;
char extra_save[10];
char reg_flag;
char ctd3_buf[0x28];
char note_buf204[0x10C];

WindowPtr look;
DialogPtr gCurrent;
MenuHandle gSpellMenu;
PixMapHandle gthePixels;
CIconHandle iconhand;
PicHandle picLightYellow;
PicHandle picLightRed;
EventRecord gTheEvent;
char mapstats[0x2c];

short tempid;
short temp;
Rect itemRect;
Rect icon;
Rect spellrect;
Rect textrect;
Point point;
Str255 tempstr;

long landlevel;
long dunglevel;
long templong;
char needupdate;
CharRecord characterl;
short font;
short itemHit;
char powerlevel;
char scribing;
char gStop;
char gQuit;
char inscroll;
Boolean inspell;
DialogPtr scroll;
CCrsrHandle sword;
RGBColor greycolor;
Rect buttonrect;
short itemType;
Handle itemHandle;
short t;
short tt;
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
DialogPtr background;
short partycondition[20];
char charselectold;
long partyx, partyy, lookx, looky;

MapRecord themap;

char logdata[3002];
ItemRecord item;
char door[4000];
short field[90][90];
RandLevelRecord randlevel;
char spellinfo[30];

void getfilename(char *name);
void scratch(short err);
void setftype(char *fname, char *ftype);
void stub_seg11_187(void);
void sound(short id);
void fastplot(short tile, Rect r, short a, short b);
void ploticon3(short id, Rect r);
void in_func(void);
void saveland(long lvl);
void xy(short mode);
void centerpict(void);
void flashmessage(char *msg, short x, short y, short a, short b);
void updatemain(short a, short b);
void DialogStr(short item, char *str);
void DialogNum(short item, short val);
void viewcharacter(short who);
void warn(short id);
void castspell(void);
void dropitem(short who, short id, short slot, short mode);
void quiet(short ch);
void pict(short id, Rect r);
void plotportrait(short id, Rect r, short caste);
void UpdateWindow(short flag);
short getselection(short id);
void textbox(short strid, short idx, short a, short b, Rect r);
void ploticon2(short id);
void center(short mon);
void updatelight(short mon, short flag);
void showresults(short mon, short code);
void bodyground(short mon, short flag);
void bodyfield(short mon);
void updatecharshort(short mon, short flag);
void delay(short t);
void updatecontrols(void);
void partyloss(short flag);
void spelleffect(short mon);
void stub_seg02_017(short a);
void stub_seg05_060(short a);
short Rand(short n);
short randrange(short a, short b);
void addspells(short caste, short level);
void updatespec(short caste, short mode);
void stub_seg07_104(short who, short flag);
short fileprep(short mode);
short checkdemo(void);
short checksave(char *s, short mode);
void stub_seg13_227(short v);
void stub_seg11_179(char *s, short mode);
void stub_seg09_145(short v);
void stub_seg11_181(short v);

extern void iteminfo(short id, short ident, short charge, short flag);
extern void killbody(short mon);
extern short levelup();
extern short loadsavedgame(void);
extern void loadlog(short id);
extern void savelog();
extern void loaditem(short id);
extern void loadland();
extern void loadpixmap(short id);
extern void loadspell2(short id);
extern void loadspell();
extern void makescroll(void);
extern void fastplotmap(short id, Rect destrect);
extern void setspellsmenu(void);
extern void showmap(short mapnumber);

void getfilename(char *name) { (void)name; }
void scratch(short err) { (void)err; }
void setftype(char *fname, char *ftype) { (void)fname; (void)ftype; }
void stub_seg11_187(void) {}
void sound(short id) { (void)id; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void in_func(void) {}
void saveland(long lvl) { (void)lvl; }
void xy(short mode) { (void)mode; }
void centerpict(void) {}
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void updatemain(short a, short b) { (void)a; (void)b; }
void DialogStr(short item, char *str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void viewcharacter(short who) { (void)who; }
void warn(short id) { (void)id; }
void castspell(void) {}
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void quiet(short ch) { (void)ch; }
void pict(short id, Rect r) { (void)id; (void)r; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void UpdateWindow(short flag) { (void)flag; }
short getselection(short id) { return id; }
void textbox(short strid, short idx, short a, short b, Rect r) { (void)strid; (void)idx; (void)a; (void)b; (void)r; }
void ploticon2(short id) { (void)id; }
void center(short mon) { (void)mon; }
void updatelight(short mon, short flag) { (void)mon; (void)flag; }
void showresults(short mon, short code) { (void)mon; (void)code; }
void bodyground(short mon, short flag) { (void)mon; (void)flag; }
void bodyfield(short mon) { (void)mon; }
void updatecharshort(short mon, short flag) { (void)mon; (void)flag; }
void delay(short t) { (void)t; }
void updatecontrols(void) {}
void partyloss(short flag) { (void)flag; }
void spelleffect(short mon) { (void)mon; }
void stub_seg02_017(short a) { (void)a; }
void stub_seg05_060(short a) { (void)a; }
short Rand(short n) { return n; }
short randrange(short a, short b) { (void)a; (void)b; return 0; }
void addspells(short caste, short level) { (void)caste; (void)level; }
void updatespec(short caste, short mode) { (void)caste; (void)mode; }
void stub_seg07_104(short who, short flag) { (void)who; (void)flag; }
short fileprep(short mode) { return mode; }
short checkdemo(void) { return 1; }
short checksave(char *s, short mode) { (void)s; (void)mode; return 1; }
void stub_seg13_227(short v) { (void)v; }
void stub_seg11_179(char *s, short mode) { (void)s; (void)mode; }
void stub_seg09_145(short v) { (void)v; }
void stub_seg11_181(short v) { (void)v; }

unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

pascal void _GetIndString(StringPtr theString, short strListID, short index);
pascal void _GetIndString(StringPtr theString, short strListID, short index)
{
	(void)theString; (void)strListID; (void)index;
}

void main(void)
{
	Rect r;
	iteminfo(1, 1, 1, 0);
	killbody(0);
	levelup(0, 0);
	loadsavedgame();
	loadlog(0);
	savelog(1, "x");
	loaditem(1);
	loadland(0L, 1);
	loadpixmap(0);
	loadspell2(1101);
	loadspell(0, 0, 0);
	makescroll();
	fastplotmap(1, r);
	setspellsmenu();
	showmap(0);
}
