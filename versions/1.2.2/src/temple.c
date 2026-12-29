/* Realmz 1.2.2 -- temple.c */

#ifndef REALMZ_UNIFIED_BUILD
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
#endif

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
