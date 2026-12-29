/*
 * Realmz 3.3 -- CODE 15 Part A1 (0xA00F0004..0xA00F0A2F).
 *
 * bodycount, monsterupdate, updatenpcmenu (bodycount.c).
 */

#include "realmz_globals.h"

typedef struct {
	unsigned char hd;          /* +0x00 */
	unsigned char bonus;       /* +0x01 */
	unsigned char dx;          /* +0x02 */
	unsigned char pict;        /* +0x03 */
	unsigned char movementmax; /* +0x04 */
	char ac;                   /* +0x05 */
	char magres;               /* +0x06 */
	char dist;                 /* +0x07 */
	char traiter;              /* +0x08 */
	char size;                 /* +0x09 */
	char type[8];              /* +0x0A .. +0x11 */
	char noofattacks;          /* +0x12 */
	char noofmagattacks;       /* +0x13 */
	char attacks[5][4];        /* +0x14 .. +0x27 */
	char damplus;              /* +0x28 */
	char castpercent;          /* +0x29 */
	char runpercent;           /* +0x2A */
	char surrenderpercent;     /* +0x2B */
	char misslepercent;        /* +0x2C */
	char cansum;               /* +0x2D */
	char save[6];              /* +0x2E .. +0x33 */
	char immune[6];            /* +0x34 .. +0x39 */
	short money[3];            /* +0x3A .. +0x3F */
	short spells[10];          /* +0x40 .. +0x53 */
	short items[6];            /* +0x54 .. +0x5F */
	short weapon;              /* +0x60 .. +0x61 */
	short iconid;              /* +0x62 .. +0x63 */
	short spellpoints;         /* +0x64 .. +0x65 */
	short exp;                 /* +0x66 .. +0x67 */
	short stamina;             /* +0x68 .. +0x69 */
	short staminamax;          /* +0x6A .. +0x6B */
	short underneath[2][2];    /* +0x6C .. +0x73 */
	char target;               /* +0x74 */
	char guarding;             /* +0x75 */
	char notonmenu;            /* +0x76 */
	char beenattacked;         /* +0x77 */
	char movement;             /* +0x78 */
	char magtohit;             /* +0x79 */
	char condition[40];        /* +0x7A .. +0xA1 */
	char lr;                   /* +0xA2 */
	char up;                   /* +0xA3 */
	char attacknum;            /* +0xA4 */
	char bonusattack;          /* +0xA5 */
	short todoondeath;         /* +0xA6 .. +0xA7 */
	short maxspellpoints;      /* +0xA8 .. +0xA9 */
	char monname[40];          /* +0xAA .. +0xD1 */
} MonsterRec33;

extern MonsterRec33 monster33[];
extern MonsterRec33 holdover[];
extern short nummon33;
extern short heldover;
extern char onlynpcs;
extern PixPatHandle base;
extern short leftshift, downshift;
extern long grow_g;
extern MenuHandle gNPC;

extern void upbutton(short flag);
extern void downbutton(short flag);
extern void sound(short id);
extern short Rand(short max);
extern void DialogStr(short itemno, StringPtr s);
extern void delay(short ticks);
extern void string(short val);
extern void ploticon2(short id);
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

void bodycount(void);
short monsterupdate(short who, Rect where);
void updatenpcmenu(void);

