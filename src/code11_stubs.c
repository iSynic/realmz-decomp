/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 11 (0xA00B0000, 10,298 bytes).
 */

#include "realmz_globals.h"

CTabHandle gClut;
CTabHandle gOrigClut;
Handle gTempHandle;

short font;
long templong;
long lookx, looky;
long moneypool[3];
double currange;
short fat, t, tt, itemType, itemHit;
short partycondition[20];
char select[10];
char q[60];
char reply;
Handle itemHandle;
Rect itemRect;
char demodata[40];
char curdir, lastdir;
char charup, charnum, charselectnew, charselectold, incombat, lightthresh;
char incamp, shopavail, campavail, templeavail, canshop, undead;
Boolean inspell;
char inscroll, initems, inswap, inbooty, intemple, inshop;
char spellrange, numoftar, targetnum, spellx, spelly;
char shopequip, lg, itemselectnew;
unsigned char incr;
char pos[10][2];
Point point;
Rect icon, buttonrect, box3, box, selectrect;
RGBColor greycolor, cyancolor;
BitMap **gbuff2;
BitMap screenBits;
CCrsrHandle sword, mouse;
WindowPtr mainwin, look, itemswindow, gshop, bootywindow;
DialogPtr gCurrent, gGeneration, gswap, charstat, scroll, spellwindow, templewindow, background;
ControlHandle shopbut, overviewbut, viewspellsbut, rest;
PicHandle grey, picLightGreen, picLightYellow, picLightRed, marker;
EventRecord gTheEvent;
Str255 tempstr;
CharRecord characterl;
CharRecord characterr;
CharRecord c[6];
ItemRecord item;

pascal OSErr stub_HandToHand(Handle *theHndl);
pascal OSErr stub_HandToHand(Handle *theHndl)
{
	(void)theHndl;
	return 0;
}
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString)
{
	(void)theNum;
	(void)theString;
}
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index)
{
	(void)theString;
	(void)strListID;
	(void)index;
}
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void drawborder(short mode, Rect r);
void ploticon3(short id, Rect r);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, unsigned char *s);
void pict(short id, Rect r);
void downbutton(short mode);
void xy(short mode);
void ploticon(short id);
void showcharge2(short ch);
void movecalc(short mon);
void string(short val);
void checkrange(short mon, short x, short y);
short cancast(short who);
short checkfortype(short who, short type, short mode);
void sound(short id);
void delay(short ticks);
void ShowStats(void);
short showcondition(short a, short b, short mode);
void upbutton(short mode);
void showspecial(void);
short Rand(short max);
void loaditem(short id);
void drawborder(short mode, Rect r) { (void)mode; (void)r; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void DialogNumLong(short item, long val) { (void)item; (void)val; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogStr(short item, unsigned char *s) { (void)item; (void)s; }
void pict(short id, Rect r) { (void)id; (void)r; }
void downbutton(short mode) { (void)mode; }
void xy(short mode) { (void)mode; }
void ploticon(short id) { (void)id; }
void showcharge2(short ch) { (void)ch; }
void movecalc(short mon) { (void)mon; }
void string(short val) { (void)val; }
void checkrange(short mon, short x, short y) { (void)mon; (void)x; (void)y; }
short cancast(short who) { (void)who; return 0; }
short checkfortype(short who, short type, short mode) { (void)who; (void)type; (void)mode; return 0; }
void sound(short id) { (void)id; }
void delay(short ticks) { (void)ticks; }
void ShowStats(void) {}
short showcondition(short a, short b, short mode) { (void)a; (void)b; (void)mode; return 0; }
void upbutton(short mode) { (void)mode; }
void showspecial(void) {}
short Rand(short max) { (void)max; return 0; }
void loaditem(short id) { (void)id; }

extern short wear();
extern void FadeScreen(short steps, short mode);
extern void getversion(unsigned char *dst);
extern void updatemoney();
extern void updatearrow(short mode);
extern void updatebooty(short mon);
extern void updatechar();
extern void updatecharinfo(void);
extern void updatecharshort();
extern void updatecontrols(void);
extern void updatefat();
extern void updateitems();
extern void updatelight();
extern void updatepictbox();
extern void updatespec(short caste, short mode);
extern void updatespell();
extern void viewcharacter();
extern short checkdemo(void);
extern void warn(short str);

void main(void)
{
	Str255 ver;
	wear(0, 0, 0);
	FadeScreen(16, 0);
	getversion(ver);
	updatemoney(0);
	updatearrow(0);
	updatebooty(0);
	updatechar(0, 0);
	updatecharinfo();
	updatecharshort(0, 0);
	updatecontrols();
	updatefat(0, 0, 0);
	updateitems(0, 0);
	updatelight(0, 0);
	updatepictbox(0, 0);
	updatespec(1, 1);
	updatespell(0);
	viewcharacter(0, 0);
	checkdemo();
	warn(1);
}
