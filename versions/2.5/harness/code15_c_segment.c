/*
 * Realmz 3.3 -- CODE 15 Part C (0xA00F398C..0xA00F4209).
 *
 * destroymonster, emptyque, lookupicon, and 24 THINK C MacTraps Toolbox glues.
 */

#include "realmz_globals.h"

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	unsigned char dx;
	unsigned char pict;
	unsigned char movementmax;
	char ac;
	char magres;
	char dist;
	char traiter;
	char size;
	char type[8];
	char noofattacks;
	char noofmagattacks;
	char attacks[5][4];
	char damplus;
	char castpercent;
	char runpercent;
	char surrenderpercent;
	char misslepercent;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	short spells[10];
	short items[6];
	short weapon;
	short iconid;
	short spellpoints;
	short exp;
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char guarding;
	char notonmenu;
	char beenattacked;
	char movement;
	char magtohit;
	char condition[40];
	char lr;
	char up;
	char attacknum;
	char bonusattack;
	short todoondeath;
	short maxspellpoints;
	char monname[40];
} MonsterRec33;

typedef struct {
	short frommonid;
	short traiter;
	short doorid;
	long x;
	long y;
} TodoQue33;

extern MonsterRec33 monster33[];
extern short nummon33;
extern TodoQue33 todoque33[20];
extern short todoqueindex;
extern short quetodo;
extern char doingque;
extern short lookupicontable[25][3];

extern void center_who(short who);
extern void showresults(short a, short b, short c_arg);
extern void bodyground(short who, short m);
extern void bodyfield(short who);
extern void killbody(short a, short idx);
extern short twixt(short val, short lo, short hi);

void destroymonster(short tt);
void emptyque(void);
short lookupicon(short iconid, short ident);
unsigned char *CtoPstr_glue(char *s);
char *PtoCstr_glue(unsigned char *s);
OSErr Gestalt_glue(OSType selector, long *response);
Size GetPtrSize_glue(Ptr p);
long NGetTrapAddress_glue(short trapNum, short tTyp);
OSErr PBControl_glue(ParmBlkPtr pb, Boolean async);
OSErr PBStatus_glue(ParmBlkPtr pb, Boolean async);
OSErr FSOpen_glue(StringPtr fileName, short vRefNum, short *refNum);
OSErr FSClose_glue(short refNum);
OSErr FSRead_glue(short refNum, long *count, Ptr buffPtr);
OSErr GetVInfo_glue(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes);
OSErr GetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo);
OSErr GetVol_glue(StringPtr volName, short *vRefNum);
OSErr SetVol_glue(StringPtr volName, short vRefNum);
OSErr SetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo);
OSErr GetEOF_glue(short refNum, long *logEOF);
OSErr SetFPos_glue(short refNum, short posMode, long posOff);
void SetSoundVol_glue(short level);
void GetSoundVol_glue(short *level);
void StringToNum_glue(StringPtr theString, long *theNum);
void NumToString_glue(long theNum, Str255 theString);
OSErr HandToHand_glue(Handle *theHndl);
void GetIndString_glue(Str255 theString, short strListID, short index);
OSErr FindFolder_glue(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID);

#include "destroymonster.c"
#include "emptyque.c"
#include "lookupicon.c"
#include "CtoPstr_glue.c"
#include "PtoCstr_glue.c"
#include "Gestalt_glue.c"
#include "GetPtrSize_glue.c"
#include "NGetTrapAddress_glue.c"
#include "PBControl_glue.c"
#include "PBStatus_glue.c"
#include "FSOpen_glue.c"
#include "FSClose_glue.c"
#include "FSRead_glue.c"
#include "GetVInfo_glue.c"
#include "GetFInfo_glue.c"
#include "GetVol_glue.c"
#include "SetVol_glue.c"
#include "SetFInfo_glue.c"
#include "GetEOF_glue.c"
#include "SetFPos_glue.c"
#include "SetSoundVol_glue.c"
#include "GetSoundVol_glue.c"
#include "StringToNum_glue.c"
#include "NumToString_glue.c"
#include "HandToHand_glue.c"
#include "GetIndString_glue.c"
#include "FindFolder_glue.c"
