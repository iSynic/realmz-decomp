/*
 * Realmz 2.0.4 — CODE 10 Part B (part 2: 0x647C..0x6B6B, 8 functions).
 *
 * Flame/condition tick animations (tickcheck, updatetorch), 3D button bevels
 * (downbutton, upbutton), and missile/weapon helpers (finddxdy, toweap,
 * tomissle, missileset).
 */

#include "realmz_globals.h"

extern Rect box, backrect, spell, icon;
extern ControlHandle torch;
extern RGBColor darkgrey, lightgrey;
extern char pos[10][2];
extern char monpos[40][2];
extern char spelllook1;
extern unsigned long oldflametick;
extern char flamestage;
extern PixPatHandle darkgrey_ppat, lightgrey_ppat;
extern void loadspell(short id);

extern short checkforitem(short id, short a, short b);
extern void ploticon3(short id, Rect r);
extern void ploticon2(short id);
extern short twixt(short val, short lo, short hi);
extern void loaditem(short id);
extern short wear(short who, short slot, short mode);
extern short checkforenemy(short mode);
extern short direction();

void tickcheck(void);
void updatetorch(void);
void downbutton();
short upbutton();
void finddxdy();
short toweap();
short tomissle();
void missileset();

/****************************** tickcheck (CODE 10 + 0x647C, 298B) ****************************/
/* Animates torch flame and active party condition icons every 10 ticks */
void tickcheck(void)
{
	if (!look) return;
	/* Added in 3.3: reset font if invalid */
	if ((font != 1601) && (font != 3))
		font = 3;
	if (TickCount() > oldflametick + 10) {
		SetPort(mainwin);
		oldflametick = TickCount();
		if (partycondition[0]) {
			/* Changed in 3.3: top = 367 - cond/4 clamped to 331, height = 30 */
			icon.top = 367 - partycondition[0] / 4;
			if (icon.top < 331)
				icon.top = 331;
			icon.left = 526;
			icon.right = icon.left + 16;
			icon.bottom = icon.top + 30;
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

/****************************** updatetorch (CODE 10 + 0x65A6, 288B) ****************************/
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

/****************************** downbutton (CODE 10 + 0x71B0, 120B) ****************************/
/* Draws a depressed 3D bevel around buttonrect */
void downbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	/* Changed in 3.3: PenPixPat instead of RGBForeColor */
	PenPixPat(darkgrey_ppat);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	PenPixPat(lightgrey_ppat);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	SetPort(oldport);
}

/****************************** upbutton (CODE 10 + 0x7228, 136B) ****************************/
/* Draws a raised 3D bevel around buttonrect and restores grey/yellow colors */
short upbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	/* Changed in 3.3: PenPixPat instead of RGBForeColor */
	PenPixPat(lightgrey_ppat);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	PenPixPat(darkgrey_ppat);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	SetPort(oldport);
	return (0);
}

/****************************** finddxdy (CODE 10 + 0x67C4, 274B) ****************************/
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

/****************************** toweap (CODE 10 + 0x73C2, 248B) ****************************/
/* Switches character to melee weapon, equipping one from inventory if unarmed */
short toweap(who)
char who;
{
	*(char *)&c[who].pad6a2 = 0;
	if (c[who].armor[2]) {
		loaditem(c[who].armor[2]);
		c[who].weaponsound = item.sound;
		return (0);
	}
	c[who].weaponsound = c[who].gender * 8 + 30;
	for (tt = 0; tt < c[who].numitems; tt++) {
		if (c[who].items[tt].id < 200) {
			loaditem(c[who].items[tt].id);
			if (abs(item.type) == 2) {
				if (wear(who, tt, 0)) return (1);
			}
		}
	}
	return (0);
}

/****************************** tomissle (CODE 10 + 0x74BA, 90B) ****************************/
/* Returns 1 if character can fire a missile weapon (no adjacent enemy, valid missile spell) */
short tomissle(who)
char who;
{
	if (checkforenemy(1)) return (FALSE);
	if (!c[who].armor[15]) return (FALSE);
	loaditem(c[who].armor[15]);
	/* Changed in 3.3: check spellinfo[23] via loadspell(item.sp2) */
	loadspell(item.sp2);
	if (spellinfo[23] != 1) return (0);
	return (1);
}

/****************************** missileset (CODE 10 + 0x6A46, 294B) ****************************/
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
