/*
 * Realmz 1.2.2 — CODE 10 Part B (part 2: 0x460A..0x4EC5, 10 functions).
 *
 * Dungeon map/wall rendering (updatewalls, plotwall), flame/condition tick
 * animations (tickcheck, updatetorch), 3D button bevels (downbutton, upbutton),
 * and missile/weapon helpers (finddxdy, toweap, tomissle, missileset).
 */

#include "realmz_globals.h"

extern Rect tiny[20];
extern Rect box, backrect, spell, icon;
extern char head;
extern ControlHandle torch;
extern RGBColor darkgrey, lightgrey;
extern char pos[10][2];
extern char monpos[40][2];
extern char spelllook1;
extern unsigned long oldflametick;
extern char flamestage;

extern void xy(short mode);
extern short checkforitem(short id, short a, short b);
extern void ploticon3(short id, Rect r);
extern void ploticon2(short id);
extern short twixt(short val, short lo, short hi);
extern void loaditem(short id);
extern short wear(short who, short slot, short mode);
extern short checkforenemy(short mode);
extern short direction();

void updatewalls(long x, long y);
void plotwall(short id);
void tickcheck(void);
void updatetorch(void);
void downbutton();
void upbutton();
void finddxdy();
void toweap();
short tomissle();
void missileset();

/****************************** updatewalls (CODE 10 + 0x460A, 352B) ****************************/
/* Renders the 20x20 2D dungeon wall grid into gbuff2 and blits to look window */
void updatewalls(long x, long y)
{
	long t, tt;

	SetPort(look);
	CopyBits(*gthePixels, *gbuff2, &tiny[15], &backrect, 0, 0L);

	box.top = -16;
	box.bottom = 0;

	for (t = y; t < y + 20; t++) {
		box.top += 16;
		box.bottom += 16;
		box.left = -16;
		box.right = 0;
		for (tt = x; tt < x + 20; tt++) {
			box.left += 16;
			box.right += 16;
			if ((t > -1) && (t < 90) && (tt > -1) && (tt < 90))
				plotwall(field[t][tt]);
		}
	}

	if (!editon) {
		box.top = box.left = 160;
		box.right = box.bottom = 176;
		CopyBits(*gthePixels, *gbuff2, &tiny[head + 15], &box, 36, 0L);
	}

	CopyBits(*gbuff2, &thePort->portBits, &backrect, &backrect, 0, 0L);
	xy(0);
}

/****************************** plotwall (CODE 10 + 0x476A, 120B) ****************************/
/* Composites bit-flagged wall/door tiles from gthePixels onto gbuff2 at box */
void plotwall(short id)
{
	register char t;
	char stop = 7;

	if (!editon) {
		if (BitTst(&id, 8)) return;
	} else {
		stop += 5;
	}

	for (t = 0; t < stop; t++) {
		if (BitTst(&id, 15 - t))
			CopyBits(*gthePixels, *gbuff2, &tiny[t], &box, 36, 0L);
	}
}

/****************************** tickcheck (CODE 10 + 0x47E2, 298B) ****************************/
/* Animates torch flame and active party condition icons every 10 ticks */
void tickcheck(void)
{
	if (!look) return;
	if (TickCount() > oldflametick + 10) {
		SetPort(mainwin);
		oldflametick = TickCount();
		if (partycondition[0]) {
			icon.top = 383 - partycondition[0] / 4;
			icon.left = 526;
			icon.right = icon.left + 16;
			icon.bottom = icon.top + 16;
			ploticon3(146 + flamestage, icon);
		}
		icon.top = 330;
		icon.left = 328;
		for (t = 1; t < 9; t++) {
			OffsetRect(&icon, 39, 0);
			if (t == 5) OffsetRect(&icon, -156, 40);
			if (partycondition[t]) ploticon2(t * 8 + 13992 + flamestage);
		}
		flamestage++;
		if (flamestage > 7) flamestage = 0;
	}
}

/****************************** updatetorch (CODE 10 + 0x490C, 288B) ****************************/
/* Redraws the torch indicator and bevel state based on party light duration */
void updatetorch(void)
{
	Rect mainrect;
	char stop = 0;

	RGBBackColor(&greycolor);
	mainrect.left = 530;
	mainrect.right = mainrect.left + 8;

	buttonrect = (**torch).contrlRect;
	if (checkforitem(805, FALSE, -1)) upbutton(TRUE);

	if (partycondition[0]) {
		stop = partycondition[0] / 31 + 1;
	} else if (checkforitem(805, FALSE, -1)) {
		stop = 2;
		mainrect.left -= 6;
		mainrect.right += 7;
		mainrect.top = 331;
		mainrect.bottom = mainrect.top + 70;
		EraseRect(&mainrect);
	}

	mainrect.left = 530;
	mainrect.right = mainrect.left + 8;
	mainrect.top = 391;

	if (stop) {
		for (t = 0; t < stop; t++) {
			mainrect.top -= 7;
			mainrect.bottom = mainrect.top + 16;
			ploticon3(154, mainrect);
		}
	} else {
		mainrect.left -= 6;
		mainrect.right += 7;
		mainrect.top = 331;
		mainrect.bottom = mainrect.top + 70;
		EraseRect(&mainrect);
	}
}

