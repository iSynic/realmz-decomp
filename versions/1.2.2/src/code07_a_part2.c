/*
 * Realmz 1.2.2 -- CODE 7 Part A2 (movemonster, moveparty, Name, number, itemcost).
 */

#include "realmz_globals.h"

extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern char monsterup;
extern char deltay;
extern char numenemy;
extern unsigned char f710_base, f70f_solid, f70d_solid2;
extern short shop_inflation;

extern void checkforenemy(short mode);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void placemonster(short x, short y, short who);
extern void drawbody(short who, short a, short b);
extern void sound(short id);
extern void collide(short who, short mode);
extern void delay(short ticks);
extern void centerfield(short x, short y);
extern char getmovecost(short tile);
extern void shift(short x, short y, short target);
extern short question(short id);
extern void in(void);
extern void swap(void);
extern void updatemain(short a, short b);
extern void updatecontrols(void);
extern void centerpict(short mode);
extern void ploticon3(short id, Rect r);
extern void warn(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void scratch(void);
extern void string(short number);

short movemonster(void);
void moveparty();
short Name(short mode);
void number(void);
void itemcost(void);

/****************************** movemonster (0xA00722B0, 1536B) ************************/
/* Advances the active monster one step toward (or fleeing from) its combat target. */
short movemonster(void)
{
	register char retreat = 1;
	short monhit[4];
	char targetx, targety;
	short numtry = 0;
	char tempcost, cost;
	register char monx, mony;
	register short idx;
	register char temptarget;

	if (monster[monsterup].condition[0]) {
		retreat = -1;
		checkforenemy(1);
	}

	tempcost = cost = 0;
	temptarget = monster[monsterup].target;
	if (temptarget < 9) {
		targetx = pos[temptarget][0];
		targety = pos[temptarget][1];
	} else {
		targetx = monpos[temptarget - 10][0];
		targety = monpos[temptarget - 10][1];
	}

	monx = monpos[monsterup][0];
	mony = monpos[monsterup][1];
	size = monster[monsterup].size;
	deltax = deltay = 0;

	if (monx < targetx) deltax = 1 * retreat;
	if (monx > targetx) deltax = -1 * retreat;
	if (mony < targety) deltay = 1 * retreat;
	if (mony > targety) deltay = -1 * retreat;

	monster[monsterup].lr = deltax;
	monster[monsterup].pad6_odd = deltay;

goback:
	if (numtry++ > 20) {
		monster[monsterup].target = -1;
		monster[monsterup].movement = 0;
		return FALSE;
	}

	monhit[0] = monhit[1] = monhit[2] = monhit[3] = f710_base;
	monhit[0] = abs(field[monx + fieldx + deltax][mony + fieldy + deltay]);
	if ((size == 1) || (size == 3))
		monhit[1] = abs(field[monx + fieldx + deltax][mony + fieldy + deltay - 1]);
	if (size > 1)
		monhit[2] = abs(field[monx + fieldx + deltax - 1][mony + fieldy + deltay]);
	if (size == 3)
		monhit[3] = abs(field[monx + fieldx + deltax - 1][mony + fieldy + deltay - 1]);

	for (idx = 0; idx <= size; idx++) {
		if ((!deltax) && (!deltay)) goto doshift;
		if ((size == 2) && (idx == 1)) idx++;
		if (monhit[idx] == q[lightthresh]) monhit[idx] = f710_base;
		if (monhit[idx] <= (short)f70f_solid) {
			if ((!size) || (monhit[idx] <= (short)f70d_solid2)) {
doshift:
				shift(monpos[monsterup][0], monpos[monsterup][1], temptarget);
				goto goback;
			}
		}
		tempcost = getmovecost(monhit[idx]);
		if (tempcost > cost) cost = tempcost;
		if (cost > monster[monsterup].movement) goto goback;
	}

	if (monster[monsterup].condition[0]) checkforenemy(2);
	bodyground(monsterup + 10, 0);
	bodyfield(monsterup + 10);
	monpos[monsterup][0] = monx + deltax;
	monpos[monsterup][1] = mony + deltay;
	monster[monsterup].movement -= cost;
	placemonster(monx + deltax, mony + deltay, monsterup);
	drawbody(monsterup + 10, 0, 0);
	sound(10000);
	collide(q[lightthresh], 0);
	delay(delayspeed / 2);

	if ((fieldx + monx + deltax < 2) || (fieldy + mony + deltay < 2) ||
	    (fieldx + monx + deltax > 87) || (fieldy + mony + deltay > 87)) {
		monster[monsterup].movement = monster[monsterup].pad4_a = 0;
		lightthresh--;
		monster[monsterup].pad2b[1] = 101;
	}

	if ((monpos[monsterup][0] < 1) || (monpos[monsterup][0] > 8) ||
	    (monpos[monsterup][1] < 1) || (monpos[monsterup][1] > 8)) {
		centerfield(monpos[monsterup][0], monpos[monsterup][1]);
	}
	return TRUE;
}

/****************************** moveparty (0xA00728B0, 286B) ***************************/
/* Moves the party forward/backward on the overland map and handles moneypool/shops. */
void moveparty(forward)
char forward;
{
	long unused;

	if ((moneypool[0] || moneypool[1] || moneypool[2]) && forward) {
		if (question(6)) {
			in();
			swap();
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			updatemain(-1, 0);
			return;
		} else {
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
		}
	}

	if (indung) return;

	if (forward) {
		if (logloaded || templeavail) {
			campavail = TRUE;
			logloaded = inshop = currentlog = intemple = templeavail = FALSE;
			updatecontrols();
		}
		campavail = TRUE;
		logloaded = inshop = currentlog = intemple = templeavail = FALSE;
	}

	lookx += deltax * forward;
	looky += deltay * forward;
	centerpict(1);
	SetPort(mainwin);
}

/****************************** Name (0xA00729CE, 846B) ********************************/
/* Prompts for a new character name (mode 0) or generic string input (mode != 0). */
short Name(short mode)
{
	FILE *fp;
	short ok = TRUE;
	char cname[30];
	DialogPtr namewindow;

	namewindow = GetNewDialog(132, 0L, (WindowPtr)-1L);
tryagain:
	SetPort(namewindow);
	ForeColor(yellowColor);
	gStop = 0;
	sound(30005);
	GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");

over:
	DrawDialog(namewindow);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if ((itemHit == 1) || (itemHit == 4)) {
			GetDItem(namewindow, 4, &itemType, &itemHandle, &buttonrect);
			GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
			if (!mode) GetIText(itemHandle, (StringPtr)cname);
			else GetIText(itemHandle, tempstr);
			ploticon3(133, buttonrect);

			if (mode) {
				PtoCstr(tempstr);
				if (((short)strlen((char *)tempstr) > 26) || (!(short)strlen((char *)tempstr))) {
					warn(70);
					SetPort(namewindow);
					ForeColor(yellowColor);
					SetIText(itemHandle, "\p");
					goto over;
				} else {
					GetIText(itemHandle, (StringPtr)demodata);
					goto out;
				}
			}

			if (StringWidth((StringPtr)cname)) {
				PtoCstr((StringPtr)cname);
				strcpy(characterl.name, cname);
				if ((short)strlen(cname) > 28) {
					warn(44);
					goto over;
				}
				strcpy(filename, ":Character Files:");
				strncat(filename, cname, 30);
				if ((fp = fopen(filename, "rb")) != NULL) {
					fclose(fp);
					flashmessage((char *)"\pIf you play a saved game which has a character by this name, this one may change to match that one.", 200, 100, 0, 6000);
					if (question(4)) {
						sound(6001);
						DrawDialog(namewindow);
						goto out;
					} else {
						goto tryagain;
					}
				} else {
					if ((fp = fopen(":Data Files:Data CD", "r+b")) == NULL) {
						if ((fp = fopen(":Data Files:Data CD", "w+b")) == NULL) scratch();
					}
					for (t = 0; t < 5000; t++) {
						strcpy(cname, "");
						fread(cname, 30, 1, fp);
						fread(&temp, 2, 1, fp);
						if (!strcmp(cname, "")) {
							gStop = 1;
							sound(6001);
							fseek(fp, (long)(t * 32), 0);
							fwrite(characterl.name, 30, 1, fp);
							fwrite(&characterl.level, 2, 1, fp);
							fclose(fp);
							goto out;
						}
					}
				}
			} else {
				sound(6000);
				if (!question(11)) goto over;
				ok = FALSE;
				goto out;
			}
		}
	}
out:
	DisposDialog(namewindow);
	return ok;
}

/****************************** itemcost (0xA00710A8, 216B) ****************************/
/* Scales item.cost by shop_inflation / 100, clamped at 32000. */
void itemcost(void)
{
	float newcost;

	newcost = item.pad1a[1];
	newcost *= shop_inflation;
	newcost /= 100;
	if (newcost > 32000) newcost = 32000;
	item.pad1a[1] = newcost;
}
