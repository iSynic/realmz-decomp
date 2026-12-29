/*
 * Realmz 1.2.2 — CODE 5 Unit A, Part 2 (0xA005199A..0xA00531A8, 8 functions).
 *
 * Combat turn ordering, character choice cursor picker, 1.2.2 spell-count
 * tables, combat target range scan, scroll selector, item-page selector,
 * keyword prompt, and character gender picker.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern PicHandle on, non, gen;
extern char up;
extern char aimindex;
extern char track[8];
extern char nspells[7];
extern char range[62];
extern char usescroll;
extern char encountflag;
extern char gotword[256];

extern void sound(short id);
extern void pict(short id, Rect r);
extern short checkrange(short who, short x, short y);
extern short cansee(short fx, short fy, short tx, short ty);
extern short Rand(short max);
extern void warn(short id);
extern void ploticon2(short id);
extern void ploticon3(short id, Rect r);
extern void updatepictbox(short who, short flag, short mode);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void centerstage(short a);
extern void combatupdate2(short who);
extern void viewcharacter(short who, short mode);
extern void cleartarget(void);
extern void in_func(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void DialogStr(short item, Str255 str);
extern void plotportrait(short id, Rect r, short caste, short mode);
extern void loadspell(short caste, short level, short num);
extern short checkfortype(short who, short type, short mode);
extern short question(short id);
extern void castspell(void);

/***************** getbattleorder (CODE 05 + 0x199A, 768B) *******************/
/* Build combat initiative queue q[] with surprise handling and agility sort. */
void getbattleorder(short suprise)
{
	short loc_temp, temp2, loc_t, test;
	char possible[6];
	char possibleindex, left;
	unsigned char mon_left;

	left = charnum - killparty;
	test = 0;
	possibleindex = 0;
	up = 0;
	killmon = 0;

	for (loc_t = 0; loc_t <= charnum; loc_t++) {
		if (c[loc_t].stamina > 0) {
			possible[possibleindex++] = loc_t;
			if (c[loc_t].condition[25]) left++;
		}
	}

	aimindex = 2;
	for (loc_t = 0; loc_t < 57; loc_t++) q[loc_t] = -1;

	switch (suprise) {
	case 1:
		for (loc_t = 0; loc_t < possibleindex; loc_t++) q[loc_t + 1] = possible[loc_t];
		goto pushon;
	case -1:
		for (loc_t = 0; loc_t < possibleindex; loc_t++) q[56 - loc_t] = possible[loc_t];
		goto pushon;
	default:
		while (left != -1) {
			loc_temp = Rand(charnum + nummon - killparty + 1);
			if (q[loc_temp] == -1) {
				q[loc_temp] = possible[possibleindex - 1];
				left--;
				possibleindex--;
			}
		}
	pushon:
		mon_left = nummon;
		while (mon_left) {
			loc_temp = Rand(charnum + nummon - killparty + 1);
			if (q[loc_temp] == -1) q[loc_temp] = 9 + mon_left--;
		}
		for (loc_t = 1; loc_t <= charnum + nummon; loc_t++) {
			for (tt = loc_t; tt <= charnum + nummon; tt++) {
				if (q[tt] < 10) loc_temp = c[q[tt]].de;
				else loc_temp = (unsigned char)monster[q[tt] - 10].pad0_2;

				if (q[tt + 1] < 10) temp2 = c[q[tt + 1]].de;
				else temp2 = (unsigned char)monster[q[tt + 1] - 10].pad0_2;

				if (temp2 > loc_temp) {
					loc_temp = q[tt];
					q[tt] = q[tt + 1];
					q[tt + 1] = loc_temp;
				}
			}
		}
		break;
	}

	for (loc_t = 1; loc_t < 57; loc_t++) {
		if (q[loc_t] < 6 && q[loc_t] > -1) c[q[loc_t]].position = loc_t;
	}
}

