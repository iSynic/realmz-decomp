/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 14 Part B
 * (Functions 9-18: 0x28D8..0x4873, 8,096 bytes).
 */

#include <stdio.h>
#include <Folders.h>
#include "realmz_globals.h"

/* Compact globals (stay under 32 KB A5 limit) */
GrafPtr thePort;
short temp, t, tt, itemType, itemHit;
Rect itemRect;
Handle itemHandle;
short delayspeed;
DialogPtr gCurrent;
DialogPtr background;
WindowPtr look;
Str255 tempstr;

Rect backrect;
short gStop33;
short reply33;
Str255 theString;
long serial;
long showserial;
long appnum;
short regflag;
FILE *gfp;
short Appl_Rsrc_Fork_Ref_Num;
Str255 Name_String;
short defaultfont;

WindowPtr gWindow;
WindowPtr mat;
WindowPtr screen;
MenuHandle prefer;
PixPatHandle base;
short width, depth;
short incombat33;
Boolean needdungeonupdate;

short oldspeed;
short oldvolume;
short volume;
char defaultspell;
char showcast;
char usehashmarks;
char numchannel33;
char lastgame;
char horseicon;
char dropitemprotection;
char forgettreasure;
char fasttrade;
char autocash;
char autojoin;
char autoid;
char usedefaultfont;
char colormenus;
char showcaste;
char reducesound33;
char showdescript;
char quickshow;
char hidedesktop;
char manualbandage;
char showbleedmessage;
char shownextroundmessage;
char auto256;
char iteminfo;
char autoweapswitch;
char nomusic;
char usenpc;
char castonfriends;
char allowfumble;
char allowunique;
char autonote;
char blank1, blank2, blank3;
short blank4, blank5, blank6, blank7, blank8, blank9, blank10;

/* Cross-segment / MacTraps glue stubs */
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal OSErr stub_FindFolder(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID) { (void)vRefNum; (void)folderType; (void)createFolder; (void)foundVRefNum; (void)foundDirID; return 0; }
pascal OSErr stub_FSClose(short refNum) { (void)refNum; return 0; }

void DialogStr(short item, StringPtr str) { (void)item; (void)str; }
void DialogNum(short item, short num) { (void)item; (void)num; }
void DialogNumLong(short item, long num) { (void)item; (void)num; }
short GetDialogNum(short item) { return item; }
short doreg(void) { return 0; }
void warn(short id) { (void)id; }
void pict(short id, Rect r) { (void)id; (void)r; }
short Rand(short n) { return n; }
void fatalerr(short id) { (void)id; }
void in(void) {}
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void sound(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void iconpicture(short mode) { (void)mode; }

extern void Copy_Part_Of_String(Str255 dst, Str255 src, short start_char, short end_char);
extern void printstat(short dlog_item, short text_y);
extern void orderform(void);
extern void getappname(void);
extern void savepref(void);
extern void getpref(void);
extern void checkserial(void);
extern short createpref(FSSpec pref_FSSpec, short mode);
extern short openpref(short mode);
extern void preferences(void);

void main(void)
{
	Str255 a, b;
	FSSpec fs;
	Copy_Part_Of_String(a, b, 1, 1);
	printstat(1, 0);
	orderform();
	getappname();
	savepref();
	getpref();
	checkserial();
	createpref(fs, 0);
	openpref(0);
	preferences();
}
