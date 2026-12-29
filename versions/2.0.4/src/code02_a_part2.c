/*
 * Realmz 2.0.4 -- CODE 2 part A2 (0xA00228CA..0xA0023315) decompilation target.
 *
 * beast, bodyfield, bodyground.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString

/* 170-byte monster record with exact CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char pad07;             /* +0x07 */
	char traiter;           /* +0x08 */
	char size;              /* +0x09 */
	char type[7];           /* +0x0A .. +0x10 */
	char pad11_a;           /* +0x11 */
	char pad11_b;           /* +0x12 */
	char magres;            /* +0x13 */
	char attacks[5][4];     /* +0x14 .. +0x27 */
	char damplus;           /* +0x28 */
	char pad29_a;           /* +0x29 */
	char pad2a[4];          /* +0x2A .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad3a[26];         /* +0x3A .. +0x53 */
	short items[6];         /* +0x54 .. +0x5F */
	short weapon;           /* +0x60 .. +0x61 */
	short iconid;           /* +0x62 .. +0x63 */
	short pad64[2];         /* +0x64 .. +0x67 */
	short stamina;          /* +0x68 .. +0x69 */
	short staminamax;       /* +0x6A .. +0x6B */
	short underneath[2][2]; /* +0x6C .. +0x73 */
	char target;            /* +0x74 */
	char pad75;             /* +0x75 */
	char pad76;             /* +0x76 */
	char pad77;             /* +0x77 */
	char movement;          /* +0x78 */
	char pad79;             /* +0x79 */
	char condition[40];     /* +0x7A .. +0xA1 */
	char lr;                /* +0xA2 */
	char pad_a3;            /* +0xA3 */
	char pad_a4[6];         /* +0xA4 .. +0xA9 */
	char monname[40];       /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonRec2;

extern MonRec2 monster2[];
#define MON2 monster2
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))

extern short maxmonsters;
extern MonRec2 monpick;
extern short incombat_204;
#define incombat incombat_204
extern char reducesound_204, numchannel_204, needdungeonupdate_204;
extern Rect backrect;
extern MenuHandle gBeast;
extern short menupos[256];
extern char gotword[40];
extern long compact_grow;

