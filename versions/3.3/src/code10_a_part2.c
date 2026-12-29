/*
 * Realmz 2.0.4 - CODE 10 Part A (Functions 7-10: 0x1F6E..0x4296).
 *
 * Spellselect, spelltargets, swap, takegold.
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char type0;
	char type1;
	char pad2a_0[8];
	char attacks[6][4];
	char pad2a_post;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	char pad2b[20];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6_a5[3];
	short maxsp_33;
	char pad6[40];
} MonsterRecord204;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char phase;
	char castlevel;
} SpellField204;

extern MonsterRecord204 monster204[];
extern MonsterRecord204 monpick204;
extern SpellField204 spellfield204[60];
extern char area_data[20][7][7];
extern short incombat204;
extern short inspell204;
extern short nummon204;
#define monster monster204
#define monpick monpick204
#define spellfield spellfield204
#define incombat incombat204
#define inspell inspell204
#define nummon nummon204

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern GrafPtr thePort;
extern Rect charselectrect;
extern short whichchar;
extern short damage;
extern short adjdam;
extern short duration;
extern short howhard;
extern char monsterup;
extern short loop;
extern short winx, winy;
extern float diffmult;
extern char target[20][2];
extern char track[110];
extern PixPatHandle greyppat;
extern char swap_pending_flag;
extern long swap_pending[3];
extern char fumble_disabled;
extern char alt_md_num;
extern short fumble_loop;
extern short dropped_count;
extern short dropped_items[20];
extern short checksave(short who);
extern void dropitem(short id, short mode);
extern void savechar(short who, short mode);
extern char numenemy;
extern char rotate;
extern char numsound;
extern char nosound;

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void loaditem(short id);
extern void getfilename(char *name);
extern void scratch(short id);
extern short Rand(short max);
extern void killchar(short who, short mode);
extern void warn(short id);
extern short removeitem(short who, short slot, short a, short b);
extern short randrange(short a, short b);
extern short combatsetup(short a, short b);
extern void placemonster(short x, short y, short idx);
extern void showresults();
extern void centerfield(short x, short y);
extern void resolvespell(void);
extern void updatemoney(short mode);
extern void pool(void);
extern void share(void);
extern void movecalc(short who);
extern void spelleffect(short who);
extern void stopsound(short ch);
extern void plotportrait(short id, Rect r, short caste);

short Spellselect(short who, short special);
short spelltargets(short tnum, short who, short mode, short bypass);
short swap(void);
short takegold(unsigned short gold, short type);
void downbutton();
void upbutton();

/****************************** Spellselect (CODE 10 + 0x1F6E, 4832B) ****************************/
short Spellselect(short who, short special)
{
	FILE *fp = NULL;
	short t, loop1, loop2, temploop;
	char too;
	Boolean sumnum, done;
	float tempfloat, multiply = 0;

	done = sumnum = 0;
	if (!special)
		return;
	if ((who < 9) && (c[who].condition[30])) {
		if (Rand(100) < 34)
			who = q[lightthresh];
	}

	if ((special == 59) || (special == 60)) {
		if (special == 60)
			damage = -damage;
		if (who < 9) {
			c[who].spellpoints += damage;
			damage = 0;
			if (c[who].spellpoints < 0)
				c[who].spellpoints = 0;
			if (c[who].spellpoints > c[who].spellpointsmax)
				c[who].spellpoints = c[who].spellpointsmax;
			updatecharshort(who, FALSE);
		} else {
			monster[who - 10].pad64[0] += damage;
			if (monster[who - 10].pad64[0] < 0)
				monster[who - 10].pad64[0] = 0;
			damage = 0;
		}
		return (0);
	}

	/* Added in 3.3: aging (68) and de-aging (69) spells */
	if ((special == 68) && (who < 9)) {
		c[who].age += damage * 30;
		damage = 0;
	}
	if ((special == 69) && (who < 9)) {
		c[who].age -= damage * 30;
		damage = 0;
	}

	/* Added in 3.3: disarm / fumble weapon (67) */
	if ((special == 67) && (!fumble_disabled)) {
		if (checksave(who))
			return (0);
		if ((who < 9) && ((c[who].armor[2]) || (c[who].armor[15]))) {
			temp = c[who].armor[2];
			if (!temp)
				temp = c[who].armor[15];
			for (fumble_loop = 0; fumble_loop <= c[who].numitems; fumble_loop++) {
				if ((c[who].items[fumble_loop].id == temp) &&
					(removeitem(who, fumble_loop, 0, 0))) {
					sound(651);
					sound(651);
					dropped_items[dropped_count++] = c[who].items[fumble_loop].id;
					dropitem(c[who].items[fumble_loop].id, 1);
					c[who].missilenum = 0;
					c[who].armor[2] = 0;
					break;
				}
			}
		} else if ((who > 9) && (monster[who - 10].weapon)) {
			monster[who - 10].weapon = 0;
			sound(651);
			sound(651);
			sound(651);
		}
	}

	if ((special == 63) && (who > 9)) {
		for (t = 0; t < 6; t++) {
			temp = monster[who - 10].items[t];
			if (temp)
				loaditem(temp);
			if (item.race[0])
				monster[who - 10].items[t] = -temp;
		}
	}

	if ((special == 49) || (special == 27)) {
		if (who < 9)
			damage = adjdam = 10 + c[who].stamina;
		else
			damage = adjdam = 10 + monster[who - 10].stamina;
	}

	if ((special == 64) && ((c[who].stamina < -9) || (c[who].condition[25]))) {
		if (Rand(100) <= c[who].spec[1]) {
			c[who].condition[25] = 0;
			c[who].stamina = -9;
			c[who].spec[1] -= 2;
			needupdate = TRUE;
			updatecharshort(who, 1);
		} else {
			/* Changed in 3.3: spec[1] = 0 and savechar instead of killchar */
			c[who].spec[1] = 0;
			characterl = c[who];
			savechar(who, 0);
			warn(24);
			return (0);
		}
	}

	if ((special == 53) || (special == 54)) {
		if ((special == 53) && (who > 9) && (monster[who - 10].pad2a_0[5]))
			return (0);
		if (who < 9) {
			c[who].condition[1] += duration;
			c[who].pad3b_odd = 0;
			c[who].pad3d = 0;
		} else {
			monster[who - 10].condition[1] += duration;
			monster[who - 10].movement = 0;
		}
	}

	if (special == 61) {
		if (who < 9) {
			for (t = 0; t < 40; t++) {
				if (c[who].condition[t] > 0)
					c[who].condition[t] = 0;
				if (c[who].traiter) {
					c[who].traiter = 0;
					killparty--;
					numenemy--;
				}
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

	if ((special == 46) && (who > 9)) {
		bodyground(who, 0);
		monpick = monster[who - 10];
		/* Changed in 3.3: alt_md_num suffix retry loop */
		while (1) {
			getfilename("Data MD");
			if (alt_md_num) {
				NumToString(alt_md_num, tempstr);
				PtoCstr(tempstr);
				strcat(filename, (char *)tempstr);
			}
			if ((fp = fopen(filename, "rb")) != NULL)
				break;
			alt_md_num = 0;
			warn(102);
		}
		do {
			fseek(fp, Rand(200) * sizeof(monpick), 0);
			fread(&monster[who - 10], sizeof(monpick), 1, fp);
		} while ((monpick.size != monster[who - 10].size) || (!monster[who - 10].pad0_0) || (monster[who - 10].cansum != 1));
		fclose(fp);

		for (t = 0; t < 40; t++) {
			if (monpick.condition[t] > -1)
				monster[who - 10].condition[t] = monpick.condition[t];
		}
		monster[who - 10].pad0_2 += (Rand(3) - 2);
		monster[who - 10].stamina = (unsigned char)monster[who - 10].pad0_1;
		for (temploop = 0; temploop < (unsigned char)monster[who - 10].pad0_0; temploop++)
			monster[who - 10].stamina += Rand(8);
		monster[who - 10].staminamax = monster[who - 10].stamina;
		monster[who - 10].weapon = monster[monsterup].attacknum = 0;
		monster[who - 10].traiter = monpick.traiter;
		monster[who - 10].lr = monster[who - 10].pad6_odd = 0;
		monster[who - 10].f6c = monpick.f6c;
		monster[who - 10].f70 = monpick.f70;
		monster[who - 10].f6e = monpick.f6e;
		monster[who - 10].f72 = monpick.f72;
		monster[who - 10].money[0] = monster[who - 10].money[1] = monster[who - 10].money[2] = 0;
		monster[who - 10].pad0_4[1] += (Rand(3) - 2);
		monster[who - 10].pad0_2 += (Rand(3) - 2);
		if (!monster[who - 10].pad0_2)
			monster[who - 10].pad0_2 = 1;
		monster[who - 10].pad0_4[2] += 3 * howhard;
		for (t = 0; t < 6; t++)
			monster[who - 10].save[t] += 7 * howhard;
		monster[who - 10].pad0_4[1] -= 2 * howhard;
		monster[who - 10].pad0_2 += howhard;

		multiply = 1 + (howhard * .33);
		tempfloat = monster[who - 10].pad64[0];
		tempfloat *= multiply;
		monster[who - 10].pad64[0] = tempfloat;

		tempfloat = monster[who - 10].stamina;
		tempfloat *= multiply;
		monster[who - 10].stamina = tempfloat;
		if (monster[who - 10].stamina < 1)
			monster[who - 10].stamina = 1;
		monster[who - 10].stamina += ((short *)tyme)[7] / (180 - 30 * howhard);
		monster[who - 10].staminamax = monster[who - 10].stamina;
		if (monster[who - 10].weapon < 0)
			monster[who - 10].weapon = monster[who - 10].items[0] = combatsetup(monster[who - 10].weapon, 0);
	}

	if (special == 58) {
		while (done == FALSE) {
			/* Changed in 3.3: max 100 monsters, field < 111, q[109..1] */
			for (loop1 = nummon; loop1 < 100; loop1++) {
				if (monster[loop1].stamina <= 0)
					sumnum = TRUE;
			}
			if (field[target[loop][0]][target[loop][1]] < 111)
				sumnum = FALSE;
			if ((field[target[loop][0]][target[loop][1] - 1] < 111) &&
				((monpick.size == 1) || (monpick.size == 3)))
				sumnum = FALSE;
			if ((field[target[loop][0] - 1][target[loop][1]] < 111) &&
				(monpick.size > 1))
				sumnum = FALSE;
			if ((field[target[loop][0] - 1][target[loop][1] - 1] < 111) &&
				(monpick.size == 3))
				sumnum = FALSE;

			if (sumnum) {
				sound(spellinfo[21] + 600);
				for (loop1 = nummon; loop1 < 100; loop1++) {
					if (monster[loop1].stamina < 1) {
						nummon++;
						monster[loop1] = monpick;
						monster[loop1].target = -1;
						monpos[loop1][0] = target[loop][0] - fieldx;
						monpos[loop1][1] = target[loop][1] - fieldy;
						for (loop2 = 109; loop2 > 0; loop2--) {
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
						if (!monster[loop1].pad0_2)
							monster[loop1].pad0_2 = 1;
						temp = monster[loop1].pad64[0] / 10;
						monster[loop1].pad64[0] += randrange(-temp, temp);
						if (monster[loop1].pad0_4[2] < 99)
							monster[loop1].pad0_4[2] += 3 * howhard;
						for (loop2 = 0; loop2 < 6; loop2++)
							monster[loop1].save[loop2] += 7 * howhard;
						monster[loop1].pad0_4[1] -= 2 * howhard;
						monster[loop1].pad0_2 += howhard;

						multiply = 1 + (howhard * .33);
						tempfloat = monster[loop1].pad64[0];
						tempfloat *= multiply;
						monster[loop1].pad64[0] = tempfloat;
						monster[loop1].maxsp_33 = monster[loop1].pad64[0];

						tempfloat = monster[loop1].stamina;
						tempfloat *= multiply;
						monster[loop1].stamina = tempfloat;
						if (monster[loop1].stamina < 1)
							monster[loop1].stamina = 1;
						monster[loop1].stamina += ((short *)tyme)[7] / (180 - 30 * howhard);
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
				if ((monster[who - 10].pad2a_0[5]) && (special == 51)) {
					sound(133);
					bodyground(who, 0);
					drawbody(who, 0, 0);
					showresults(who, -4);
					return (0);
				}
				if (!monster[who - 10].traiter)
					numenemy++;
				monster[who - 10].traiter = too;
				monster[who - 10].target = -1;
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
		updatecharshort(who, 1);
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

/****************************** spelltargets (CODE 10 + 0x372E, 1428B) ****************************/
short spelltargets(short tnum, short who, short mode, short bypass)
{
	register short t, tt;
	short targetcount = 0;
	short startx, starty, temptraiter, miss, hit, spellsize = 1, tempval;

	hit = miss = 0;
	for (t = 0; t < 110; t++)
		track[t] = 0;

	if (spellinfo[23] == 4)
		spellsize = powerlevel;
	if (spellinfo[23] == 3)
		spellsize = spellinfo[24];
	if (spellinfo[25] == 58)
		spellsize = spellinfo[24] + 8199;
	if (spellinfo[6])
		spellsize += rotate;

	if ((spellinfo[2]) && (!mode)) {
		for (t = 0; t < 60; t++) {
			if (!spellfield[t].active) {
				spellfield[t].phase = lightthresh;
				spellfield[t].powerlevel = powerlevel;
				spellfield[t].castlevel = castlevel;
				spellfield[t].rotate = 0;
				if (spellinfo[6])
					spellfield[t].rotate = rotate;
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
			if (area_data[spellsize - 1][tt][t]) {
				tempval = abs(field[t + startx][tt + starty]);
				if (((tempval < 110) && (who == -1)) || (tempval == who)) {
					if (spellinfo[27] != 9) {
						if ((tempval < 9) && (c[tempval].condition[30]) && (Rand(100) < 34) && (!bypass))
							track[q[lightthresh]] = TRUE;
						else if ((tempval > 9) && (monster[tempval - 10].condition[30]) && (Rand(100) < 34) && (!bypass))
							track[q[lightthresh]] = TRUE;
						else if ((tempval > 9) && (monster[tempval - 10].pad0_4[2] > 100))
							track[tempval] = FALSE;
						else
							track[tempval] = TRUE;
					} else {
						if ((tempval > 9) && (monster[tempval - 10].pad0_4[2] > 100))
							track[tempval] = FALSE;
						else
							track[tempval] = TRUE;
					}
				}
			}
		}
	}

	if (mode) {
		temptraiter = monster[monsterup].traiter;
		for (t = 0; t <= charnum; t++) {
			if (track[t]) {
				if (c[t].traiter != temptraiter) {
					hit++;
					if (c[t].spellpoints)
						hit++;
				} else {
					miss++;
				}
			}
		}
		for (t = 10; t < 60; t++) {
			if (track[t]) {
				if (monster[t - 10].traiter != temptraiter)
					hit += 1 + monster[t - 10].type0;
				else
					miss++;
			}
		}
		if (spellinfo[8] == 4) {
			tempval = hit;
			hit = miss;
			miss = tempval;
		}
		for (t = 0; t < 60; t++)
			track[t] = 0;
		return (hit - miss);
	}

	inspell = TRUE;
	resolvespell();
	inspell = FALSE;
	return (0);
}

/****************************** swap (CODE 10 + 0x3CC2, 2624B) ****************************/
short swap(void)
{
	Rect rect2, rect1;
	long grow;
	short moneytype, looktype = 154;
	char direction, wieght, times;

	whichchar = charselectnew;
	/* Added in 3.3: merge pending money pool */
	if (swap_pending_flag) {
		moneypool[0] += swap_pending[0];
		moneypool[1] += swap_pending[1];
		moneypool[2] += swap_pending[2];
		swap_pending[2] = swap_pending[1] = swap_pending[0] = 0;
	}
	SetCCursor(mouse);
	for (t = 0; t <= numsound; t++)
		stopsound(t);
	templong = MaxMem(&grow);
	gswap = GetNewDialog(141, 0L, (WindowPtr)-1L);
	gCurrent = gswap;
	SetPort(gswap);
	/* Added in 3.3: set background pixpat */
	BackPixPat(greyppat);
	TextFont(font);
	TextSize(22);
	MoveWindow(gswap, winx + 80, winy + 5, FALSE);
	ShowWindow(gswap);
	EraseRect(&gswap->portRect);

	if ((logloaded) || (templeavail))
		looktype = 0;

	inswap = TRUE;
	if (!nosound)
		sound(3003);

	GetDItem(gswap, 7, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2002, itemRect);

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
		plotportrait(c[t].portrait, itemRect, c[t].caste);
	}

	updatemoney(0);
	GetDItem(gswap, 23 + charselectnew, &itemType, &itemHandle, &charselectrect);
	DrawPicture(marker, &charselectrect);

	if ((logloaded) || (templeavail))
		DialogStr(64, "\pMoney Changing is available.");
	else
		DialogStr(64, "\pMoney Changing is not available.");

	for (;;) {
tryover:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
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
			return (0);
		}
	}
}

/****************************** takegold (CODE 10 + 0x41B4, 226B) ****************************/
short takegold(unsigned short gold, short type)
{
	short t;
	char charindex = 0;
	unsigned short maxgold[2];
	unsigned short tempgold = gold;

	if (gold < moneypool[type]) {
		moneypool[type] -= gold;
		return (TRUE);
	} else {
		maxgold[0] = maxgold[1] = 0;
		for (t = 0; t <= charnum; t++) {
			maxgold[0] += c[t].money[0];
			maxgold[1] += c[t].money[1];
		}

		if (gold > maxgold[type] + moneypool[type]) {
			warn(50);
			return (FALSE);
		}

		tempgold -= moneypool[type];
		moneypool[type] = 0;
		do {
			if (c[charindex].money[type]) {
				tempgold--;
				c[charindex].money[type]--;
				c[charindex].load--;
			}
			charindex++;
			if (charindex > charnum)
				charindex = 0;
		} while (tempgold);
	}
	return (TRUE);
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
