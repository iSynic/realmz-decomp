/*
 * Cross-segment stubs, globals, and entry point for Realmz 2.0.4 CODE 7 Part A (functions 0-18).
 */

#include "realmz_globals.h"

char indung;
char charnum;
DialogPtr gCurrent, background;
WindowPtr mainwin, look;
short t, temp, itemType, itemHit;
Handle itemHandle;
Rect itemRect;
Str255 tempstr;
CharRecord characterl, characterr;
CharRecord c[2];
ItemRecord item;
MapRecord themap;
RGBColor greycolor;
char filename[256];
long lookx, looky, partyx, partyy;
double currange;
char pos[10][2];
short font;

/* CODE 7 Part A specific globals */
short reply_w;
char pick;
char target[7][2];
char track[60];
short extracode[5];
short damage;
char range[7];
long tempvalue;
long floorx, floory;
FInfo gFInfo;

WindowPtr shopwindow;
WindowPtr mat;
short defaultfont;
short leftshift, downshift;
short width, depth;
char pref_active;
char prefdata[40];
char pref_defaultspell;
char pref_showcast;
char pref_usehashmarks;
char pref_a49d;
char pref_dropitemprotection;
char pref_forgettreasure;
char pref_fasttrade;
char pref_autocash;
char pref_autojoin;
char pref_autoid;
char pref_usedefaultfont;
char pref_colormenus;
char pref_showcaste;
char pref_reducesound;
char pref_showdescript;
char pref_quickshow;
char pref_hidedesktop;
char pref_manualbandage;
char pref_showbleedmessage;
char pref_shownextroundmessage;
char pref_auto256;
char pref_autoweapswitch;

pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_StringToNum(Str255 theString, long *theNum);
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo) { (void)fileName; (void)vRefNum; (void)fndrInfo; return 0; }
pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo) { (void)fileName; (void)vRefNum; (void)fndrInfo; return 0; }

void getfilename(char *name);
void scratch(short code);
short Rand(short max);
void updatepictbox(short who, short mode);
void checkrange(short body, short x, short y);
void saveback(void);
void ploticon3(short id, Rect r);
void sound(short id);
void updatemain(short a, short b);
void DialogStr(short item, char *s);
void loaditem(short id);
void dropitem(short who, short id, short slot, short mode);
void deletechar(char *name, short mode);
void addcharlist(char *name, short race);
short doreg(void);

void getfilename(char *name) { (void)name; }
void scratch(short code) { (void)code; }
short Rand(short max) { return max; }
void updatepictbox(short who, short mode) { (void)who; (void)mode; }
void checkrange(short body, short x, short y) { (void)body; (void)x; (void)y; }
void saveback(void) {}
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void sound(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void DialogStr(short item, char *s) { (void)item; (void)s; }
void loaditem(short id) { (void)id; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void addcharlist(char *name, short race) { (void)name; (void)race; }
short doreg(void) { return 1; }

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
extern void getcharrange();
extern short GetDialogNum(short number);
extern void xy(short mode);
extern void preferences(void);
extern void savechar();
extern void setfiletype(char *name, char *type);
extern void setfilekind();
extern void calcw(short who);

void main(void)
{
	Rect r;
	getexp(1, 1, 0);
	cleartarget();
	pict(128, r);
	string(1);
	loadextracode(0);
	tween(1, 0, 2);
	twixt(1, 0, 2);
	randrange(1, 6);
	updateprep();
	movecalc(0);
	strength(0, 18);
	getcharrange(0);
	GetDialogNum(1);
	xy(0);
	preferences();
	savechar(0);
	setfiletype("a", "b");
	setfilekind("a", 1);
	calcw(0);
}
