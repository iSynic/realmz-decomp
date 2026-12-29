/*
 * Cross-segment stubs, globals, and entry point for CODE 7 Part A (functions 1-18).
 */

#include "realmz_globals.h"

char indung;
char charnum;
char charselectnew;
short currentscenario;
DialogPtr gCurrent, gGeneration;
WindowPtr mainwin;
MenuHandle gSpellMenu, gGame;
short t, temp, itemType, itemHit;
Handle itemHandle;
Rect itemRect;
Str255 tempstr;
CharRecord characterl, characterr;
CharRecord c[2];
ItemRecord item;
MapRecord themap;
RGBColor greycolor;
char reply;
char incombat;
char filename[256];
long lookx, looky, partyx, partyy;

/* CODE 7 Part A specific globals */
Handle copywright;
Handle myMenuBar;
MenuHandle gApple;
MenuHandle gFile;
MenuHandle gOptions;
MenuHandle gParty;
MenuHandle gBeast;
MenuHandle prefer;
MenuHandle gSound;
MenuHandle gSpeed;
short oldspeed;
short soundvol;
char pref_a2, pref_a3, pref_a4, pref_a5;
char pref_9a, pref_9b, pref_9c, pref_9f, pref_a0, pref_a1;
short thief_tumblers;
char thief_mod[8];
char pick;
char target[7][2];
char track[60];
short extracode[5];
short damage;
long tempvalue;
long floorx, floory;
short shop_inflation;
char monsterup;
char deltax, deltay;
char numenemy, killmon;
unsigned char f710_base, f70f_solid, f70d_solid2;
short field[90][90];
long fieldx, fieldy;
char pos[10][2];
char monpos[40][2];
MonsterRecord monster[2];
char size, lightthresh;
char q[60];
short delayspeed;
long moneypool[3];
char logloaded, templeavail, campavail, inshop, currentlog, intemple;
char gStop;
Rect buttonrect;
char demodata[40];
Boolean inspell;
short font;

pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_StringToNum(Str255 theString, long *theNum);
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

short checkscen(char *name, short mode);
void delay(short ticks);
void sound(short id);
void DialogNum(short item, short val);
short Rand(short max);
void getfilename(char *name);
void scratch(void);
void updatepictbox(short who, short mode);
void in(void);
void portrait(void);
void iconpicture(void);
void warn(short id);
void updatemain(short a, short b);
void checkforenemy(short mode);
void bodyground(short who, short mode);
void bodyfield(short who);
void placemonster(short x, short y, short who);
void drawbody(short who, short a, short b);
void collide(short who, short mode);
void centerfield(short x, short y);
char getmovecost(short tile);
void shift(short x, short y, short target);
short question(short id);
void swap(void);
void updatecontrols(void);
void centerpict(short mode);
void ploticon3(short id, Rect r);
void flashmessage(char *msg, short x, short y, short a, short b);

short checkscen(char *name, short mode) { (void)name; (void)mode; return 0; }
void delay(short ticks) { (void)ticks; }
void sound(short id) { (void)id; }
void DialogNum(short item, short val) { (void)item; (void)val; }
short Rand(short max) { return max; }
void getfilename(char *name) { (void)name; }
void scratch(void) {}
void updatepictbox(short who, short mode) { (void)who; (void)mode; }
void in(void) {}
void portrait(void) {}
void iconpicture(void) {}
void warn(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void checkforenemy(short mode) { (void)mode; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void bodyfield(short who) { (void)who; }
void placemonster(short x, short y, short who) { (void)x; (void)y; (void)who; }
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void collide(short who, short mode) { (void)who; (void)mode; }
void centerfield(short x, short y) { (void)x; (void)y; }
char getmovecost(short tile) { (void)tile; return 1; }
void shift(short x, short y, short target) { (void)x; (void)y; (void)target; }
short question(short id) { (void)id; return 0; }
void swap(void) {}
void updatecontrols(void) {}
void centerpict(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }

extern void MenuInit(void);
extern short picklock(short who, short type);
extern void getexp();
extern void cleartarget(void);
extern void pict(short id, Rect frame);
extern void string(short number);
extern void loadextracode(short id);
extern short tween(short val, short left, short right);
extern short twixt(short val, short left, short right);
extern short randrange(short low, short high);
extern void updateprep(void);
extern void movecalc();
extern void strength(short unused, short st);
extern short GetDialogNum(short number);
extern void xy(short mode);
extern void modify(short mode);
extern short cancast(short who);
extern short movemonster(void);
extern void moveparty();
extern short Name(short mode);
extern void number(void);
extern void itemcost(void);

void main(void)
{
	Rect r;
	MenuInit();
	picklock(0, 0);
	getexp(1, 1, 0);
	cleartarget();
	pict(128, r);
	string(1);
	loadextracode(0);
	tween(1, 0, 2);
	twixt(1, 0, 2);
	randrange(1, 6);
	updateprep();
	strength(0, 18);
	GetDialogNum(1);
	xy(0);
	modify(1);
	cancast(0);
	movemonster();
	moveparty(1);
	Name(0);
	number();
	itemcost();
}
