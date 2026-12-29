/*
 * Realmz 1.2.2 — CODE 11 (0xA00B0000, 10,298 bytes) decompilation target.
 * Equipment wearing, 8-bit CLUT screen fades, HUD/status/party UI updaters,
 * character sheet viewer, shareware registration check, and warning dialog.
 */

#include "realmz_globals.h"

extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern void drawborder(short mode, Rect r);
extern void ploticon3(short id, Rect r);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void xy(short mode);
extern void ploticon(short id);
extern void showcharge2(short ch);
extern void movecalc(short mon);
extern void string(short val);
extern void checkrange(short mon, short x, short y);
extern short cancast(short who);
extern short checkfortype(short who, short type, short mode);
extern void sound(short id);
extern void delay(short ticks);
extern void ShowStats(void);
extern short showcondition(short a, short b, short mode);
extern void upbutton(short mode);
extern void showspecial(void);
extern short Rand(short max);
extern void loaditem(short id);

short wear();
void SetupFade(GDHandle dev);
void CalcFadeStep(short steps, FadeSteps *fs);
void FadeOut(short steps, FadeSteps fs);
void FadeIn(short steps, FadeSteps fs);
void FadeBlack(void);
void CleanupFade(void);
void FadeScreen(short steps, short mode);
void getversion(unsigned char *dst);
void updatemoney();
void updatearrow(short mode);
void updatebooty(short mon);
void updatechar();
void updatecharinfo(void);
void updatecharshort();
void updatecontrols(void);
void updatefat();
void updateitems();
void updatelight();
void updatepictbox();
void updatespec(short caste, short mode);
void updatespell();
void viewcharacter();
short checkdemo(void);
void warn(short str);

/****************************** wear (CODE 11 + 0x0004, 1562B) *******************************/
/* Equips an inventory item if race/caste/slot/hands allow and applies stat/condition bonuses */
short wear(character, itemnum, play)
short character, itemnum;
char play;
{
	short unused_s;
	Rect box2;
	Rect unused_r;

	if ((incombat) && (character != q[lightthresh])) {
		warn(10);
		return 0;
	}
	box2.right = 640;
	box2.bottom = 460;
	box2.left = box2.right - 356;
	box2.top = box2.bottom - 119;
	reply = false;
	loaditem(c[character].items[itemnum].id);
	if ((incombat) && (c[character].condition[25])) play = false;
	if (!item.race[c[character].race]) {
		if (play) warn(30);
		goto out;
	}
	if (!item.caste[c[character].caste]) {
		if (play) warn(29);
		goto out;
	}
	if (item.type > 19) {
		if (play) warn(48);
		goto out;
	}
	if (item.type > 1) {
		if (c[character].armor[item.type]) {
			warn(9);
			goto out;
		}
	}
	switch (item.type) {
		case 2:
			if ((c[character].nohands < 2) && (!c[character].armor[2])) {
				if (item.nohands + c[character].nohands > 2) {
					if (play) warn(8);
					goto out;
				}
				c[character].armor[2] = item.itemid;
				c[character].weaponsound = item.sound;
				c[character].nohands += item.nohands;
				if (c[character].items[itemnum].ident) c[character].weaponnum = 1;
				else c[character].weaponnum = 0;
				reply = true;
			}
			break;
		case 15:
			if (!c[character].armor[15]) {
				c[character].armor[15] = item.itemid;
				if (c[character].items[itemnum].ident) c[character].missilenum = 1;
				else c[character].missilenum = 0;
				reply = true;
			}
			break;
		case 3:
			if (c[character].nohands + item.nohands > 2) {
				if (play) warn(8);
				goto out;
			}
			c[character].armor[3] = item.itemid;
			c[character].nohands++;
			reply = true;
			break;
		case 0:
			if ((c[character].armor[0] == 0) || (c[character].armor[1] == 0)) {
				reply = true;
				if (c[character].armor[0] == 0) c[character].armor[0] = item.itemid;
				else c[character].armor[1] = item.itemid;
				if (c[character].armor[0] == c[character].armor[1]) {
					c[character].armor[1] = 0;
					reply = false;
					if (play) warn(31);
					goto out;
				}
			}
			break;
		default:
			c[character].armor[item.type] = item.itemid;
			reply = true;
			break;
	}
	if (reply) {
		c[character].items[itemnum].equip = true;
		characterr = c[character];
		c[character].magst += item.st;
		c[character].ac += item.ac;
		c[character].maglu += item.lu;
		c[character].magres += item.magres;
		c[character].spellpointsmax += item.spellpoints;
		c[character].spellpoints += item.spellpoints;
		c[character].damage += item.damage;
		c[character].movebonus += item.movement;
		movecalc(character);
		if ((item.sp1 > 59) && (item.sp1 < 100)) c[character].condition[item.sp2] = 0;
		if ((item.sp1 > 19) && (item.sp1 < 60)) c[character].condition[item.sp1 - 20] = item.sp2;
		if (item.sp3) {
			if (item.sp3 < 0) c[character].special[item.sp3 - 1] += item.sp5;
			else if (item.sp3 < 16) c[character].spec[item.sp3 - 1] += item.sp5;
			else partycondition[item.sp3 - 30] += item.sp5;
		}
		if (item.sp4) {
			if (item.sp4 < 0) c[character].special[item.sp4 - 1] += item.sp5;
			else if (item.sp4 < 16) c[character].spec[item.sp4 - 1] += item.sp5;
			else partycondition[item.sp4 - 30] += item.sp5;
		}
	}
	if (reply) if ((item.sound) && (play)) sound(600 + item.sound);
out:
	select[character] = reply;
	return reply;
}

