/*
 * globals.c -- Global State, Constant Tables & Utility Helpers (PlayerPRO 5)
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x0834A..0x084A5, 0x08C7C..0x08CDB, 0x0CAC0).
 * 12 functions + constant tables. Pure C89.
 */

#include "PlayerPRO5.h"

/* Global active MADLibrary instance and hardware interrupt pointer */
MADLibrary *gMADLib = 0L;
MADLibrary *gPlugLib = 0L;
Ptr gAWACProc = 0L;

/* Octave-0 12-semitone base period table (from DATA 0 @ 0x7FFFFEA0) */
const unsigned long gMADNoteTab[12] = {
	27392UL, 25856UL, 24384UL, 23040UL,
	21696UL, 20480UL, 19328UL, 18240UL,
	17216UL, 16256UL, 15360UL, 14512UL
};

/* 64-entry vibrato sine lookup table (from DATA 0 @ 0x7FFFFEEC) */
const short gMADVibTab[64] = {
	   0,   50,  100,  149,  196,  241,  284,  325,
	 362,  396,  426,  452,  473,  490,  502,  510,
	 512,  510,  502,  490,  473,  452,  426,  396,
	 362,  325,  284,  241,  196,  149,  100,   50,
	   0,  -49,  -99, -148, -195, -240, -283, -324,
	-361, -395, -425, -451, -472, -489, -501, -509,
	-511, -509, -501, -489, -472, -451, -425, -395,
	-361, -324, -283, -240, -195, -148,  -99,  -49
};

/* -------------------------------------------------------------------------
 * File I/O wrappers (CODE 1 @ 0x0834A..0x08425)
 * ------------------------------------------------------------------------- */

short iFileOpenReadPermission(char *fName)
{
	short refNum;
	OSErr err;
	Str255 pName;
	short len;

	len = 0;
	while (fName[len] != '\0' && len < 255) {
		pName[len + 1] = (unsigned char)fName[len];
		len++;
	}
	pName[0] = (unsigned char)len;

	refNum = 0;
	err = FSOpen(pName, 0, &refNum);
	if (err != noErr) {
		return 0;
	}
	return refNum;
}

long iFileGetLength(short refNum)
{
	long fLen;

	fLen = 0;
	GetEOF(refNum, &fLen);
	return fLen;
}

OSErr iFileRead(long count, Ptr buf, short refNum)
{
	long ioCount;

	ioCount = count;
	return FSRead(refNum, &ioCount, buf);
}

OSErr iFileSeek(long offset, short refNum)
{
	return SetFPos(refNum, fsFromMark, offset);
}

OSErr iFileClose(short refNum)
{
	return FSClose(refNum);
}

/* -------------------------------------------------------------------------
 * Endianness no-op stubs (big-endian 68k native; CODE 1 @ 0x08426..0x08445)
 * ------------------------------------------------------------------------- */

void MADDebugStr(long *val)
{
	(void)val;
}

void MADDebugStr2(short *val)
{
	(void)val;
}

/* -------------------------------------------------------------------------
 * String & memory utilities (CODE 1 @ 0x08446..0x084A5, 0x08C7C..0x08CDB, 0x0CAC0)
 * ------------------------------------------------------------------------- */

void MADstrcpy(char *dst, const char *src)
{
	long i;

	i = 0;
	do {
		dst[i] = src[i];
		i++;
	} while (src[i - 1] != '\0');
}

short MADstrcmp(const char *s1, const char *s2)
{
	long i;

	i = 0;
	do {
		if (s1[i] != s2[i]) {
			return -1;
		}
		i++;
	} while (s2[i - 1] != '\0');
	return 0;
}

Ptr MADNewPtr(long size, MADLibrary *lib)
{
	if (lib != 0L && lib->sysMemory) {
		return NewPtrSys(size);
	}
	return NewPtr(size);
}

Ptr MADNewPtrClear(long size, MADLibrary *lib)
{
	if (lib != 0L && lib->sysMemory) {
		return NewPtrSysClear(size);
	}
	return NewPtrClear(size);
}

void MADCopyPStr(unsigned char *dst, const unsigned char *src)
{
	unsigned char len;
	short i;

	len = src[0];
	if (len < 221) {
		for (i = 0; i <= (short)len; i++) {
			dst[i] = src[i];
		}
	}
}
