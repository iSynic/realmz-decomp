/*
 * Realmz 3.3 CODE 12 (part 2: 0x1FBE..0x2D1B) - HUD Update, PixMap Buffers,
 * Sound/Music Driver, and Item Stats Display.
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

typedef struct {
	short ac;            /* +0x00 */
	short pad02;         /* +0x02 */
	short damage;        /* +0x04 */
	short pad06[24];     /* +0x06 .. +0x35 */
	short vssmall;       /* +0x36 */
	short pad38;         /* +0x38 */
	short heat;          /* +0x3A */
	short cold;          /* +0x3C */
	short electric;      /* +0x3E */
	short vsundead;      /* +0x40 */
	short vsdd;          /* +0x42 */
	short vsevil;        /* +0x44 */
} Item33;

typedef struct {
	char pad[1056];
} MADSpec33;

extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
pascal OSErr SetDepth33(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth33
extern pascal OSErr stub_Gestalt(OSType selector, long *response);
#define Gestalt stub_Gestalt
extern pascal OSErr stub_FSOpen(unsigned char *name, short vRefNum, short *refNum);
#define FSOpen stub_FSOpen
extern pascal OSErr stub_FSClose(short refNum);
#define FSClose stub_FSClose
extern pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
#define FSRead stub_FSRead
extern pascal OSErr stub_GetEOF(short refNum, long *logEOF);
#define GetEOF stub_GetEOF
extern pascal OSErr stub_SetVol(unsigned char *volName, short vRefNum);
#define SetVol stub_SetVol
extern pascal OSErr stub_GetFInfo(unsigned char *name, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_HGetVol(unsigned char *volName, short *vRefNum, long *dirID);
#define HGetVol stub_HGetVol

extern short incombat33;
extern short soundvol;
extern short currentplay;
extern short musictoggle[20];
extern unsigned short musictracks;
extern char revertgame;
extern char currentDepth;
extern char curchan, maxchan;
extern char nomusic, Stopmusic, nodispose;
extern char musicplaying;
extern char hasStereo, has16Bit, hasSndMgr3, hasASC;
extern char landtype33;
extern char incombat_flag;
extern char iteminfo33;
extern long compactResult;
extern OSType musicFileType;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2, musicmenu;
extern PicHandle gMainPic;
extern PixMapHandle gbuff1pm, gbuff2pm, gbuff3pm;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Handle sndhandle33[4];
extern short snderr33;
extern char *madHeaderPtr;
extern Rect iconrect33;
extern Item33 item33;

extern void warn(short id);
extern void delay(short ticks);
extern void string(short val);
extern void tickcheck(void);
extern void centerpict_2(short mode);
extern void updatefat(short a, short b, short c);
extern void updatetorch(void);
extern void drawparty(short mode);
extern void restoreback(void);
extern void updatepartyselect(void);
extern void stub_187_seg11(short who);
extern void stub_164_seg10(long v);
extern void MADStop(void);
extern void MADDisposeMusic(void);
extern void MADReset(void);
extern short MADInitDriver(short mode, long rate);
extern void MADConvertMOD(Ptr data, long len, MADSpec33 *spec);
extern void MADLoadSpec(MADSpec33 spec);
extern short MADLoadMADF(unsigned char *name);
extern void MADSetTracks(short tracks);
extern void MADStart(void);

void updatemain();
short allocbuffers(void);
void memout(void);
void initbuffers(void);
void quiet(short id);
void music(short mode, short song);
void selectmusic(void);
short sound(short id);
void showitemstats(void);

/****************************** updatemain (CODE 12 + 0x1FBE, 210B) **************************/
/* Changed in 3.3: calls selectmusic() after menu bar restore */
void updatemain(a, b)
char a;
char b;
{
	Rect r;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	selectmusic();
	SetPort(mainwin);
	TextFont(font);
	if (!b || needupdate) drawparty(0);
	else
	{
		restoreback();
		updatepartyselect();
	}
	if (!incombat33)
	{
		if (!a) centerpict_2(0);
		updatefat(1, 0, 0);
		r.top = 321;
		r.left = 0;
		r.bottom = 460;
		r.right = 640;
		DrawPicture(gMainPic, &r);
		updatetorch();
		tickcheck();
		stub_187_seg11(charselectnew);
		stub_164_seg10(0L);
		if (revertgame) return;
	}
	SetPort(mainwin);
}

/****************************** allocbuffers (CODE 12 + 0x2090, 428B) ************************/
/* Changed in 3.3: allocates pixel storage for 4 offscreen PixMaps (added gbuff1pm 640x96) */
short allocbuffers(void)
{
	Rect r;
	long w, h, sz;
	short rb, err;
	Ptr p;

	r = (*gthePixels)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gthePixels)->pixelSize * ((w + 15) / 16)) * 2);
	p = NewPtrClear((long)rb * h);
	err = MemError();
	if (!err)
	{
		(*gthePixels)->rowBytes = rb | 0x8000;
		(*gthePixels)->baseAddr = p;
	}
	else
	{
		memout();
	}

	r = (*gbuff1pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff1pm)->pixelSize * ((w + 15) / 16)) * 2);
	p = NewPtrClear((long)rb * h);
	err = MemError();
	if (!err)
	{
		(*gbuff1pm)->rowBytes = rb | 0x8000;
		(*gbuff1pm)->baseAddr = p;
	}
	else
	{
		memout();
	}

	r = (*gbuff2pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff2pm)->pixelSize * ((w + 15) / 16)) * 2);
	sz = (long)rb * h;
	p = NewPtrClear(sz);
	err = MemError();
	if (!err)
	{
		(*gbuff2pm)->rowBytes = rb | 0x8000;
		(*gbuff2pm)->baseAddr = p;
	}
	else
	{
		memout();
	}

	p = NewPtrClear(sz);
	err = MemError();
	if (!err)
	{
		(*gbuff3pm)->rowBytes = rb | 0x8000;
		(*gbuff3pm)->baseAddr = p;
	}
	else
	{
		memout();
	}
	return err;
}