/****************************** SetupFade (CODE 11 + 0x061E, 80B) ****************************/
/* Snapshots main GDevice CLUT into gOrigClut and locks both handles for palette fade */
void SetupFade(GDHandle dev)
{
	CTabHandle ct;

	ct = (**(**dev).gdPMap).pmTable;
	gClut = ct;
	gTempHandle = (Handle)ct;
	HandToHand(&gTempHandle);
	gOrigClut = (CTabHandle)gTempHandle;
	HLock((Handle)gClut);
	HLock((Handle)gOrigClut);
}

/****************************** CalcFadeStep (CODE 11 + 0x066E, 114B) ************************/
/* Computes per-step RGB decrements across 255 palette entries */
void CalcFadeStep(short steps, FadeSteps *fs)
{
	short i;

	for (i = 0; i < 255; i++) {
		fs->r[i] = (**gClut).ctTable[i].rgb.red / steps;
		fs->g[i] = (**gClut).ctTable[i].rgb.green / steps;
		fs->b[i] = (**gClut).ctTable[i].rgb.blue / steps;
	}
}

/****************************** FadeOut (CODE 11 + 0x06E0, 184B) *****************************/
/* Steps CLUT entries down to black over N steps (entries 0..126, then FadeBlack) */
void FadeOut(short steps, FadeSteps fs)
{
	short i, s;

	for (s = steps; s >= 0; s--) {
		for (i = 0; i < 127; i++) {
			if ((**gClut).ctTable[i].rgb.red > fs.r[i])
				(**gClut).ctTable[i].rgb.red -= fs.r[i];
			if ((**gClut).ctTable[i].rgb.green > fs.g[i])
				(**gClut).ctTable[i].rgb.green -= fs.g[i];
			if ((**gClut).ctTable[i].rgb.blue > fs.b[i])
				(**gClut).ctTable[i].rgb.blue -= fs.b[i];
		}
		SetEntries(0, 254, (**gClut).ctTable);
	}
	FadeBlack();
}

/****************************** FadeIn (CODE 11 + 0x0798, 216B) ******************************/
/* Steps CLUT entries up from black toward gOrigClut over N steps */
void FadeIn(short steps, FadeSteps fs)
{
	short i, s;

	FadeBlack();
	for (s = 0; s < steps; s++) {
		for (i = 0; i < 255; i++) {
			if ((**gClut).ctTable[i].rgb.red < (**gOrigClut).ctTable[i].rgb.red)
				(**gClut).ctTable[i].rgb.red += fs.r[i];
			if ((**gClut).ctTable[i].rgb.green < (**gOrigClut).ctTable[i].rgb.green)
				(**gClut).ctTable[i].rgb.green += fs.g[i];
			if ((**gClut).ctTable[i].rgb.blue < (**gOrigClut).ctTable[i].rgb.blue)
				(**gClut).ctTable[i].rgb.blue += fs.b[i];
		}
		SetEntries(0, 254, (**gClut).ctTable);
	}
}

/****************************** FadeBlack (CODE 11 + 0x0870, 82B) ****************************/
/* Zeroes all 255 palette entries on the main display */
void FadeBlack(void)
{
	short i;

	for (i = 0; i < 255; i++) {
		(**gClut).ctTable[i].rgb.red = 0;
		(**gClut).ctTable[i].rgb.green = 0;
		(**gClut).ctTable[i].rgb.blue = 0;
	}
	SetEntries(0, 254, (**gClut).ctTable);
}

