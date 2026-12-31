/*
 * library.c -- MADLibrary 5 Initialization & External Format Plug-in Manager
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x0960E..0x09813, 0x0ADA0, 0x0CB04..0x0D3C7).
 * 16 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* -------------------------------------------------------------------------
 * Library Lifecycle (CODE 1 @ 0x0960E..0x096D1)
 * ------------------------------------------------------------------------- */

OSErr MADInitLibrary(char *PlugsFolderName, Boolean sysMemory)
{
	short i;

	if (sysMemory) {
		gMADLib = (MADLibrary *)NewPtrSysClear(sizeof(MADLibrary));
	} else {
		gMADLib = (MADLibrary *)NewPtrClear(sizeof(MADLibrary));
	}
	if (gMADLib == 0L) {
		return P5_ERR_MEM;
	}

	gMADLib->IDType = 'MADD';
	gMADLib->sysMemory = sysMemory;
	for (i = 0; i < 12; i++) {
		gMADLib->mytab[i] = gMADNoteTab[i];
	}

	MADInitPlugs(PlugsFolderName);
	return P5_NO_ERR;
}

OSErr MADDisposeLibrary(void)
{
	if (gMADLib != 0L) {
		MADClosePlugs();
		gMADLib->IDType = 'XXXX';
		DisposPtr((Ptr)gMADLib);
		gMADLib = 0L;
	}
	return P5_NO_ERR;
}

MADLibrary *MADGetPlugFolder(void)
{
	return gMADLib;
}

/* -------------------------------------------------------------------------
 * Public Music Identification & Loading Dispatch (CODE 1 @ 0x0978C..0x09813)
 * ------------------------------------------------------------------------- */

OSErr MADMusicIdentifyCString(char *type, char *fName)
{
	return MADPlugIdentify(type, fName);
}

OSErr MADLoadMusicFileCString(MADMusic **theMusic, const char *type, char *fName)
{
	if (MADstrcmp("MADH", type) == 0) {
		return MADLoadMusicFileInternal(theMusic, fName);
	}
	return MADPlugLoad(type, fName, theMusic);
}

/* -------------------------------------------------------------------------
 * Plug-in Resource Discovery & Invocation (CODE 1 @ 0x0CB04..0x0D3C7)
 * ------------------------------------------------------------------------- */

Handle MADFindPlugResource(OSType resType, short resID, MADLibrary *lib)
{
	Handle h;

	(void)lib;
	h = Get1Resource(resType, resID);
	if (h != 0L) {
		DetachResource(h);
	}
	return h;
}

OSErr MADCallPlug(short plugIdx, OSType order, char *fName, MADMusic *theMusic)
{
	PlugInfo *plug;
	OSErr err;
	char fNameCopy[256];
	char infoBuf[256];
	MADDriverSettings plugInit;
	short i;
	typedef OSErr (*PlugEntryProc)(OSType order, char *AlienFile, MADMusic *music,
	                               void *info, MADDriverSettings *init);
	PlugEntryProc proc;

	if (gPlugLib == 0L || gPlugLib->ThePlug == 0L) {
		return P5_ERR_NO_PLUG;
	}
	if (plugIdx < 0 || plugIdx >= gPlugLib->TotalPlug) {
		return P5_ERR_NO_PLUG;
	}

	plug = &gPlugLib->ThePlug[plugIdx];
	if (plug->hPlug == 0L || *plug->hPlug == 0L) {
		return P5_ERR_NO_PLUG;
	}

	for (i = 0; i < (short)sizeof(infoBuf); i++) {
		infoBuf[i] = 0;
	}
	for (i = 0; i < (short)sizeof(plugInit); i++) {
		((char *)&plugInit)[i] = 0;
	}
	plugInit.sysMemory = gPlugLib->sysMemory;

	i = 0;
	if (fName != 0L) {
		while (fName[i] != '\0' && i < 254) {
			fNameCopy[i] = fName[i];
			i++;
		}
	}
	fNameCopy[i] = '\0';

	HLock(plug->hPlug);
	proc = (PlugEntryProc)(*plug->hPlug);
	err = proc(order, fNameCopy, theMusic, infoBuf, &plugInit);
	HUnlock(plug->hPlug);
	return err;
}

