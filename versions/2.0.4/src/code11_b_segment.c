/*
 * Realmz 2.0.4 - CODE 11 Part B (0xA00B0CD8..0xA00B32EF, 13 functions).
 * Fast HUD updaters, controls/fatigue/items/portrait/spec/spell updaters,
 * character sheet viewer, equipment wearing, and serial blacklist check.
 */

#include "realmz_globals.h"

/* 2.0.4 globals whose type widened from char/unsigned char to short vs 1.2.2 */
#define incombat incombat_204
#define inspell inspell_204
#define undead undead_204
#define lg lg_204
#define incr incr_204
#define reply reply_204
extern short incombat_204;
extern short inspell_204;
extern short undead_204;
extern short lg_204;
extern short incr_204;
extern short reply_204;

/* 2.0.4 CODE 11 additional globals */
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

extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void xy(short mode);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch);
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
short wear();
void setfree(long serialnum);

/****************************** updatechar (CODE 11 + 0x0CD8, 1120B) *************************/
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

/****************************** updatecharinfo (CODE 11 + 0x1138, 924B) **********************/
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

/****************************** updatecharshort (CODE 11 + 0x14D4, 550B) *********************/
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

/****************************** updatecontrols (CODE 11 + 0x16FA, 872B) **********************/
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