extern void in(void);
extern void out(void);
extern void pict(short id, Rect r);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void getfilename(char *name);
extern void scratch2(short code);
extern void loaditem(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void quiet(short ch);
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

void beast(short who, short mode);
void bodyfield(short mon);
void bodyground();

/******************************** beast (CODE 2 + 0x28CA, 2036B) **********************/
/* Monster / Bestiary inspection dialog (DLOG 163 / 158) */
void beast(short who, short mode)
{
	FILE *fp;
	short index, t;
	char pad_local;
	Str255 des;
	Boolean winjump = 0;
	long grow;

	fp = NULL;
	SetCCursor(sword);
	if (mode) winjump++;
	for (t = 0; t <= numchannel_204; t++) quiet(t);
	if (!reducesound_204) sound(133);
	templong = MaxMem(&grow);
	maxmonsters = CountMItems(gBeast);
	needdungeonupdate_204 = 1;
	in();

	gGeneration = GetNewDialog(163 - 5 * winjump, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	TextFont(font);
	ForeColor(yellowColor);

	if (winjump) {
		MoveWindow(gGeneration, backrect.left + 142, backrect.top + 40, 0);
		ShowWindow(gGeneration);
	} else {
		MoveWindow(gGeneration, backrect.left + 80, backrect.top + 333, 0);
		ShowWindow(gGeneration);
	}

	DialogStr(42, (StringPtr)"\p");

	if (mode == 2) pict(154, itemRect);
	else pict(142, itemRect);

	if (mode == 1) {
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch2(4);
		fseek(fp, (long)(menupos[who] - 1) * sizeof(monpick), 0);
		fread(&monpick, sizeof(monpick), 1, fp);
		fclose(fp);
		index = who;
	} else {
		monpick = MON2[who - 10];
	}

	if (mode) {
		for (t = 29; t < 42; t++)
			DialogStr(t, (StringPtr)"\p");
	}

backup:
	strcpy(gotword, monpick.monname);
	CtoPstr(gotword);
	DialogStr(7, (StringPtr)gotword);

	if (mode == 1) {
		getfilename("Data DES");
		if ((fp = fopen(filename, "rb")) == NULL) scratch2(5);
		fseek(fp, (long)(menupos[index] - 1) * 256, 0);
		fread(&des, 256, 1, fp);
		fclose(fp);
		DialogStr(28, (StringPtr)des);
	}

	DialogStr(6, (StringPtr)"\p");

	if (monpick.size < 2) InsetRect(&itemRect, 16, 0);
	if ((monpick.size == 0) || (monpick.size == 2)) InsetRect(&itemRect, 0, 16);

	iconhand = 0L;
	iconhand = GetCIcon(monpick.iconid);
	if (!iconhand) iconhand = GetCIcon(131);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	if (monpick.weapon > 0) {
		loaditem(monpick.weapon);
		for (t = 11; t < 23; t++)
			DialogStr(t, (StringPtr)"\p");
		DialogStr(8, (StringPtr)"\pVs. Sm/Md");
		DialogStr(9, (StringPtr)"\pVs. Large");
		DialogStr(10, (StringPtr)"\p");
		DialogNum(18, ITEM_VSSMALL + monpick.damplus);
		DialogNum(19, ITEM_VSLARGE + monpick.damplus);
		DialogNum(13, monpick.damplus + 1);
		DialogNum(14, monpick.damplus + 1);
	} else if (monpick.weapon) {
		DialogStr(8, (StringPtr)"\p    By");
		DialogStr(9, (StringPtr)"\pWeapon");
		DialogStr(10, (StringPtr)"\p   Type");
		for (t = 11; t < 23; t++)
			DialogStr(t, (StringPtr)"\p");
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

	DialogStr(27, (StringPtr)"\pNo Special Atacks");
	for (t = 0; t < 5; t++) {
		if (monpick.attacks[t][3]) {
			GetIndString(tempstr, 137, monpick.attacks[t][3] + 1);
			DialogStr(27, tempstr);
		}
	}

	DialogNum(26, monpick.movementmax);
	DialogNum(43, monpick.f00);
	DialogNum(25, monpick.ac);
	DialogNum(24, monpick.hd);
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
			if ((fp = fopen(filename, "rb")) == NULL) scratch2(6);
			fseek(fp, (long)(menupos[index] - 1) * sizeof(monpick), 0);
			fread(&monpick, sizeof(monpick), 1, fp);
			fclose(fp);
			ploticon3(136, buttonrect);
			goto backup;
		}
	}
out:
	GetDItem(gGeneration, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	if (!reducesound_204) sound(133);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	out();
}

/******************************** bodyfield (CODE 2 + 0x30BE, 256B) *******************/
/* Restores underlying combat map tiles when a body leaves its square */
void bodyfield(short mon)
{
	char t, tt;

	if (mon > 9) {
		mon -= 10;
		for (t = 0; t < 2; t++) {
			for (tt = 0; tt < 2; tt++) {
				if (MON2[mon].underneath[t][tt])
					field[monpos[mon][0] + fieldx - 1 + t][monpos[mon][1] + fieldy - 1 + tt] = MON2[mon].underneath[t][tt];
			}
		}
	} else {
		field[pos[mon][0] + fieldx][pos[mon][1] + fieldy] = (unsigned char)c[mon].pad2_10;
	}
}

/******************************** bodyground (CODE 2 + 0x31BE, 344B) ******************/
/* Redraws underlying ground tile(s) beneath a character or monster */
void bodyground(body, where)
char body;
char where;
{
	char x, y;
	short t, tt;
	Rect groundrect;

	if (!incombat) return;
	SetPort(look);

	if (body > 9) {
		body -= 10;
		x = monpos[body][0] - 1;
		y = monpos[body][1] - 1;
		for (t = 0; t < 2; t++) {
			for (tt = 0; tt < 2; tt++) {
				if (MON2[body].underneath[t][tt]) {
					groundrect.top = 32 * (y + tt);
					groundrect.left = 32 * (x + t);
					groundrect.right = groundrect.left + 32;
					groundrect.bottom = groundrect.top + 32;
					fastplot(MON2[body].underneath[t][tt], groundrect, 0, where);
				}
			}
		}
	} else {
		groundrect.top = 32 * pos[body][1];
		groundrect.left = 32 * pos[body][0];
		groundrect.right = groundrect.left + 32;
		groundrect.bottom = groundrect.top + 32;
		fastplot((unsigned char)c[body].pad2_10, groundrect, 0, where);
	}
}