/****************************** downbutton (CODE 10 + 0x4A2C, 120B) ****************************/
/* Draws a depressed 3D bevel around buttonrect */
void downbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	RGBForeColor(&darkgrey);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	RGBForeColor(&lightgrey);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	SetPort(oldport);
}

/****************************** upbutton (CODE 10 + 0x4AA4, 134B) ****************************/
/* Draws a raised 3D bevel around buttonrect and restores grey/yellow colors */
void upbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	RGBForeColor(&lightgrey);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	RGBForeColor(&darkgrey);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	SetPort(oldport);
}

/****************************** finddxdy (CODE 10 + 0x4B2A, 274B) ****************************/
/* Computes unit direction vector between attacker and target and loads missile sprite */
void finddxdy(from, to)
char from, to;
{
	char tempx, tempy, tempx1, tempy1;
	float dx = 0;
	float dy = 0;

	if (from > 9) {
		from -= 10;
		tempx1 = monpos[from][0];
		tempy1 = monpos[from][1];
	} else {
		tempx1 = pos[from][0];
		tempy1 = pos[from][1];
	}

	if (to < 9) {
		tempx = pos[to][0];
		tempy = pos[to][1];
	} else {
		to -= 10;
		tempx = monpos[to][0];
		tempy = monpos[to][1];
	}

	if (tempx < tempx1 - 1) dx = -1;
	if (tempx > tempx1 + 1) dx = 1;
	if (tempy < tempy1 - 1) dy = -1;
	if (tempy > tempy1 + 1) dy = 1;

	missileset(dx, dy);
}

/****************************** toweap (CODE 10 + 0x4C3C, 238B) ****************************/
/* Switches character to melee weapon, equipping one from inventory if unarmed */
void toweap(who)
char who;
{
	*(char *)&c[who].pad6a2 = 0;
	if (c[who].armor[2]) {
		loaditem(c[who].armor[2]);
		c[who].weaponsound = item.sound;
		return;
	}
	c[who].weaponsound = 38;
	for (tt = 0; tt < c[who].numitems; tt++) {
		if (twixt(c[who].items[tt].id, 0, 200)) {
			loaditem(c[who].items[tt].id);
			if (item.type == 2) {
				if (wear(who, tt, 0)) return;
			}
		}
	}
}

/****************************** tomissle (CODE 10 + 0x4D2A, 118B) ****************************/
/* Returns 1 if character can fire a missile weapon (no adjacent enemy, has bow/ammo) */
short tomissle(who)
char who;
{
	if (checkforenemy(1)) return (FALSE);
	if (!c[who].armor[15]) return (FALSE);
	loaditem(c[who].armor[15]);
	if (twixt(item.itemid, 104, 108) && !c[who].armor[10]) return (0);
	return (1);
}

/****************************** missileset (CODE 10 + 0x4DA0, 294B) ****************************/
/* Loads directional missile CIcon and copies it into gthePixels offscreen sheet */
void missileset(dx, dy)
float dx, dy;
{
	Rect targetrect;

	SetPort(mainwin);
	targetrect.right = 0;
	targetrect.top = 0;
	targetrect.left = -32;
	targetrect.bottom = 32;
	OffsetRect(&targetrect, spelllook1 * 32, 0);
	iconhand = 0L;
	if (spelllook1 > 3)
		iconhand = GetCIcon(12032);
	else
		iconhand = GetCIcon(11992 + spelllook1 * 8 + direction(dx, dy));

	if (iconhand) {
		ForeColor(blackColor);
		BackColor(whiteColor);
		PlotCIcon(&spell, iconhand);
		if (iconhand) {
			CopyBits((BitMap *)&(**iconhand).iconPMap, *gthePixels,
				&(**iconhand).iconPMap.bounds, &targetrect, 0, 0L);
			DisposeCIcon(iconhand);
		}
		RGBBackColor(&greycolor);
	}
}


extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern DialogPtr gCurrent, templewindow;
extern Str255 tempstr;
extern CharRecord characterl;
extern short templecost;
extern short font, itemType, itemHit;
extern Rect itemRect;
extern Handle itemHandle;
extern long moneypool[3];
extern char charnum, charselectnew, intemple;
extern void in(void);
extern void sound(short id);
extern void DialogNum(short item, short val);
extern void DialogNumLong(short item, long val);
extern void DialogStr(short item, Str255 str);
extern void pict(short id, Rect r);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void heal(short who, short amt, short mode);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void viewcharacter(short who, short mode);
extern short question(short id);
extern void pool(void);
extern void share(void);
extern short showcondition(short a, short b, short c);
extern void ShowStats(void);
extern void spelllist(short who, short special);
extern void swap(void);
void temple(void);

