/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 3.3 CODE 11 Part C (0xA00B2F9A..0xA00B58C7, 15 functions).
 */

#include "realmz_globals.h"

/* 3.3 widened globals */
short incombat_33;
short inspell_33;
short undead_33;
short lg_33;
short incr_33;
short reply_33;

/* 3.3 additional globals */
PixPatHandle greypat;
PixPatHandle yellowpat;
PixPatHandle redpat;
char turnundead_avail;
char allowdup;
CCrsrHandle sword;
WindowPtr campwindow;
WindowPtr curitemswindow;
WindowPtr gitems;
char reducesound;
short GlobalLeft;
short GlobalTop;
short holdval;
char gotword[256];

/* Standard globals used by CODE 11 Part C */
short font;
long templong;
long moneypool[3];
long lookx, looky;
Point point;
char curdir, lastdir;
char pos[10][2];
double currange;
short fat, t, tt, itemType, itemHit;
short partycondition[20];
char select[10];
char q[60];
Handle itemHandle;
Rect itemRect;
char charup, charnum, charselectnew, charselectold, lightthresh;
char incamp, shopavail, campavail, templeavail, canshop;
char spellrange, numoftar, targetnum, spellx, spelly;
char shopequip, itemselectnew;
Rect icon, buttonrect, box3, box, selectrect;
RGBColor greycolor, cyancolor;
WindowPtr mainwin, look, itemswindow, bootywindow;
DialogPtr gCurrent, gGeneration, charstat, gswap;
ControlHandle shopbut, overviewbut, viewspellsbut, rest;
PicHandle grey, picLightGreen, picLightYellow, picLightRed, marker;
Str255 tempstr;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
ItemRecord item;

pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_StringToNum(Str255 theString, long *theNum);
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, unsigned char *s);
void ploticon3(short id, Rect r);
void plotportrait(short id, Rect r, short caste);
void pict(short id, Rect r);
void downbutton(short mode);
void upbutton(short mode);
void xy(short mode);
void ploticon(short id, short mode);
void showcharge2(short ch, short ident);
void movecalc(short mon);
void string(short val);
void checkrange(short mon, short x, short y);
short cancast(short who);
short checkfortype(short who, short type, short mode);
short checkforitem(short id, short mode, short who);
void sound(short id);
void ShowStats(void);
short showcondition(short a, short b, short mode);
void showspecial(void);
short Rand(short max);
void loaditem(short id);
void warn(short id);
void calcw(short who);
void flashmessage(unsigned char *msg, short x, short y, short a, short b);
void getnumber(void);
void savecharacter(short who, short mode);
void scratch(short id);

void DialogNumLong(short item, long val) { (void)item; (void)val; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogStr(short item, unsigned char *s) { (void)item; (void)s; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void pict(short id, Rect r) { (void)id; (void)r; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void xy(short mode) { (void)mode; }
void ploticon(short id, short mode) { (void)id; (void)mode; }
void showcharge2(short ch, short ident) { (void)ch; (void)ident; }
void movecalc(short mon) { (void)mon; }
void string(short val) { (void)val; }
void checkrange(short mon, short x, short y) { (void)mon; (void)x; (void)y; }
short cancast(short who) { (void)who; return 0; }
short checkfortype(short who, short type, short mode) { (void)who; (void)type; (void)mode; return 0; }
short checkforitem(short id, short mode, short who) { (void)id; (void)mode; (void)who; return 0; }
void sound(short id) { (void)id; }
void ShowStats(void) {}
short showcondition(short a, short b, short mode) { (void)a; (void)b; (void)mode; return 0; }
void showspecial(void) {}
short Rand(short max) { (void)max; return 0; }
void loaditem(short id) { (void)id; }
void warn(short id) { (void)id; }
void calcw(short who) { (void)who; }
void flashmessage(unsigned char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void getnumber(void) {}
void savecharacter(short who, short mode) { (void)who; (void)mode; }
void scratch(short id) { (void)id; }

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
extern short wear();

void main(void)
{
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
	wear(0, 0, 0);
}