/****************************** memout (CODE 12 + 0x223C, 50B) *******************************/
/* Fatal out-of-memory handler: shows warn(56), restores monitor depth, and exits */
void memout(void)
{
	warn(56);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	exit(0);
}

/**************************** initbuffers (CODE 12 + 0x226E, 868B) ***************************/
/* Changed in 3.3: configures 4 offscreen 8-bit Color QuickDraw PixMaps (added 640x96 gbuff1pm) */
void initbuffers(void)
{
	long unused;
	Rect r;
	register short err;

	r.top = 0;
	r.left = 0;
	r.right = 640;
	r.bottom = 320;
	gMainDevice = GetMainDevice();
	gthePixels = NewPixMap();
	gbuff1pm = NewPixMap();
	gbuff2pm = NewPixMap();
	gbuff3pm = NewPixMap();
	(**gthePixels).bounds = r;
	(**gthePixels).pixelSize = 8;

	r.top = 0;
	r.left = 0;
	r.right = 640;
	r.bottom = 96;
	(**gbuff1pm).bounds = r;
	(**gbuff1pm).pixelSize = 8;

	r.top = 0;
	r.left = 0;
	r.right = 320;
	r.bottom = 320;
	(**gbuff2pm).bounds = r;
	(**gbuff2pm).pixelSize = 8;
	(**gbuff3pm).bounds = r;
	(**gbuff3pm).pixelSize = 8;

	allocbuffers();

	gColorTable = (**(**gMainDevice).gdPMap).pmTable;
	err = HandToHand((Handle *)&gColorTable);
	if (err == noErr)
	{
		(**gColorTable).ctFlags = 0;
		for (err = 0; err <= (**gColorTable).ctSize; err++)
			(**gColorTable).ctTable[err].value = err;
		DisposHandle((Handle)(**gthePixels).pmTable);
		(**gthePixels).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff1pm).pmTable);
		(**gbuff1pm).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff2pm).pmTable);
		(**gbuff2pm).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff3pm).pmTable);
		(**gbuff3pm).pmTable = gColorTable;
	}
	else
		memout();

	(**gthePixels).pixelType = 0;
	(**gthePixels).cmpCount = 1;
	(**gthePixels).cmpSize = 8;
	(**gthePixels).packType = 0;
	(**gthePixels).packSize = 0;
	(**gthePixels).planeBytes = 0;
	(**gthePixels).pmVersion = 0;

	(**gbuff1pm).pixelType = 0;
	(**gbuff1pm).cmpCount = 1;
	(**gbuff1pm).cmpSize = 8;
	(**gbuff1pm).packType = 0;
	(**gbuff1pm).packSize = 0;
	(**gbuff1pm).planeBytes = 0;
	(**gbuff1pm).pmVersion = 0;

	(**gbuff2pm).pixelType = 0;
	(**gbuff2pm).cmpCount = 1;
	(**gbuff2pm).cmpSize = 8;
	(**gbuff2pm).packType = 0;
	(**gbuff2pm).packSize = 0;
	(**gbuff2pm).planeBytes = 0;
	(**gbuff2pm).pmVersion = 0;

	(**gbuff3pm).pixelType = 0;
	(**gbuff3pm).cmpCount = 1;
	(**gbuff3pm).cmpSize = 8;
	(**gbuff3pm).packType = 0;
	(**gbuff3pm).packSize = 0;
	(**gbuff3pm).planeBytes = 0;
	(**gbuff3pm).pmVersion = 0;

	HNoPurge((Handle)gthePixels);
	HNoPurge((Handle)gbuff1pm);
	HNoPurge((Handle)gbuff2pm);
	HNoPurge((Handle)gbuff3pm);
	HLock((Handle)gthePixels);
	HLock((Handle)gbuff1pm);
	HLock((Handle)gbuff2pm);
	HLock((Handle)gbuff3pm);
}