/****************************** CleanupFade (CODE 11 + 0x08C2, 130B) *************************/
/* Restores original CLUT, refreshes inverse color table, and unlocks handles */
void CleanupFade(void)
{
	short i;

	for (i = 0; i < 255; i++) {
		(**gClut).ctTable[i].rgb.red = (**gOrigClut).ctTable[i].rgb.red;
		(**gClut).ctTable[i].rgb.green = (**gOrigClut).ctTable[i].rgb.green;
		(**gClut).ctTable[i].rgb.blue = (**gOrigClut).ctTable[i].rgb.blue;
	}
	(**gClut).ctSeed = GetCTSeed();
	MakeITable(0L, 0L, 0);
	HUnlock((Handle)gClut);
	HUnlock((Handle)gOrigClut);
}

/****************************** FadeScreen (CODE 11 + 0x0944, 128B) **************************/
/* Full screen fade out (mode 0) or fade in (mode != 0) on the main display */
void FadeScreen(short steps, short mode)
{
	FadeSteps fs;
	GDHandle oldDev, mainDev;

	oldDev = GetGDevice();
	mainDev = GetMainDevice();
	SetGDevice(mainDev);
	SetupFade(mainDev);
	CalcFadeStep(steps, &fs);
	if (mode == 0) FadeOut(steps, fs);
	else FadeIn(steps, fs);
	CleanupFade();
	SetGDevice(oldDev);
	DisposHandle((Handle)gOrigClut);
}

/****************************** getversion (CODE 11 + 0x09C4, 68B) ***************************/
/* Copies the short version Pascal string from the app's 'vers' ID 1 resource */
void getversion(unsigned char *dst)
{
	Handle h;
	short len;

	h = Get1Resource('vers', 1);
	HLockHi(h);
	len = ((unsigned char *)*h)[6];
	BlockMove(*h + 6, dst, len + 1);
	HUnlock(h);
	ReleaseResource(h);
}

/****************************** updatemoney (CODE 11 + 0x0A08, 238B) *************************/
/* Refreshes pooled gold/gems/jewelry (and per-character totals if mode == 0) in gswap */
void updatemoney(mode)
char mode;
{
	SetPort(gswap);
	gCurrent = gswap;
	TextSize(22);
	TextFont(font);
	DialogNumLong(11, moneypool[0]);
	DialogNumLong(12, moneypool[1]);
	DialogNumLong(13, moneypool[2]);
	TextSize(14);
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			DialogNum(35 + 4 * t, c[t].money[0]);
			DialogNum(36 + 4 * t, c[t].money[1]);
			DialogNum(37 + 4 * t, c[t].money[2]);
			DialogNum(38 + 4 * t, c[t].movementmax);
		}
	}
}

/****************************** updatearrow (CODE 11 + 0x0AF6, 274B) *************************/
/* Updates 8-way directional color cursor (crsr 138..146) relative to party/active tile */
void updatearrow(short mode)
{
	CCrsrHandle crsr;

	curdir = 0;
	if (mode) {
		if (point.v > looky * 32) curdir += 3;
		if (point.v > looky * 32 + 32) curdir += 3;
		if (point.h > lookx * 32) curdir += 1;
		if (point.h > lookx * 32 + 32) curdir += 1;
	} else {
		if (point.v > pos[charup][1] * 32) curdir += 3;
		if (point.v > pos[charup][1] * 32 + 32) curdir += 3;
		if (point.h > pos[charup][0] * 32) curdir += 1;
		if (point.h > pos[charup][0] * 32 + 32) curdir += 1;
	}
	if (curdir != lastdir) {
		crsr = GetCCursor(138 + curdir);
		SetCCursor(crsr);
		DisposCCursor(crsr);
		lastdir = curdir;
	}
}

/****************************** updatebooty (CODE 11 + 0x0C08, 300B) *************************/
/* Refreshes movement, load/max load, and item count in the booty distribution window */
void updatebooty(short mon)
{
	Rect box;

	TextSize(14);
	TextMode(0);
	TextFace(bold);
	RGBForeColor(&cyancolor);
	box.left = 449;
	box.right = box.left + 20;
	box.top = 50 * mon + 30;
	box.bottom = box.top + 15;
	movecalc(mon);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].movementmax + c[mon].movebonus);
	box.left += 74;
	box.right += 95;
	NumToString(c[mon].load, tempstr);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	DrawString(tempstr);
	NumToString(c[mon].loadmax, tempstr);
	MoveTo(box.left + 53, box.top + 10);
	DrawString(tempstr);
	box.left += 92;
	box.right += 92;
	box.top -= 22;
	box.bottom -= 22;
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].numitems);
}

