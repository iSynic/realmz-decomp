/*
 * Realmz 3.3 CODE 14 Part A (Segment 1):
 *   beast, buildmonster, GWorldInit, HideMenuBar, ShowMenuBar
 *   (0x0004..0x133F, 4,924 bytes)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <QDOffscreen.h>
#include "realmz_globals.h"

/* 3.3 210-byte (0xD2) MonsterRecord */
typedef struct {
	unsigned char hd;      /* +0x00 */
	unsigned char bonus;   /* +0x01 */
	unsigned char dx;      /* +0x02 */
	unsigned char pict;    /* +0x03 */
	unsigned char movementmax; /* +0x04 */
	char ac;               /* +0x05 */
	char magres;           /* +0x06 */
	char pad07;            /* +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type[7];          /* +0x0A .. +0x10 */
	char pad11[3];         /* +0x11 .. +0x13 */
	char attacks[5][4];    /* +0x14 .. +0x27 */
	short damplus;         /* +0x28 .. +0x29 */
	char pad2a[4];         /* +0x2A .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	short money[3];        /* +0x3A .. +0x3F */
	char pad40[20];        /* +0x40 .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short iconid;          /* +0x62 .. +0x63 */
	short spellpoints;     /* +0x64 .. +0x65 */
	short maxspellpoints;  /* +0x66 .. +0x67 */
	short stamina;         /* +0x68 .. +0x69 */
	short staminamax;      /* +0x6A .. +0x6B */
	char pad6c[14];        /* +0x6C .. +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char up;               /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char padA5[3];         /* +0xA5 .. +0xA7 */
	short maxsp2;          /* +0xA8 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

/* 3.3 time struct (tm_yday at offset +14) */
typedef struct {
	short pad[7];
	short tm_yday;
} TymeStruct33;

extern MonsterRecord33 monpick;
extern MonsterRecord33 monster33[2];
extern TymeStruct33 tyme33;

extern short defaultfont;
extern CCrsrHandle sword;
extern char numchannel33;
extern char reducesound33;
extern MenuHandle gBeast;
extern short maxmonsters;
extern Boolean needdungeonupdate;
extern PixPatHandle base;
extern Rect backrect;
extern char monsterset;
extern short menupos[256];
extern char gotword[80];
extern short howhard;
extern short item_vssmall;
extern short item_vslarge;

extern PixPatHandle gHilite, gNeutral, gShadow;
extern GWorldPtr gBackWorld, gFloorWorld, gHWallsWorld, gVWallsWorld, gPillarsWorld;
extern PixMapHandle gBackPix, gFloorPix, gHWallsPix, gVWallsPix, gPillarsPix;
extern CGrafPtr savedPort33;
extern GDHandle savedDevice33;
extern Rect WALLDEST[14];
extern Rect WALL1[4], WALL2[4], WALL3[4], WALL4[4];
extern Rect VERTDEST[10];
extern Rect VERTSOURCE[3][10];
extern Rect PILLAR_RECT_SOURCE[4];
extern Rect LEFT_PILLAR_RECT[4];
extern Rect RIGHT_PILLAR_RECT[4];

extern short oldMBarHeight;
extern RgnHandle oldGrayRgn;

extern char *stub_PtoCstr(unsigned char *s);
extern unsigned char *stub_CtoPstr(char *s);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define PtoCstr stub_PtoCstr
#define CtoPstr stub_CtoPstr
#define GetIndString stub_GetIndString
#define NumToString stub_NumToString

extern void quiet(short ch);
extern void sound(short id);
extern void in(void);
extern void out(void);
extern void DialogStr(short item, StringPtr str);
extern void DialogNum(short item, short num);
extern void pict(short id, Rect r);
extern void getfilename(char *name);
extern void warn(short id);
extern void scratch2(short id);
extern void loaditem(short id);
extern void ploticon3(short id, Rect r);
extern short Rand(short n);
extern short randrange(short lo, short hi);
extern short combatsetup(short weapon, short a);

void beast(short who, short mode, short specific);
void buildmonster(short traiter);
void GWorldInit(void);
void HideMenuBar(void);
void ShowMenuBar(void);

/**************************** beast (CODE 14 + 0x0004, 2352B) ****************************/
void beast(short who, short mode, short specific)
{
	FILE *fp;
	short index, t;
	Str255 des;
	Boolean winjump = 0;
	GrafPtr oldport;
	long grow;

	GetPort(&oldport);
	fp = NULL;
	SetCCursor(sword);
	if (mode) winjump++;

	for (t = 0; t <= numchannel33; t++) quiet(t);
	if (!reducesound33) sound(133);

	templong = MaxMem(&grow);
	maxmonsters = CountMItems(gBeast);
	needdungeonupdate = TRUE;
	in();

	gGeneration = GetNewDialog(163 - 5 * winjump, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	BackPixPat(base);
	TextFont(defaultfont);
	ForeColor(yellowColor);

	if (winjump) {
		MoveWindow(gGeneration, backrect.left + 142, backrect.top + 40, FALSE);
		ShowWindow(gGeneration);
	} else {
		MoveWindow(gGeneration, backrect.left + 80, backrect.top + 333, FALSE);
		ShowWindow(gGeneration);
	}

	EraseRect(&gGeneration->portRect);
	DialogStr(42, (StringPtr)"\p");

	if (mode == 2) pict(154, itemRect);
	else pict(142, itemRect);

	if (mode == 1) {
		getfilename("Data MD");
		if (monsterset) {
			NumToString((long)monsterset, tempstr);
			PtoCstr(tempstr);
			strcat(filename, (char *)tempstr);
		}
		if ((fp = fopen(filename, "rb")) == NULL) {
			if (monsterset) {
				monsterset = 0;
				warn(102);
				goto out;
			} else {
				scratch2(4);
			}
		}
		if (specific) fseek(fp, (long)specific * sizeof(monpick), 0);
		else fseek(fp, (long)(menupos[who] - 1) * sizeof(monpick), 0);
		fread(&monpick, sizeof(monpick), 1, fp);
		fclose(fp);
		index = who;
	} else {
		monpick = monster33[who - 10];
	}

	if (mode) {
		for (t = 29; t < 42; t++) DialogStr(t, (StringPtr)"\p");
		for (t = 44; t < 49; t++) DialogStr(t, (StringPtr)"\p");
	}

backup:
	strcpy(gotword, monpick.monname);
	CtoPstr(gotword);
	DialogStr(7, (StringPtr)gotword);

	if (mode == 1) {
		getfilename("Data DES");
		if ((fp = fopen(filename, "rb")) == NULL) scratch2(5);
		if (specific) fseek(fp, (long)specific * 256, 0);
		else fseek(fp, (long)(menupos[index] - 1) * 256, 0);
		fread(&des, 256, 1, fp);
		fclose(fp);
		DialogStr(28, (StringPtr)des);
	}

	DialogStr(6, (StringPtr)"\p");
	if (monpick.size < 2) InsetRect(&itemRect, 16, 0);
	if ((monpick.size == 0) || (monpick.size == 2)) InsetRect(&itemRect, 0, 16);

	iconhand = GetCIcon(monpick.iconid);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	if (monpick.weapon > 0) {
		loaditem(monpick.weapon);
		for (t = 11; t < 23; t++) DialogStr(t, (StringPtr)"\p");
		DialogStr(8, (StringPtr)"\pVs. Sm/Md");
		DialogStr(9, (StringPtr)"\pVs. Large");
		DialogStr(10, (StringPtr)"\p");
		DialogNum(18, item_vssmall + monpick.damplus);
		DialogNum(19, item_vslarge + monpick.damplus);
		DialogNum(13, monpick.damplus + 1);
		DialogNum(14, monpick.damplus + 1);
	} else if (monpick.weapon) {
		DialogStr(8, (StringPtr)"\p    By");
		DialogStr(9, (StringPtr)"\pWeapon");
		DialogStr(10, (StringPtr)"\p   Type");
		for (t = 11; t < 23; t++) DialogStr(t, (StringPtr)"\p");
	} else {
		for (t = 0; t < 5; t++) {
			if (monpick.attacks[t][0]) {
				DialogNum(t + 13, monpick.attacks[t][0]);
				DialogNum(t + 18, monpick.attacks[t][1]);
				GetIndString(tempstr, 128, monpick.attacks[t][2] - 31);
				DialogStr(t + 8, tempstr);
			} else {
				DialogStr(t + 13, (StringPtr)"\p");
				DialogStr(t + 18, (StringPtr)"\p");
				DialogStr(t + 8, (StringPtr)"\p");
			}
		}
	}

	DialogStr(27, (StringPtr)"\pNo Special Attacks");
	for (t = 0; t < 5; t++) {
		if (monpick.attacks[t][3]) {
			GetIndString(tempstr, 137, monpick.attacks[t][3] + 1);
			DialogStr(27, tempstr);
		}
	}

	DialogNum(26, monpick.magres);
	DialogNum(43, monpick.hd);
	DialogNum(25, monpick.ac);
	DialogNum(24, monpick.movementmax);
	DialogNum(23, abs(monpick.condition[10]));

	if (mode) {
		GetDItem(gGeneration, 29, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 7; t++) {
			if (monpick.type[t]) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
		GetDItem(gGeneration, 36, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 6; t++) {
			if (monpick.immune[t]) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
		GetDItem(gGeneration, 44, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 5; t++) {
			if (monpick.save[t] < 0) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		if (mode != 1) goto out;
		if ((itemHit == 1) || (itemHit == 4)) goto out;
		if ((itemHit == 2) || (itemHit == 3)) {
			sound(141);
			ploticon3(135, buttonrect);
			if (itemHit == 3) index += 2;
			index--;
			if (index < 1) index = 1;
			if (index > maxmonsters) index = maxmonsters;

			getfilename("Data MD");
			if ((fp = fopen(filename, "rb")) == NULL) {
				monsterset = 0;
				warn(102);
				goto out;
			}
			if (specific) fseek(fp, (long)specific * sizeof(monpick), 0);
			else fseek(fp, (long)(menupos[index] - 1) * sizeof(monpick), 0);
			fread(&monpick, sizeof(monpick), 1, fp);
			fclose(fp);
			ploticon3(136, buttonrect);
			goto backup;
		}
	}

out:
	GetDItem(gGeneration, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	if (!reducesound33) sound(133);
	SetPort(oldport);
	DisposDialog(gGeneration);
	out();
}

/************************* buildmonster (CODE 14 + 0x0934, 700B) *************************/
void buildmonster(short traiter)
{
	short tempt;
	float tempfloat, multiply = 0;

	monpick.attacknum = 0;
	monpick.stamina = monpick.bonus;
	for (tempt = 0; tempt < (short)monpick.hd; tempt++) monpick.stamina += Rand(8);
	monpick.staminamax = monpick.stamina;
	if (traiter > -1) monpick.traiter = (char)traiter;
	monpick.lr = monpick.up = 0;
	monpick.ac += (Rand(3) - 2);
	monpick.dx += (Rand(3) - 2);
	if (monpick.dx < 1) monpick.dx = 1;

	temp = monpick.spellpoints / 10;
	monpick.spellpoints += randrange(-temp, temp);

	if (monpick.magres < 99) monpick.magres += (3 * howhard);
	for (tempt = 0; tempt < 6; tempt++) monpick.save[tempt] += 7 * howhard;
	monpick.ac -= (2 * howhard);
	monpick.dx += howhard;

	multiply = (1 + (howhard * 0.33));

	tempfloat = monpick.spellpoints;
	tempfloat *= multiply;
	monpick.spellpoints = tempfloat;
	monpick.maxsp2 = monpick.spellpoints;

	tempfloat = monpick.stamina;
	tempfloat *= multiply;
	monpick.stamina = tempfloat;

	if (monpick.stamina < 1) monpick.stamina = 1;
	monpick.stamina += (tyme33.tm_yday / (180 - (30 * howhard)));
	monpick.staminamax = monpick.stamina;

	if (monpick.weapon < 0) {
		monpick.weapon = monpick.items[0] = combatsetup(monpick.weapon, 0);
	}
}

/************************* GWorldInit (CODE 14 + 0x0BF0, 1736B) **************************/
void GWorldInit(void)
{
	PicHandle picture;

	gHilite = GetPixPat(128);
	gNeutral = GetPixPat(129);
	gShadow = GetPixPat(130);

	SetRect(&WALLDEST[0], -62, 45, 14, 102);
	SetRect(&WALLDEST[1], 14, 45, 90, 102);
	SetRect(&WALLDEST[2], 90, 45, 166, 102);
	SetRect(&WALLDEST[3], 166, 45, 242, 102);
	SetRect(&WALLDEST[4], 242, 45, 318, 102);

	SetRect(&WALLDEST[5], -16, 40, 80, 112);
	SetRect(&WALLDEST[6], 80, 40, 176, 112);
	SetRect(&WALLDEST[7], 176, 40, 272, 112);

	SetRect(&WALLDEST[8], -64, 32, 64, 128);
	SetRect(&WALLDEST[9], 64, 32, 192, 128);
	SetRect(&WALLDEST[10], 192, 32, 320, 128);

	SetRect(&WALLDEST[11], -160, 16, 32, 160);
	SetRect(&WALLDEST[12], 32, 16, 224, 160);
	SetRect(&WALLDEST[13], 224, 16, 416, 160);

	SetRect(&WALL1[0], 0, 0, 192, 144);
	SetRect(&WALL1[1], 128, 225, 320, 369);
	SetRect(&WALL1[2], 320, 0, 512, 144);
	SetRect(&WALL1[3], 448, 225, 640, 369);

	SetRect(&WALL2[0], 0, 144, 128, 240);
	SetRect(&WALL2[1], 192, 129, 320, 225);
	SetRect(&WALL2[2], 320, 144, 448, 240);
	SetRect(&WALL2[3], 512, 129, 640, 225);

	SetRect(&WALL3[0], 0, 240, 96, 312);
	SetRect(&WALL3[1], 224, 57, 320, 129);
	SetRect(&WALL3[2], 320, 240, 416, 312);
	SetRect(&WALL3[3], 544, 57, 640, 129);

	SetRect(&WALL4[0], 0, 312, 57, 369);
	SetRect(&WALL4[1], 244, 0, 320, 57);
	SetRect(&WALL4[2], 320, 312, 396, 369);
	SetRect(&WALL4[3], 564, 0, 640, 57);

	SetRect(&VERTDEST[0], 90, 45, 98, 102);
	SetRect(&VERTDEST[1], 158, 45, 166, 102);
	SetRect(&VERTDEST[2], 80, 40, 90, 112);
	SetRect(&VERTDEST[3], 166, 40, 176, 112);
	SetRect(&VERTDEST[4], 64, 32, 80, 128);
	SetRect(&VERTDEST[5], 176, 32, 192, 128);
	SetRect(&VERTDEST[6], 32, 16, 64, 160);
	SetRect(&VERTDEST[7], 192, 16, 224, 160);
	SetRect(&VERTDEST[8], 0, 0, 32, 192);
	SetRect(&VERTDEST[9], 224, 0, 256, 192);

	for (tt = 0; tt < 3; tt++) {
		for (t = 0; t < 10; t++) {
			VERTSOURCE[tt][t] = VERTDEST[t];
			OffsetRect(&VERTSOURCE[tt][t], 0, 192 * tt);
		}
		OffsetRect(&VERTSOURCE[tt][1], -60, 0);
		OffsetRect(&VERTSOURCE[tt][3], -60, 0);
		OffsetRect(&VERTSOURCE[tt][5], -60, 0);
		OffsetRect(&VERTSOURCE[tt][7], -60, 0);
		OffsetRect(&VERTSOURCE[tt][9], -60, 0);
	}

	SetRect(&PILLAR_RECT_SOURCE[0], 0, 0, 32, 150);
	SetRect(&PILLAR_RECT_SOURCE[1], 32, 0, 48, 96);
	SetRect(&PILLAR_RECT_SOURCE[2], 48, 0, 60, 72);
	SetRect(&PILLAR_RECT_SOURCE[3], 60, 0, 70, 57);

	SetRect(&LEFT_PILLAR_RECT[0], 16, 16, 48, 166);
	SetRect(&LEFT_PILLAR_RECT[1], 56, 32, 72, 128);
	SetRect(&LEFT_PILLAR_RECT[2], 74, 40, 86, 112);
	SetRect(&LEFT_PILLAR_RECT[3], 86, 45, 96, 102);

	SetRect(&RIGHT_PILLAR_RECT[0], 208, 16, 240, 166);
	SetRect(&RIGHT_PILLAR_RECT[1], 184, 32, 200, 128);
	SetRect(&RIGHT_PILLAR_RECT[2], 170, 40, 182, 112);
	SetRect(&RIGHT_PILLAR_RECT[3], 162, 45, 172, 102);

	GetGWorld(&savedPort33, &savedDevice33);

	picture = GetPicture(50);
	NewGWorld(&gBackWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gBackWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gBackPix = gBackWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	NewGWorld(&gFloorWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gFloorWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gFloorPix = gFloorWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	picture = GetPicture(51);
	NewGWorld(&gHWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gHWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gHWallsPix = gHWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	picture = GetPicture(52);
	NewGWorld(&gVWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gVWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gVWallsPix = gVWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	picture = GetPicture(55);
	NewGWorld(&gPillarsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gPillarsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gPillarsPix = gPillarsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	SetGWorld(savedPort33, savedDevice33);
}

/************************* HideMenuBar (CODE 14 + 0x12B8, 108B) **************************/
void HideMenuBar(void)
{
	Rect screenRect;
	RgnHandle desktopRgn;
	GDHandle mainDev;

	oldMBarHeight = MBarHeight;
	MBarHeight = 0;
	oldGrayRgn = NewRgn();
	CopyRgn(GrayRgn, oldGrayRgn);
	desktopRgn = NewRgn();
	mainDev = GetMainDevice();
	screenRect = (**mainDev).gdRect;
	RectRgn(desktopRgn, &screenRect);
	UnionRgn(oldGrayRgn, desktopRgn, GrayRgn);
	PaintOne(0L, oldGrayRgn);
}

/************************* ShowMenuBar (CODE 14 + 0x1324, 28B) ***************************/
void ShowMenuBar(void)
{
	MBarHeight = oldMBarHeight;
	SectRgn(oldGrayRgn, GrayRgn, GrayRgn);
	DrawMenuBar();
}