/****************************** temple (CODE 10 + 0x2D8E, 2294B) ****************************/
/* Modal temple dialog for healing, curing conditions, and resurrection */
void temple(void)
{
	short cost[9] = {250, 350, 850, 200, 750, 200, 350, 550, 1500};
	short templong, conditionindex = 0;
	float tempcost;

	in();

	for (t = 0; t < 9; t++) {
		tempcost = cost[t];
		tempcost *= templecost;
		tempcost /= 100;
		cost[t] = tempcost;
	}

	templewindow = GetNewDialog(159, 0L, (WindowPtr)-1L);
	sound(10105);

bigupdate:
	SetPort(templewindow);
	gCurrent = templewindow;
	TextFont(font);
	TextSize(14);
	TextFace(bold);

	for (t = 15; t < 24; t++) {
		GetDItem(templewindow, t, &itemType, &itemHandle, &buttonrect);
		upbutton(0);
		DialogNum(t + 31, cost[t - 15]);
	}

	for (t = 24; t < 37; t++) {
		GetDItem(templewindow, t, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}

update:
	SetPort(templewindow);
	ForeColor(yellowColor);
	TextSize(14);

	CtoPstr(c[charselectnew].name);
	DialogStr(65, (StringPtr)c[charselectnew].name);
	PtoCstr((StringPtr)c[charselectnew].name);

	if (c[charselectnew].stamina < c[charselectnew].staminamax)
		ForeColor(redColor);
	DialogNum(66, c[charselectnew].stamina);
	ForeColor(yellowColor);
	DialogNum(67, c[charselectnew].staminamax);

	DialogStr(5, "\p");
	pict(0, itemRect);
	DialogStr(14, "\p");
	ploticon3(c[charselectnew].portrait, itemRect);

	if (c[charselectnew].stamina < 1) {
		InsetRect(&itemRect, -9, -9);
		ploticon3(2019, itemRect);
		InsetRect(&itemRect, 9, 9);
		if (c[charselectnew].stamina < -9)
			ploticon3(2015, itemRect);
		else
			ploticon3(177, itemRect);
	}

	DialogNum(55, c[charselectnew].money[0]);
	DialogNumLong(56, moneypool[0]);

	for (t = 0; t < 5; t++)
		DialogStr(59 + t, "\p");
	for (t = 0; t < 40; t++) {
		if (c[charselectnew].condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(59 + conditionindex++, tempstr);
			if (conditionindex == 5) break;
		}
	}
	conditionindex = 0;

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(templewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if ((itemHit > 14) && (itemHit < 24)) {
			downbutton(0);
			sound(10129);
			if (cost[itemHit - 15] < (c[charselectnew].money[0] + moneypool[0])) {
				templong = cost[itemHit - 15];
				moneypool[0] -= templong;
				if (moneypool[0] < 0) {
					c[charselectnew].money[0] += moneypool[0];
					c[charselectnew].load += moneypool[0];
					moneypool[0] = 0;
				}
				switch (itemHit) {
				case 15:
					heal(charselectnew, Rand(8), FALSE);
					break;
				case 16:
					heal(charselectnew, randrange(3, 24), FALSE);
					break;
				case 17:
					heal(charselectnew, 5000, FALSE);
					break;
				case 18:
					c[charselectnew].condition[28] = 0;
					break;
				case 19:
					c[charselectnew].condition[26] = 0;
					break;
				case 20:
					c[charselectnew].condition[9] = 0;
					break;
				case 21:
					c[charselectnew].condition[27] = 0;
					break;
				case 22:
					spelllist(charselectnew, 62);
					break;
				case 23:
					spelllist(charselectnew, 64);
					break;
				}
				upbutton(0);
				goto update;
			} else {
				warn(49);
			}
			upbutton(0);
		}

		ForeColor(yellowColor);

		if (itemHit == 10) {
			ploticon3(129, buttonrect);
			in();
			swap();
			updatemain(FALSE, -1);
			goto bigupdate;
		}

		if (itemHit == 5) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, -1);
			DrawDialog(templewindow);
			goto bigupdate;
		}

		if ((itemHit == 6) || (itemHit == 7)) {
			ploticon3(135, buttonrect);
			sound(141);
			charselectnew++;
			if (itemHit == 6) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			ploticon3(136, buttonrect);
			goto update;
		}

		if ((itemHit == 11) || (itemHit == 1)) {
			ploticon3(129, buttonrect);
			in();
			if ((moneypool[0]) || (moneypool[1]) || (moneypool[2])) {
				if (question(6))
					swap();
				else
					moneypool[0] = moneypool[1] = moneypool[2] = 0;
			}
			DisposDialog(templewindow);
			updatemain(FALSE, -1);
			intemple = FALSE;
			return;
		}

		if ((itemHit == 8) || (itemHit == 9)) {
			ploticon3(133, buttonrect);
			if (itemHit == 8)
				pool();
			else
				share();
			DialogNum(55, c[charselectnew].money[0]);
			DialogNumLong(56, moneypool[0]);
			ploticon3(134, buttonrect);
		}

		if (itemHit == 3) {
			downbutton(FALSE);
			if (showcondition(charselectnew, charselectnew, 1) > -1) {
				characterl = c[charselectnew];
				ShowStats();
			}
			upbutton(FALSE);
		}

		if (itemHit == 2) {
			downbutton(FALSE);
			showcondition(charselectnew, charselectnew, 0);
			upbutton(FALSE);
		}
	}
}

