/* Realmz 3.3 -- getbattleorder.c */

/***************** getbattleorder (CODE 05 + 0x0D06, 752B) *******************/
/* Build combat initiative queue q[] with surprise handling and agility sort. */
void getbattleorder(short suprise)
{
	short loc_temp, temp2, loc_t, test;
	char possible[6];
	char possibleindex, left, adjust;

	left = charnum - killparty;
	test = possibleindex = killmon = up = adjust = 0;

	for (loc_t = 0; loc_t <= charnum; loc_t++) {
		if (c[loc_t].stamina > 0) {
			possible[possibleindex++] = loc_t;
			if (c[loc_t].condition[25]) {
				left++;
				adjust++;
			}
		}
	}

	aimindex = 2;
	for (loc_t = 0; loc_t < 110; loc_t++) q[loc_t] = -1;

	switch (suprise) {
	case 1:
		for (loc_t = 0; loc_t < possibleindex; loc_t++) q[loc_t + 1] = possible[loc_t];
		goto pushon;
	case -1:
		for (loc_t = 0; loc_t < possibleindex; loc_t++) q[109 - loc_t] = possible[loc_t];
		goto pushon;
	default:
		while (left + 1) {
			loc_temp = Rand(charnum + nummon - killparty + 1 + adjust);
			if (q[loc_temp] == -1) {
				q[loc_temp] = possible[possibleindex-- - 1];
				left--;
			}
		}
	pushon:
		left = nummon;
		while (left) {
			loc_temp = Rand(charnum + nummon - killparty + 1 + adjust);
			if (q[loc_temp] == -1) q[loc_temp] = 9 + left--;
		}
		if (!suprise) {
			for (loc_t = 1; loc_t <= charnum + nummon; loc_t++) {
				for (tt = loc_t; tt <= charnum + nummon; tt++) {
					if (q[tt] > -1) {
						if (q[tt] < 10) loc_temp = c[q[tt]].de;
						else loc_temp = (unsigned char)monster[q[tt] - 10].pad0_2;

						temp2 = 0;
						if ((q[tt + 1] < 10) && (q[tt + 1] > -1)) temp2 = c[q[tt + 1]].de;
						else if (q[tt + 1] > 9) temp2 = (unsigned char)monster[q[tt + 1] - 10].pad0_2;

						if (temp2 > loc_temp) {
							loc_temp = q[tt];
							q[tt] = q[tt + 1];
							q[tt + 1] = loc_temp;
						}
					}
				}
			}
		}
		break;
	}

	for (loc_t = 1; loc_t < 110; loc_t++) {
		if (q[loc_t] < 6 && q[loc_t] > -1) c[q[loc_t]].position = loc_t;
	}
}