/****************************** updatefat (CODE 11 + 0x1A62, 402B) ***************************/
/* Updates and draws the party fatigue bar (grey -> yellow > 70 -> red > 105) */
void updatefat(show, num, erase)
char show, num, erase;
{
	if ((FrontWindow() == look) || (FrontWindow() == campwindow)) {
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

/****************************** updateitems (CODE 11 + 0x1BF4, 422B) *************************/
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
			showcharge2(characterl.items[t + incr].charge);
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

/****************************** updatelight (CODE 11 + 0x1D9A, 142B) *************************/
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

/****************************** updatepictbox (CODE 11 + 0x1E28, 338B) ***********************/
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

/****************************** updatespec (CODE 11 + 0x1F7A, 626B) **************************/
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

/****************************** updatespell (CODE 11 + 0x21EC, 304B) *************************/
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

/****************************** viewcharacter (CODE 11 + 0x231C, 1688B) **********************/
/* Modal character sheet viewer (DLOG 138) with portrait strip, stat validation, & popups */
void viewcharacter(view, mode)
char view, mode;
{
	short oldchar;
	long grow;
	char *statptr;

	oldchar = charselectnew;
	if (!reducesound) sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	MoveWindow(gGeneration, GlobalLeft + 24, GlobalTop + 15, false);
	ShowWindow(gGeneration);
	DrawDialog(gGeneration);
	BeginUpdate(gGeneration);
	EndUpdate(gGeneration);
	gCurrent = gGeneration;
	calcw(view);
	characterl = c[view];
	templong = MaxMem(&grow);
	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(c[view].portrait, itemRect, c[view].caste);
	for (t = 0; t <= charnum; t++) {
		GetDItem(gGeneration, 73 + t, &itemType, &itemHandle, &itemRect);
		if (t == view) ploticon3(129, itemRect);
		InsetRect(&itemRect, 9, 9);
		plotportrait(c[t].portrait, itemRect, c[t].caste);
	}
	ShowStats();
	charselectnew = view;

recheck:
	statptr = &characterl.st;
	for (t = 0; t < 7; t++) {
		holdval = *statptr++;
		if ((holdval < 3) || (holdval > 25)) {
			switch (t) {
				case 0:
					flashmessage("\pThis characters strength is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 1:
					flashmessage("\pThis characters intelligence is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 2:
					flashmessage("\pThis characters wisdom is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 3:
					flashmessage("\pThis characters dexterity is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 4:
					flashmessage("\pThis characters constitution is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 5:
					flashmessage("\pThis characters karisma is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 6:
					flashmessage("\pThis characters luck is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
			}
			getnumber();
			StringToNum((StringPtr)gotword, &templong);
			if ((templong > 2) && (templong < 26)) {
				holdval = *statptr--;
				*statptr++ = templong;
				c[charselectnew] = characterl;
				ShowStats();
				savecharacter(charselectnew, 0);
			} else {
				warn(86);
				goto recheck;
			}
		}
	}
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
		if (itemHit == 5) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 2);
			upbutton(0);
		}
		SetPort(gGeneration);
		if ((itemHit > 72) && (itemHit < 79) && (mode != 1) && ((itemHit - 73) <= charnum)) {
			GetDItem(gGeneration, 73 + charselectnew, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			ploticon3(129, buttonrect);
			sound(141);
			charselectnew = itemHit - 73;
			GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
			plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
			calcw(charselectnew);
			characterl = c[charselectnew];
			ShowStats();
			goto recheck;
		}
		if ((itemHit == 72) || (itemHit == 1)) {
			GetDItem(gGeneration, 72, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
		out:
			sound(141);
			DisposDialog(gGeneration);
			charselectnew = oldchar;
			return;
		}
	}
}

/****************************** wear (CODE 11 + 0x29B4, 1954B) *******************************/
/* Equips an inventory item if unique/race/caste/slot/hands allow and applies bonuses */
short wear(character, itemnum, play)
short character, itemnum;
char play;
{
	short t;
	Boolean correct;
	short holdtype;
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
	item.type = holdtype = abs(item.type);
	if (item.pad1a[1] < 0) {
		for (t = 0; t <= charnum; t++) {
			if (t != character) {
				if (checkforitem(item.itemid, false, t)) {
					warn(79);
					return 0;
				}
			}
		}
	}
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
			correct = false;
			for (t = 0; t <= c[character].numitems; t++) {
				loaditem(c[character].items[t].id);
				if ((abs(item.type) == holdtype) && (c[character].items[t].equip)) correct = true;
			}
			if (correct) {
				warn(9);
				goto out;
			} else {
				loaditem(c[character].items[itemnum].id);
				item.type = holdtype = abs(item.type);
				c[character].armor[item.type] = 0;
				if (item.nohands) c[character].nohands = 0;
			}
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
				*((char *)&c[character].pad6a2) = false;
			}
			break;
		case 15:
			if (!c[character].armor[15]) {
				c[character].armor[15] = item.itemid;
				if (c[character].items[itemnum].ident) c[character].missilenum = 1;
				else c[character].missilenum = 0;
				*((char *)&c[character].pad6a2) = true;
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
			} else {
				warn(9);
				goto out;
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
		if ((item.sp1 > 19) && (item.sp1 < 60)) {
			if (c[character].condition[item.sp1 - 20] > -1) c[character].condition[item.sp1 - 20] = 0;
			c[character].condition[item.sp1 - 20] += item.sp2;
		}
		if (item.sp3) {
			if (item.sp3 < 0) c[character].special[abs(item.sp3) - 1] += item.sp5;
			else if (item.sp3 < 16) c[character].spec[item.sp3 - 1] += item.sp5;
			else partycondition[item.sp3 - 30] -= item.sp5;
		}
		if (item.sp4) {
			if (item.sp4 < 0) c[character].special[abs(item.sp4) - 1] += item.sp5;
			else if (item.sp4 < 16) c[character].spec[item.sp4 - 1] += item.sp5;
			else partycondition[item.sp4 - 30] -= item.sp5;
		}
	}
	if (reply) if ((item.sound) && (play)) sound(600 + item.sound);
out:
	select[character] = reply;
	return reply;
}

/****************************** setfree (CODE 11 + 0x3156, 410B) *****************************/
/* Checks registration serial against known pirated numbers and removes game files if matched */
void setfree(long serialnum)
{
	Boolean bad = false;

	if (serialnum == -988475062L) bad = true;
	if (serialnum == -431334868L) bad = true;
	if (serialnum == 7716135L) bad = true;
	if (serialnum == 12345678L) bad = true;
	if (serialnum == 13987297L) bad = true;
	if (serialnum == 30951344L) bad = true;
	if (serialnum == 13392474L) bad = true;
	if (serialnum == 28743159L) bad = true;
	if (serialnum == 25552665L) bad = true;
	if (serialnum == 18640472L) bad = true;
	if (serialnum == 740408L) bad = true;
	if (serialnum == 1697495L) bad = true;
	if (serialnum == 7376L) bad = true;
	if (serialnum == 17663L) bad = true;
	if (serialnum == 307806044L) bad = true;
	if (bad == true) {
		remove(":Data Files:Data D");
		remove(":Realmz Manual");
		remove(":Data Files:Data 1");
		remove(":Realmz 2.0.2");
		remove(":Realmz 2.0.1");
		remove(":Realmz 2.0.2");
		remove(":Realmz 1.6.3");
		remove(":Realmz 1.6.2");
		remove(":Realmz 1.6.1");
		remove(":Realmz 1.6");
		remove(":Realmz 1.5.5");
		remove(":Realmz 1.5.4");
		remove(":Realmz 1.5.3");
		remove(":Realmz 1.5.2");
		remove(":Realmz 1.5.1");
		remove(":Realmz 1.5");
		remove(":Realmz 1.3");
		remove(":Realmz 1.3.1");
		remove(":Realmz 1.3.2");
		remove(":Realmz 1.2");
		remove(":Realmz 1.2.1");
		remove(":Realmz 1.2.2");
		scratch(-500);
	}
}