OSErr MADPlugLoad(const char *type, char *fName, MADMusic **theMusic)
{
	short i;
	OSErr err;

	if (gPlugLib == 0L || gPlugLib->ThePlug == 0L) {
		return P5_ERR_NO_PLUG;
	}
	for (i = 0; i < gPlugLib->TotalPlug; i++) {
		if (MADstrcmp(type, gPlugLib->ThePlug[i].type) == 0) {
			*theMusic = (MADMusic *)MADNewPtrClear(sizeof(MADMusic), gPlugLib);
			if (*theMusic == 0L) {
				return P5_ERR_MEM;
			}
			err = MADCallPlug(i, 'IMPL', fName, *theMusic);
			if (err != P5_NO_ERR) {
				DisposPtr((Ptr)*theMusic);
				*theMusic = 0L;
			}
			return err;
		}
	}
	return P5_ERR_NO_PLUG;
}

OSErr MADTestMADHFile(char *fName)
{
	short refNum;
	char sig[10];
	OSErr err;

	refNum = iFileOpenReadPermission(fName);
	if (refNum == 0) {
		return P5_ERR_MEM;
	}
	iFileRead(10L, sig, refNum);
	if (sig[0] == 'M' && sig[1] == 'A' && sig[2] == 'D' && sig[3] == 'H') {
		err = P5_NO_ERR;
	} else {
		err = P5_ERR_MEM;
	}
	iFileClose(refNum);
	return err;
}

OSErr MADPlugIdentify(char *type, char *fName)
{
	short refNum;
	long fLen;
	short i;
	OSErr err;

	MADstrcpy(type, "!!!!");
	refNum = iFileOpenReadPermission(fName);
	if (refNum == 0) {
		return P5_ERR_MEM;
	}
	fLen = iFileGetLength(refNum);
	iFileClose(refNum);
	if (fLen < 100L) {
		return P5_ERR_TOO_SMALL;
	}

	if (MADTestMADHFile(fName) == P5_NO_ERR) {
		MADstrcpy(type, "MADH");
		return P5_NO_ERR;
	}

	if (gPlugLib != 0L && gPlugLib->ThePlug != 0L) {
		for (i = 0; i < gPlugLib->TotalPlug; i++) {
			err = MADCallPlug(i, 'TEST', fName, 0L);
			if (err == P5_NO_ERR) {
				MADstrcpy(type, gPlugLib->ThePlug[i].type);
				return P5_NO_ERR;
			}
		}
	}

	MADstrcpy(type, "!!!!");
	return P5_ERR_NO_PLUG;
}

Boolean MADPlugAvailable(const char *type)
{
	short i;

	if (MADstrcmp(type, "MADH") == 0) {
		return true;
	}
	if (gPlugLib == 0L || gPlugLib->ThePlug == 0L) {
		return false;
	}
	for (i = 0; i < gPlugLib->TotalPlug; i++) {
		if (MADstrcmp(type, gPlugLib->ThePlug[i].type) == 0) {
			return true;
		}
	}
	return false;
}

void MADScanPlugFolder(long dirID, short vRefNum, MADLibrary *lib)
{
	CInfoPBRec cpb;
	Str255 fName;
	short idx;
	short refNum;
	OSErr err;

	idx = 1;
	for (;;) {
		cpb.hFileInfo.ioNamePtr = fName;
		cpb.hFileInfo.ioVRefNum = vRefNum;
		cpb.hFileInfo.ioFDirIndex = idx;
		cpb.hFileInfo.ioDirID = dirID;
		err = PBGetCatInfoSync(&cpb);
		if (err != noErr) {
			break;
		}
		if ((cpb.hFileInfo.ioFlAttrib & 0x10) == 0) {
			refNum = HOpenResFile(vRefNum, dirID, fName, fsRdPerm);
			if (refNum != -1) {
				MADLoadPlugResources(refNum, lib);
				CloseResFile(refNum);
			}
		}
		idx++;
	}
}