/****************************** quiet (CODE 12 + 0x25D2, 74B) ********************************/
/* Immediately quiets and flushes a Sound Manager channel */
void quiet(short id)
{
	SndCommand cmd;

	if (maxchan > -1);
	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	SndDoImmediate(sndchan[id], &cmd);
	cmd.cmd = flushCmd;
	SndDoImmediate(sndchan[id], &cmd);
}

/****************************** music (CODE 12 + 0x261C, 1012B) ******************************/
/* Added in 3.3: PlayerPRO/MADF/STrk background music driver initialization and playback */
void music(short mode, short song)
{
	long resp;
	long fsize;
	short refnum;
	short vref;
	long dirid;
	short err;
	Ptr buf;
	unsigned char fname[64];
	FInfo finfo;
	Str255 songname;
	MADSpec33 spec;
	unsigned char volname[68];
	NumVersion sndver;
	FILE *mfp;

	if (nomusic) return;
	if (Stopmusic) return;
	if (nodispose) return;

	if (musictoggle[song] && mode != 0)
	{
		if (!musicplaying) return;
		currentplay = 0;
		musicplaying = FALSE;
		MADStop();
		MADDisposeMusic();
		MADReset();
		return;
	}

	if (song != 0)
	{
		if (song == currentplay) return;
		GetIndString(songname, 140, song);
		PtoCstr(songname);
		mfp = fopen((char *)songname, "rb");
		if (!mfp) return;
		fclose(mfp);
		currentplay = song;
		CtoPstr((char *)songname);
	}

	if (mode == -2 && musicplaying)
	{
		musicplaying = FALSE;
		MADStop();
		MADDisposeMusic();
		MADReset();
	}

	compactResult = CompactMem(0);

	if (mode == 0)
	{
		Gestalt('hdwr', &resp);
		hasASC = (BitTst(&resp, 28) != 0);
		Gestalt('snd ', &resp);
		hasStereo = BitTst(&resp, 31);
		has16Bit = BitTst(&resp, 30);
		sndver = SndSoundManagerVersion();
		hasSndMgr3 = (sndver.majorRev > 2);

		if (hasStereo == 1 && has16Bit == 1)
		{
			if (hasSndMgr3)
			{
				if (MADInitDriver(4, 0x00040000L)) ExitToShell();
				return;
			}
			if (hasASC == 1)
			{
				if (MADInitDriver(2, 0x00040000L)) ExitToShell();
				return;
			}
			if (MADInitDriver(5, 0x00040000L)) ExitToShell();
			return;
		}
		else
		{
			if (hasSndMgr3)
			{
				if (MADInitDriver(3, 0x00040000L)) ExitToShell();
				return;
			}
			if (hasASC == 1)
			{
				if (MADInitDriver(1, 0x00040000L)) ExitToShell();
				return;
			}
		}
		return;
	}

	HGetVol(tempstr, &vref, &dirid);
	finfo.fdType = 'MADF';
	finfo.fdCreator = 'STrk';
	GetFInfo(songname, 0, &finfo);
	strcpy((char *)fname, (char *)songname);
	musicFileType = finfo.fdType;
	SetVol(0L, vref);

	if (musicFileType == 'STrk')
	{
		if (FSOpen(fname, 0, &refnum) != noErr) goto done;
		GetEOF(refnum, &fsize);
		buf = NewPtr(fsize);
		err = FSRead(refnum, &fsize, buf);
		FSClose(refnum);
		if (err != noErr) goto done;
		MADConvertMOD(buf, fsize, &spec);
		MADLoadSpec(spec);
		if (madHeaderPtr[0xDA6] != 4)
		{
			SysBeep(20);
			goto done;
		}
		DisposPtr(buf);
	}
	else if (musicFileType == 'MADF')
	{
		if (MADLoadMADF(fname) != 0) goto done;
	}
	else
	{
		goto done;
	}

	if ((unsigned char)madHeaderPtr[0xDA6] != musictracks)
	{
		musictracks = (unsigned char)madHeaderPtr[0xDA6];
		MADSetTracks(musictracks);
	}
	MADStart();
	musicplaying = TRUE;
	SetItem(musicmenu, 5, fname);
	CheckItem(musicmenu, 1, TRUE);

done:
	SetVol(0L, vref);
}

