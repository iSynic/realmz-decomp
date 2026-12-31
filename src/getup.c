/* Realmz 6.1.2 -- getup.c */
/**************** getup (0xA00460C2, 5372B) ****************************/
/* Changed in 6.1.2: early return if special_enc ends battle, bleeding sounds, New Combat Round. */
short getup(short skip)
{
	float top, bottom, loc_percent = 0;
	short loc_t, loc_tt;
	Boolean showbleed;

	cleartarget();
	itemused204 = FALSE;
	memoryspell204 = usescroll = FALSE;
	canundo204 = TRUE;
	flag_3b3e = FALSE;
	flag_3b42 = FALSE;
	flag_3c72 = FALSE;

	if (killparty > charnum) partyloss(0);

	reply204 = FALSE;
	for (loc_t = 0; loc_t <= charnum; loc_t++)
		if (c[loc_t].inbattle && !c[loc_t].traiter) reply204 = TRUE;
	if (!reply204) {
		killmon = numenemy;
		flag_3f8a = TRUE;
		booty(2);
		return (0);
	}

startover:
	if (!skip) {
		if ((q[up] > 9 && monster[monsterup].guarding) ||
		    (q[up] < 9 && c[q[up]].pad1b)) {
#ifdef REALMZ_UNIFIED_BUILD
			showresults(q[up], -5, 0);
#else
			showresults(q[up], -5);
#endif
		}
	}

	nospell204 = didattack204 = poss204 = key_g = inspell204 = 0;

	if (q[up] < 9) {
		updatelight(q[up], 1);
		if (c[q[up]].condition[25] > 0) c[q[up]].condition[25] = 0;
	}

	if (numchannel < 2) {
		for (loc_t = 0; loc_t <= numchannel; loc_t++) quiet(loc_t);
	}

getnew:
	up++;
	for (loc_t = 0; loc_t < 60; loc_t++) {
		if (que[loc_t].duration && que[loc_t].phase == up)
			que[loc_t].duration--;
	}
	if (killmon >= numenemy) return (0);

	for (loc_t = 0; loc_t < 61; loc_t++) collide_skip[loc_t] = 0;
	check_combat_hook();
	aimindex = up;

	if (up > 109) {
		combatround++;
		if (special_enc < 0) {
			flag_3b3f = TRUE;
			loaddoor2(abs(special_enc));
			do_enc_macro(0L, 0L, -1, 0L);
			flag_3b3f = FALSE;
			if (killmon == numenemy) {
				flag_3b3f = FALSE;
				return (0);
			}
		}
		if (blankround++ > 8) {
			killmon = numenemy;
			flag_3f8a = TRUE;
			goto getnew;
		}

		up = aimindex = 0;
		reduce();

		for (loc_t = 0; loc_t <= charnum; loc_t++) {
			updatelight(loc_t, 0);
			c[loc_t].pad1a = FALSE;
			for (loc_tt = 0; loc_tt < 61; loc_tt++) collide_skip[loc_tt] = 0;
			if (c[loc_t].stamina > 0) collide(loc_t, FALSE, FALSE);
			if (c[loc_t].bleeding) {
				if (c[loc_t].stamina > -10) {
					c[loc_t].stamina--;
					if (c[loc_t].stamina < -9) {
						c[loc_t].bleeding = 0;
						c[loc_t].stat_unconscious--;
						c[loc_t].stat_deaths++;
						updatepictbox(loc_t, 1, 0);
						sound(132);
						flashmessage("\pYour friend has bled to death!", 30, 100, 180, 10122);
					} else {
						if (Rand(100) < 50) sound(10121);
						else sound(10123);
					}
				}
				updatechar(loc_t, 3);
			}
		}

		for (loc_t = 0; loc_t < 100; loc_t++) {
			for (loc_tt = 0; loc_tt < 40; loc_tt++)
				if (monster[loc_t].condition[loc_tt] > 0) monster[loc_t].condition[loc_tt]--;
			monster[loc_t].beenattacked = FALSE;
			monster[loc_t].attacknum = 0;

			if (monster[loc_t].condition[10] && monster[loc_t].stamina > 0 &&
			    monster[loc_t].stamina < monster[loc_t].staminamax) {
				damage = abs(monster[loc_t].condition[10]);
				monster[loc_t].stamina += damage;
				if (monster[loc_t].stamina > monster[loc_t].staminamax) {
					damage -= (monster[loc_t].stamina - monster[loc_t].stamina);
					monster[loc_t].stamina = monster[loc_t].staminamax;
				}
				regenerate204 = TRUE;
#ifdef REALMZ_UNIFIED_BUILD
				if (damage) showresults(loc_t + 10, 0, 0);
#else
				if (damage) showresults(loc_t + 10, 0);
#endif
				regenerate204 = FALSE;
			}

			if (monster[loc_t].condition[28] && !monster[loc_t].condition[25] &&
			    monster[loc_t].stamina > 0) {
				damage = abs(monster[loc_t].condition[28]);
				monster[loc_t].stamina -= damage;
#ifdef REALMZ_UNIFIED_BUILD
				showresults(loc_t + 10, 29, 0);
#else
				showresults(loc_t + 10, 29);
#endif
				if (monster[loc_t].stamina < 1) killbody(loc_t + 10, 0);
			}

			if (monster[loc_t].condition[9] && !monster[loc_t].condition[25] &&
			    monster[loc_t].stamina > 0) {
				damage = abs(monster[loc_t].condition[9]);
				monster[loc_t].stamina -= damage;
				poisoned204 = TRUE;
#ifdef REALMZ_UNIFIED_BUILD
				showresults(loc_t + 10, 0, 0);
#else
				showresults(loc_t + 10, 0);
#endif
				poisoned204 = FALSE;
				if (monster[loc_t].stamina < 1) killbody(loc_t + 10, 0);
			}

			if (monster[loc_t].condition[34]) {
				monster[loc_t].spellpoints -= monster[loc_t].condition[34];
				if (monster[loc_t].spellpoints < 0) monster[loc_t].spellpoints = 0;
			}

			if (monster[loc_t].condition[33] && monster[loc_t].type0) {
				monster[loc_t].spellpoints += monster[loc_t].condition[34];
			}

			for (loc_tt = 0; loc_tt < 61; loc_tt++) collide_skip[loc_tt] = 0;
			if (monster[loc_t].stamina > 0) collide(loc_t + 10, FALSE, FALSE);
			monster[loc_t].beenattacked = FALSE;
		}

		if (!showbleedmessage) {
			showbleed = FALSE;
			for (loc_t = 0; loc_t <= charnum; loc_t++)
				if (c[loc_t].bleeding) showbleed = TRUE;
			if (showbleed) {
				if (Rand(100) < 50) sound(10121);
				else sound(10123);
				flashmessage("\pYour friend is bleeding and will die if you do not bandage the wounds!", 30, 100, 120, 10122);
			}
		}

		if (shownextroundmessage)
			flashmessage("\pNew Combat Round.", 30, 100, 120, 139);
	}

	if (q[up] < 0) goto getnew;

	if (q[up] < 9) {
		if (!c[q[up]].inbattle) goto getnew;
	} else {
		if (monster[q[up] - 10].stamina < 1) goto getnew;
	}

	if ((q[up] < 9 && c[q[up]].condition[1]) ||
	    (q[up] > 9 && monster[q[up] - 10].condition[1]))
		goto getnew;

	if (q[up] < 9 && c[q[up]].traiter)
		c[q[up]].condition[25] = poss204 = TRUE;

	if (q[up] < 9) {
		monsterturn204 = 0;
		charup = q[up];
		undox204 = pos[charup][0] + fieldx;
		undoy204 = pos[charup][1] + fieldy;

		if (c[charup].condition[0]) {
			if (!c[charup].condition[25]) c[charup].condition[25] = TRUE;
		}

		if (c[charup].condition[25] > -1 && c[charup].condition[29]) {
			temp = Rand(100);
			if (temp < 40) {
				if (Rand(2) == 1 && !c[charup].traiter) {
					c[charup].traiter++;
					if (!c[charup].condition[25]) c[charup].condition[25] = TRUE;
					numenemy++;
					killparty++;
				} else if (Rand(2) == 2 && c[charup].traiter) {
					c[charup].traiter = 0;
					numenemy--;
					killparty--;
				}
			} else if (temp > 60) {
				c[charup].condition[0]++;
			} else {
				c[charup].condition[1]++;
				goto getnew;
			}
		}

		movecalc(charup);
		c[charup].pad3d = c[charup].movementmax;
		c[charup].spells_cast_round = 0;
		combatupdate2(charup);
		updatecontrols();

		if (c[charup].pad3b_odd > 0) c[charup].pad3b_odd = 1;
		if (c[charup].pad3b_odd < 0) c[charup].pad3b_odd = 0;
		c[charup].pad3b_odd += c[charup].normattacks + c[charup].attackbonus;
		if (c[charup].condition[23]) c[charup].pad3b_odd += 4;

		if (!inwindow(charup)) centerfield(pos[charup][0], pos[charup][1]);
		else centerfield(screensize ? 7 : 5, screensize ? 6 : 5);
		if (!c[charup].condition[25]) sound(138);
	} else {
		monsterturn204 = 1;
		monsterup = q[up] - 10;
		monster[monsterup].attacknum = 0;

		if (monster[monsterup].condition[29]) {
			temp = Rand(100);
			if (temp < 40) {
				if (Rand(2) == 1 && !monster[monsterup].traiter) {
					monster[monsterup].traiter++;
					numenemy++;
				} else if (Rand(2) == 1 && monster[monsterup].traiter) {
					monster[monsterup].traiter = 0;
					numenemy--;
				}
			} else if (temp > 60) {
				monster[monsterup].condition[0]++;
			} else {
				monster[monsterup].condition[1]++;
				goto getnew;
			}
		}

		monster[monsterup].movement = monster[monsterup].movementmax;
		monster[monsterup].movement -= monster[monsterup].condition[2];
		if (monster[monsterup].condition[6]) monster[monsterup].movement /= 2;
		if (monster[monsterup].condition[23]) {
			monster[monsterup].movement *= 2;
			monster[monsterup].bonusattack = 2;
			for (loc_t = 1; loc_t < monster[monsterup].noofattacks + monster[monsterup].bonusattack; loc_t++) {
				if (!monster[monsterup].attacks[loc_t][0]) {
					monster[monsterup].attacks[loc_t][0] = monster[monsterup].attacks[0][0];
					monster[monsterup].attacks[loc_t][1] = monster[monsterup].attacks[0][1];
					monster[monsterup].attacks[loc_t][2] = monster[monsterup].attacks[0][2];
					monster[monsterup].attacks[loc_t][3] = monster[monsterup].attacks[0][3];
				}
			}
		} else {
			monster[monsterup].bonusattack = 0;
		}

		combatupdate2(q[up]);
		if (!inwindow(q[up])) centerfield(monpos[monsterup][0], monpos[monsterup][1]);
		else centerfield(screensize ? 7 : 5, screensize ? 6 : 5);

		top = monster[monsterup].stamina;
		bottom = monster[monsterup].stamina;
		loc_percent = top / bottom * 100;

		if (loc_percent < monster[monsterup].attacks[5][3]) {
#ifdef REALMZ_UNIFIED_BUILD
			if (monster[monsterup].attacks[5][3] == 101) showresults(monsterup + 10, -8, 0);
			else showresults(monsterup + 10, -7, 0);
#else
			if (monster[monsterup].attacks[5][3] == 101) showresults(monsterup + 10, -8);
			else showresults(monsterup + 10, -7);
#endif
			monster[monsterup].stamina = 0;
			bodyground(q[up], 0);
			bodyfield(q[up]);
			if (monster[monsterup].traiter) killmon++;
			goto startover;
		}

		if (loc_percent < monster[monsterup].attacks[5][2]) {
			monster[monsterup].condition[0] = -1;
#ifdef REALMZ_UNIFIED_BUILD
			showresults(monsterup + 10, -6, 0);
#else
			showresults(monsterup + 10, -6);
#endif
		}
	}

	FlushEvents(everyEvent, 0);
	canundo204 = TRUE;
}
