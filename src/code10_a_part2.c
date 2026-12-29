/*
 * Realmz 1.2.2 - CODE 10 Part A (Functions 7-10: 0x1406..0x2D8E).
 *
 * Special spell effect handlers (Spellselect / spelllist.c), spell area
 * target gathering (spelltargets), money/gem swapping dialog (swap),
 * and gold deduction helper (takegold).
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern Rect charselectrect;
extern short whichchar;
extern short damage;
extern short duration;
extern short howhard;
extern char monsterup;
extern short loop;
extern float diffmult;
extern char target[20][2];
extern char track[60];
extern char numenemy;
extern char rotate;
extern MonsterRecord monpick;

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void updatechar(short who, short mode);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void loaditem(short id);
extern void getfilename(char *name);
extern void scratch(void);
extern short Rand(short max);
extern void killchar(short who);
extern void warn(short id);
extern short removeitem(short who, short slot, short a, short b);
extern short randrange(short a, short b);
extern short combatsetup(short a, short b);
extern void placemonster(short x, short y, short idx);
extern void showresults(short who, short iconid);
extern void centerfield(short x, short y);
extern void resolvespell(void);
extern void updatemoney(short mode);
extern void pool(void);
extern void share(void);
extern void movecalc(short who);
extern void spelleffect(short who);

short Spellselect(short who, short special);
void spelltargets(short tnum, short who);
void swap(void);
short takegold(unsigned short gold);
void downbutton();
void upbutton();

/****************************** Spellselect (CODE 10 + 0x1406, 2818B) ****************************/
/* Special spell effect handler (1.2.2 spelllist.c) */
short Spellselect(short who, short special)
{
	FILE *fp;
	short t, loop1, loop2;
	char too;
	Boolean sumnum, done;

	done = sumnum = 0;
	if (!special)
		return;
	if ((who < 9) && (c[who].condition[30]))
		who = q[lightthresh];

	if ((special == 59) || (special == 60)) {
		if (special == 60)
			damage = -damage;
		if (who < 9) {
			c[who].spellpoints += damage;
			damage = 0;
		} else {
			monster[who - 10].pad64[0] += damage;
			damage = 0;
		}
		return (0);
	}

	if ((special == 63) && (who > 9)) {
		for (t = 0; t < 6; t++) {
			temp = abs(monster[who - 10].items[t]);
			if (temp)
				loaditem(temp);
			if (item.race[0])
				monster[who - 10].items[t] = -temp;
		}
	}

	if ((special == 49) || (special == 27)) {
		if (who < 9)
			damage = 10 + c[who].stamina;
		else
			damage = 10 + monster[who - 10].stamina;
	}

	if ((special == 46) && (who > 9)) {
		who -= 10;
		bodyground(who, 0);
		monpick = monster[who];
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL)
			scratch();
		do {
			fseek(fp, Rand(111) * sizeof(monpick), 0);
			fread(&monster[who], sizeof(monpick), 1, fp);
		} while (monpick.size != monster[who].size);
		fclose(fp);

		for (t = 0; t < 40; t++) {
			if (monpick.condition[t] > -1)
				monster[who].condition[t] = monpick.condition[t];
		}
		monster[who].pad0_2 += (Rand(3) - 2);
		monster[who].stamina = (unsigned char)monster[who].pad0_1;
		for (t = 0; t < (unsigned char)monster[who].pad0_0; t++)
			monster[who].stamina += Rand(8);
		monster[who].staminamax = monster[who].stamina;
		monster[who].weapon = 0;
		monster[who].lr = 0;
		monster[who].pad6_odd = 0;
		monster[who].f6c = monpick.f6c;
		monster[who].f70 = monpick.f70;
		monster[who].f6e = monpick.f6e;
		monster[who].f72 = monpick.f72;
	}

	if ((special == 64) && ((c[who].stamina < -9) || (c[who].condition[25]))) {
		if (Rand(100) <= c[who].spec[1]) {
			c[who].condition[25] = 0;
			c[who].stamina = -9;
			c[who].spec[1] -= 2;
			needupdate = TRUE;
			updatechar(who, 1);
		} else {
			c[who].spec[1] = -100;
			characterl = c[who];
			killchar(who);
			warn(24);
			return;
		}
	}

	if ((special == 53) || (special == 54)) {
		if ((special == 53) && (who > 9) && (monster[who - 10].pad2a_0[5]))
			return;
		if (who < 9)
			c[who].condition[1] += duration;
		else
			monster[who - 10].condition[1] += duration;
	}

	if (special == 24)
		c[who].age += powerlevel * 30;

	if (special == 61) {
		if (who < 9) {
			for (t = 0; t < 40; t++) {
				if (c[who].condition[t] > 0)
					c[who].condition[t] = 0;
			}
		} else {
			for (t = 0; t < 40; t++) {
				if (monster[who - 10].condition[t] > 0)
					monster[who - 10].condition[t] = 0;
			}
		}
	}

	if (special == 62) {
		c[who].condition[3] = 0;
		for (t = 0; t < c[who].numitems; t++) {
			loaditem(c[who].items[t].id);
			if (item.pad1a[3])
				removeitem(who, t, FALSE, TRUE);
		}
	}

	if (special == 58) {
		while (done == FALSE) {
			for (loop1 = nummon; loop1 < 50; loop1++) {
				if (monster[loop1].stamina <= 0)
					sumnum = TRUE;
			}
			if (field[target[loop][0]][target[loop][1]] < 61)
				sumnum = FALSE;
			if ((field[target[loop][0]][target[loop][1] - 1] < 61) &&
				((monpick.size == 1) || (monpick.size == 3)))
				sumnum = FALSE;
			if ((field[target[loop][0] - 1][target[loop][1]] < 61) &&
				(monpick.size > 1))
				sumnum = FALSE;
			if ((field[target[loop][0] - 1][target[loop][1] - 1] < 61) &&
				(monpick.size == 3))
				sumnum = FALSE;

			if (sumnum) {
				sound(spellinfo[21] + 600);
				for (loop1 = nummon; loop1 < 50; loop1++) {
					if (monster[loop1].stamina < 1) {
						nummon++;
						monster[loop1] = monpick;
						monster[loop1].target = -1;
						monpos[loop1][0] = target[loop][0] - fieldx;
						monpos[loop1][1] = target[loop][1] - fieldy;
						for (loop2 = 56; loop2 > 0; loop2--) {
							if (q[loop2] == -1) {
								q[loop2] = loop1 + 10;
								showresults(loop1 + 10, -12);
								break;
							}
						}
						monster[loop1].stamina = (unsigned char)monster[loop1].pad0_1;
						for (loop2 = 0; loop2 < (unsigned char)monster[loop1].pad0_0; loop2++)
							monster[loop1].stamina += Rand(8);
						monster[loop1].staminamax = monster[loop1].stamina;
						monster[loop1].traiter = c[charup].traiter;
						monster[loop1].lr = monster[loop1].pad6_odd = 0;
						monster[loop1].pad0_4[1] += (Rand(3) - 2);
						monster[loop1].pad0_2 += (Rand(3) - 2);
						temp = monster[loop1].pad64[0] / 10;
						monster[loop1].pad64[0] += randrange(-temp, temp);
						monster[loop1].pad0_4[2] += 2 * howhard;
						for (loop2 = 0; loop2 < 6; loop2++)
							monster[loop1].save[loop2] += 5 * howhard;
						monster[loop1].pad0_4[1] -= howhard;
						monster[loop1].pad0_2 += howhard;
						monster[loop1].pad0_4[0] += howhard;
						monster[loop1].pad64[0] *= diffmult;
						monster[loop1].stamina *= diffmult;
						if (monster[loop1].stamina < 1)
							monster[loop1].stamina = 1;
						monster[loop1].staminamax = monster[loop1].stamina;
						if (monster[loop1].weapon < 0)
							monster[loop1].weapon = monster[loop1].items[0] = combatsetup(monster[loop1].weapon, 0);
						placemonster(monpos[loop1][0], monpos[loop1][1], loop1);
						spelleffect(loop1 + 10);
						return (0);
					}
				}
			}
			sound(133);
			showresults(q[lightthresh], -9);
			return (0);
		}
	}

	if ((special == 51) || (special == 52)) {
		if (q[lightthresh] < 9)
			too = c[charup].traiter;
		else
			too = monster[monsterup].traiter;

		if (!too) {
			if (who > 9) {
				if ((monster[who - 10].pad2a_0[5]) && (special == 51)) {
					sound(133);
					bodyground(who, 0);
					drawbody(who, 0, 0);
					showresults(who, -4);
					return (0);
				}
				if (monster[who - 10].traiter) {
					monster[who - 10].target = -1;
					monster[who - 10].traiter = 0;
					numenemy--;
				}
			} else if (c[who].traiter) {
				c[who].traiter = 0;
				killparty--;
				numenemy--;
			}
		} else {
			if (who < 9) {
				if (c[who].traiter != too) {
					if (!c[who].traiter) {
						numenemy++;
						killparty++;
					}
					c[who].target = -1;
					c[who].traiter = too;
				}
			} else {
				monster[who - 10].traiter = too;
				monster[who - 10].target = -1;
				if (!monster[who - 10].traiter)
					numenemy++;
			}
		}
	}

	if (special == 2) {
		if (who < 9)
			c[who].pad3d = 0;
		else
			monster[who - 10].movement = 0;
	}

	if ((special == 7) || (special == 3)) {
		if (who < 9)
			c[who].pad3d = c[who].pad3d / 2;
		else
			monster[who - 10].movement = monster[who - 10].movement / 2;
	}

	if ((special == 26) && (c[who].stamina < -9)) {
		c[who].condition[25] = -1;
		c[who].stamina = c[who].staminamax / 4;
		updatechar(who, 1);
	}

	if (special == 10) {
		if (who < 9) {
			if ((c[who].caste == 1) && (Rand(100) <= c[who].level * 5))
				c[who].condition[9] = 0;
			if (c[who].condition[25] < 0)
				c[who].condition[9] = 0;
		} else if ((monster[who - 10].immune[5]) || (monster[who - 10].condition[25])) {
			monster[who - 10].condition[9] = 0;
		}
	}
	return (1);
}

