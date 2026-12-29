/*
 * Realmz 3.3 CODE 14 Part B (Segment 1):
 *   Copy_Part_Of_String, printstat, orderform, getappname,
 *   savepref, getpref, checkserial, createpref, openpref
 *   (0x28D8..0x3CEF, 5,144 bytes)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <PrintTraps.h>
#include <Folders.h>
#include <Script.h>
#include "realmz_globals.h"

#define LINE_SPACING_TEXT 15
#define PREF_RES_ID 128

typedef struct {
	short delayspeed;
	short oldspeed;
	short oldvolume;
	short volume;
	char defaultspell;
	char showcast;
	char usehashmarks;
	char numchannel;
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
	char reducesound;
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
	short defaultfont;
	long serial;
	Str255 name_str;
	char autonote;
	char blank1;
	char blank2;
	char blank3;
	short blank4;
	short blank5;
	short blank6;
	short blank7;
	short blank8;
	short blank9;
	short blank10;
} PrefRecord33, *PrefPtr33, **PrefHandle33;

extern char *stub_PtoCstr(unsigned char *s);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
extern pascal void stub_NumToString(long theNum, Str255 theString);
extern pascal OSErr stub_FindFolder(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID);
extern pascal OSErr stub_FSClose(short refNum);
#define PtoCstr stub_PtoCstr
#define GetIndString stub_GetIndString
#define NumToString stub_NumToString
#define FindFolder stub_FindFolder
#define FSClose stub_FSClose

extern Rect backrect;
extern short gStop33;
extern short reply33;
extern Str255 theString;
extern long serial;
extern long showserial;
extern long appnum;
extern short regflag;
extern FILE *gfp;
extern short Appl_Rsrc_Fork_Ref_Num;
extern Str255 Name_String;
extern short defaultfont;

extern short oldspeed;
extern short oldvolume;
extern short volume;
extern char defaultspell;
extern char showcast;
extern char usehashmarks;
extern char numchannel33;
extern char lastgame;
extern char horseicon;
extern char dropitemprotection;
extern char forgettreasure;
extern char fasttrade;
extern char autocash;
extern char autojoin;
extern char autoid;
extern char usedefaultfont;
extern char colormenus;
extern char showcaste;
extern char reducesound33;
extern char showdescript;
extern char quickshow;
extern char hidedesktop;
extern char manualbandage;
extern char showbleedmessage;
extern char shownextroundmessage;
extern char auto256;
extern char iteminfo;
extern char autoweapswitch;
extern char nomusic;
extern char usenpc;
extern char castonfriends;
extern char allowfumble;
extern char allowunique;
extern char autonote;
extern char blank1, blank2, blank3;
extern short blank4, blank5, blank6, blank7, blank8, blank9, blank10;

extern void DialogStr(short item, StringPtr str);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern short GetDialogNum(short item);
extern short doreg(void);
extern void warn(short id);
extern void pict(short id, Rect r);
extern short Rand(short n);
extern void fatalerr(short id);

void Copy_Part_Of_String(Str255 dst, Str255 src, short start_char, short end_char);
void printstat(short dlog_item, short text_y);
void orderform(void);
void getappname(void);
void savepref(void);
void getpref(void);
void checkserial(void);
short createpref(FSSpec pref_FSSpec, short mode);
short openpref(short mode);

#include "orderform.c"
#include "getappname.c"
#include "pref.c"
#include "checkserial.c"
#include "pref_seg14.c"
