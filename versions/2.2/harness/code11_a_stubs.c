/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 11 Part A (0xA00B0004..0xA00B0CD7, 13 functions).
 */

#include "realmz_globals.h"

typedef struct {
	char hd;               /* +0x00 */
	char pad01[0xA9];      /* +0x01 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 */
} MonPickRecord;

short incombat_204;

Handle copywright;
Handle myMenuBar;
MenuHandle copy_menu;
MenuHandle gScenario;
MenuHandle gApple;
MenuHandle gFile;
MenuHandle gGame;
MenuHandle gOptions;
MenuHandle gParty;
MenuHandle gBeast;
MenuHandle prefer;
MenuHandle gSound;
MenuHandle gSpeed;
short oldspeed;
short volume;
char seenit;
short count;
short menupos[251];
char gotword[256];
MonPickRecord monpick;

CTabHandle gClut;
CTabHandle gOrigClut;
Handle gTempHandle;

short font;
short currentscenario;
long lookx, looky;
long moneypool[3];
short t;
char curdir, lastdir;
char charup, charnum;
char pos[10][2];
Point point;
RGBColor greycolor, cyancolor;
WindowPtr bootywindow;
DialogPtr gCurrent, gswap;
Str255 tempstr;
char filename[256];
CharRecord c[2];

pascal OSErr stub_HandToHand(Handle *theHndl);
pascal OSErr stub_HandToHand(Handle *theHndl) { (void)theHndl; return 0; }
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, unsigned char *s);
void pict(short id, Rect r);
void movecalc(short mon);
void string(short val);
short doreg(void);
void aboutrealmz(void);
short testscenario(char *name, short mode);
void getfilename(char *name);
void scratch(short id);
void flashmessage(unsigned char *msg, short x, short y, short a, short b);
void setfileinfo(char *type, char *path);

void DialogNumLong(short item, long val) { (void)item; (void)val; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogStr(short item, unsigned char *s) { (void)item; (void)s; }
void pict(short id, Rect r) { (void)id; (void)r; }
void movecalc(short mon) { (void)mon; }
void string(short val) { (void)val; }
short doreg(void) { return 0; }
void aboutrealmz(void) {}
short testscenario(char *name, short mode) { (void)name; (void)mode; return 0; }
void getfilename(char *name) { (void)name; }
void scratch(short id) { (void)id; }
void flashmessage(unsigned char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void setfileinfo(char *type, char *path) { (void)type; (void)path; }

extern void FadeScreen(short steps, short mode);
extern void getversion(unsigned char *dst, short id);
extern void MenuInit(void);
extern void updatemonstermenu(short currentload);
extern void updatemoney();
extern void updatearrow(short mode);
extern void updatebooty(short mon);

void main(void)
{
	Str255 ver;
	FadeScreen(16, 0);
	getversion(ver, 1);
	MenuInit();
	updatemonstermenu(1);
	updatemoney(0);
	updatearrow(0);
	updatebooty(0);
}
