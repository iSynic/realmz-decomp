/*
 * Realmz 1.2.2 - CODE 10 Part A (Functions 1-6: 0x0004..0x1406).
 *
 * Spell info HUD & dialog display, character stats sheet, combat target
 * markers, spell selection dialog, and spell visual effects.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *dst, char *src, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern Rect spellrect2;
extern Rect bigspellrect;
extern Rect bodyrect;
extern BitMap gmaps;
extern short itemused;
extern char target[20][2];
extern MonsterRecord monpick;

extern void string(short val);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void fastplot(short tile, Rect r, short a, short b);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void updatechar(short who, short mode);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void downbutton();
extern void upbutton();

void showspellinfo(void);
void ShowStats(void);
void showtargets_10();
void spelllist();
void spelleffect(short who);
void spellinfoupdate(void);

/****************************** showspellinfo (CODE 10 + 0x0004, 396B) ****************************/
void showspellinfo(void)
{
	short tempint;

	spellrect2 = spellrect;
	tempint = 10000;
	switch (spellinfo[23]) {
	case 5:
		if (spellinfo[24])
			tempint = 9999 + spellinfo[24];
		else
			tempint = 10215;
		break;
	case 9:
		tempint = 10211;
		break;
	case 10:
		tempint = 10210;
		break;
	case 11:
		tempint = 10212;
		break;
	case 6:
		tempint = 10213;
		break;
	case 4:
		tempint = 9999 + powerlevel;
		break;
	case 3:
		tempint = 9999 + spellinfo[24];
		break;
	case 7:
		tempint = 10214;
		break;
	}
	if (spellinfo[25] == 58)
		tempint = 10013 + spellinfo[24];

	SetPort(mainwin);
	BackColor(whiteColor);
	iconhand = 0L;
	iconhand = GetCIcon(tempint);
	if (iconhand) {
		PlotCIcon(&spellrect, iconhand);
		CopyBits(&(**iconhand).iconBMap, &gmaps,
			&(**iconhand).iconPMap.bounds, &bigspellrect, 0, 0L);
		DisposeCIcon(iconhand);
	}
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	TextSize(14);
	MoveTo(369, 402);

	itemused = 0;
	GetIndString(tempstr, 1000 * (castcaste + 1) + castlevel, castnum + 1);
	DrawString(tempstr);
	TextMode(1);
	TextSize(16);
	ForeColor(redColor);
	MoveTo(548, 385);
	string(powerlevel);
}