/****************************** updatechar (CODE 11 + 0x0D34, 1078B) *************************/
/* Draws a character's 50px status strip (name, AC, stamina, attacks/SP) in mainwin */
void updatechar(who, mode)
char who, mode;
{
	GrafPtr oldport;
	Rect rect;
	short ydist;
	short temp;

	GetPort(&oldport);
	if ((!mode) || (mode == 3)) SetPort(mainwin);
	TextMode(1);
	TextFont(font);
	rect.left = 380;
	rect.right = 640;
	rect.top = who * 50;
	rect.bottom = rect.top + 50;
	switch (mode) {
		case 2:
			rect.left -= 60;
			EraseRect(&rect);
			return;
		case 5:
		case 3:
			switch (c[who].caste) {
				case 1: temp = 189; break;
				case 2: temp = 190; break;
				case 3:
					if (c[who].level > 6) temp = 192;
					else temp = 189;
					break;
				case 4: temp = 189; break;
				case 5: temp = 191; break;
				default: temp = 192; break;
			}
			pict(temp, rect);
			break;
		case 4:
			pict(184, rect);
			return;
	}
	ydist = rect.top + 41;
	if (mode) updatepictbox(who, 1);
	ForeColor(yellowColor);
	TextSize(15);
	MoveTo(420, ydist - 22);
	CtoPstr(c[who].name);
	DrawString((StringPtr)c[who].name);
	PtoCstr((StringPtr)c[who].name);
	TextSize(17);
	MoveTo(614, ydist - 22);
	string(c[who].ac);
	MoveTo(450, ydist);
	string(c[who].staminamax);
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), ydist);
	if (c[who].stamina < c[who].staminamax) ForeColor(redColor);
	DrawString(tempstr);
	RGBForeColor(&cyancolor);
	switch (c[who].caste) {
		case 1:
		case 4:
		lbl_attacks:
			MoveTo(598, ydist);
			temp = c[who].normattacks + c[who].attackbonus;
			if (c[who].condition[23]) temp *= 2;
			if (c[who].condition[6]) temp /= 2;
			switch (temp) {
				case 0: DrawString("\p0   1"); break;
				case 1: DrawString("\p1   2"); break;
				case 2: DrawString("\p1   1"); break;
				case 3: DrawString("\p3   2"); break;
				case 4: DrawString("\p2   1"); break;
				case 5: DrawString("\p5   2"); break;
				default: DrawString("\p3   1"); break;
			}
			break;
		case 2:
			MoveTo(590, ydist);
			string(c[who].f1ef);
			break;
		case 3:
			if (c[who].level < 7) goto lbl_attacks;
			else goto lbl_sp;
		case 5:
			MoveTo(598, ydist);
			string(c[who].f1f1);
			break;
		default:
		lbl_sp:
			MoveTo(606, ydist);
			string(c[who].spellpointsmax);
			if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(redColor);
			NumToString(c[who].spellpoints, tempstr);
			MoveTo(594 - StringWidth(tempstr), ydist);
			DrawString(tempstr);
			break;
	}
	if (incombat) updatelight(who, 0);
	SetPort(oldport);
}

/****************************** updatecharinfo (CODE 11 + 0x116A, 924B) **********************/
/* Populates attributes, combat stats, load, and top 5 conditions in the charstat dialog */
void updatecharinfo(void)
{
	GrafPtr oldport;
	char conditionindex = 0;

	GetPort(&oldport);
	SetPort(charstat);
	gCurrent = charstat;
	RGBForeColor(&cyancolor);
	TextSize(20);
	DialogStr(4, "\p");
	DialogNum(5, c[charselectnew].st + c[charselectnew].magst);
	DialogNum(6, c[charselectnew].in);
	DialogNum(7, c[charselectnew].wi);
	DialogNum(8, c[charselectnew].de);
	DialogNum(9, c[charselectnew].co + c[charselectnew].magco);
	DialogNum(10, c[charselectnew].lu);
	DialogNum(11, c[charselectnew].ch + c[charselectnew].maglu);
	DialogNum(12, c[charselectnew].movementmax);
	ForeColor(yellowColor);
	DialogNum(13, c[charselectnew].damage);
	DialogNum(16, c[charselectnew].stamina);
	DialogNum(17, c[charselectnew].staminamax);
	if (c[charselectnew].spellpointsmax) {
		DialogNum(14, c[charselectnew].spellpoints);
		DialogNum(15, c[charselectnew].spellpointsmax);
	} else {
		DialogStr(14, "\p");
		DialogStr(15, "\p");
	}
	DialogNum(18, c[charselectnew].ac);
	DialogNum(19, c[charselectnew].magres);
	DialogNum(20, c[charselectnew].tohit);
	DialogNum(25, c[charselectnew].load);
	DialogNum(28, c[charselectnew].loadmax);
	TextSize(14);
	RGBForeColor(&cyancolor);
	for (t = 29; t < 34; t++) DialogStr(t, "\p");
	for (t = 0; t < 40; t++) {
		if (c[charselectnew].condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(29 + conditionindex++, tempstr);
			if (conditionindex == 5) return;
		}
	}
	SetPort(oldport);
}

