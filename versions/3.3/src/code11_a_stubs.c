/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 3.3 CODE 11 Slice A (Functions 0-23: 0x0004..0x2559).
 */

#include "realmz_globals.h"

/* 3.3 MonPickRecord (210B = 0xD2) */
typedef struct {
	char hd;               /* +0x00 */
	char pad01[0x75];      /* +0x01 .. +0x75 */
	char hidden;           /* +0x76 */
	char pad77[0x33];      /* +0x77 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210B) */
} MonPickRecord;

/* Core shared globals (compact c[2]/monster[2] to stay under 32 KB A5 limit) */
short font;
char charnum;
char indung;
short currentscenario;
MenuHandle gGame;
long lookx, looky;
long landlevel;
long partyx, partyy;
char filename[256];
MapRecord themap;
RGBColor greycolor;
double currange;
short tempid, temp, t, tt, itemType, itemHit;
Rect itemRect;
Handle itemHandle;
char pos[10][2];
Rect box3;
DialogPtr gCurrent;
short tempselection;
Rect icon;
WindowPtr mainwin;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
ItemRecord item;
Str255 tempstr;
char shopequip;

/* CODE 11 Slice A specific globals */
Handle copywright;
Handle myMenuBar;
MenuHandle copy_menu;
MenuHandle gScenario;
MenuHandle gApple;
MenuHandle gFile;
MenuHandle gOptions;
MenuHandle gParty;
MenuHandle gBeast;
MenuHandle prefer;
MenuHandle gSound;
MenuHandle gSpeed;
MenuHandle gMenu145;
MenuHandle gMenu146;
short oldspeed;
short volume;
short musicvol;
char seenit;
short count;
short menupos[251];
char gotword[256];
MonPickRecord monpick;
Str255 versionstr;
Str255 regname;
short pick;
char target[7][2];
char track[110];
short extracode[5];
short damage;
char range[7];
long tempvalue;
long floorx, floory;
FInfo gFInfo;
PixPatHandle gBackPat;
char charactive[6];
RgnHandle pictbox[6];
long regflags;
long errflags;
char isbeta;
char lowdiskspace;
FILE *errfp;
char cr;
short shop;
short skip;
short middle;
short curControlValue, maxControlValue, minControlValue;
short shopselection;
short identified;
short theshop_id[1000];
ControlHandle gCurCtrl;
ControlHandle charitemsvert, shopitemsvert;

/* Toolbox / Pascal / C string glue stubs */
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
pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo) { (void)fileName; (void)vRefNum; (void)fndrInfo; return 0; }
pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo) { (void)fileName; (void)vRefNum; (void)fndrInfo; return 0; }

/* Cross-segment function stubs */
short doreg(void);
void aboutrealmz(void);
void regmenu(void);
void getfilename(char *name);
void flashmessage(unsigned char *msg, short x, short y, short a, short b);
short Rand(short max);
void updatepictbox(short who, short mode);
void highlightbox(short mode);
void checkrange(short body, short x, short y);
void sound(short id);
void myexit(void);
void loaditem(short id);
void dropitem(short who, short id, short slot, short mode);
void deletechar(char *name, short mode);
void addcharlist(char *name, short race);
void ploticon(short id, short mode);
void showcharge2(short chg, short ident);

short doreg(void) { return 0; }
void aboutrealmz(void) {}
void regmenu(void) {}
void getfilename(char *name) { (void)name; }
void flashmessage(unsigned char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
short Rand(short max) { (void)max; return 1; }
void updatepictbox(short who, short mode) { (void)who; (void)mode; }
void highlightbox(short mode) { (void)mode; }
void checkrange(short body, short x, short y) { (void)body; (void)x; (void)y; }
void sound(short id) { (void)id; }
void myexit(void) {}
void loaditem(short id) { (void)id; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void addcharlist(char *name, short race) { (void)name; (void)race; }
void ploticon(short id, short mode) { (void)id; (void)mode; }
void showcharge2(short chg, short ident) { (void)chg; (void)ident; }

/* Forward declarations of CODE 11 Slice A functions */
extern void getversion(short id);
extern void MenuInit(void);
extern void updatemonstermenu(short currentload);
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
extern short strength(short st);
extern void getcharrange();
extern short GetDialogNum(short number);
extern void xy(short mode);
extern void scratch(short location);
extern void scratch2(short location);
extern void savechar();
extern void setfiletype(char *name, char *type);
extern void setfilekind();
extern void calcw(short who);
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);

void main(void)
{
	Rect r;
	getversion(1);
	MenuInit();
	updatemonstermenu(0);
	getexp(1, 1, 0);
	cleartarget();
	pict(1, r);
	string(0);
	loadextracode(0);
	tween(0, 0, 0);
	twixt(0, 0, 0);
	randrange(0, 1);
	updateprep();
	movecalc(0);
	strength(10);
	getcharrange(0);
	GetDialogNum(1);
	xy(0);
	scratch(0);
	scratch2(0);
	savechar(0);
	setfiletype(filename, "scen");
	setfilekind(filename, 1);
	calcw(0);
	scrollitems(0L, 0);
}