/************************** bodycount (CODE 15 + 0x0004, 2080B) **************************/
void bodycount(void)
{
	DialogPtr bodyc;
	short count = 0;
	short maxtochose = 4;
	CCrsrHandle compassnew;
	char sel[110];
	char chosen = 0;

	for (t = 0; t < 110; t++) sel[t] = 0;

	for (t = 0; t < nummon33; t++) {
		monster33[t].beenattacked = monster33[t].condition[0] = monster33[t].condition[1] =
			monster33[t].condition[2] = monster33[t].condition[5] = monster33[t].condition[29] =
			monster33[t].condition[38] = 0;
		if (monster33[t].cansum < 0) monster33[t].traiter = 0;
		if ((monster33[t].stamina > 0) && (!monster33[t].traiter) && (monster33[t].cansum) &&
			(((onlynpcs) && (monster33[t].cansum == -1)) || (!onlynpcs))) {
			sel[count++] = t + 1;
		}
	}

	if (!count) return;

	MaxMem(&grow_g);

	bodyc = GetNewDialog(173, 0L, (WindowPtr)-1L);
	gCurrent = bodyc;
	SetPort(bodyc);
	BackPixPat(base);
	ForeColor(yellowColor);
	MoveWindow(bodyc, leftshift, downshift, 0);
	ShowWindow(bodyc);
	EraseRect(&bodyc->portRect);
	DrawDialog(bodyc);
	ForeColor(blackColor);
	BackColor(whiteColor);
	TextFont(3);
	TextSize(10);

	grow_g = t;
	sound(29999 + Rand(4));

	for (t = 0; t < count - 1; t++) {
		for (tt = 0; tt < count - 1; tt++) {
			if ((monster33[sel[tt] - 1].stamina < monster33[sel[tt + 1] - 1].stamina) ||
				(monster33[sel[tt + 1] - 1].cansum == -1)) {
				temp = sel[tt];
				sel[tt] = sel[tt + 1];
				sel[tt + 1] = temp;
			}
		}
	}

	for (t = 0; t < 32; t++) {
		if (sel[t]) {
			GetDItem(bodyc, t + 3, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			monsterupdate(sel[t] - 1, buttonrect);

			if ((monster33[abs(sel[t]) - 1].cansum == -1) && (chosen < 6)) {
				downbutton(0);
				sel[t] = -abs(sel[t]);
				chosen++;
			}
		}
	}

	for (t = 0; t < 32; t++)
		if (sel[t] < 0) maxtochose++;
	if (maxtochose > 6) maxtochose = 6;

	for (t = 0; t < 10; t++) {
		if (sel[t] > 0) {
			GetDItem(bodyc, t + 3, &itemType, &itemHandle, &buttonrect);
			if (chosen < maxtochose) {
				downbutton(0);
				sel[t] = -abs(sel[t]);
				chosen++;
			}
		}
	}

over:
	gCurrent = bodyc;
	SetPort(bodyc);
	sound(29999 + Rand(4));
	ForeColor(blackColor);
	BackColor(whiteColor);
	BeginUpdate(bodyc);
	EndUpdate(bodyc);

	compassnew = GetCCursor(147 - chosen + maxtochose);
	if (compassnew) {
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(bodyc, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 2) goto out;

		if ((itemHit > 2) && (itemHit < 35)) {
			if (((chosen > (maxtochose - 1)) && (sel[itemHit - 3] > 0)) || (!sel[itemHit - 3])) {
toomany:
				TextMode(1);
				TextSize(12);
				ForeColor(yellowColor);
				DialogStr(41, (StringPtr)"\pYou have already bagged your limit -OR- there is no monster here.");
				sound(6000);
				delay(120);
				DialogStr(41, (StringPtr)"\p");
				goto over;
			} else if (sel[itemHit - 3] < 0) {
				if (monster33[abs(sel[itemHit - 3]) - 1].cansum == -1) {
					upbutton(0);
					sound(141);
					sel[itemHit - 3] = abs(sel[itemHit - 3]);
					chosen--;

					TextMode(0);
					TextSize(12);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					DialogStr(41, (StringPtr)"\pThis NPC may be important to the scenario.  Leave behind at your own risk.");
					sound(6000);
					delay(120);
					DialogStr(41, (StringPtr)"\p");
					goto over;
				}
				upbutton(0);
				sound(141);
				sel[itemHit - 3] = abs(sel[itemHit - 3]);
				chosen--;
			} else if (chosen < maxtochose) {
				downbutton(0);
				sound(141);
				sel[itemHit - 3] = -abs(sel[itemHit - 3]);
				chosen++;
			} else {
				goto toomany;
			}
		}

		compassnew = GetCCursor(147 - chosen + maxtochose);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
	}

out:
	heldover = chosen;
	for (t = 0; t < 32; t++) {
		if (sel[t] < 0) {
			chosen--;
			holdover[chosen] = monster33[abs(sel[t]) - 1];
			for (tt = 0; tt < 4; tt++)
				if (holdover[chosen].condition[tt] > 0) holdover[chosen].condition[tt] = 0;
			holdover[chosen].condition[35] = 0;
			monster33[abs(sel[t]) - 1].stamina = monster33[abs(sel[t]) - 1].hd = 0;
			for (tt = 0; tt < 6; tt++) monster33[abs(sel[t]) - 1].items[tt] = 0;
			for (tt = 0; tt < 3; tt++) monster33[abs(sel[t]) - 1].money[tt] = 0;
		}
	}
	updatenpcmenu();
	for (t = 0; t < 100; t++) monster33[t].stamina = 0;
	DisposDialog(bodyc);
}

/************************** monsterupdate (CODE 15 + 0x0824, 316B) ***********************/
short monsterupdate(short who, Rect where)
{
	ForeColor(yellowColor);
	MoveTo(where.left + 5, where.bottom + 14);
	string(monster33[who].stamina);
	MoveTo(where.left + 40, where.bottom + 14);
	string(monster33[who].staminamax);

	ForeColor(whiteColor);
	MoveTo(where.left + 5, where.bottom + 29);
	string(monster33[who].spellpoints);
	MoveTo(where.left + 40, where.bottom + 29);
	string(monster33[who].maxspellpoints);

	if (monster33[who].cansum == -1) {
		icon.top = where.top;
		icon.left = where.left;
		ploticon2(2003);
	}

	iconhand = 0L;
	iconhand = GetCIcon(monster33[who].iconid);

	if (!monster33[who].size) InsetRect(&where, 19, 19);
	if (monster33[who].size == 2) InsetRect(&where, 3, 19);
	if (monster33[who].size == 1) InsetRect(&where, 19, 3);
	if (monster33[who].size == 3) InsetRect(&where, 3, 3);

	if (iconhand) {
		PlotCIcon(&where, iconhand);
		DisposCIcon(iconhand);
	}
	return 0;
}

/************************** updatenpcmenu (CODE 15 + 0x0960, 208B) ***********************/
void updatenpcmenu(void)
{
	short t;

	EnableItem(gNPC, 0);

	for (t = 1; t < 7; t++) {
		SetItem(gNPC, t, (StringPtr)"\p ");
		DisableItem(gNPC, t);
		SetItemIcon(gNPC, t, 0);
	}

	for (t = 1; t <= heldover; t++) {
		EnableItem(gNPC, t);
		strcpy((char *)tempstr, holdover[t - 1].monname);
		CtoPstr((char *)tempstr);
		SetItem(gNPC, t, tempstr);
		if (holdover[t - 1].iconid < 512)
			SetItemIcon(gNPC, t, holdover[t - 1].iconid);
		holdover[t - 1].beenattacked = holdover[t - 1].guarding = holdover[t - 1].target = 0;
	}
}
