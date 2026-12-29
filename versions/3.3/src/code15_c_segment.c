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

/*********************** destroymonster (CODE 15 + 0x398C, 356B) *************************/
void destroymonster(short tt)
{
	short ttt, sz;
	Rect r;

	monster33[tt].stamina = 1;
	center_who(tt + 10);
	monster33[tt].stamina = 0;
	sz = monster33[tt].size;
	r.top = monpos[tt][1] * 32;
	r.left = monpos[tt][0] * 32;
	killmon++;
	monster33[tt].traiter = 0;
	monster33[tt].movement = 0;
	for (ttt = 0; ttt < 40; ttt++) monster33[tt].condition[ttt] = 0;

	r.bottom = r.top + 32;
	r.right = r.left + 32;

	if ((sz == 1) || (sz == 3)) r.top -= 32;
	if (sz > 1) r.left -= 32;

	SetPort(look);
	iconhand = 0L;
	iconhand = GetCIcon(2015 + sz);
	if (iconhand) {
		PlotCIcon(&r, iconhand);
		DisposCIcon(iconhand);
	}

	for (ttt = 1; ttt < 110; ttt++) {
		if (q[ttt] == (tt + 10)) q[ttt] = -1;
	}

	showresults(tt + 10, -14, tt + 10);
	bodyground(tt + 10, 0);
	bodyfield(tt + 10);

	for (ttt = 0; ttt < nummon33; ttt++) {
		if (monster33[ttt].target == tt) monster33[ttt].target = -1;
	}
}

/************************** emptyque (CODE 15 + 0x3AF0, 86B) *****************************/
void emptyque(void)
{
	short t;

	doingque = 1;
	for (t = 0; t < todoqueindex; t++) {
		if (todoque33[t].doorid) killbody(0, t + 1);
		todoque33[t].doorid = 0;
	}
	doingque = quetodo = todoqueindex = 0;
}

/************************* lookupicon (CODE 15 + 0x3B46, 74B) ****************************/
short lookupicon(short iconid, short ident)
{
	short lookloop;

	if (!ident) {
		for (lookloop = 0; lookloop < 25; lookloop++) {
			if (twixt(item.icon, lookupicontable[lookloop][0], lookupicontable[lookloop][1]))
				iconid = lookupicontable[lookloop][2];
		}
	}
	return iconid;
}

/************************* CtoPstr_glue (CODE 15 + 0x3B90, 28B) **************************/
unsigned char *CtoPstr_glue(char *s)
{
	char *p = s;
	char prev = 0, ch;

	do {
		ch = *p;
		*p++ = prev;
		prev = ch;
	} while (ch != 0);
	*s = (char)((p - s) - 1);
	return (unsigned char *)s;
}

/************************* PtoCstr_glue (CODE 15 + 0x3BAC, 26B) **************************/
char *PtoCstr_glue(unsigned char *s)
{
	unsigned short len = *s;
	unsigned char *p = s;

	while (len--) {
		*p = p[1];
		p++;
	}
	*p = 0;
	return (char *)s;
}

/************************* Gestalt_glue (CODE 15 + 0x3BC6, 526B) *************************/
OSErr Gestalt_glue(OSType selector, long *response)
{
	OSErr err;
	long resp;

	asm {
		move.l  #0x0000A89F, D0
		dc.w    0xA746
		move.l  A0, -(SP)
		move.l  #0x0000A0AD, D0
		dc.w    0xA346
		cmpa.l  (SP)+, A0
		beq.s   @nogestalt
		move.l  selector, D0
		dc.w    0xA1AD
		move.l  A0, resp
		move.w  D0, err
		bra.s   @done
	@nogestalt:
		move.w  #-5551, err
		clr.l   resp
	@done:
	}
	if (response) *response = resp;
	return err;
}

/*********************** GetPtrSize_glue (CODE 15 + 0x3DD4, 14B) *************************/
Size GetPtrSize_glue(Ptr p)
{
	Size sz;

	asm {
		movea.l p, A0
		dc.w    0xA021
		tst.l   D0
		bpl.s   @ok
		moveq   #0, D0
	@ok:
		move.l  D0, sz
	}
	return sz;
}

/******************** NGetTrapAddress_glue (CODE 15 + 0x3DE2, 20B) ***********************/
long NGetTrapAddress_glue(short trapNum, short tTyp)
{
	long addr;

	asm {
		move.w  trapNum, D0
		tst.w   tTyp
		beq.s   @ostrap
		dc.w    0xA746
		bra.s   @done
	@ostrap:
		dc.w    0xA346
	@done:
		move.l  A0, addr
	}
	return addr;
}

