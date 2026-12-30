/* Realmz 3.3 -- bodyfield.c */

/******************************** bodyfield (CODE 2 + 0x345E, 370B) *******************/
/* Changed in 3.3: unrolled by monster size; character underneath moved to short array */
short bodyfield(short mon)
{
	if (mon > 9) {
		mon -= 10;
		if (MON2[mon].size == 3)
			field[monpos[mon][0] + fieldx - 1][monpos[mon][1] + fieldy - 1] = MON2[mon].underneath[0][0];
		if (MON2[mon].size > 1)
			field[monpos[mon][0] + fieldx - 1][monpos[mon][1] + fieldy] = MON2[mon].underneath[0][1];
		if ((MON2[mon].size == 3) || (MON2[mon].size == 1))
			field[monpos[mon][0] + fieldx][monpos[mon][1] + fieldy - 1] = MON2[mon].underneath[1][0];
		field[monpos[mon][0] + fieldx][monpos[mon][1] + fieldy] = MON2[mon].underneath[1][1];
	} else {
		field[pos[mon][0] + fieldx][pos[mon][1] + fieldy] = charunder_33[mon];
	}
	return 0;
}