void MADSearchPlugFiles(short vRefNum, long dirID, unsigned char *folderName)
{
	CInfoPBRec cpb;
	OSErr err;

	cpb.dirInfo.ioNamePtr = folderName;
	cpb.dirInfo.ioVRefNum = vRefNum;
	cpb.dirInfo.ioFDirIndex = 0;
	cpb.dirInfo.ioDrDirID = dirID;
	err = PBGetCatInfoSync(&cpb);
	if (err == noErr && (cpb.dirInfo.ioFlAttrib & 0x10) != 0) {
		MADScanPlugFolder(cpb.dirInfo.ioDrDirID, vRefNum, gPlugLib);
	}
}

static void MADLoadOnePlugResource(short resID, MADLibrary *lib)
{
	Handle hCode;
	Handle hStr;
	Str255 tmp;
	PlugInfo *plug;

	if (lib == 0L || lib->ThePlug == 0L || lib->TotalPlug >= P5_MAX_PLUGS) {
		return;
	}
	hCode = MADFindPlugResource('CODE', resID, lib);
	if (hCode == 0L) {
		return;
	}
	hStr = Get1Resource('STR#', resID);
	if (hStr == 0L) {
		DisposHandle(hCode);
		return;
	}

	plug = &lib->ThePlug[lib->TotalPlug];
	HGetVol(0L, &plug->file.vRefNum, &plug->file.parID);
	MADCopyPStr(plug->file.name, (const unsigned char *)"\pRsrcPlugSys");
	plug->hPlug = hCode;
	plug->resID = resID;

	GetIndString(tmp, resID, 1);
	if (tmp[0] >= 4) {
		plug->type[0] = (char)tmp[1];
		plug->type[1] = (char)tmp[2];
		plug->type[2] = (char)tmp[3];
		plug->type[3] = (char)tmp[4];
	}
	plug->type[4] = '\0';

	GetIndString(tmp, resID, 2);
	plug->mode = (tmp[0] > 0) ? (char)tmp[1] : 0;

	GetIndString(plug->MenuName, resID, 3);
	GetIndString(plug->AuthorString, resID, 4);

	ReleaseResource(hStr);
	lib->TotalPlug++;
}

void MADLoadPlugResources(short refNum, MADLibrary *lib)
{
	short i;

	(void)refNum;
	if (lib == 0L || lib->ThePlug == 0L) {
		return;
	}

	/* External Plugs/ files store their 68k CODE + STR# metadata at resource ID 1000 */
	MADLoadOnePlugResource(1000, lib);

	/* Embedded app-fork plug-ins use resource IDs 5000..5039 */
	for (i = 0; i < P5_MAX_PLUGS; i++) {
		MADLoadOnePlugResource((short)(5000 + i), lib);
	}
}

void MADInitPlugs(char *folderName)
{
	short vRefNum;
	long dirID;
	Str255 pFolder;
	short len;

	gPlugLib = MADGetPlugFolder();
	if (gPlugLib == 0L) {
		return;
	}
	HGetVol(0L, &vRefNum, &dirID);
	gPlugLib->ThePlug = (PlugInfo *)MADNewPtr(
		(long)P5_MAX_PLUGS * (long)sizeof(PlugInfo), gPlugLib);
	gPlugLib->TotalPlug = 0;

	if (folderName != 0L && folderName[0] != '\0') {
		len = 0;
		while (folderName[len] != '\0' && len < 255) {
			pFolder[len + 1] = (unsigned char)folderName[len];
			len++;
		}
		pFolder[0] = (unsigned char)len;
		MADSearchPlugFiles(vRefNum, dirID, pFolder);
	}
	HSetVol(0L, vRefNum, dirID);
	MADLoadPlugResources(CurResFile(), gPlugLib);
}

void MADClosePlugs(void)
{
	short i;

	if (gPlugLib == 0L || gPlugLib->ThePlug == 0L) {
		return;
	}
	for (i = 0; i < gPlugLib->TotalPlug; i++) {
		if (gPlugLib->ThePlug[i].hPlug != 0L) {
			DisposHandle(gPlugLib->ThePlug[i].hPlug);
			gPlugLib->ThePlug[i].hPlug = 0L;
		}
	}
	DisposPtr((Ptr)gPlugLib->ThePlug);
	gPlugLib->ThePlug = 0L;
	gPlugLib->TotalPlug = 0;
}