/************************ PBControl_glue (CODE 15 + 0x3DF6, 18B) *************************/
OSErr PBControl_glue(ParmBlkPtr pb, Boolean async)
{
	OSErr err;

	asm {
		movea.l pb, A0
		tst.b   async
		bne.s   @as
		dc.w    0xA004
		bra.s   @done
	@as:
		dc.w    0xA404
	@done:
		move.w  D0, err
	}
	return err;
}

/************************ PBStatus_glue (CODE 15 + 0x3E08, 18B) **************************/
OSErr PBStatus_glue(ParmBlkPtr pb, Boolean async)
{
	OSErr err;

	asm {
		movea.l pb, A0
		tst.b   async
		bne.s   @as
		dc.w    0xA005
		bra.s   @done
	@as:
		dc.w    0xA405
	@done:
		move.w  D0, err
	}
	return err;
}

/************************* FSOpen_glue (CODE 15 + 0x3E1A, 64B) ***************************/
OSErr FSOpen_glue(StringPtr fileName, short vRefNum, short *refNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioNamePtr = fileName;
	pb.ioParam.ioVRefNum = vRefNum;
	pb.ioParam.ioVersNum = 0;
	pb.ioParam.ioPermssn = 0;
	pb.ioParam.ioMisc = 0L;
	asm {
		lea     pb, A0
		moveq   #0x1A, D0
		dc.w    0xA060
		cmpi.w  #-50, D0
		bne.s   @done
		dc.w    0xA000
	@done:
		move.w  D0, err
	}
	*refNum = pb.ioParam.ioRefNum;
	return err;
}

/************************* FSClose_glue (CODE 15 + 0x3E5A, 26B) **************************/
OSErr FSClose_glue(short refNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	asm {
		lea     pb, A0
		dc.w    0xA001
		move.w  D0, err
	}
	return err;
}

/************************* FSRead_glue (CODE 15 + 0x3E74, 72B) ***************************/
OSErr FSRead_glue(short refNum, long *count, Ptr buffPtr)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	pb.ioParam.ioBuffer = buffPtr;
	pb.ioParam.ioReqCount = *count;
	pb.ioParam.ioPosMode = 0;
	pb.ioParam.ioPosOffset = 0;
	asm {
		lea     pb, A0
		dc.w    0xA002
		move.w  D0, err
	}
	*count = pb.ioParam.ioActCount;
	return err;
}

/************************ GetVInfo_glue (CODE 15 + 0x3EBC, 66B) **************************/
OSErr GetVInfo_glue(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes)
{
	HParamBlockRec pb;
	OSErr err;

	pb.volumeParam.ioNamePtr = volName;
	pb.volumeParam.ioVRefNum = drvNum;
	pb.volumeParam.ioVolIndex = 0;
	asm {
		lea     pb, A0
		dc.w    0xA207
		move.w  D0, err
	}
	*vRefNum = pb.volumeParam.ioVRefNum;
	*freeBytes = ((pb.volumeParam.ioVAlBlkSiz >> 9) * (unsigned short)pb.volumeParam.ioVFrBlk) << 9;
	return err;
}

/************************ GetFInfo_glue (CODE 15 + 0x3EFE, 54B) **************************/
OSErr GetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo)
{
	ParamBlockRec pb;
	OSErr err;

	pb.fileParam.ioNamePtr = fileName;
	pb.fileParam.ioVRefNum = vRefNum;
	pb.fileParam.ioFVersNum = 0;
	pb.fileParam.ioFDirIndex = 0;
	asm {
		lea     pb, A0
		dc.w    0xA00C
		move.w  D0, err
	}
	BlockMove(&pb.fileParam.ioFlFndrInfo, fndrInfo, 16L);
	return err;
}

/************************* GetVol_glue (CODE 15 + 0x3F34, 34B) ***************************/
OSErr GetVol_glue(StringPtr volName, short *vRefNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.volumeParam.ioNamePtr = volName;
	asm {
		lea     pb, A0
		dc.w    0xA014
		move.w  D0, err
	}
	*vRefNum = pb.volumeParam.ioVRefNum;
	return err;
}

/************************* SetVol_glue (CODE 15 + 0x3F56, 32B) ***************************/
OSErr SetVol_glue(StringPtr volName, short vRefNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.volumeParam.ioNamePtr = volName;
	pb.volumeParam.ioVRefNum = vRefNum;
	asm {
		lea     pb, A0
		dc.w    0xA015
		move.w  D0, err
	}
	return err;
}

/************************ SetFInfo_glue (CODE 15 + 0x3F76, 58B) **************************/
OSErr SetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo)
{
	ParamBlockRec pb;
	OSErr err;

	pb.fileParam.ioNamePtr = fileName;
	pb.fileParam.ioVRefNum = vRefNum;
	pb.fileParam.ioFVersNum = 0;
	pb.fileParam.ioFDirIndex = 0;
	asm {
		lea     pb, A0
		dc.w    0xA00C
	}
	BlockMove(fndrInfo, &pb.fileParam.ioFlFndrInfo, 16L);
	asm {
		lea     pb, A0
		dc.w    0xA00D
		move.w  D0, err
	}
	return err;
}

