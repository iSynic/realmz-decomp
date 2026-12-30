/* Realmz 1.2.2 -- spellselect.c */
/****************************** Spellselect (CODE 10 + 0x1406, 2818B) ****************************/
/* Special spell effect handler (1.2.2 spelllist.c) */
#ifdef REALMZ_UNIFIED_BUILD
short Spellselect(who, special)
short who, special;
#else
short Spellselect(short who, short special)
#endif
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
#ifdef REALMZ_UNIFIED_BUILD
								showresults(loop1 + 10, -12, 0);
#else
								showresults(loop1 + 10, -12);
#endif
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
#ifdef REALMZ_UNIFIED_BUILD
							monster[loop1].weapon = monster[loop1].items[0] = combatsetup(monster[loop1].weapon, 0, 0);
#else
							monster[loop1].weapon = monster[loop1].items[0] = combatsetup(monster[loop1].weapon, 0);
#endif
						placemonster(monpos[loop1][0], monpos[loop1][1], loop1);
						spelleffect(loop1 + 10);
						return (0);
					}
				}
			}
			sound(133);
#ifdef REALMZ_UNIFIED_BUILD
			showresults(q[lightthresh], -9, 0);
#else
			showresults(q[lightthresh], -9);
#endif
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
#ifdef REALMZ_UNIFIED_BUILD
					showresults(who, -4, 0);
#else
					showresults(who, -4);
#endif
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