/****************************** updatecharshort (CODE 11 + 0x1506, 506B) *********************/
/* Fast partial redraw of a character's AC, stamina, and spell points in mainwin */
void updatecharshort(who, forcebox)
char who, forcebox;
{
	GrafPtr oldport;
	Rect unused_r;
	short ydist;

	if (who > charnum) return;
	GetPort(&oldport);
	SetPort(mainwin);
	RGBBackColor(&greycolor);
	TextFont(font);
	TextMode(1);
	TextSize(17);
	if (forcebox) {
		updatepictbox(who, 0);
		if (incombat) updatelight(who, 0);
	}
	box.top = who * 50 + 8;
	box.bottom = box.top + 15;
	box.left = 610;
	box.right = 634;
	ForeColor(yellowColor);
	MoveTo(614, box.top + 11);
	NumToString(c[who].ac, tempstr);
	EraseRect(&box);
	DrawString(tempstr);
	box.top = who * 50 + 29;
	box.bottom = box.top + 15;
	box.left = 416;
	box.right = 445;
	ydist = box.top + 30;
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), box.top + 12);
	EraseRect(&box);
	if (c[who].stamina < c[who].staminamax) ForeColor(redColor);
	DrawString(tempstr);
	if (c[who].spellpointsmax) {
		RGBForeColor(&cyancolor);
		box.left += 150;
		box.right += 151;
		if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(redColor);
		NumToString(c[who].spellpoints, tempstr);
		MoveTo(594 - StringWidth(tempstr), box.top + 12);
		EraseRect(&box);
		DrawString(tempstr);
	}
	SetPort(oldport);
}

/****************************** updatecontrols (CODE 11 + 0x1700, 866B) **********************/
/* Redraws active character marker and context-sensitive action buttons (cast/shop/camp/turn) */
void updatecontrols(void)
{
	Rect controlrect;
	Boolean tag;

	SetPort(mainwin);
	ForeColor(blackColor);
	DrawPicture(grey, &selectrect);
	if (incombat) {
		charselectnew = charup;
		if (!inspell && undead && !c[charup].hasturned) {
			controlrect.left = 526;
			controlrect.right = 559;
			controlrect.top = 333;
			controlrect.bottom = 383;
			if ((c[charselectnew].caste == 7) || (c[charselectnew].caste == 3 && c[charselectnew].level > 3)) {
				pict(181, controlrect);
			}
		}
	}
	controlrect.left = 308;
	controlrect.right = 358;
	controlrect.top = 410;
	controlrect.bottom = 460;
	selectrect.top = charselectnew * 50;
	selectrect.bottom = selectrect.top + 50;
	selectrect.left = 321;
	selectrect.right = 330;
	DrawPicture(marker, &selectrect);
	charselectold = charselectnew;
	if (cancast(charselectnew) && !inspell) pict(162, controlrect);
	else pict(154, controlrect);
	controlrect.left += 50;
	controlrect.right += 50;
	tag = false;
	if (!inspell && c[charselectnew].armor[13]) {
		ShowControl(viewspellsbut);
		pict(151, controlrect);
	} else {
		HideControl(viewspellsbut);
		pict(154, controlrect);
	}
	if (!incombat) {
		controlrect.left = 408;
		controlrect.right = controlrect.left + 50;
		if (!charnum) pict(154, controlrect);
		controlrect.left = 508;
		controlrect.right = 558;
		if (canshop || shopavail) {
			campavail = false;
			ShowControl(shopbut);
			pict(225, controlrect);
		} else if (templeavail) {
			ShowControl(shopbut);
			pict(200, controlrect);
		} else {
			HideControl(shopbut);
		}
		if (incamp) {
			ShowControl(rest);
			pict(157, controlrect);
		} else if (!canshop && !shopavail && !templeavail) {
			HideControl(rest);
			pict(154, controlrect);
		}
		controlrect.left = 558;
		controlrect.right = 608;
		if (incamp) {
			if (checkfortype(charselectnew, 13, 1)) {
				ShowControl(overviewbut);
				pict(175, controlrect);
			} else {
				HideControl(overviewbut);
				pict(154, controlrect);
			}
		} else {
			ShowControl(overviewbut);
			pict(195, controlrect);
		}
	}
}

