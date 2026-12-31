/*
 * Realmz 2.0.4 -- CODE 7 Part A (0xA0070004 .. 0xA00714C5, functions 0-18).
 *
 * Experience table lookup, targeting/drawing/math utilities, party portrait
 * strip prep, movement calculation, strength bonus table, character range
 * scan, dialog/coordinate helpers, preferences dialog, character saving,
 * Mac Finder file type helpers, and character encumbrance calculation.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define SetFInfo stub_SetFInfo

/* Additional globals specific to CODE 7 Part A */
extern short reply_w;
extern char pick;
extern char target[7][2];
extern char track[60];
extern short extracode[5];
extern short damage;
extern char range[7];
extern long tempvalue;
extern long floorx, floory;
extern FInfo gFInfo;

/* Preferences dialog globals */
extern WindowPtr shopwindow;
extern WindowPtr mat;
extern short defaultfont;
extern short leftshift, downshift;
extern short width, depth;
extern char pref_active;
extern char prefdata[40];
extern char pref_defaultspell;
extern char pref_showcast;
extern char pref_usehashmarks;
extern char pref_a49d;
extern char pref_dropitemprotection;
extern char pref_forgettreasure;
extern char pref_fasttrade;
extern char pref_autocash;
extern char pref_autojoin;
extern char pref_autoid;
extern char pref_usedefaultfont;
extern char pref_colormenus;
extern char pref_showcaste;
extern char pref_reducesound;
extern char pref_showdescript;
extern char pref_quickshow;
extern char pref_hidedesktop;
extern char pref_manualbandage;
extern char pref_showbleedmessage;
extern char pref_shownextroundmessage;
extern char pref_auto256;
extern char pref_autoweapswitch;

/* Cross-segment helpers */
extern void getfilename(char *name);
extern void scratch(short code);
extern short Rand(short max);
extern void updatepictbox(short who, short mode);
extern void checkrange(short body, short x, short y);
extern void saveback(void);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void updatemain(short a, short b);
extern void DialogStr(short item, char *s);
extern void loaditem(short id);
extern void dropitem(short who, short id, short slot, short mode);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short doreg(void);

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
void strength(short unused, short st);
void getcharrange();
short GetDialogNum(short number);
void xy(short mode);
void preferences(void);
void savechar();
void setfiletype(char *name, char *type);
void setfilekind();
void calcw(short who);

#include "misc.c"
#include "preferences.c"
#include "files.c"
#include "misc_seg07.c"
