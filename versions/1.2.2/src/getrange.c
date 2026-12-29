/* Realmz 1.2.2 -- getrange.c */

/****************** getrange (CODE 05 + 0x2362, 808B) ************************/
/* Scan all combatants for targets in spell range and line of sight. */
short getrange(body, side, flip)
register char body;
char side;
char flip;
{
	char loc_t, total;
	short fromx, fromy;
	Boolean bad;

	total = 0;
	if (body < 10) {
		fromx = pos[body][0];
		fromy = pos[body][1];
	} else {
		fromx = monpos[body - 10][0];
		fromy = monpos[body - 10][1];
	}

	for (loc_t = 0; loc_t < 62; loc_t++) range[loc_t] = 127;

	for (loc_t = 0; loc_t <= charnum; loc_t++) {
		bad = FALSE;
		if (c[loc_t].inbattle) {
			if (c[loc_t].stamina > 0 &&
			    ((c[loc_t].traiter != side && flip != 4) ||
			     (c[loc_t].traiter == side && flip == 4))) {
				if (checkrange(body, pos[loc_t][0], pos[loc_t][1])) {
					if ((spellinfo[0] + spellinfo[1]) > 0) {
						if (!cansee(fromx, fromy, pos[loc_t][0], pos[loc_t][1])) bad = TRUE;
					}
					if (!bad) {
						range[loc_t] = currange;
						total++;
					}
				}
				if (currange < range[61]) range[61] = currange;
			}
		}
	}

	for (loc_t = 0; loc_t < nummon; loc_t++) {
		bad = FALSE;
		if (monster[loc_t].stamina > 0 &&
		    ((monster[loc_t].traiter != side && flip != 4) ||
		     (monster[loc_t].traiter == side && flip == 4))) {
			checkrange(body, monpos[loc_t][0], monpos[loc_t][1]);
			if ((spellinfo[0] + spellinfo[1]) > 0) {
				if (!cansee(fromx, fromy, monpos[loc_t][0], monpos[loc_t][1])) bad = TRUE;
			}
			if (currange <= spellrange && !bad) {
				range[loc_t + 10] = currange;
				total++;
			}
			if (currange < range[61]) range[61] = currange;
		}
	}
	return (total);
}