/****************************** updatefat (CODE 11 + 0x1A62, 388B) ***************************/
/* Updates and draws the party fatigue bar (grey -> yellow > 70 -> red > 105) */
void updatefat(show, num, erase)
char show, num, erase;
{
	if (FrontWindow() == look) {
		SetPort(mainwin);
		if (erase) {
			buttonrect.top = 300;
			buttonrect.bottom = 321;
			buttonrect.left = 321;
			buttonrect.right = 640;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		if (incombat) return;
		if (num < 0) {
			buttonrect.top = 304;
			buttonrect.bottom = 318;
			buttonrect.left = 500;
			buttonrect.right = 501 + fat;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		fat += num;
		if (fat > 135) fat = 135;
		if (fat < 4) fat = 4;
		if (show) {
			buttonrect.top = 300;
			buttonrect.bottom = 321;
			buttonrect.left = 321;
			buttonrect.right = 640;
			pict(199, buttonrect);
		}
		buttonrect.top = 304;
		buttonrect.bottom = 317;
		buttonrect.left = 500;
		buttonrect.right = 500 + fat;
		RGBBackColor(&greycolor);
		if (fat > 70) BackColor(yellowColor);
		if (fat > 105) BackColor(redColor);
		EraseRect(&buttonrect);
		downbutton(1);
		RGBBackColor(&greycolor);
		if (!num) xy(0);
	}
}

/****************************** updateitems (CODE 11 + 0x1BE6, 380B) *************************/
/* Redraws visible inventory rows [top..bottom] and selection marker in itemswindow */
void updateitems(top, bottom)
char top, bottom;
{
	short t;

	SetPort(itemswindow);
	TextSize(15);
	ForeColor(blackColor);
	characterl = c[charselectnew];
	for (t = top; t < bottom + 1; t++) {
		icon.top = 15 + 40 * t;
		icon.bottom = icon.top + 32;
		if (characterl.items[t + incr].id) {
			shopequip = characterl.items[t + incr].equip;
			lg = characterl.items[t + incr].ident;
			ploticon(characterl.items[t + incr].id);
			showcharge2(characterl.items[t + incr].charge);
		} else {
			icon.left = 10;
			icon.right = 283;
			EraseRect(&icon);
		}
	}
	if (characterl.numitems <= itemselectnew) {
		itemselectnew = characterl.numitems - 1;
		if (itemselectnew == -1) itemselectnew++;
		EraseRect(&box3);
		box3.top = 11 + itemselectnew * 40;
		box3.bottom = box3.top + 40;
		DrawPicture(marker, &box3);
	}
	c[charselectnew] = characterl;
}

/****************************** updatelight (CODE 11 + 0x1D62, 142B) *************************/
/* Draws combat turn indicator LED (yellow active, green ready, red acted) */
void updatelight(mon, mode)
char mon, mode;
{
	Rect r;

	SetPort(mainwin);
	r.top = mon * 50 + 9;
	r.left = 393;
	r.right = r.left + 9;
	r.bottom = r.top + 9;
	if (mode) {
		DrawPicture(picLightYellow, &r);
	} else if (c[mon].position >= lightthresh && c[mon].position != -1) {
		DrawPicture(picLightGreen, &r);
	} else {
		DrawPicture(picLightRed, &r);
	}
}

/****************************** updatepictbox (CODE 11 + 0x1DF0, 308B) ***********************/
/* Draws character portrait icon plus unconscious/dead/bleeding overlays (2019/2015/177) */
void updatepictbox(mon, mode)
char mon, mode;
{
	if (mon > charnum) return;
	icon.top = mon * 50;
	icon.left = 320;
	icon.right = 380;
	icon.bottom = icon.top + 50;
	if (!mode) drawborder(1, icon);
	icon.left += 10;
	InsetRect(&icon, 9, 9);
	ploticon3(c[mon].portrait, icon);
	if (c[mon].stamina < 1) {
		InsetRect(&icon, -9, -9);
		ploticon3(2019, icon);
		InsetRect(&icon, 9, 9);
		if (c[mon].stamina < -9) ploticon3(2015, icon);
		else if (!c[mon].bleeding && incombat) ploticon3(177, icon);
	}
}

/****************************** updatespec (CODE 11 + 0x1F24, 626B) **************************/
/* Initializes (mode 1) or levels up (default) a character's 14 special ability percentages */
void updatespec(short caste, short mode)
{
	char cbase[14][8] = {
		0,0,0,0,2,0,0,0,
		3,3,0,8,20,0,0,0,
		0,0,0,0,0,0,0,0,
		5,3,3,3,0,0,0,0,
		1,2,3,5,15,5,5,10,
		6,5,6,6,8,2,5,3,
		2,3,2,10,20,3,2,5,
		0,5,0,0,15,0,0,0,
		5,6,5,7,12,5,4,5,
		12,10,10,10,0,0,10,0,
		3,10,3,10,25,10,3,4,
		0,10,0,0,25,0,0,0,
		0,10,0,0,30,0,0,0,
		0,0,100,0,-15,100,100,100
	};
	char cgain[14][8] = {
		0,0,0,0,1,0,0,0,
		2,2,0,2,3,0,0,0,
		0,0,0,0,0,0,0,0,
		0,1,0,0,0,0,0,0,
		0,0,0,0,3,2,1,2,
		0,0,0,0,3,0,0,0,
		2,3,2,4,4,0,0,0,
		0,2,0,0,3,0,0,0,
		0,3,0,0,3,0,0,0,
		0,0,0,0,0,0,0,0,
		2,4,2,3,4,0,0,0,
		0,1,0,0,3,0,0,0,
		0,1,0,0,3,0,0,0,
		0,0,0,0,8,0,0,0
	};
	char rbase[14][9] = {
		0,2,2,-2,2,-3,-4,1,-1,
		0,15,-10,10,0,5,5,-5,5,
		85,75,75,90,80,90,95,80,90,
		0,0,0,0,0,0,0,0,0,
		0,10,10,-5,5,5,15,2,-2,
		0,5,0,3,0,4,5,0,2,
		0,5,-3,8,3,0,0,0,4,
		0,2,-5,5,1,0,0,0,2,
		0,0,0,10,0,0,0,0,5,
		0,0,0,0,0,0,0,0,0,
		0,5,5,-5,10,-3,-5,2,-2,
		0,3,3,-5,10,-3,-5,1,-2,
		0,-10,3,-15,15,0,0,10,-3,
		0,0,0,0,0,0,0,0,0
	};
	char demodif[14][9] = {
		-5,-4,-3,-2,-1,1,2,3,4,
		-12,-8,-6,-4,-2,2,4,6,8,
		0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,
		-20,-15,-10,-5,-2,5,8,11,15,
		0,0,0,0,0,0,0,0,0,
		-25,-20,-15,-10,-5,5,10,15,20,
		0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,
		-10,-8,-6,-4,-2,5,10,15,20,
		-25,-20,-15,-10,-5,5,10,15,20,
		-25,-20,-15,-10,-5,5,10,15,20,
		0,0,0,0,0,0,0,0,0
	};
	char range1[10] = { 3,4,5,6,7,17,18,19,20,21 };
	char range2[9] = { 3,4,5,6,7,17,18,19,20 };
	char stmodif[14][10] = {
		-6,-5,-4,-3,-2,1,1,2,3,4,
		-5,-4,-3,-2,-1,1,2,3,4,5,
		0,0,0,0,0,0,0,0,0,0,
		-5,-4,-3,-2,-1,1,2,3,4,5,
		0,0,0,0,0,0,0,0,0,0,
		-75,-60,-45,-30,-15,5,10,15,20,25,
		0,0,0,0,0,0,0,0,0,0,
		-10,-8,-6,-4,-2,2,4,6,8,10,
		0,0,0,0,0,0,0,0,0,0,
		-75,-60,-45,-30,-15,5,10,15,20,25,
		-5,-4,-3,-2,-1,1,2,3,4,5,
		0,0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,0
	};

	switch (mode) {
		case 1:
			t = 0;
			while (t < 14) {
				characterl.spec[t] = rbase[t][characterl.race - 1] + cbase[t][caste - 1];
				t++;
			}
			for (tt = 0; tt < 10; tt++) {
				if (range1[tt] == characterl.st) {
					for (t = 0; t < 14; t++) characterl.spec[t] += stmodif[t][tt];
				}
			}
			for (tt = 0; tt < 9; tt++) {
				if (range2[tt] == characterl.de) {
					for (t = 0; t < 14; t++) characterl.spec[t] += demodif[t][tt];
				}
			}
			characterl.spec[2] += characterl.co;
			break;
		default:
			for (t = 0; t < 14; t++) {
				if (cgain[t][caste - 1]) characterl.spec[t] += Rand(cgain[t][caste - 1]);
			}
			break;
	}
	if ((caste != 5) && (caste != 2)) {
		characterl.spec[12] = 0;
		characterl.spec[11] = 0;
		characterl.spec[7] = 0;
		characterl.spec[0] = 0;
	}
	if (caste > 4) characterl.spec[3] = 0;
	for (t = 0; t < 14; t++) {
		if (characterl.spec[t] > 100) characterl.spec[t] = 100;
	}
}

/****************************** updatespell (CODE 11 + 0x2196, 304B) *************************/
/* Updates spell targeting range readout and remaining-targets cursor (crsr 147+) */
void updatespell(force)
char force;
{
	static short oldrange;
	Rect box;
	CCrsrHandle compassnew;
	short range;

	checkrange(charup, spellx, spelly);
	range = currange;
	if ((oldrange != range) || (force)) {
		SetPort(mainwin);
		TextSize(18);
		TextFace(bold);
		ForeColor(redColor);
		box.top = 427;
		box.bottom = 445;
		box.left = 479;
		box.right = box.left + 25;
		MoveTo(479, 443);
		EraseRect(&box);
		string(range);
		MoveTo(605, 443);
		string(spellrange);
		compassnew = GetCCursor(147 + numoftar - targetnum);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		SetPort(look);
	}
	oldrange = currange;
}

/****************************** viewcharacter (CODE 11 + 0x22C6, 746B) ***********************/
/* Modal character sheet viewer (DLOG 138) with item/condition/special popups & prev/next */
void viewcharacter(view, mode)
char view, mode;
{
	short oldchar;

	oldchar = charselectnew;
	sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	DrawDialog(gGeneration);
	gCurrent = gGeneration;
	characterl = c[view];
	DialogStr(68, "\p");
	ploticon3(c[view].portrait, itemRect);
	ShowStats();
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit == 3) {
			downbutton(0);
			if (showcondition(charselectnew, charselectnew, 1) > -1) {
				characterl = c[charselectnew];
				ShowStats();
			}
			upbutton(0);
		}
		if (itemHit == 2) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 0);
			upbutton(0);
		}
		if (itemHit == 4) {
			downbutton(0);
			characterl = c[charselectnew];
			showspecial();
			gCurrent = gGeneration;
			ShowStats();
		}
		SetPort(gGeneration);
		if (((itemHit == 5) || (itemHit == 6)) && (mode != 1)) {
			ploticon3(135, buttonrect);
			sound(141);
			charselectnew++;
			if (itemHit == 5) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			DialogStr(68, "\p");
			ploticon3(c[charselectnew].portrait, itemRect);
			characterl = c[charselectnew];
			ShowStats();
			ploticon3(136, buttonrect);
		}
		if ((itemHit == 72) || (itemHit == 1)) {
			ploticon3(129, buttonrect);
			break;
		}
	}
	sound(647);
	DisposDialog(gGeneration);
	charselectnew = oldchar;
}

