/* Realmz 3.3 -- checkforsecret.c */

/****************************** checkforsecret (CODE 3 + 0x3D9A, 626B) ***********************/
/* Search the 3x3 area around the party for hidden secrets (overland) or secret doors (dungeon). */
short checkforsecret(force)
char force;
{
	short t, tt, chancesecret = 0;
	short secretcheck = 3840;

	reply_s = 0;
	if (!indung) {
		fieldx = partyx + lookx - 1;
		fieldy = partyy + looky - 1;
	} else {
		fieldy = floorx - 1;
		fieldx = floory - 1;
	}

	/* Changed in 3.3: average party secret-detection skill instead of max */
	for (t = 0; t <= charnum; t++) {
		chancesecret += c[t].spec[3];
	}
	chancesecret /= (charnum + 1);
	if (partycondition[2]) chancesecret = 100;
	if (partycondition[5] || force) {
		chancesecret = 100;
		timeclick(4, true);
		if (secret_abort_98c9) return 0;
	}

	for (tt = fieldy; tt < fieldy + 3; tt++) {
		for (t = fieldx; t < fieldx + 3; t++) {
			if (t > -1 && tt > -1 && tt < 90 && t < 90) {
				reply_s++;
				if (!indung) {
					temp = abs(field[t][tt]);
					BitClr(&temp, 1L);
					BitClr(&temp, 2L);
					if (temp > 2999) {
						if (Rand(100) <= chancesecret) {
							if (field[t][tt] > 0) field[t][tt] -= 1000;
							else field[t][tt] += 1000;
							centerpict();
							GetIndString(tempstr, 138, reply_s);
#ifdef REALMZ_UNIFIED_BUILD
							flashmessage(tempstr, 30, 375, 5000, 0);
#else
							flashmessage(tempstr, 30, 375, 5000);
#endif
							if (t == fieldx + 1 && tt == fieldy + 1) return 1;
						}
					}
				} else {
					if (BitAnd(field[t][tt], secretcheck) && !BitTst(&field[t][tt], 9L)) {
						if (Rand(100) <= chancesecret) {
							BitSet(&field[t][tt], 9L);
							BitSet(&field[t][tt], 2L);
							GetIndString(tempstr, 139, reply_s);
#ifdef REALMZ_UNIFIED_BUILD
							flashmessage(tempstr, 30, 375, 5000, 0);
#else
							flashmessage(tempstr, 30, 375, 5000);
#endif
							return 1;
						}
					}
				}
			}
		}
	}
	return 0;
}