/************************** getchoice (CODE 05 + 0x1C9A, 992B) ***************/
/* Interactive party-member picker using numbered target cursors. */
short getchoice(short number, short in_items, short candead)
{
	char loop, count, testvalue;
	short key, tempkillparty;
	CCrsrHandle compassnew;
	Rect choicerect;

	choicerect.top = 0;
	choicerect.bottom = 50 * (charnum + 1);
	choicerect.left = 332;
	choicerect.right = 392;

	tempkillparty = 0;
	if (!candead) tempkillparty = killparty;
	if (number > charnum - tempkillparty) number = charnum - tempkillparty;

	count = number + 1;
	for (loop = 0; loop < 8; loop++) track[loop] = 0;

	compassnew = GetCCursor(147 + count);
	SetCCursor(compassnew);
	DisposCCursor(compassnew);

	for (;;) {
	loopback:
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);

		switch (gTheEvent.what) {
		case keyDown:
			key = gTheEvent.message & charCodeMask;
			if (key == 'a') {
				itemHit = -1;
				for (t = 0; t < 8; t++) track[t] = 0;
				inspell = 0;
				goto abort;
			}
			if (key == ' ' && inspell) goto abort;
			break;

		case mouseDown:
			point = gTheEvent.where;
			GlobalToLocal(&point);
			if (PtInRect(point, &choicerect)) {
				itemHit = point.v / 50;
				itemRect.top = itemHit * 50;
				itemRect.left = 330;
				itemRect.right = 380;
				itemRect.bottom = itemRect.top + 50;
				buttonrect = itemRect;
				goto bustout;
			} else {
				sound(6000);
				goto loopback;
			}
		}
	}

bustout:
	if (!candead && c[itemHit].stamina < 1) {
		sound(6000);
		goto loopback;
	}

	ploticon3(129, buttonrect);
	if (!track[itemHit]) {
		count--;
		sound(141);
		compassnew = GetCCursor(147 + count);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		track[itemHit] = count + 1;
		icon.top = itemRect.top + 9;
		icon.left = itemRect.left + 9;
		ploticon2(2201 + count);
	} else {
		count++;
		sound(144);
		testvalue = track[itemHit];
		track[itemHit] = FALSE;
		for (t = 0; t <= charnum; t++)
			if (track[t] < testvalue && track[t]) track[t]++;
		compassnew = GetCCursor(147 + count);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		for (t = 0; t <= charnum; t++) {
			updatepictbox(t, FALSE, 1);
			if (track[t]) ploticon2(2200 + track[t]);
		}
		updatecontrols();
	}
	ploticon3(130, buttonrect);

	if (count != 0) goto loopback;

abort:
	SetCCursor(sword);
	if (!in_items) {
		if (!incombat) EraseRect(&textrect);
		for (t = 0; t <= charnum; t++) updatepictbox(t, TRUE, 1);
	}
	updatecontrols();
	return (itemHit + 1);
}

