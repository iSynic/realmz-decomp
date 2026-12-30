/* Realmz 5.1.5 -- spellselect.c */
/****************************** Spellselect (CODE 11 + 0x004A, 6726B) ****************************/
/* Changed in 5.1.5: Turn Undead (90), aging/de-aging (24/91/92), updatechar(who, 3). */
short Spellselect(short who, short special)
{
	FILE *fp = NULL;
	short t, loop1, loop2, temploop, turn_bonus, turn_dc, age_delta;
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

	/* Changed in 5.1.5: special 68 resets party fatigue to 1 */
	if (special == 68) {
		fat = 1;
		updatefat(0, 0, 0);
		return (0);
	}

	/* Added in 3.3: disarm / fumble weapon (67) */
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
			for (fumble_loop = 0; fumble_loop <= c[who].numitems; fumble_loop++) {
				if ((c[who].items[fumble_loop].id == temp) &&
					(removeitem(who, fumble_loop, 0, 0))) {
					sound(651);
					sound(651);
					dropped_items[dropped_count++] = c[who].items[fumble_loop].id;
#ifdef REALMZ_UNIFIED_BUILD
					dropitem(who, c[who].items[fumble_loop].id, fumble_loop, 1);
#else
					dropitem(c[who].items[fumble_loop].id, 1);
#endif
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
				NEW_515_seg06_6478(temp);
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

	/* Changed in 4.1.2/5.1.5: resurrection always succeeds; updatechar(who, 3) */
	if ((special == 64) && ((c[who].stamina < -9) || (c[who].condition[25]))) {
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
			updatechar(who, 3);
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
			NEW_515_seg06_6478(c[who].items[t].id);
			if ((item.pad1a[3]) && (c[who].items[t].equip))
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
#ifdef REALMZ_UNIFIED_BUILD
			monster[who - 10].weapon = monster[who - 10].items[0] = combatsetup(monster[who - 10].weapon, 0, 0);
#else
			monster[who - 10].weapon = monster[who - 10].items[0] = combatsetup(monster[who - 10].weapon, 0);
#endif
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
#ifdef REALMZ_UNIFIED_BUILD
							monster[loop1].weapon = monster[loop1].items[0] = combatsetup(monster[loop1].weapon, 0, 0);
#else
							monster[loop1].weapon = monster[loop1].items[0] = combatsetup(monster[loop1].weapon, 0);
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

	/* Added in 5.1.5: Turn Undead spell effect (90) */
	if (special == 90) {
		turn_bonus = c[charup].level * 3 + powerlevel * 5;
		if ((monster[who - 10].type1 || monster[who - 10].pad2a_0[0]) &&
			monster[who - 10].traiter &&
			monster[who - 10].cansum != -1 &&
			monster[who - 10].stamina > 0) {
			turn_dc = (unsigned char)monster[who - 10].pad0_0 * 5 + (100 - turn_bonus);
			if (turn_dc < 25) turn_dc = 25;
			temp = Rand(100) - turn_dc;
			if (temp < 1) return 0;
			if (temp < 30) {
				undead--;
				monster[who - 10].stamina = 0;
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
				monster[who - 10].traiter = c[charup].traiter;
				spelleffect(who, 0);
			}
		}
	}

	if ((special == 51) || (special == 52)) {
		if (q[lightthresh] < 9)
			too = c[charup].traiter;
		else
			too = monster[monsterup].traiter;

		if (!too) {
			if (who > 9) {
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
					updatechar(who, 3);
				}
			} else {
				if (!monster[who - 10].traiter)
					numenemy++;
				monster[who - 10].traiter = too;
				monster[who - 10].target = -1;
			}
		}
	}

	if (special == 2) {
		if (who < 9) {
			c[who].pad3d = 0;
			updatechar(who, 3);
		} else {
			monster[who - 10].movement = 0;
		}
	}

	if ((special == 7) || (special == 3)) {
		if (who < 9) {
			c[who].pad3d = c[who].pad3d / 2;
			updatechar(who, 3);
		} else {
			monster[who - 10].movement = monster[who - 10].movement / 2;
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
		} else if ((monster[who - 10].immune[5]) || (monster[who - 10].condition[25])) {
			monster[who - 10].condition[9] = 0;
		}
	}

	/* Added in 5.1.5: aging (24 / 91) and de-aging (92) with agegroup transitions */
	if (((special == 24) || (special == 91)) && (who < 9)) {
		NEW_515_seg02_355C(c[who].race, 0);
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
		NEW_515_seg02_355C(c[who].race, 0);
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
