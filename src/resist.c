/* Realmz 4.1.2 -- resist.c */

/****************************** resist (CODE 8 + 0x5358, 1090B) ******************************/
/* Check spell resistance / DRV / magic screen / missile dodge. Returns 0, 1, or 2 (DRV). */
short resist(short who)
{
	short chance;

	reply = 0;
	if (who < 0) return 0;
	/* Changed in 3.3: exclude damagetype == -9 from DRV check */
	if ((spellinfo[26] < 0 && abs(spellinfo[26]) != 9) || spellinfo[27] == 0) {
		chance = 35;
		if (spellinfo[27] == 0) {
			if (who < 9) {
				chance = c[who].save[0];
			} else {
				chance = 35 + 4 * monster[who - 10].pad0_0;
				if ((&monster[who - 10].pad1)[0]) chance += 5;
				if ((&monster[who - 10].pad1)[5]) chance += 5;
			}
		} else {
			if (who < 9) chance += 5 * c[who].level;
			else chance += 5 * monster[who - 10].pad0_0;
			if (q[lightthresh] < 9) chance -= 5 * c[charup].level;
			else chance -= 5 * monster[monsterup].pad0_0;
		}
		if (spellinfo[7]) chance += powerlevel * spellinfo[7];
		if (Rand(100) <= chance) {
			showresults2(who, -25);
			delay(0);
			return 2;
		}
	}
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Realmz Castle Tier 3: guard spellinfo[27] < 6 to avoid OOB immune[6] on
	 * class 6 spells (Cosmic Blast), and return 1 when PC magic resistance succeeds.
	 */
	if (who > 9 && spellinfo[27] >= 0 && spellinfo[27] < 6 &&
	    (monster[who - 10].immune[spellinfo[27]] || monster[who - 10].pad0_4[2] >= 101)) {
		return 1;
	}
	if ((spellinfo[8] == 1 || spellinfo[8] > 2) && abs(spellinfo[27]) != 9) return 0;
	if (who < 9) {
		for (ttt = castlevel; ttt < 5; ttt++) {
			if (c[who].condition[ttt + 16]) reply = 1;
		}
		if ((spellinfo[27] == 0 || spellinfo[27] == 5) && c[who].condition[25]) return 1;
		if (abs(spellinfo[27]) == 9 && inspell) {
			reply = 0;
			if (c[who].condition[8]) return 1;
			if (Rand(100) <= c[who].dodge - spellinfo[3]) return 1;
		} else if (Rand(100) <= c[who].magres + powerlevel * spellinfo[9]) {
			return 1;
		}
	/* *** END CHANGES *** */
	} else {
		for (ttt = castlevel; ttt < 5; ttt++) {
			if (monster[who - 10].condition[ttt + 16]) reply = 1;
		}
		if ((spellinfo[27] == 0 || spellinfo[27] == 5) && monster[who - 10].condition[25]) return 1;
		if (abs(spellinfo[27]) == 9 && inspell) {
			reply = 0;
			if (monster[who - 10].condition[8]) return 1;
			if (Rand(100) <= 5 * (unsigned char)monster[who - 10].pad0_2 + 10 - c[charup].missile - spellinfo[3]) return 1;
		} else if (Rand(100) <= monster[who - 10].pad0_4[2] + powerlevel * spellinfo[9]) {
			reply = 1;
		}
	}
	return reply;
}
