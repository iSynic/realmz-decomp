/*
 * Realmz 2.0.4 -- mactraps_glue.c
 *
 * Pure C / inline-trap implementations of the small glue routines that
 * THINK C's MacTraps library provides in Realmz 2.0.4:
 *   CtoPstr, PtoCstr, GetIndString, NumToString, StringToNum,
 *   GetFInfo, SetFInfo, SetSoundVol, HandToHand, DIBadMount,
 *   plus PenPixPat and SetDepth inline traps.
 *
 * Allows linking a complete standalone Classic Mac application with only ANSI
 * (or MacTraps can be linked instead in the THINK C IDE).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Packages.h>
#include <Sound.h>

#undef GetIndString
#undef NumToString
#undef StringToNum
#undef GetFInfo
#undef SetFInfo
#undef SetSoundVol
#undef HandToHand
#undef DIBadMount
#undef PenPixPat
#undef SetDepth
#undef NGetTrapAddress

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

pascal void realmz_NumToString(long theNum, StringPtr theString)
{
	char buf[32];
	short len;
	sprintf(buf, "%ld", theNum);
	len = (short)strlen(buf);
	if (len > 255) len = 255;
	theString[0] = (unsigned char)len;
	BlockMove(buf, &theString[1], (long)len);
}

pascal void realmz_StringToNum(ConstStr255Param theString, long *theNum)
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
	/* Sound Manager volume (0..7) stored in low-memory SdVolume ($260) */
	*(unsigned char *)0x0260 = (unsigned char)(level & 7);
}

pascal OSErr realmz_HandToHand(Handle *theHndl)
{
#ifdef THINK_C
	OSErr err;
	if (!theHndl || !*theHndl) return nilHandleErr;
	asm {
		move.l	theHndl,a1
		move.l	(a1),a0
		dc.w	0xA9E1		/* _HandToHand */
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

pascal OSErr realmz_DIBadMount(Point where, long evtMessage)
{
	(void)where;
	(void)evtMessage;
	return noErr;
}

pascal void realmz_PenPixPat(PixPatHandle pp)
{
#ifdef THINK_C
	PenPixPat(pp);
#else
	(void)pp;
#endif
}

#ifdef THINK_C
pascal OSErr _realmz_SetDepthTrap(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x303C, 0x0A13, 0xAAA2};
#endif

pascal OSErr realmz_SetDepth(GDHandle gd, short depth, short whichFlags, short flags)
{
#ifdef THINK_C
	return _realmz_SetDepthTrap(gd, depth, whichFlags, flags);
#else
	(void)gd;
	(void)depth;
	(void)whichFlags;
	(void)flags;
	return noErr;
#endif
}

pascal long realmz_NGetTrapAddress(short trapNum, short tTyp)
{
#ifdef THINK_C
	long addr;
	if (tTyp == 0) {
		asm {
			move.w	trapNum,d0
			dc.w	0xA346		/* _GetOSTrapAddress */
			move.l	a0,addr
		}
	} else {
		asm {
			move.w	trapNum,d0
			dc.w	0xA746		/* _GetToolTrapAddress */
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