/****************************** checkdemo (CODE 11 + 0x25B0, 104B) ***************************/
/* Returns 1 if :Data Files:Data D contains the 40-byte registered user block, else 0 (demo) */
short checkdemo(void)
{
	FILE *fp;

	if ((fp = fopen(":Data Files:Data D", "rb")) == NULL) return 0;
	fread(&templong, 4, 1, fp);
	if (!fread(&demodata, 40, 1, fp)) {
		fclose(fp);
		return 0;
	}
	fclose(fp);
	return 1;
}

/****************************** warn (CODE 11 + 0x2618, 546B) ********************************/
/* Saves screen rect into gbuff2, shows modal warning DLOG 140 (STR# 3), and restores screen */
void warn(short str)
{
	FILE *fp;
	RGBColor fore, back;
	GrafPtr oldport;
	Rect blit, itemRect;
	DialogPtr warning;

	GetPort(&oldport);
	GetForeColor(&fore);
	GetBackColor(&back);
	SetCCursor(sword);
	blit.top = 0;
	blit.bottom = 62;
	blit.left = 0;
	blit.right = 261;
	itemRect.top = 40;
	itemRect.left = 10;
	itemRect.right = 271;
	itemRect.bottom = 102;
	if (look) SetPort(mainwin);
	if (inswap) SetPort(gswap);
	else if (inbooty) SetPort(bootywindow);
	else if (initems) SetPort(itemswindow);
	else if (inshop) SetPort(gshop);
	else if (intemple) SetPort(templewindow);
	else if (spellwindow) SetPort(spellwindow);
	else if (inscroll) SetPort(scroll);
	else if (background) SetPort(background);
	else SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&screenBits, *gbuff2, &itemRect, &blit, 0, 0L);
	GetIndString(tempstr, 3, abs(str));
	ParamText(tempstr, "\p", "\p", "\p");
	warning = GetNewDialog(140, 0L, (WindowPtr)-1L);
	SetPort(warning);
	SetCCursor(mouse);
	ForeColor(yellowColor);
	DrawDialog(warning);
	sound(6000);
	delay(10);
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown)) break;
	}
	DisposDialog(warning);
	SetCCursor(sword);
	itemHit = inspell = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);
	SetPort(oldport);
	CopyBits(*gbuff2, &screenBits, &blit, &itemRect, 0, 0L);
	RGBBackColor(&back);
	RGBForeColor(&fore);
	FlushEvents(everyEvent, 0);
}
