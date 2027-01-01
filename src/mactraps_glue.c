/*
 * Realmz 4.1.2 -- mactraps_glue.c
 *
 * Pure C / inline-trap implementations of the small MacTraps glue routines
 * plus GammaFade compat routines (gama_setup, gama_set, ansi_gama_setup,
 * ansi_gama_dispose) so Realmz 3.3 links standalone with only ANSI.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Packages.h>
#include <Sound.h>

#ifndef RMZ_S32_DEFINED
#define RMZ_S32_DEFINED
#if defined(__LP64__) || defined(_LP64)
typedef int rmz_s32;
typedef unsigned int rmz_u32;
#else
typedef long rmz_s32;
typedef unsigned long rmz_u32;
#endif
#endif

#undef GetIndString
#undef NumToString
#undef StringToNum
#undef GetFInfo
#undef SetFInfo
#undef SetSoundVol
#undef GetSoundVol
#undef HandToHand
#undef DIBadMount
#undef FSOpen
#undef FSClose
#undef FSRead
#undef GetVInfo
#undef GetVol
#undef SetVol
#undef GetEOF
#undef SetFPos
#undef HGetVol
#undef HSetVol
#undef NGetTrapAddress
#undef GetPtrSize
#undef GetHandleSize
#undef Gestalt

unsigned char *CtoPstr(void *vp)
{
	char *s = (char *)vp;
	short len = 0;
	short i;
	while (s[len] && len < 255) len++;
	for (i = len; i > 0; i--) s[i] = s[i - 1];
	s[0] = (char)len;
	return (unsigned char *)s;
}

char *PtoCstr(void *vp)
{
	unsigned char *s = (unsigned char *)vp;
	short len = s[0];
	short i;
	for (i = 0; i < len; i++) s[i] = s[i + 1];
	s[len] = 0;
	return (char *)s;
}

pascal void realmz_GetIndString(StringPtr theString, short strListID, short index)
{
	Handle h;
	unsigned char *p;
	short count, i;

	theString[0] = 0;
	if (index < 1) return;
	h = GetResource('STR#', strListID);
	if (!h) return;
	HLock(h);
	p = (unsigned char *)*h;
	count = ((short)p[0] << 8) | p[1];
	p += 2;
	if (index <= count) {
		for (i = 1; i < index; i++) {
			p += 1 + p[0];
		}
		BlockMove(p, theString, (long)(1 + p[0]));
	}
	HUnlock(h);
}

pascal void realmz_NumToString(rmz_s32 theNum, StringPtr theString)
{
	char buf[32];
	short len;
	sprintf(buf, "%ld", theNum);
	len = (short)strlen(buf);
	if (len > 255) len = 255;
	theString[0] = (unsigned char)len;
	BlockMove(buf, &theString[1], (long)len);
}

pascal void realmz_StringToNum(ConstStr255Param theString, rmz_s32 *theNum)
{
	char buf[256];
	short len = theString[0];
	BlockMove(&theString[1], buf, (long)len);
	buf[len] = 0;
	*theNum = atol(buf);
}

pascal OSErr realmz_GetFInfo(ConstStr255Param fileName, short vRefNum, FInfo *fndrInfo)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.fileParam.ioNamePtr = (StringPtr)fileName;
	pb.fileParam.ioVRefNum = vRefNum;
	err = PBGetFInfoSync(&pb);
	if (err == noErr && fndrInfo) {
		*fndrInfo = pb.fileParam.ioFlFndrInfo;
	}
	return err;
}

pascal OSErr realmz_SetFInfo(ConstStr255Param fileName, short vRefNum, const FInfo *fndrInfo)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.fileParam.ioNamePtr = (StringPtr)fileName;
	pb.fileParam.ioVRefNum = vRefNum;
	err = PBGetFInfoSync(&pb);
	if (err != noErr) return err;
	if (fndrInfo) {
		pb.fileParam.ioFlFndrInfo = *fndrInfo;
	}
	return PBSetFInfoSync(&pb);
}

pascal void realmz_SetSoundVol(short level)
{
	*(unsigned char *)0x0260 = (unsigned char)(level & 7);
}

pascal void realmz_GetSoundVol(short *level)
{
	if (level) {
		*level = (short)(*(unsigned char *)0x0260 & 7);
	}
}

pascal OSErr realmz_HandToHand(Handle *theHndl)
{
#ifdef THINK_C
	OSErr err;
	if (!theHndl || !*theHndl) return nilHandleErr;
	asm {
		move.l	theHndl,a1
		move.l	(a1),a0
		dc.w	0xA9E1
		move.l	a0,(a1)
		move.w	d0,err
	}
	return err;
#else
	Handle src, dst;
	Size sz;
	if (!theHndl || !*theHndl) return nilHandleErr;
	src = *theHndl;
	sz = GetHandleSize(src);
	dst = NewHandle(sz);
	if (!dst) return MemError();
	BlockMove(*src, *dst, sz);
	*theHndl = dst;
	return noErr;
#endif
}

pascal OSErr realmz_DIBadMount(Point where, rmz_s32 evtMessage)
{
	(void)where;
	(void)evtMessage;
	return noErr;
}

pascal OSErr realmz_FSOpen(ConstStr255Param fileName, short vRefNum, short *refNum)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.ioParam.ioNamePtr = (StringPtr)fileName;
	pb.ioParam.ioVRefNum = vRefNum;
	pb.ioParam.ioPermssn = 0;
	err = PBOpenSync(&pb);
	if (refNum) *refNum = pb.ioParam.ioRefNum;
	return err;
}

pascal OSErr realmz_FSClose(short refNum)
{
	ParamBlockRec pb;
	memset(&pb, 0, sizeof(pb));
	pb.ioParam.ioRefNum = refNum;
	return PBCloseSync(&pb);
}

pascal OSErr realmz_FSRead(short refNum, rmz_s32 *count, void *buffPtr)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.ioParam.ioRefNum = refNum;
	pb.ioParam.ioBuffer = (Ptr)buffPtr;
	pb.ioParam.ioReqCount = count ? *count : 0L;
	err = PBReadSync(&pb);
	if (count) *count = pb.ioParam.ioActCount;
	return err;
}

pascal OSErr realmz_GetVInfo(short drvNum, StringPtr volName, short *vRefNum, rmz_s32 *freeBytes)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.volumeParam.ioNamePtr = volName;
	pb.volumeParam.ioVRefNum = drvNum;
	err = PBGetVInfoSync(&pb);
	if (err == noErr) {
		if (vRefNum) *vRefNum = pb.volumeParam.ioVRefNum;
		if (freeBytes) *freeBytes = (long)(unsigned short)pb.volumeParam.ioVFrBlk * (long)pb.volumeParam.ioVAlBlkSiz;
	}
	return err;
}

pascal OSErr realmz_GetVol(StringPtr volName, short *vRefNum)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.volumeParam.ioNamePtr = volName;
	err = PBGetVolSync(&pb);
	if (vRefNum) *vRefNum = pb.volumeParam.ioVRefNum;
	return err;
}

pascal OSErr realmz_SetVol(ConstStr255Param volName, short vRefNum)
{
	ParamBlockRec pb;
	memset(&pb, 0, sizeof(pb));
	pb.volumeParam.ioNamePtr = (StringPtr)volName;
	pb.volumeParam.ioVRefNum = vRefNum;
	return PBSetVolSync(&pb);
}

pascal OSErr realmz_GetEOF(short refNum, rmz_s32 *logEOF)
{
	ParamBlockRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.ioParam.ioRefNum = refNum;
	err = PBGetEOFSync(&pb);
	if (logEOF) *logEOF = (long)pb.ioParam.ioMisc;
	return err;
}

pascal OSErr realmz_SetFPos(short refNum, short posMode, rmz_s32 posOff)
{
	ParamBlockRec pb;
	memset(&pb, 0, sizeof(pb));
	pb.ioParam.ioRefNum = refNum;
	pb.ioParam.ioPosMode = posMode;
	pb.ioParam.ioPosOffset = posOff;
	return PBSetFPosSync(&pb);
}

pascal OSErr realmz_HGetVol(StringPtr volName, short *vRefNum, rmz_s32 *dirID)
{
	WDPBRec pb;
	OSErr err;
	memset(&pb, 0, sizeof(pb));
	pb.ioNamePtr = volName;
	err = PBHGetVolSync(&pb);
	if (err == noErr) {
		if (vRefNum) *vRefNum = pb.ioWDVRefNum;
		if (dirID) *dirID = pb.ioWDDirID;
	}
	return err;
}

pascal OSErr realmz_HSetVol(StringPtr volName, short vRefNum, rmz_s32 dirID)
{
	WDPBRec pb;
	memset(&pb, 0, sizeof(pb));
	pb.ioNamePtr = volName;
	pb.ioVRefNum = vRefNum;
	pb.ioWDDirID = dirID;
	return PBHSetVolSync(&pb);
}

short gama_setup(void)
{
	return 0;
}

void gama_set(GDHandle dev, short pct)
{
	(void)dev;
	(void)pct;
}

short ansi_gama_setup(void)
{
	return 0;
}

void ansi_gama_dispose(void)
{
}

pascal rmz_s32 realmz_NGetTrapAddress(short trapNum, short tTyp)
{
#ifdef THINK_C
	long addr;
	if (tTyp == 0) {
		asm {
			move.w	trapNum,d0
			dc.w	0xA346
			move.l	a0,addr
		}
	} else {
		asm {
			move.w	trapNum,d0
			dc.w	0xA746
			move.l	a0,addr
		}
	}
	return addr;
#else
	(void)trapNum;
	(void)tTyp;
	return 0L;
#endif
}

pascal Size realmz_GetPtrSize(Ptr p)
{
#ifdef THINK_C
	long sz;
	asm {
		movea.l	p,a0
		dc.w	0xA021
		tst.l	d0
		bpl.s	@ok
		moveq	#0,d0
	@ok:
		move.l	d0,sz
	}
	return sz;
#else
	(void)p;
	return 0L;
#endif
}

/* Added in Realmz 4.1.2 (CODE 15 + 0x3F34, 14B): _GetHandleSize glue */
pascal Size realmz_GetHandleSize(Handle h)
{
#ifdef THINK_C
	long sz;
	asm {
		movea.l	h,a0
		dc.w	0xA025
		tst.l	d0
		bpl.s	@ok
		moveq	#0,d0
	@ok:
		move.l	d0,sz
	}
	return sz;
#else
	(void)h;
	return 0L;
#endif
}

pascal OSErr realmz_Gestalt(OSType selector, rmz_s32 *response)
{
#ifdef THINK_C
	OSErr err;
	long resp = 0;
	asm {
		move.l	#0x0000A89F,d0
		dc.w	0xA746
		move.l	a0,-(sp)
		move.l	#0x0000A0AD,d0
		dc.w	0xA346
		cmpa.l	(sp)+,a0
		beq.s	@nogestalt
		move.l	selector,d0
		dc.w	0xA1AD
		move.l	a0,resp
		move.w	d0,err
		bra.s	@done
	@nogestalt:
		move.w	#-5550,err
	@done:
	}
	if (response) *response = resp;
	return err;
#else
	(void)selector;
	if (response) *response = 0L;
	return -5550;
#endif
}
