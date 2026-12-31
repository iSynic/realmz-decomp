/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 15 Part C
 * (destroymonster, emptyque, lookupicon, and 24 MacTraps Toolbox glues).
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

/* Core globals */
char killmon;
char monpos[40][2];
char q[60];
CIconHandle iconhand;
WindowPtr look;

ItemRecord item;
/* Realmz 3.3 CODE 15 Part C globals */
MonsterRec33 monster33[2];
short nummon33;
TodoQue33 todoque33[20];
short todoqueindex;
short quetodo;
char doingque;
short lookupicontable[25][3];

/* Cross-segment stubs */
void center_who(short who) {}
void showresults(short a, short b, short c_arg) {}
void bodyground(short who, short m) {}
void bodyfield(short who) {}
void killbody(short a, short idx) {}
short twixt(short val, short lo, short hi) { return 0; }

extern void destroymonster(short tt);
extern void emptyque(void);
extern short lookupicon(short iconid, short ident);
extern unsigned char *CtoPstr_glue(char *s);
extern char *PtoCstr_glue(unsigned char *s);
extern OSErr Gestalt_glue(OSType selector, long *response);
extern Size GetPtrSize_glue(Ptr p);
extern long NGetTrapAddress_glue(short trapNum, short tTyp);
extern OSErr PBControl_glue(ParmBlkPtr pb, Boolean async);
extern OSErr PBStatus_glue(ParmBlkPtr pb, Boolean async);
extern OSErr FSOpen_glue(StringPtr fileName, short vRefNum, short *refNum);
extern OSErr FSClose_glue(short refNum);
extern OSErr FSRead_glue(short refNum, long *count, Ptr buffPtr);
extern OSErr GetVInfo_glue(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes);
extern OSErr GetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo);
extern OSErr GetVol_glue(StringPtr volName, short *vRefNum);
extern OSErr SetVol_glue(StringPtr volName, short vRefNum);
extern OSErr SetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo);
extern OSErr GetEOF_glue(short refNum, long *logEOF);
extern OSErr SetFPos_glue(short refNum, short posMode, long posOff);
extern void SetSoundVol_glue(short level);
extern void GetSoundVol_glue(short *level);
extern void StringToNum_glue(StringPtr theString, long *theNum);
extern void NumToString_glue(long theNum, Str255 theString);
extern OSErr HandToHand_glue(Handle *theHndl);
extern void GetIndString_glue(Str255 theString, short strListID, short index);
extern OSErr FindFolder_glue(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID);

int main(void)
{
	long l = 0;
	short s = 0;
	Str255 st;
	FInfo fi;
	Handle h = 0L;

	destroymonster(0);
	emptyque();
	lookupicon(0, 0);
	CtoPstr_glue((char *)st);
	PtoCstr_glue(st);
	Gestalt_glue(0, &l);
	GetPtrSize_glue((Ptr)st);
	NGetTrapAddress_glue(0, 0);
	PBControl_glue(0L, 0);
	PBStatus_glue(0L, 0);
	FSOpen_glue(st, 0, &s);
	FSClose_glue(0);
	FSRead_glue(0, &l, (Ptr)st);
	GetVInfo_glue(0, st, &s, &l);
	GetFInfo_glue(st, 0, &fi);
	GetVol_glue(st, &s);
	SetVol_glue(st, 0);
	SetFInfo_glue(st, 0, &fi);
	GetEOF_glue(0, &l);
	SetFPos_glue(0, 0, 0);
	SetSoundVol_glue(0);
	GetSoundVol_glue(&s);
	StringToNum_glue(st, &l);
	NumToString_glue(0, st);
	HandToHand_glue(&h);
	GetIndString_glue(st, 0, 0);
	FindFolder_glue(0, 0, 0, &s, &l);
	return 0;
}