/****************************** selectmusic (CODE 12 + 0x2A10, 94B) **************************/
/* Added in 3.3: chooses ambient music track based on dungeon/land type */
void selectmusic(void)
{
	if (!incombat_flag)
	{
		if (indung)
			music(-2, 2);
		else
		{
			switch (landtype33)
			{
				case 0: music(-2, 1); break;
				case 3: music(-2, 4); break;
				case 4: music(-2, 3); break;
			}
		}
	}
}

/****************************** sound (CODE 12 + 0x2A6E, 332B) *******************************/
/* Changed in 3.3: per-channel sndhandle33[curchan] array with inline quiet/flush commands */
short sound(short id)
{
	SndCommand cmd;

	if (!soundvol || maxchan < 0)
	{
		if (id < 0) delay(20);
		return 0;
	}
	curchan++;
	if (curchan > maxchan) curchan = 0;
	HUnlock(sndhandle33[curchan]);
	sndhandle33[curchan] = GetResource('snd ', abs(id));
	HLock(sndhandle33[curchan]);
	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	snderr33 = SndDoImmediate(sndchan[curchan], &cmd);
	cmd.cmd = flushCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	snderr33 = SndDoImmediate(sndchan[curchan], &cmd);
	if (sndhandle33)
	{
		if (id > 0)
			SndPlay(sndchan[curchan], sndhandle33[curchan], TRUE);
		else
			SndPlay(sndchan[curchan], sndhandle33[curchan], FALSE);
		return 0;
	}
}

/****************************** showitemstats (CODE 12 + 0x2BBA, 354B) ***********************/
/* Added in 3.3: draws compact inline item damage/hit/AC summary below item icon */
void showitemstats(void)
{
	if (!iteminfo33) return;

	MoveTo(iconrect33.left + 34, iconrect33.top + 30);
	ForeColor(blackColor);
	TextSize(10);
	TextMode(1);
	TextFont(3);

	if (item33.vssmall > 0)
	{
		ForeColor(redColor);
		DrawString("\pDamage ");
		string(item33.damage + 1);
		DrawString("\p to ");
		string(item33.vssmall + item33.damage);
		if (item33.heat + item33.cold + item33.electric +
			item33.vsundead + item33.vsdd + item33.vsevil)
			DrawString("\p + Special  ");
		else
			DrawString("\p  ");
	}

	if (item33.damage > 0)
	{
		if (!item33.vssmall)
		{
			ForeColor(redColor);
			DrawString("\pDamage +");
			string(item33.damage);
			DrawString("\p  ");
		}
		ForeColor(blackColor);
		DrawString("\pHit +");
		string(item33.damage * 5);
		DrawString("\p%");
		DrawString("\p   ");
	}
	else if (item33.vssmall)
	{
		DrawString("\p  ");
	}

	if (item33.ac < 0)
	{
		ForeColor(blueColor);
		DrawString("\pAC ");
		string(item33.ac);
	}

	ForeColor(blackColor);
	TextFont(font);
	TextFace(0);
	TextSize(15);
	TextMode(0);
}
