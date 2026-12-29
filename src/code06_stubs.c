/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * so that CODE 2 (src/code06_segment.c) emits real cross-segment `jsr d16(a5)` calls
 * and real 32-bit Far DATA CREL relocations matching Realmz 1.2.2 CODE 6.
 */

#include "realmz_globals.h"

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
char killparty;
char charnum;
char killmon;
char size;
unsigned char nummon;
char charselectnew;
char haveitem[32];
char q[60];
char pos[10][2];
char monpos[40][2];

CharRecord c[2];
MonsterRecord monster[2];

WindowPtr look;
DialogPtr gCurrent;
MenuHandle gSpellMenu;
PixMapHandle gthePixels;
CIconHandle iconhand;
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
char castcaste;
char castlevel;
char castnum;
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
Str255 tempstr;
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
void scratch(void);
void setftype(char *fname, char *ftype);
void stub_seg11_017(void);
void stub_seg15_030(short val);
void fastplot(short tile, Rect r, short a, short b);
void ploticon3(short id, Rect r);
void in_func(void);
void saveland(long lvl);
void xy(short mode);
void centerpict(void);
void showdialogtext(short itemno, char *txt);
void flashmessage(char *msg, short x, short y, short a, short b);
void updatemain(short a, short b);
void center(short mon);
void updatelight(short mon, short flag);
void showresults(short mon, short code);
void bodyground(short mon, short flag);
void bodyfield(short mon);
void sound(short id);
void updatecharshort(short mon, short flag);
void delay(short t);
void updatecontrols(void);
void partyloss(void);
void spelleffect(short mon);

extern void killbody();
extern void savelog();
extern void loadlog(short id);
extern void loaditem(short id);
extern void loadland();
extern void loadspell2(short id);
extern void loadspell();
extern void fastplotmap(short id, Rect destrect);
extern void showmap(short mapnumber);
extern void setspellsmenu(void);

void getfilename(char *name) { (void)name; }
void scratch(void) {}
void setftype(char *fname, char *ftype) { (void)fname; (void)ftype; }
void stub_seg11_017(void) {}
void stub_seg15_030(short val) { (void)val; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void in_func(void) {}
void saveland(long lvl) { (void)lvl; }
void xy(short mode) { (void)mode; }
void centerpict(void) {}
void showdialogtext(short itemno, char *txt) { (void)itemno; (void)txt; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void updatemain(short a, short b) { (void)a; (void)b; }
void center(short mon) { (void)mon; }
void updatelight(short mon, short flag) { (void)mon; (void)flag; }
void showresults(short mon, short code) { (void)mon; (void)code; }
void bodyground(short mon, short flag) { (void)mon; (void)flag; }
void bodyfield(short mon) { (void)mon; }
void sound(short id) { (void)id; }
void updatecharshort(short mon, short flag) { (void)mon; (void)flag; }
void delay(short t) { (void)t; }
void updatecontrols(void) {}
void partyloss(void) {}
void spelleffect(short mon) { (void)mon; }
short Rand(short n) { return n; }
short stub_seg07_132(short a, short b) { (void)a; (void)b; return 0; }
void addspells(short caste, short level) { (void)caste; (void)level; }
void DialogStr(short item, char *str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void updatespec(short caste, short mode) { (void)caste; (void)mode; }
void viewcharacter(short who) { (void)who; }
void warn(short id) { (void)id; }
void castspell(void) {}
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
short fileprep(short mode) { return mode; }
short checkdemo(void) { return 1; }
short checksave(char *s, short mode) { (void)s; (void)mode; return 1; }
void stub_seg09_175(short v) { (void)v; }
void stub_seg15_048(short v) { (void)v; }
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
	killbody(0);
	levelup(0, 0);
	savelog(1, "x");
	loadlog(0);
	loadsavedgame();
	loaditem(1);
	loadland(0L, 1);
	loadspell2(1101);
	loadspell(0, 0, 0);
	makescroll();
	fastplotmap(1, r);
	showmap(0);
	setspellsmenu();
}
