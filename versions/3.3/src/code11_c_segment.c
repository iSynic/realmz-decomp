/*
 * Realmz 3.3 - CODE 11 Part C1 (0xA00B2F9A..0xA00B461F, 11 functions).
 * HUD/party/character/controls/fatigue/items/light/portrait updaters.
 */

#include "realmz_globals.h"

/* 2.0.4/3.3 globals whose type widened from char/unsigned char to short vs 1.2.2 */
#define incombat incombat_33
#define inspell inspell_33
#define undead undead_33
#define lg lg_33
#define incr incr_33
#define reply reply_33
extern short incombat_33;
extern short inspell_33;
extern short undead_33;
extern short lg_33;
extern short incr_33;
extern short reply_33;

/* Additional globals */
extern PixPatHandle greypat;
extern PixPatHandle yellowpat;
extern PixPatHandle redpat;
extern char turnundead_avail;
extern WindowPtr campwindow;
extern WindowPtr curitemswindow;
extern WindowPtr gitems;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short holdval;
extern char gotword[256];

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void xy(short mode);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch, short ident);
extern void movecalc(short mon);
extern void string(short val);
extern void checkrange(short mon, short x, short y);
extern short cancast(short who);
extern short checkfortype(short who, short type, short mode);
extern short checkforitem(short id, short mode, short who);
extern void sound(short id);
extern void ShowStats(void);
extern short showcondition(short a, short b, short mode);
extern void showspecial(void);
extern short Rand(short max);
extern void loaditem(short id);
extern void warn(short id);
extern void calcw(short who);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern void getnumber(void);
extern void savecharacter(short who, short mode);
extern void scratch(short id);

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

/****************************** updatemoney (CODE 11 + 0x2F9A, 238B) *************************/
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

/****************************** updatearrow (CODE 11 + 0x3088, 274B) *************************/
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

/****************************** updatebooty (CODE 11 + 0x319A, 332B) *************************/
/* Refreshes movement, load/max load, and item count in the booty distribution window */
void updatebooty(short mon)
{
	Rect box;

	SetPort(bootywindow);
	/* Added in 3.3: set background PixPat */
	BackPixPat(greypat);
	TextSize(14);
	/* Changed in 3.3: TextMode(1) instead of TextMode(0) */
	TextMode(1);
	TextFace(bold);
	TextFont(1602);
	RGBForeColor(&cyancolor);
	RGBBackColor(&greycolor);
	/* Changed in 3.3: shifted column x-coordinates */
	box.left = 470;
	box.right = box.left + 20;
	box.top = 50 * mon + 30;
	box.bottom = box.top + 15;
	movecalc(mon);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].movementmax + c[mon].movebonus);
	box.left += 72;
	box.right += 93;
	NumToString(c[mon].load, tempstr);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	DrawString(tempstr);
	NumToString(c[mon].loadmax, tempstr);
	MoveTo(box.left + 53, box.top + 10);
	DrawString(tempstr);
	box.left += 70;
	box.right = 633;
	box.top -= 22;
	box.bottom -= 22;
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].numitems);
}

/****************************** updatechar (CODE 11 + 0x32E6, 1152B) *************************/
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
	TextFace(bold);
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
	if (c[who].ac > -1) MoveTo(614, ydist - 22);
	else MoveTo(600, ydist - 22);
	string(c[who].ac);
	MoveTo(450, ydist);
	string(c[who].staminamax);
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), ydist);
	/* Changed in 3.3: whiteColor instead of redColor for damaged stamina */
	if (c[who].stamina < c[who].staminamax) ForeColor(whiteColor);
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
			/* Changed in 3.3: x=604/593, smaller font for >999 SP, whiteColor for damaged SP */
			MoveTo(604, ydist);
			if (c[who].spellpointsmax > 999) TextSize(12);
			string(c[who].spellpointsmax);
			if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(whiteColor);
			NumToString(c[who].spellpoints, tempstr);
			MoveTo(593 - StringWidth(tempstr), ydist);
			DrawString(tempstr);
			TextSize(17);
			break;
	}
	if (incombat) updatelight(who, 0);
	SetPort(oldport);
}

/****************************** updatecharinfo (CODE 11 + 0x3766, 972B) **********************/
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
	/* Changed in 3.3: include movebonus, shrink SP font for >999 SP */
	DialogNum(12, c[charselectnew].movementmax + c[charselectnew].movebonus);
	ForeColor(yellowColor);
	DialogNum(13, c[charselectnew].damage);
	DialogNum(16, c[charselectnew].stamina);
	DialogNum(17, c[charselectnew].staminamax);
	if (c[charselectnew].spellpointsmax) {
		if (c[charselectnew].spellpointsmax > 999) TextSize(16);
		DialogNum(14, c[charselectnew].spellpoints);
		DialogNum(15, c[charselectnew].spellpointsmax);
	} else {
		DialogStr(14, "\p");
		DialogStr(15, "\p");
	}
	TextSize(20);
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