/********************************** getnumspells (CODE 05 + 0x207A, 744B) ****/
/* Populate nspells[0..6] from 1.2.2 class spell tables minus already-known spells. */
void getnumspells(short caste, short level)
{
	char sorc[30][7] = {
		{1,0,0,0,0,0,0}, {2,0,0,0,0,0,0}, {3,1,0,0,0,0,0}, {4,2,0,0,0,0,0},
		{5,3,1,0,0,0,0}, {6,4,2,0,0,0,0}, {7,5,3,1,0,0,0}, {8,6,4,1,0,0,0},
		{9,7,5,2,1,0,0}, {10,8,6,3,1,0,0}, {11,9,7,3,2,1,0}, {12,9,8,4,3,2,0},
		{12,10,8,4,3,2,1}, {12,10,9,5,4,3,1}, {12,11,9,5,4,3,2}, {12,11,9,6,5,4,2},
		{12,11,10,6,5,4,3}, {12,12,10,7,6,5,3}, {12,12,11,7,6,5,4}, {12,12,11,8,6,6,4},
		{12,12,11,8,7,6,5}, {12,12,11,9,7,7,5}, {12,12,11,9,8,7,6}, {12,12,12,10,8,8,6},
		{12,12,12,10,9,9,7}, {12,12,12,11,9,9,8}, {12,12,12,11,10,10,9}, {12,12,12,12,10,10,10},
		{12,12,12,12,11,11,11}, {12,12,12,12,12,12,12}
	};
	char priest[19][7] = {
		{12,0,0,0,0,0,0}, {12,0,0,0,0,0,0}, {12,0,0,0,0,0,0},
		{12,12,0,0,0,0,0}, {12,12,0,0,0,0,0}, {12,12,0,0,0,0,0},
		{12,12,12,0,0,0,0}, {12,12,12,0,0,0,0}, {12,12,12,0,0,0,0},
		{12,12,12,12,0,0,0}, {12,12,12,12,0,0,0}, {12,12,12,12,0,0,0},
		{12,12,12,12,12,0,0}, {12,12,12,12,12,0,0}, {12,12,12,12,12,0,0},
		{12,12,12,12,12,12,0}, {12,12,12,12,12,12,0}, {12,12,12,12,12,12,0},
		{12,12,12,12,12,12,12}
	};
	char paladin[10][7] = {
		{12,0,0,0,0,0,0}, {12,0,0,0,0,0,0}, {12,0,0,0,0,0,0},
		{12,12,0,0,0,0,0}, {12,12,0,0,0,0,0}, {12,12,0,0,0,0,0},
		{12,12,12,0,0,0,0}, {12,12,12,0,0,0,0}, {12,12,12,0,0,0,0},
		{12,12,12,12,0,0,0}
	};

	level--;
	switch (caste) {
	case 3:
		if (characterl.wi > 16) level += (characterl.wi - 16);
		if (level < 7 || level > 16) return;
		for (t = 0; t < 7; t++) nspells[t] = paladin[level - 7][t];
		for (t = 0; t < 7; t++)
			if (nspells[t])
				for (tt = 0; tt < 12; tt++) characterl.spellbook[t][tt] = 1;
		break;
	case 6:
		if (characterl.in > 16) level += (characterl.in - 16);
		if (level > 29) return;
		for (t = 0; t < 7; t++) nspells[t] = sorc[level][t];
		break;
	case 7:
		if (characterl.wi > 16) level += (characterl.wi - 16);
		if (level > 18) return;
		for (t = 0; t < 7; t++) nspells[t] = priest[level][t];
		for (t = 0; t < 7; t++)
			if (nspells[t])
				for (tt = 0; tt < 12; tt++) characterl.spellbook[t][tt] = 1;
		break;
	case 8:
		if (characterl.in > 16) level += (characterl.in - 16);
		if (level > 29) return;
		for (t = 0; t < 7; t++) nspells[t] = sorc[level][t];
		break;
	}

	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < 12; tt++) {
			if (characterl.spellbook[t][tt]) nspells[t]--;
		}
		if (nspells[t] < 0) nspells[t] = 0;
	}
}

/****************** getrange (CODE 05 + 0x2362, 808B) ************************/
/* Scan all combatants for targets in spell range and line of sight. */
short getrange(body, side, flip)
register char body;
char side;
char flip;
{
	char loc_t, total;
	short fromx, fromy;
	Boolean bad;

	total = 0;
	if (body < 10) {
		fromx = pos[body][0];
		fromy = pos[body][1];
	} else {
		fromx = monpos[body - 10][0];
		fromy = monpos[body - 10][1];
	}

	for (loc_t = 0; loc_t < 62; loc_t++) range[loc_t] = 127;

	for (loc_t = 0; loc_t <= charnum; loc_t++) {
		bad = FALSE;
		if (c[loc_t].inbattle) {
			if (c[loc_t].stamina > 0 &&
			    ((c[loc_t].traiter != side && flip != 4) ||
			     (c[loc_t].traiter == side && flip == 4))) {
				if (checkrange(body, pos[loc_t][0], pos[loc_t][1])) {
					if ((spellinfo[0] + spellinfo[1]) > 0) {
						if (!cansee(fromx, fromy, pos[loc_t][0], pos[loc_t][1])) bad = TRUE;
					}
					if (!bad) {
						range[loc_t] = currange;
						total++;
					}
				}
				if (currange < range[61]) range[61] = currange;
			}
		}
	}

	for (loc_t = 0; loc_t < nummon; loc_t++) {
		bad = FALSE;
		if (monster[loc_t].stamina > 0 &&
		    ((monster[loc_t].traiter != side && flip != 4) ||
		     (monster[loc_t].traiter == side && flip == 4))) {
			checkrange(body, monpos[loc_t][0], monpos[loc_t][1]);
			if ((spellinfo[0] + spellinfo[1]) > 0) {
				if (!cansee(fromx, fromy, monpos[loc_t][0], monpos[loc_t][1])) bad = TRUE;
			}
			if (currange <= spellrange && !bad) {
				range[loc_t + 10] = currange;
				total++;
			}
			if (currange < range[61]) range[61] = currange;
		}
	}
	return (total);
}

