/* Realmz 3.3 -- spelltargets.c */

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

	if (spellinfo[23] == 9) {
		/* Added in 7.0.4: target all living friends */
		for (t = 0; t <= charnum; t++) {
			if (c[t].traiter == 0 && c[t].inbattle != 0) track[t] = TRUE;
		}
		for (t = 0; t < nummon; t++) {
			if (monster[t].traiter == 0 && monster[t].stamina > 0) track[t + 10] = TRUE;
		}
	} else if (spellinfo[23] == 10) {
		/* Added in 7.0.4: target all living enemies */
		for (t = 0; t <= charnum; t++) {
			if (c[t].traiter != 0 && c[t].inbattle != 0) track[t] = TRUE;
		}
		for (t = 0; t < nummon; t++) {
			if (monster[t].traiter != 0 && monster[t].stamina > 0) track[t + 10] = TRUE;
		}
	} else if (spellinfo[23] == 12) {
		/* Added in 7.0.4: target all living combatants (party + monsters) */
		for (t = 0; t <= charnum; t++) {
			if (c[t].inbattle != 0) track[t] = TRUE;
		}
		for (t = 0; t < nummon; t++) {
			if (monster[t].stamina > 0) track[t + 10] = TRUE;
		}
	} else {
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
	if (q[lightthresh] < 10) centerfield(5, 5);
	return (0);
}
