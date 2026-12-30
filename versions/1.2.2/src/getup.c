/* Realmz 1.2.2 -- getup.c */

/**************** getup (CODE 05 + 0x4254, 3740B) ****************************/
/* Advance combat initiative queue, tick round conditions, and activate next unit. */
void getup(short skip)
{
	short loc_t, loc_tt;
	short showbleed;

	cleartarget();
	infocombat = usescroll = memoryspell = itemused = FALSE;
	canundo = TRUE;
	cleanup = cycle = physical = FALSE;

	if (killparty > charnum) partyloss();

	reply = FALSE;
	for (loc_t = 0; loc_t <= charnum; loc_t++)
		if (c[loc_t].inbattle && !c[loc_t].traiter) reply = TRUE;
	if (!reply) {
		killmon = numenemy;
		coward = TRUE;
		booty(2);
		return;
	}

startover:
	if (!skip) {
		if (q[up] > -1) {
			if (q[up] > 9) {
				if (monster[q[up] - 10].pad4_a) showresults(q[up], -5, 0);
			} else {
				if (c[q[up]].pad1b) showresults(q[up], -5, 0);
			}
		}
	}

	nospell = didattack = poss = key_g = inspell = 0;

	if (q[up] < 9 && q[up] > -1) {
		updatelight(q[up], 1);
		if (c[q[up]].condition[25] > 0) c[q[up]].condition[25] = 0;
	}

getnew:
	up++;
	if (killmon >= numenemy) return;
	for (loc_t = 0; loc_t < 60; loc_t++) collidecheck[loc_t] = 0;

#ifndef REALMZ_UNIFIED_BUILD
	emptyque();
#endif
	aimindex = up;

	if (up > 56) {
		combatround++;
		if (blankround++ > 8) {
			killmon = numenemy;
			coward = TRUE;
			goto getnew;
		}

		up = aimindex = 0;
		reduce();

		for (loc_t = 0; loc_t <= charnum; loc_t++) {
			updatelight(loc_t, 0);
			for (loc_tt = 0; loc_tt < 60; loc_tt++) collidecheck[loc_tt] = 0;
			if (c[loc_t].stamina > 0) collide(loc_t, FALSE);
			c[loc_t].pad1a = FALSE;
			if (c[loc_t].bleeding) {
				if (c[loc_t].stamina > -10) {
					c[loc_t].stamina--;
					if (c[loc_t].stamina < -9) {
						c[loc_t].bleeding = 0;
						updatepictbox(loc_t, 1, 0);
						sound(132);
						flashmessage("\pYour friend has bled to death!", 30, 100, 180, 10122);
					}
				}
				updatechar(loc_t, 3);
			}
		}

		for (loc_t = 0; loc_t < maxmon; loc_t++) {
			for (loc_tt = 0; loc_tt < 40; loc_tt++)
				if (monster[loc_t].condition[loc_tt] > 0) monster[loc_t].condition[loc_tt]--;
			monster[loc_t].pad4_c = FALSE;

			if (monster[loc_t].condition[10] && monster[loc_t].stamina > 0 &&
			    monster[loc_t].stamina < monster[loc_t].staminamax) {
				damage = abs(monster[loc_t].condition[10]);
				monster[loc_t].stamina += damage;
				if (monster[loc_t].stamina > monster[loc_t].staminamax)
					monster[loc_t].stamina = monster[loc_t].staminamax;
				regenerate = TRUE;
				if (damage) showresults(loc_t + 10, 0, 0);
				regenerate = FALSE;
			}

			if (monster[loc_t].condition[9] && !monster[loc_t].condition[25] &&
			    monster[loc_t].stamina > 0) {
				damage = abs(monster[loc_t].condition[9]);
				monster[loc_t].stamina -= damage;
				poisoned = TRUE;
				showresults(loc_t + 10, 0, 0);
				poisoned = FALSE;
				if (monster[loc_t].stamina < 1) killbody(loc_t + 10);
			}

			for (loc_tt = 0; loc_tt < 60; loc_tt++) collidecheck[loc_tt] = 0;
			if (monster[loc_t].stamina > 0) collide(loc_t + 10, FALSE);
			monster[loc_t].pad4_c = FALSE;
		}

		showbleed = FALSE;
		for (loc_t = 0; loc_t <= charnum; loc_t++)
			if (c[loc_t].bleeding) showbleed = TRUE;
		if (showbleed)
			flashmessage("\pYour friend is bleeding!", 30, 100, 120, 10122);
	}

	if (q[up] < 0) goto getnew;

	if (q[up] < 9) {
		if (!c[q[up]].inbattle) goto getnew;
		if (c[q[up]].condition[1]) goto getnew;
		if (c[q[up]].traiter) c[q[up]].condition[25] = poss = TRUE;
	} else if (q[up] > -1) {
		if (monster[q[up] - 10].stamina < 1) goto getnew;
		if (monster[q[up] - 10].condition[1]) goto getnew;
	}

	if (q[up] < 9 && q[up] > -1) {
		monsterturn = 0;
		charup = q[up];
		undox = pos[charup][0] + fieldx;
		undoy = pos[charup][1] + fieldy;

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
		combatupdate2(charup);
		updatecontrols();

		if (!inwindow(charup)) centerfield(pos[charup][0], pos[charup][1]);
		else centerfield(5, 5);
		if (!c[charup].condition[25]) sound(138);
	} else {
		monsterturn = 1;
		monsterup = q[up] - 10;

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

		monster[monsterup].movement = monster[monsterup].pad0_4[0];
		monster[monsterup].movement -= monster[monsterup].condition[2];
		if (monster[monsterup].condition[6]) monster[monsterup].movement /= 2;
		if (monster[monsterup].condition[23]) monster[monsterup].movement *= 2;

		combatupdate2(q[up]);
		if (!inwindow(q[up])) centerfield(monpos[monsterup][0], monpos[monsterup][1]);
		else centerfield(5, 5);

		percent = ((float)monster[monsterup].stamina / (float)monster[monsterup].staminamax) * 100;
		if (percent < monster[monsterup].pad2b[3]) {
			monster[monsterup].stamina = 0;
			bodyground(q[up], 0);
			bodyfield(q[up]);
			if (monster[monsterup].traiter) killmon++;
			goto startover;
		}
	}

	canundo = TRUE;
	FlushEvents(everyEvent, 0);
}