/****************************** updatecharshort (CODE 11 + 0x3B32, 586B) *********************/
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
	/* Added in 3.3: set background PixPat */
	BackPixPat(greypat);
	TextFont(font);
	TextFace(bold);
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
	if (c[who].ac > -1) MoveTo(614, box.top + 11);
	else MoveTo(600, box.top + 11);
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
	/* Changed in 3.3: whiteColor instead of redColor, smaller font for >999 SP, x=593 */
	if (c[who].stamina < c[who].staminamax) ForeColor(whiteColor);
	DrawString(tempstr);
	if (c[who].spellpointsmax) {
		if (c[who].spellpointsmax > 999) TextSize(12);
		RGBForeColor(&cyancolor);
		box.left += 150;
		box.right += 151;
		if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(whiteColor);
		NumToString(c[who].spellpoints, tempstr);
		MoveTo(593 - StringWidth(tempstr), box.top + 12);
		EraseRect(&box);
		DrawString(tempstr);
	}
	SetPort(oldport);
}

/****************************** updatecontrols (CODE 11 + 0x3D7C, 890B) **********************/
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
		/* Changed in 3.3: added turnundead_avail gate */
		if (!inspell && undead && turnundead_avail && !c[charup].hasturned) {
			/* Changed in 3.3: shifted turn-undead button rect */
			controlrect.left = 522;
			controlrect.right = controlrect.left + 34;
			controlrect.top = 366;
			controlrect.bottom = controlrect.top + 39;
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
	if (!inspell && checkfortype(charselectnew, 13, 1)) {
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
		if (incamp) {
			HideControl(shopbut);
			ShowControl(rest);
			pict(157, controlrect);
		} else {
			if (canshop || shopavail) {
				HideControl(rest);
				campavail = false;
				ShowControl(shopbut);
				pict(225, controlrect);
			} else if (templeavail) {
				HideControl(rest);
				ShowControl(shopbut);
				pict(200, controlrect);
			} else {
				HideControl(rest);
				ShowControl(shopbut);
				pict(180, controlrect);
			}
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

/****************************** updatefat (CODE 11 + 0x40F6, 414B) ***************************/
/* Updates and draws the party fatigue bar (grey -> yellow > 70 -> red > 105) */
void updatefat(show, num, erase)
char show, num, erase;
{
	if ((FrontWindow() == look) || (FrontWindow() == campwindow)) {
		SetPort(mainwin);
		/* Changed in 3.3: BackPixPat for grey/yellow/red fatigue bar */
		BackPixPat(greypat);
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
		if (fat > 70) BackPixPat(yellowpat);
		if (fat > 105) BackPixPat(redpat);
		EraseRect(&buttonrect);
		downbutton(1);
		BackPixPat(greypat);
		if (!num) xy(0);
	}
}

/****************************** updateitems (CODE 11 + 0x4294, 428B) *************************/
/* Redraws visible inventory rows [top..bottom] and selection marker in itemswindow */
void updateitems(top, bottom)
char top, bottom;
{
	short t;

	SetPort(itemswindow);
	TextSize(15);
	ForeColor(blackColor);
	characterl = c[charselectnew];
	if (!curitemswindow) curitemswindow = gitems;
	for (t = top; t < bottom + 1; t++) {
		icon.top = 15 + 40 * t;
		icon.bottom = icon.top + 32;
		icon.left = 10;
		icon.right = 42;
		if (characterl.items[t + incr].id) {
			shopequip = characterl.items[t + incr].equip;
			lg = characterl.items[t + incr].ident;
			ploticon(characterl.items[t + incr].id, 0);
			/* Changed in 3.3: showcharge2 takes ident flag as 2nd param */
			showcharge2(characterl.items[t + incr].charge, lg);
		} else {
			icon.left = 10;
			icon.right = 283;
			EraseRect(&icon);
			icon.right = 42;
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

/****************************** updatelight (CODE 11 + 0x4440, 142B) *************************/
/* Draws combat turn indicator LED (yellow active, green ready, red acted) */
void updatelight(mon, mode)
char mon, mode;
{
	Rect r;

	SetPort(mainwin);
	r.top = mon * 50 + 9;
	/* Changed in 3.3: r.left = 387 (was 393) */
	r.left = 387;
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

/****************************** updatepictbox (CODE 11 + 0x44CE, 338B) ***********************/
/* Draws character portrait icon plus unconscious/dead/bleeding overlays (2019/2015/177) */
void updatepictbox(mon, mode)
char mon, mode;
{
	if (mon > charnum) return;
	icon.top = mon * 50;
	icon.left = 320;
	icon.right = 380;
	icon.bottom = icon.top + 50;
	if (!mode) {
		pict(1, icon);
		icon.left += 10;
		InsetRect(&icon, 9, 9);
	} else {
		icon.left += 10;
		InsetRect(&icon, 9, 9);
	}
	plotportrait(c[mon].portrait, icon, c[mon].caste);
	if (c[mon].stamina < 1) {
		InsetRect(&icon, -9, -9);
		ploticon3(2019, icon);
		InsetRect(&icon, 9, 9);
		if (c[mon].stamina < -9) ploticon3(2015, icon);
		else if (!c[mon].bleeding && incombat) ploticon3(177, icon);
	}
}