/****************************** spelltargets (CODE 10 + 0x1F08, 1082B) ****************************/
void spelltargets(short tnum, short who)
{
	FILE *fp;
	register short starty, t, tt;
	short spellsize = 1;
	short tempval, startx;
	char area[7][7];

	for (t = 0; t < 60; t++)
		track[t] = 0;

	if (spellinfo[23] == 4)
		spellsize = powerlevel;
	if ((spellinfo[23] == 3) || (spellinfo[23] == 5))
		spellsize = spellinfo[24];
	if (spellinfo[25] == 58)
		spellsize = spellinfo[24] + 8199;
	if (spellinfo[6])
		spellsize += rotate;

	if ((fp = fopen(":Data Files:Data AD", "rb")) == NULL)
		scratch();
	fseek(fp, (spellsize - 1) * sizeof(area), 0);
	fread(area, 49, 1, fp);
	fclose(fp);

	if (spellinfo[2]) {
		for (t = 0; t < 20; t++) {
			if (!spellfield[t].active) {
				((char *)&spellfield[t])[16] = powerlevel;
				((char *)&spellfield[t])[17] = 0;
				if (spellinfo[6])
					((char *)&spellfield[t])[17] = rotate;
				spellfield[t].shape = spellsize;
				spellfield[t].x = target[0][0] - 3;
				spellfield[t].y = target[0][1] - 3;
				((short *)&spellfield[t])[0] = spellfield[t].y;
				((short *)&spellfield[t])[1] = spellfield[t].x;
				((short *)&spellfield[t])[3] = ((short *)&spellfield[t])[1] + 7;
				((short *)&spellfield[t])[2] = ((short *)&spellfield[t])[0] + 7;
				((short *)&spellfield[t])[4] = 1000 * castcaste + 100 * castlevel + castnum + 1101;
				spellfield[t].active = randrange(spellinfo[16], spellinfo[17]);
				for (tt = 0; tt < powerlevel; tt++)
					spellfield[t].active += randrange(spellinfo[18], spellinfo[19]);
				spellfield[t].icon = spellinfo[2];
				centerfield(5, 5);
				goto passout;
			}
		}
	}
passout:

	if (spellinfo[23] > 1) {
		startx = target[0][0] - 3;
		starty = target[0][1] - 3;
	} else {
		if (target[tnum][1] == 2) {
			startx = monpos[target[tnum][0] - 10][0] - 3 + fieldx;
			starty = monpos[target[tnum][0] - 10][1] - 3 + fieldy;
		} else {
			startx = pos[target[tnum][0]][0] - 3 + fieldx;
			starty = pos[target[tnum][0]][1] - 3 + fieldy;
		}
	}

	for (tt = 0; tt < 7; tt++) {
		for (t = 0; t < 7; t++) {
			if (area[tt][t]) {
				tempval = abs(field[t + startx][tt + starty]);
				if (((tempval < 60) && (who == -1)) || (tempval == who)) {
					if (spellinfo[27] != 9) {
						if ((tempval < 9) && (c[tempval].condition[30]))
							track[q[lightthresh]] = TRUE;
						else if ((tempval > 9) && (monster[tempval - 10].condition[30]))
							track[q[lightthresh]] = TRUE;
						else
							track[tempval] = TRUE;
					} else {
						track[tempval] = TRUE;
					}
				}
			}
		}
	}

	inspell = TRUE;
	resolvespell();
	inspell = FALSE;
}

