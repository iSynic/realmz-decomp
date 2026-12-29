/*
 * Realmz 3.3 -- CODE 11 Slice A (0xA00B0004 .. 0xA00B2559, functions 0-23).
 *
 * Version reader, menu initialization, bestiary menu builder/sorter,
 * experience table lookup, targeting/drawing/math utilities, party portrait
 * strip prep, movement calculation, strength bonus table, character range
 * scan, dialog/coordinate helpers, fatal error handlers (scratch/scratch2),
 * character saving, Mac Finder file type helpers, encumbrance calculation,
 * and shop/inventory scroll callback.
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

extern Handle copywright;
extern Handle myMenuBar;
extern MenuHandle copy_menu;
extern MenuHandle gScenario;
extern MenuHandle gApple;
extern MenuHandle gFile;
extern MenuHandle gOptions;
extern MenuHandle gParty;
extern MenuHandle gBeast;
extern MenuHandle prefer;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern MenuHandle gMenu145;
extern MenuHandle gMenu146;
extern short oldspeed;
extern short volume;
extern short musicvol;
extern char seenit;
extern short count;
extern short menupos[251];
extern char gotword[256];
extern MonPickRecord monpick;
extern Str255 versionstr;
extern Str255 regname;
extern short pick;
extern char target[7][2];
extern char track[110];
extern short extracode[5];
extern short damage;
extern char range[7];
extern long tempvalue;
extern long floorx, floory;
extern FInfo gFInfo;
extern PixPatHandle gBackPat;
extern char charactive[6];
extern RgnHandle pictbox[6];
extern long regflags;
extern long errflags;
extern char isbeta;
extern char lowdiskspace;
extern FILE *errfp;

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define SetFInfo stub_SetFInfo

extern short doreg(void);
extern void aboutrealmz(void);
extern void regmenu(void);
extern void getfilename(char *name);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern short Rand(short max);
extern void updatepictbox(short who, short mode);
extern void highlightbox(short mode);
extern void checkrange(short body, short x, short y);
extern void sound(short id);
extern void myexit(void);
extern void loaditem(short id);
extern void dropitem(short who, short id, short slot, short mode);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);

void getversion(short id);
void MenuInit(void);
void updatemonstermenu(short currentload);
void getexp();
void cleartarget(void);
void pict(short id, Rect frame);
void string(short number);
void loadextracode(short id);
short tween(short val, short left, short right);
short twixt(short val, short left, short right);
short randrange(short low, short high);
void updateprep(void);
void movecalc();
short strength(short st);
void getcharrange();
short GetDialogNum(short number);
void xy(short mode);
void scratch(short location);
void scratch2(short location);
void savechar();
void setfiletype(char *name, char *type);
void setfilekind();
void calcw(short who);

#include "GetVersStr.c"
#include "menuinit.c"
#include "misc_seg11.c"
#include "files.c"
#include "calcw.c"