/************************ getscroll (CODE 05 + 0x268A, 2060B) ****************/
/* Scroll-case dialog (DLOG 154) allowing a character to cast from a scroll. */
short getscroll(void)
{
	GrafPtr oldport;
	short loc_hit;
	short loc_t;
	Boolean first;

	first = TRUE;
	GetPort(&oldport);
	sound(647);
	inscroll = TRUE;
	if (!initems) in_func();

	scroll = GetNewDialog(154, 0L, (WindowPtr)-1L);
	SetPort(scroll);
	gStop = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);

	if (incombat) charselectnew = charup;
	if (!checkfortype(charselectnew, 13, FALSE)) goto more;
	first = FALSE;

over:
	SetPort(scroll);
	RGBBackColor(&greycolor);
	gStop = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	EraseRect(&scroll->portRect);
	DrawDialog(scroll);

over2:
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(19, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	DialogStr(13, "\p");
	pict(0, itemRect);
	DialogStr(16, "\p");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
	ForeColor(yellowColor);
	cleartarget();

	iconhand = 0L;
	for (loc_t = 0; loc_t < 5; loc_t++) {
		GetDItem(scroll, loc_t + 2, &itemType, &itemHandle, &itemRect);
		if (c[charselectnew].scrollcase[loc_t].powerlevel)
			iconhand = GetCIcon(167 + c[charselectnew].scrollcase[loc_t].powerlevel);
		else
			iconhand = GetCIcon(176);

		if (iconhand) {
			PlotCIcon(&itemRect, iconhand);
			DisposeCIcon(iconhand);
		}

		if (c[charselectnew].scrollcase[loc_t].powerlevel) {
			GetIndString(tempstr,
			             1000 * c[charselectnew].scrollcase[loc_t].castcaste +
			             c[charselectnew].scrollcase[loc_t].castlevel,
			             c[charselectnew].scrollcase[loc_t].castnum);
			DialogStr(loc_t + 20, tempstr);
		} else {
			DialogStr(loc_t + 20, "\p");
		}
	}

	SetPort(scroll);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &loc_hit);
		GetDItem(scroll, loc_hit, &itemType, &itemHandle, &buttonrect);

		if (loc_hit == 13) {
			ploticon3(129, buttonrect);
			sound(141);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, 0);
			if (incombat) {
				centerstage(0);
				combatupdate2(charup);
				updatecontrols();
			}
			needupdate = TRUE;
			SelectWindow(scroll);
			goto over;
		}

		if (loc_hit == 12 || loc_hit == 1) {
			ploticon3(129, buttonrect);
			sound(141);
			inspell = 0;
			goto out;
		}

		if (loc_hit == 14 || loc_hit == 15) {
			ploticon3(135, buttonrect);
			sound(141);
		more:
			charselectnew++;
			if (loc_hit == 14) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (!checkfortype(charselectnew, 13, FALSE)) goto more;
			if (!first) {
				ploticon3(136, buttonrect);
				first = FALSE;
			}
			goto over2;
		}

		if (c[charselectnew].stamina < 1) {
			if (!initems) SetPort(look);
			else SetPort(itemswindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			warn(27);
			goto over;
		}

		if (c[charselectnew].condition[25]) {
			if (!initems) SetPort(look);
			else SetPort(itemswindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			warn(25);
			goto over;
		}

		if (c[charselectnew].scrollcase[loc_hit - 7].powerlevel) {
			if (incombat && charselectnew != charup) {
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(10);
				goto over;
			}

			castnum = c[charselectnew].scrollcase[loc_hit - 7].castnum - 1;
			powerlevel = c[charselectnew].scrollcase[loc_hit - 7].powerlevel;
			castcaste = c[charselectnew].scrollcase[loc_hit - 7].castcaste - 1;
			castlevel = c[charselectnew].scrollcase[loc_hit - 7].castlevel;
			loadspell(castcaste, castlevel, castnum);
			usescroll = TRUE;

			if (!incombat && !spellinfo[29] && !encountflag) {
				if (question(-5)) c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
				goto over;
			}
			if (incombat && !spellinfo[28]) {
				if (question(-5)) c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
				goto over;
			}

			c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
			DisposDialog(scroll);
			inscroll = FALSE;
			SetPort(oldport);
			if (encountflag) return (castcaste * 1000 + castlevel * 100 + castnum + 1);
			castspell();
			return (1);
		}
	}

out:
	DisposDialog(scroll);
	inscroll = FALSE;
	SetPort(oldport);
	return (0);
}

