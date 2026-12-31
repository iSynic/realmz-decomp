/* Realmz 6.1.2 -- spelllist.c */

/****************************** spelllist (0xA007840A, 7752B) ******************************/
/* Special spell effects dispatcher (restored from 5.1.5's swapped spellselect.c). */
short spelllist(short who, short special)
{
	FILE *fp = NULL;
	short t, loop1, loop2, temploop, turn_bonus, turn_dc, age_delta;
	char too;
	Boolean sumnum, done;
	float tempfloat, multiply = 0;
	MonsterRecord savedmon;

	done = sumnum = 0;
	if (!special)
		return 0;
	if (who < 0)
		return 0;
	if (lightthresh < 0)
		lightthresh = 0;
	if ((who <= charnum) && (c[who].condition[30])) {
		if (Rand(100) < 34)
			who = q[lightthresh];
	}
	if (who < 0)
		return 0;
	if (twixt(who, charnum + 1, 9))
		return 0;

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
			monster33[who - 10].spellpoints += damage;
			if (monster33[who - 10].spellpoints < 0)
				monster33[who - 10].spellpoints = 0;
			damage = 0;
		}
		return (0);
	}

	/* Disarm / fumble weapon (67) */
	if ((special == 67) && (!fumble_disabled)) {
#ifdef REALMZ_UNIFIED_BUILD
		if (checksave(7, who))
#else
		if (checksave(who))
#endif
			return (0);
		if ((who < 9) && ((c[who].armor[2]) || (c[who].armor[15]))) {
			temp = c[who].armor[2];
			if (!temp)
				temp = c[who].armor[15];
			for (fumble_loop = 0; (fumble_loop < c[who].numitems) && (fumble_loop < 30); fumble_loop++) {
				if (c[who].items[fumble_loop].id == temp) {
					if (numdropped_33 >= 20) break;
					if (removeitem(who, fumble_loop, 0, 0)) {
						sound(651);
						sound(651);
						dropped_items_33[numdropped_33++] = temp;
#ifdef REALMZ_UNIFIED_BUILD
						dropitem(who, temp, fumble_loop, 1);
#else
						dropitem(temp, 1);
#endif
						c[who].missilenum = 0;
						c[who].armor[2] = 0;
						break;
					}
				}
			}
		} else if ((who > 9) && (monster33[who - 10].weapon)) {
			monster33[who - 10].weapon = 0;
			sound(651);
			sound(651);
			sound(651);
		}
	}

	if ((special == 63) && (who > 9)) {
		for (t = 0; t < 6; t++) {
			temp = monster33[who - 10].items[t];
			if (temp)
				loaditem_515(temp);
			if (item.race[0])
				monster33[who - 10].items[t] = -temp;
		}
	}

	if ((special == 49) || (special == 27)) {
		if (who < 9) {
			damage = adjdam = 10 + c[who].stamina;
			if (special == 27)
				c[who].condition[26] = -1;
		} else {
			damage = adjdam = 10 + monster33[who - 10].stamina;
		}
	}

	if ((special == 64) && (!c[who].condition[26]) && ((c[who].stamina < -9) || (c[who].condition[25]))) {
		c[who].condition[25] = 0;
		c[who].stamina = -9;
		c[who].spec[1] -= 2;
		needupdate = TRUE;
		updatechar(who, 3);
	}

	if ((special == 53) || (special == 54)) {
		if (who < 9) {
			c[who].condition[1] += duration;
			c[who].pad3b_odd = 0;
			c[who].pad3d = 0;
			updatechar(who, 3);
		} else {
			monster33[who - 10].condition[1] += duration;
			monster33[who - 10].movement = 0;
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
			updatechar(who, 3);
		} else {
			for (t = 0; t < 40; t++) {
				if (monster33[who - 10].condition[t] > 0)
					monster33[who - 10].condition[t] = 0;
			}
		}
	}

	if (special == 62) {
		c[who].condition[3] = 0;
		for (t = 0; t < c[who].numitems; t++) {
			loaditem_515(c[who].items[t].id);
			if ((item.pad1a[3]) && (c[who].items[t].equip))
				removeitem(who, t, FALSE, TRUE);
		}
	}

	if ((special == 46) && (who > 9)) {
		bodyground(who, 0);
		savedmon = monster33[who - 10];
		memcpy(&monpick, &savedmon, sizeof(MonsterRecord));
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
			fseek(fp, Rand(200) * (long)sizeof(MonsterRecord), 0);
			fread(&monster33[who - 10], sizeof(MonsterRecord), 1, fp);
		} while ((savedmon.size != monster33[who - 10].size) || (!monster33[who - 10].hd) || (monster33[who - 10].cansum != 1));
		fclose(fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapMonsterRec(&monster33[who - 10]);
#endif

		for (t = 0; t < 40; t++) {
			if (savedmon.condition[t] > -1)
				monster33[who - 10].condition[t] = savedmon.condition[t];
		}
		monster33[who - 10].dx += (Rand(3) - 2);
		monster33[who - 10].stamina = monster33[who - 10].bonus;
		for (temploop = 0; temploop < (short)monster33[who - 10].hd; temploop++)
			monster33[who - 10].stamina += Rand(8);
		monster33[who - 10].staminamax = monster33[who - 10].stamina;
		monster33[who - 10].weapon = monster33[monsterup].attacknum = 0;
		monster33[who - 10].traiter = savedmon.traiter;
		monster33[who - 10].lr = monster33[who - 10].up = 0;
		monster33[who - 10].underneath[0][0] = savedmon.underneath[0][0];
		monster33[who - 10].underneath[1][0] = savedmon.underneath[1][0];
		monster33[who - 10].underneath[0][1] = savedmon.underneath[0][1];
		monster33[who - 10].underneath[1][1] = savedmon.underneath[1][1];
		monster33[who - 10].money[0] = monster33[who - 10].money[1] = monster33[who - 10].money[2] = 0;
		monster33[who - 10].ac += (Rand(3) - 2);
		monster33[who - 10].dx += (Rand(3) - 2);
		if (!monster33[who - 10].dx)
			monster33[who - 10].dx = 1;
		monster33[who - 10].magres += 3 * howhard;
		for (t = 0; t < 6; t++)
			monster33[who - 10].save[t] += 7 * howhard;
		monster33[who - 10].ac -= 2 * howhard;
		monster33[who - 10].dx += howhard;

		multiply = 1 + (howhard * .33);
		tempfloat = monster33[who - 10].spellpoints;
		tempfloat *= multiply;
		monster33[who - 10].spellpoints = tempfloat;

		tempfloat = monster33[who - 10].stamina;
		tempfloat *= multiply;
		monster33[who - 10].stamina = tempfloat;
		if (monster33[who - 10].stamina < 1)
			monster33[who - 10].stamina = 1;
		monster33[who - 10].stamina += ((short *)tyme)[7] / (180 - 30 * howhard);
		monster33[who - 10].staminamax = monster33[who - 10].stamina;
		if (monster33[who - 10].weapon < 0)
#ifdef REALMZ_UNIFIED_BUILD
			monster33[who - 10].weapon = monster33[who - 10].items[0] = combatsetup(monster33[who - 10].weapon, 0, 0);
#else
			monster33[who - 10].weapon = monster33[who - 10].items[0] = combatsetup(monster33[who - 10].weapon, 0);
#endif
	}

	if (special == 58) {
		while (done == FALSE) {
			for (loop1 = nummon; loop1 < 100; loop1++) {
				if (monster33[loop1].stamina <= 0)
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
					if (monster33[loop1].stamina < 1) {
						nummon++;
						memcpy(&monster33[loop1], &monpick, sizeof(MonsterRecord));
						monster33[loop1].target = -1;
						monpos[loop1][0] = target[loop][0] - fieldx;
						monpos[loop1][1] = target[loop][1] - fieldy;
						for (loop2 = 109; loop2 > 0; loop2--) {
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
						monster33[loop1].stamina = monster33[loop1].bonus;
						for (loop2 = 0; loop2 < (short)monster33[loop1].hd; loop2++)
							monster33[loop1].stamina += Rand(8);
						monster33[loop1].staminamax = monster33[loop1].stamina;
						monster33[loop1].traiter = c[charup].traiter;
						monster33[loop1].lr = monster33[loop1].up = 0;
						monster33[loop1].ac += (Rand(3) - 2);
						monster33[loop1].dx += (Rand(3) - 2);
						if (!monster33[loop1].dx)
							monster33[loop1].dx = 1;
						temp = monster33[loop1].spellpoints / 10;
						monster33[loop1].spellpoints += randrange(-temp, temp);
						if (monster33[loop1].magres < 99)
							monster33[loop1].magres += 3 * howhard;
						for (loop2 = 0; loop2 < 6; loop2++)
							monster33[loop1].save[loop2] += 7 * howhard;
						monster33[loop1].ac -= 2 * howhard;
						monster33[loop1].dx += howhard;

						multiply = 1 + (howhard * .33);
						tempfloat = monster33[loop1].spellpoints;
						tempfloat *= multiply;
						monster33[loop1].spellpoints = tempfloat;
						monster33[loop1].maxspellpoints = monster33[loop1].spellpoints;

						tempfloat = monster33[loop1].stamina;
						tempfloat *= multiply;
						monster33[loop1].stamina = tempfloat;
						if (monster33[loop1].stamina < 1)
							monster33[loop1].stamina = 1;
						monster33[loop1].stamina += ((short *)tyme)[7] / (180 - 30 * howhard);
						monster33[loop1].staminamax = monster33[loop1].stamina;
						if (monster33[loop1].weapon < 0)
#ifdef REALMZ_UNIFIED_BUILD
							monster33[loop1].weapon = monster33[loop1].items[0] = combatsetup(monster33[loop1].weapon, 0, 0);
#else
							monster33[loop1].weapon = monster33[loop1].items[0] = combatsetup(monster33[loop1].weapon, 0);
#endif
						placemonster(monpos[loop1][0], monpos[loop1][1], loop1);
						spelleffect(loop1 + 10, 0);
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

	/* Turn Undead spell effect (90) */
	if (special == 90) {
		turn_bonus = c[charup].level * 3 + powerlevel * 5;
		if ((monster33[who - 10].type[1] || monster33[who - 10].type[2]) &&
			monster33[who - 10].traiter &&
			monster33[who - 10].cansum != -1 &&
			monster33[who - 10].stamina > 0) {
			turn_dc = (short)monster33[who - 10].hd * 5 + (100 - turn_bonus);
			if (turn_dc < 25) turn_dc = 25;
			temp = Rand(100) - turn_dc;
			if (temp < 1) return 0;
			if (temp < 30) {
				undead--;
				monster33[who - 10].stamina = 0;
				killbody(who, 0);
			} else {
				numenemy--;
				undead--;
				sound(630);
#ifdef REALMZ_UNIFIED_BUILD
				showresults(who, -13, 0);
#else
				showresults(who, -13);
#endif
				monster33[who - 10].traiter = c[charup].traiter;
				spelleffect(who, 0);
			}
		}
	}

	if ((special == 51) || (special == 52)) {
		if (q[lightthresh] < 9)
			too = c[charup].traiter;
		else
			too = monster33[monsterup].traiter;

		if (!too) {
			if (who > 9) {
				if (monster33[who - 10].traiter) {
					monster33[who - 10].target = -1;
					monster33[who - 10].traiter = 0;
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
					updatechar(who, 3);
				}
			} else {
				if (!monster33[who - 10].traiter)
					numenemy++;
				monster33[who - 10].traiter = too;
				monster33[who - 10].target = -1;
			}
		}
	}

	if (special == 2) {
		if (who < 9) {
			c[who].pad3d = 0;
			updatechar(who, 3);
		} else {
			monster33[who - 10].movement = 0;
		}
	}

	if ((special == 7) || (special == 3)) {
		if (who < 9) {
			c[who].pad3d = c[who].pad3d / 2;
			updatechar(who, 3);
		} else {
			monster33[who - 10].movement = monster33[who - 10].movement / 2;
		}
	}

	if ((special == 26) && (c[who].stamina < -9)) {
		c[who].condition[25] = -1;
		c[who].stamina = c[who].staminamax / 4;
		updatechar(who, 3);
	}

	if (special == 10) {
		if (who < 9) {
			if (c[who].condition[25] < 0)
				c[who].condition[9] = 0;
			updatechar(who, 3);
		} else if ((monster33[who - 10].immune[5]) || (monster33[who - 10].condition[25])) {
			monster33[who - 10].condition[9] = 0;
		}
	}

	/* Aging (24 / 91) and de-aging (92) with agegroup transitions */
	if (((special == 24) || (special == 91)) && (who <= charnum)) {
		load_race_caste_515(c[who].race, 0);
		age_delta = duration;
		if (special == 24) age_delta = powerlevel;
		age_delta *= 30;
		tempfloat = (float)(*(short *)(&race_rec_515[0xC0])) * 0.01f;
		age_delta = (short)(tempfloat * (float)age_delta);
		c[who].age += age_delta;
		characterl = c[who];
		temp = NEW_515_seg03_4FC4(c[who].age, c[who].race, c[who].agegroup);
		c[who] = characterl;
		if (temp != 0) {
			if (FrontWindow() == look) saveback();
			NEW_515_seg03_506C(who, c[who].agegroup, 0);
			if (FrontWindow() == look) updatemain(FALSE, -1);
			else if (FrontWindow() == charstat) last_cast_flag_515 = 1;
		}
	}

	if ((special == 92) && (who < 9)) {
		load_race_caste_515(c[who].race, 0);
		tempfloat = (float)(*(short *)(&race_rec_515[0xC0])) * 0.01f;
		age_delta = (short)(tempfloat * (float)(duration * 30));
		c[who].age -= age_delta;
		if (c[who].age < 3650L) c[who].age = 3650L;
		temp = Rand(3);
		c[who].staminamax -= temp;
		if (c[who].staminamax < 1) c[who].staminamax = 1;
		c[who].stamina -= temp;
		if (c[who].stamina < 1) c[who].stamina = 1;
		characterl = c[who];
		temp = NEW_515_seg03_4FC4(c[who].age, c[who].race, c[who].agegroup);
		c[who] = characterl;
		if (temp != 0) {
			if (FrontWindow() == look) saveback();
			NEW_515_seg03_506C(who, c[who].agegroup, 1);
			if (FrontWindow() == look) updatemain(FALSE, -1);
			else if (FrontWindow() == charstat) last_cast_flag_515 = 1;
		}
	}
	return (1);
}