/************************* GetEOF_glue (CODE 15 + 0x3FB0, 34B) ***************************/
OSErr GetEOF_glue(short refNum, long *logEOF)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	asm {
		lea     pb, A0
		dc.w    0xA011
		move.w  D0, err
	}
	*logEOF = (long)pb.ioParam.ioMisc;
	return err;
}

/************************* SetFPos_glue (CODE 15 + 0x3FD2, 38B) **************************/
OSErr SetFPos_glue(short refNum, short posMode, long posOff)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	pb.ioParam.ioPosMode = posMode;
	pb.ioParam.ioPosOffset = posOff;
	asm {
		lea     pb, A0
		dc.w    0xA044
		move.w  D0, err
	}
	return err;
}

/*********************** SetSoundVol_glue (CODE 15 + 0x3FF8, 44B) ************************/
void SetSoundVol_glue(short level)
{
	ParamBlockRec pb;

	pb.cntrlParam.ioCRefNum = -4;
	pb.cntrlParam.csCode = 2;
	pb.cntrlParam.csParam[0] = level;
	asm {
		lea     pb, A0
		dc.w    0xA204
	}
}

/*********************** GetSoundVol_glue (CODE 15 + 0x4024, 6B) *************************/
void GetSoundVol_glue(short *level)
{
	short v;

	v = *(unsigned char *)0x0260 & 7;
	if (level) *level = v;
}

/*********************** StringToNum_glue (CODE 15 + 0x402A, 20B) ************************/
void StringToNum_glue(StringPtr theString, long *theNum)
{
	long n;

	asm {
		movea.l theString, A0
		move.w  #1, -(SP)
		dc.w    0xA9EE
		move.l  D0, n
	}
	*theNum = n;
}

/*********************** NumToString_glue (CODE 15 + 0x403E, 18B) ************************/
void NumToString_glue(long theNum, Str255 theString)
{
	asm {
		movea.l theString, A0
		move.l  theNum, D0
		clr.w   -(SP)
		dc.w    0xA9EE
	}
}

/*********************** HandToHand_glue (CODE 15 + 0x4050, 22B) *************************/
OSErr HandToHand_glue(Handle *theHndl)
{
	Handle h = *theHndl;
	OSErr err;

	asm {
		movea.l h, A0
		dc.w    0xA9E1
		move.l  A0, h
		move.w  D0, err
	}
	*theHndl = h;
	return err;
}

/********************** GetIndString_glue (CODE 15 + 0x4066, 70B) ************************/
void GetIndString_glue(Str255 theString, short strListID, short index)
{
	Handle h;
	unsigned char *p;
	unsigned short count, i;

	h = GetResource('STR#', strListID);
	theString[0] = 0;
	if (h && index > 0) {
		p = (unsigned char *)*h;
		count = *(unsigned short *)p;
		p += 2;
		if ((unsigned short)index <= count) {
			for (i = index - 1; i > 0; i--) p += *p + 1;
			BlockMove(p, theString, (long)(*p + 1));
		}
	}
}

/*********************** FindFolder_glue (CODE 15 + 0x40AC, 350B) ************************/
OSErr FindFolder_glue(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID)
{
	long resp;
	OSErr err;

	if ((Gestalt_glue('fold', &resp) == 0) && (resp & 1)) {
		asm {
			subq.l  #2, SP
			move.w  vRefNum, -(SP)
			move.l  folderType, -(SP)
			move.b  createFolder, -(SP)
			move.l  foundVRefNum, -(SP)
			move.l  foundDirID, -(SP)
			moveq   #0, D0
			dc.w    0xA823
			move.w  (SP)+, err
		}
		return err;
	}
	if ((folderType == 'macs') || (folderType == 'temp') || (folderType == 'pref') ||
		(folderType == 'extn') || (folderType == 'ctrl') || (folderType == 'amnu') ||
		(folderType == 'strt') || (folderType == 'prnt')) {
		HParamBlockRec pb;
		pb.volumeParam.ioNamePtr = 0L;
		pb.volumeParam.ioVRefNum = (vRefNum == -32768) ? *(short *)0x0A58 : vRefNum;
		pb.volumeParam.ioVolIndex = 0;
		asm {
			lea     pb, A0
			dc.w    0xA207
			move.w  D0, err
		}
		if (err == 0) {
			*foundVRefNum = pb.volumeParam.ioVRefNum;
			*foundDirID = pb.volumeParam.ioVFndrInfo[0];
			if (!(*foundDirID)) err = -43;
		}
		return err;
	}
	return -50;
}