/****************************** swap (CODE 10 + 0x2342, 2434B) ****************************/
void swap(void)
{
	Rect rect2, rect1;
	short moneytype, looktype = 154;
	char direction, wieght, times;

	whichchar = charselectnew;
	gswap = GetNewDialog(141, 0L, (WindowPtr)-1L);
	gCurrent = gswap;
	SetPort(gswap);
	TextFont(font);
	TextSize(22);

	if ((logloaded) || (templeavail))
		looktype = 0;

	inswap = TRUE;
	sound(3003);

	GetDItem(gswap, 7, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2013, itemRect);

	GetDItem(gswap, 8, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2011, itemRect);

	GetDItem(gswap, 9, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2014, itemRect);

	GetDItem(gswap, 10, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2012, itemRect);

	GetDItem(gswap, 4, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);
	GetDItem(gswap, 5, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);
	GetDItem(gswap, 6, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

	ForeColor(blackColor);
	BackColor(whiteColor);
	GetDItem(gswap, 14, &itemType, &itemHandle, &rect1);
	pict(161, rect1);
	rect2 = rect1;

	for (t = 1; t <= charnum; t++) {
		rect2.top += 75;
		rect2.bottom += 75;
		CopyBits(&thePort->portBits, &thePort->portBits, &rect1, &rect2, 0, 0L);
	}

	TextFace(bold);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	for (t = 0; t <= charnum; t++) {
		GetDItem(gswap, 29 + t, &itemType, &itemHandle, &itemRect);
		pict(1, itemRect);
		itemRect.top += 9;
		itemRect.left += 19;
		itemRect.right -= 9;
		itemRect.bottom -= 9;
		ploticon3(c[t].portrait, itemRect);
	}

	updatemoney(0);
	GetDItem(gswap, 23 + charselectnew, &itemType, &itemHandle, &charselectrect);
	DrawPicture(marker, &charselectrect);
	gQuit = FALSE;

	while (!gQuit) {
tryover:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		DialogStr(64, "\p");
		GetDItem(gswap, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 2) {
			ploticon3(133, buttonrect);
			pool();
			updatemoney(0);
			ploticon3(134, buttonrect);
		}
		if (itemHit == 3) {
			ploticon3(133, buttonrect);
			share();
			updatemoney(0);
			ploticon3(134, buttonrect);
		}
		if ((itemHit > 16) && (itemHit < 23)) {
			ploticon3(135, buttonrect);
			moneytype = (itemHit - 17) / 2;
			wieght = times = 1;
			if (moneytype == 0)
				times = 5;
			if (moneytype == 2)
				wieght = 15;

			while (Button()) {
				if (((itemHit == 17) || (itemHit == 19) || (itemHit == 21)) &&
					(c[whichchar].money[moneytype] >= times))
					direction = -1;
				else if (((itemHit == 18) || (itemHit == 20) || (itemHit == 22)) &&
					(moneypool[moneytype] >= times))
					direction = 1;
				else
					direction = 0;

				if ((c[whichchar].load + (wieght * times) > c[whichchar].loadmax) &&
					(direction == 1))
					direction = 0;
				moneypool[moneytype] -= direction * times;
				TextSize(22);
				if (direction > 0)
					sound(10051);
				else
					sound(663);
				DialogNumLong(11 + moneytype, moneypool[moneytype]);
				c[whichchar].money[moneytype] += direction * times;
				c[whichchar].load += direction * wieght * times;
				movecalc(whichchar);
				TextSize(14);
				DialogNum(38 + 4 * whichchar, c[whichchar].movementmax);
				DialogNum(35 + moneytype + 4 * whichchar, c[whichchar].money[moneytype]);
			}
			ploticon3(136, buttonrect);
		}

		if (itemHit == 10) {
			if ((!logloaded) && (!templeavail)) {
				sound(6000);
				DialogStr(64, "\pMoney Changing is not available.");
				goto tryover;
			}
			ploticon3(129, buttonrect);
			while ((Button()) && (moneypool[2])) {
				sound(-10129);
				moneypool[2]--;
				moneypool[1] += 5;
				updatemoney(1);
			}
			ploticon3(130, buttonrect);
		}

		if ((itemHit == 8) || (itemHit == 9)) {
			if ((!logloaded) && (!templeavail)) {
				sound(6000);
				DialogStr(64, "\pMoney Changing is not available.");
				goto tryover;
			}
			ploticon3(129, buttonrect);
			while ((Button()) && (moneypool[1])) {
				if (itemHit == 9)
					sound(10129);
				else
					sound(-10129);
				moneypool[1]--;
				moneypool[0] += 100;
				updatemoney(1);
			}
			ploticon3(130, buttonrect);
		}

		if ((itemHit > 28) && (itemHit < 35)) {
			if (itemHit - 29 <= charnum) {
				buttonrect.left += 10;
				ploticon3(129, buttonrect);
				sound(141);
				whichchar = itemHit - 29;
				DrawPicture(grey, &charselectrect);
				GetDItem(gswap, itemHit - 6, &itemType, &itemHandle, &charselectrect);
				DrawPicture(marker, &charselectrect);
				ploticon3(130, buttonrect);
			}
		}

		if (itemHit == 7) {
			if ((!logloaded) && (!templeavail)) {
				sound(6000);
				DialogStr(64, "\pMoney Changing is not available.");
				goto tryover;
			}
			ploticon3(129, buttonrect);
			while ((Button()) && (moneypool[0] > 114)) {
				sound(10129);
				moneypool[0] -= 115;
				moneypool[1]++;
				updatemoney(1);
			}
			ploticon3(130, buttonrect);
		}

		if ((itemHit == 1) || (itemHit == 59)) {
			sound(141);
			ploticon3(133, buttonrect);
			DisposDialog(gswap);
			inswap = FALSE;
			return;
		}
	}
}

/****************************** takegold (CODE 10 + 0x2CC4, 202B) ****************************/
short takegold(unsigned short gold)
{
	char charindex = 0;
	unsigned short maxgold = 0;
	unsigned short tempgold = gold;
	short t;

	if (gold < moneypool[0]) {
		moneypool[0] -= gold;
		return (TRUE);
	} else {
		maxgold = 0;
		for (t = 0; t <= charnum; t++)
			maxgold += c[t].money[0];

		if (gold > maxgold + moneypool[0]) {
			warn(50);
			return (FALSE);
		}

		tempgold -= moneypool[0];
		moneypool[0] = 0;
		do {
			if (c[charindex].money[0]) {
				tempgold--;
				c[charindex].money[0]--;
				c[charindex].load--;
			}
			charindex++;
			if (charindex > charnum)
				charindex = 0;
		} while (tempgold);
	}
}

/* Dummy intra-segment stubs so JSR d16(PC) matches CODE 10 layout (omitted from spec.json) */
void downbutton(flag)
Boolean flag;
{
	(void)flag;
}

void upbutton(flag)
Boolean flag;
{
	(void)flag;
}
