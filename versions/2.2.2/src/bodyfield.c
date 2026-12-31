/* Realmz 2.0.4 -- bodyfield.c */

/******************************** bodyfield (CODE 2 + 0x30BE, 256B) *******************/
/* Restores underlying combat map tiles when a body leaves its square */
void bodyfield(short mon)
{
	char t, tt;

	if (mon > 9) {
		mon -= 10;
		for (t = 0; t < 2; t++) {
			for (tt = 0; tt < 2; tt++) {
				if (MON2[mon].underneath[t][tt])
					field[monpos[mon][0] + fieldx - 1 + t][monpos[mon][1] + fieldy - 1 + tt] = MON2[mon].underneath[t][tt];
			}
		}
	} else {
		field[pos[mon][0] + fieldx][pos[mon][1] + fieldy] = (unsigned char)c[mon].pad2_10;
	}
}