/****************************** getselection (CODE 05 + 0x2E96, 28B) *********/
/* Round item ID down to its 200-entry STR# page base (100% canary match). */
short getselection(short tid)
{
	tempselection = (tid / 200) * 200;
	return (tempselection);
}

/******************************** getword (CODE 05 + 0x2EB2, 146B) ***********/
/* Prompt player for a keyword in DLOG 157 and store Pascal string in demodata. */
void getword(void)
{
	DialogPtr win;
	CCrsrHandle edit;

	edit = GetCCursor(155);
	SetCCursor(edit);
	DisposCCursor(edit);

	win = GetNewDialog(157, 0L, (WindowPtr)-1L);
	SetPort(win);
	TextSize(18);
	TextFont(font);
	ForeColor(yellowColor);

	do {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	} while (itemHit != 1);

	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, (unsigned char *)demodata);
	DisposDialog(win);
	SetCCursor(sword);
}

/***************************** Gender (CODE 05 + 0x2F44, 612B) ***************/
/* Character generation gender picker dialog (DLOG 133). */
void Gender(void)
{
	short oldhit;

	oldhit = 2;
	gGeneration = GetNewDialog(133, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	TextSize(22);
	ForeColor(yellowColor);
	TextFont(font);
	gStop = FALSE;

	GetDItem(gGeneration, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	DrawPicture(gen, &itemRect);
	MoveTo(itemRect.left + 30, itemRect.top + 25);
	DrawString("\pMale");

	GetDItem(gGeneration, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	DrawPicture(gen, &itemRect);
	MoveTo(itemRect.left + 30, itemRect.top + 25);
	DrawString("\pFemale");

	while (gStop == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit != 6 && itemHit != 1) {
			GetDItem(gGeneration, itemHit + 5, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
			sound(130);
			GetDItem(gGeneration, oldhit + 2, &itemType, &itemHandle, &itemRect);
			DrawPicture(non, &itemRect);
			characterl.gender = itemHit - 1;
			GetDItem(gGeneration, itemHit + 2, &itemType, &itemHandle, &itemRect);
			DrawPicture(on, &itemRect);
			oldhit = itemHit;
			upbutton(FALSE);
		} else if ((itemHit == 6 || itemHit == 1) && characterl.gender != 0) {
			GetDItem(gGeneration, 6, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			gStop = TRUE;
		} else if (itemHit == 6 || itemHit == 1) {
			sound(6000);
		}
	}

	DisposDialog(gGeneration);
}