/****************************** ShowStats (CODE 10 + 0x01A2, 1286B) ****************************/
void ShowStats(void)
{
	short t;
	char conditionindex = 0;
	char special[50], specialindex;

	gCurrent = gGeneration;
	SetPort(gGeneration);
	TextSize(20);
	TextFace(bold);
	TextFont(font);
	RGBForeColor(&cyancolor);
	DialogNum(19, characterl.st + characterl.magst);
	DialogNum(20, characterl.in);
	DialogNum(21, characterl.wi);
	DialogNum(22, characterl.de);
	DialogNum(23, characterl.co + characterl.magco);
	DialogNum(24, characterl.lu);
	DialogNum(25, characterl.ch + characterl.maglu);
	DialogNum(26, characterl.movementmax + characterl.movebonus);
	templong = characterl.age / 365;
	DialogNumLong(71, templong);

	TextSize(14);
	GetIndString(tempstr, 900 + characterl.caste, characterl.level);
	DialogStr(33, tempstr);
	TextSize(20);
	ForeColor(yellowColor);
	DialogNum(64, characterl.money[0]);
	DialogNum(65, characterl.money[1]);
	DialogNum(66, characterl.money[2]);

	TextSize(16);
	DialogNumLong(45, *(long *)characterl.pad5_44);
	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(46, tempstr);
	GetIndString(tempstr, 129, characterl.race);
	DialogStr(47, tempstr);
	GetIndString(tempstr, 130, characterl.pad3c_b);
	DialogStr(48, tempstr);
	if (characterl.gender == 1)
		DialogStr(49, "\pMale");
	else
		DialogStr(49, "\pFemale");

	TextSize(20);
	DialogNum(50, characterl.load);
	DialogNum(51, characterl.loadmax);
	DialogNum(34, characterl.missile);
	DialogNum(35, characterl.dodge);
	DialogNum(36, characterl.pad0c);

	RGBForeColor(&cyancolor);
	DialogNum(32, characterl.level);
	for (t = 0; t < 8; t++)
		DialogNum(t + 37, characterl.save[t]);

	CtoPstr(characterl.name);
	DialogStr(67, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);

	RGBForeColor(&cyancolor);
	DialogNum(52, characterl.damage);
	DialogNum(53, characterl.tohit);

	if (characterl.spellpointsmax) {
		DialogNum(54, characterl.spellpoints);
		DialogNum(55, characterl.spellpointsmax);
	} else {
		DialogStr(54, "\p");
		DialogStr(55, "\p");
	}
	DialogNum(56, characterl.stamina);
	DialogNum(57, characterl.staminamax);
	DialogNum(58, characterl.ac);
	DialogNum(59, characterl.magres);

	TextSize(13);
	ForeColor(yellowColor);
	specialindex = 0;
	for (t = 0; t < 4; t++)
		DialogStr(60 + t, "\p");
	for (t = 0; t < 12; t++) {
		if (characterl.special[t]) {
			if (characterl.special[t] > 0)
				strcpy(special, "+ ");
			else
				strcpy(special, "");
			NumToString(characterl.special[t], tempstr);
			PtoCstr(tempstr);
			strncat(special, (char *)tempstr, 3);
			GetIndString(tempstr, 132, t + 1);
			PtoCstr(tempstr);
			strncat(special, (char *)tempstr, 45);
			CtoPstr(special);
			DialogStr(60 + specialindex++, (unsigned char *)special);
		}
	}
	TextSize(14);
	for (t = 0; t < 5; t++)
		DialogStr(27 + t, "\p");
	for (t = 0; t < 40; t++) {
		if (characterl.condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(27 + conditionindex++, tempstr);
			if (conditionindex == 5)
				return;
		}
	}
}

/****************************** showtargets_10 (CODE 10 + 0x06A8, 442B) ****************************/
void showtargets_10(where)
char where;
{
	if (spellinfo[23] > 1)
		return;
	if (!targetnum)
		return;
	SetPort(look);

	for (t = 0; t < targetnum; t++) {
		if (target[t][1] == 1) {
			icon.top = 32 * pos[target[t][0]][1];
			icon.left = 32 * pos[target[t][0]][0];
		} else if (target[t][1] == 2) {
			icon.top = 32 * monpos[target[t][0] - 10][1];
			icon.left = 32 * monpos[target[t][0] - 10][0];
			size = monster[target[t][0] - 10].size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		} else if (target[t][0] != -1) {
			icon.top = 32 * (target[t][1] - fieldy);
			icon.left = 32 * (target[t][0] - fieldx);
			size = monpick.size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		}
		icon.bottom = icon.top + 32;
		icon.right = icon.left + 32;
		fastplot(5, icon, 36, where);
	}
}

/****************************** spelllist (CODE 10 + 0x0862, 1690B) ****************************/
/* Spell selection dialog (1.2.2 spellselect.c) */
void spelllist(lockflag)
Boolean lockflag;
{
	short spelllevel, oldlevel;
	short oldhit, t;
	Rect light;
	DialogPtr spellwin;
	CharRecord lock;
	Boolean skiptest;

	sound(3000);
	oldlevel = 0;
	lock = characterl;
	spellwin = GetNewDialog(135, 0L, (WindowPtr)-1L);
	DrawDialog(spellwin);
	SetPort(spellwin);
	gCurrent = spellwin;
	ForeColor(yellowColor);
	DialogStr(34, "\p");
	ploticon3(characterl.portrait, itemRect);
	TextSize(20);
	TextFont(font);
	CtoPstr(characterl.name);
	DialogStr(33, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);
	TextSize(12);
	TextFont(0);

	for (t = 0; t < 7; t++)
		DialogNum(24 + t, characterl.pad3b[t]);

	spelllevel = 0;
	oldhit = 10;
	GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
	SetIText(itemHandle, "\p");
	pict(131, light);
	DialogStr(37, "\p");
	GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
	pict(130, itemRect);
	GetDItem(spellwin, 2, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

	gQuit = FALSE;
	light.top += 3;
	light.left = 152;
	light.right = 161;
	light.bottom = light.top + 9;
	DialogStr(36, "\p");

	for (t = 0; t < 12; t++) {
		GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.top--;
		if (characterl.spellbook[spelllevel][t]) {
			DrawPicture(picLightGreen, &light);
			downbutton(FALSE);
			if (lockflag)
				DrawPicture(picLightRed, &light);
		} else {
			upbutton(FALSE);
			ForeColor(yellowColor);
		}
		GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, t + 1);
		DialogStr(10 + t, tempstr);
		light.top += 17;
		light.bottom += 17;
	}

	while (!gQuit) {
over:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(spellwin, itemHit, &itemType, &itemHandle, &buttonrect);
		if ((itemHit == 1) || (itemHit == 32)) {
			for (t = 0; t < 7; t++) {
				if (characterl.pad3b[t]) {
					sound(6000);
					goto over;
				}
			}
			ploticon3(129, buttonrect);
			goto out;
		}
		if ((itemHit < 9) && (itemHit > 1)) {
			GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
			pict(130, itemRect);
			downbutton(FALSE);
			sound(137);
			spelllevel = itemHit - 2;
			GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
			pict(131, light);
			light.top += 2;
			light.bottom = light.top + 9;
			light.left = 152;
			light.right = 161;
			ForeColor(yellowColor);
			for (t = 0; t < 12; t++) {
				GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
				buttonrect.left -= 2;
				buttonrect.top--;
				if (characterl.spellbook[spelllevel][t])
					downbutton(FALSE);
				else {
					upbutton(FALSE);
					ForeColor(yellowColor);
				}
				if ((lock.spellbook[spelllevel][t]) && (lockflag))
					DrawPicture(picLightRed, &light);
				else if (characterl.spellbook[spelllevel][t])
					DrawPicture(picLightGreen, &light);
				light.top += 17;
				light.bottom += 17;
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, t + 1);
				DialogStr(10 + t, tempstr);
			}
		}
		if ((itemHit > 9) && (itemHit < 22)) {
			GetIText(itemHandle, tempstr);
			skiptest = FALSE;
			if (((!lock.spellbook[spelllevel][itemHit - 10]) &&
				(characterl.spellbook[spelllevel][itemHit - 10]) && (lockflag)) ||
				((!lockflag) && (characterl.spellbook[spelllevel][itemHit - 10]))) {
				buttonrect.left -= 2;
				buttonrect.top--;
				upbutton(FALSE);
				ForeColor(yellowColor);
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				sound(144);
				light.top = 85 + (itemHit - 10) * 17;
				light.left = 152;
				light.right = 161;
				light.bottom = light.top + 9;
				DrawPicture(picLightYellow, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 0;
				characterl.pad3b[spelllevel]++;
				DialogNum(24 + spelllevel, characterl.pad3b[spelllevel]);
				skiptest = TRUE;
			}
			if ((characterl.spellbook[spelllevel][itemHit - 10] == 0) &&
				(characterl.pad3b[spelllevel] > 0) && (!skiptest)) {
				buttonrect.left -= 2;
				buttonrect.top--;
				downbutton(FALSE);
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				ForeColor(yellowColor);
				sound(145);
				light.top = 85 + (itemHit - 10) * 17;
				light.bottom = light.top + 9;
				light.left = 152;
				light.right = 161;
				DrawPicture(picLightGreen, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 1;
				characterl.pad3b[spelllevel]--;
				DialogNum(24 + spelllevel, characterl.pad3b[spelllevel]);
			}
		}
	}
out:
	DisposDialog(spellwin);
}

/****************************** spelleffect (CODE 10 + 0x0EFC, 556B) ****************************/
void spelleffect(short t)
{
	short start, tt, end;
	Rect store;

	store.top = store.left = 0;
	store.bottom = store.right = 64;

	if (!spellinfo[20])
		start = 12032;
	else
		start = (spellinfo[20] * 8) + 11992;

	if (!incombat) {
		bodyrect.top = 50 * t + 9;
		bodyrect.bottom = bodyrect.top + 32;
		bodyrect.left = 339;
		bodyrect.right = bodyrect.left + 32;
		if ((itemused) && (initems))
			SetPort(itemswindow);
		else
			SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(&thePort->portBits, *gbuff2, &bodyrect, &store, 0, 0L);
		tt = start;
		end = start + 8;
		for (; tt < end; tt++) {
			CopyBits(*gbuff2, &thePort->portBits, &store, &bodyrect, 0, 0L);
			ploticon3(tt, bodyrect);
			delay(1 + delayspeed / 30);
		}
		updatechar(t, 1);
		RGBBackColor(&greycolor);
	} else {
		SetPort(look);
		bodyground(t, 0);
		drawbody(t, 0, 0);
		if ((spellinfo[23] == 9) || (spellinfo[23] == 10)) {
			drawbody(t, TRUE, 0);
			delay(10);
			drawbody(t, 0, 0);
			return;
		}
		CopyBits(&look->portBits, *gbuff2, &bodyrect, &store, 0, 0L);
		for (tt = start; tt < start + 8; tt++) {
			CopyBits(*gbuff2, &look->portBits, &store, &bodyrect, 0, 0L);
			ploticon3(tt, bodyrect);
			delay(1 + delayspeed / 30);
		}
		CopyBits(*gbuff2, &look->portBits, &store, &bodyrect, 0, 0L);
	}
}

/****************************** spellinfoupdate (CODE 10 + 0x1128, 716B) ****************************/
void spellinfoupdate(void)
{
	short tempint;

	ForeColor(yellowColor);
	DialogNum(13, spellinfo[13] * powerlevel + spellinfo[11]);
	DialogNum(50, spellinfo[14] * powerlevel + spellinfo[12]);

	DialogNum(14, abs(spellinfo[18] * powerlevel + spellinfo[16]));
	DialogNum(15, abs(spellinfo[19] * powerlevel + spellinfo[17]));

	DialogNum(18, abs(spellinfo[15] + spellinfo[22] * powerlevel));

	tempint = 1;
	if (spellinfo[23] < 1)
		tempint = powerlevel;
	DialogNum(19, tempint);

	if (spellinfo[26] < 1) {
		DialogStr(52, "\pVs");
		DialogStr(53, "\p");
	} else {
		if ((spellinfo[8] == 1) || (spellinfo[8] > 2))
			DialogStr(52, "\pNo");
		else if (!spellinfo[9])
			DialogStr(52, "\pYes");
		else
			DialogNum(52, powerlevel * spellinfo[9]);
	}

	if (spellinfo[8] > 1)
		DialogStr(53, "\pNo");
	else if ((!spellinfo[7]) && (!spellinfo[4]))
		DialogStr(53, "\pYes");
	else
		DialogNum(53, spellinfo[4] + powerlevel * spellinfo[7]);

	RGBForeColor(&cyancolor);
	TextSize(26);
	TextFont(font);
	DialogNum(54, powerlevel);
	TextFont(0);
	TextSize(12);
	ForeColor(yellowColor);

	tempint = 10000;
	switch (spellinfo[23]) {
	case 5:
		if (spellinfo[24])
			tempint = 9999 + spellinfo[24];
		else
			tempint = 10215;
		break;
	case 9:
		tempint = 10211;
		break;
	case 10:
		tempint = 10210;
		break;
	case 11:
		tempint = 10212;
		break;
	case 6:
		tempint = 10213;
		break;
	case 4:
		tempint = 9999 + powerlevel;
		break;
	case 3:
		tempint = 9999 + spellinfo[24];
		break;
	case 7:
		tempint = 10214;
		break;
	}
	GetDItem(gCurrent, 16, &itemType, &itemHandle, &itemRect);
	ploticon3(tempint, itemRect);
}
