/* Realmz 3.3 -- movemonster.c */
/****************************** movemonster (CODE 8 + 0x0004, 1616B) *********************/
/* Advances the active monster one step toward (or fleeing from) its combat target. */
short movemonster(void)
{
	register char retreat = 1;
	short monhit[4];
	char tar[2];
	short numtry = 0;
	char tempcost, cost;
	register char temptarget;
	register short idx;
	register char mony, monx;

	if (monster[monsterup].condition[0]) {
		retreat = -1;
		checkforenemy(1);
	}

	tempcost = cost = 0;
	temptarget = monster[monsterup].target;
	if (temptarget < 9 && temptarget > -1) {
		tar[0] = pos[temptarget][0];
		tar[1] = pos[temptarget][1];
	} else if (temptarget > 9) {
		tar[0] = monpos[temptarget - 10][0];
		tar[1] = monpos[temptarget - 10][1];
	} else {
		return FALSE;
	}

	monx = monpos[monsterup][0];
	mony = monpos[monsterup][1];
	size = monster[monsterup].size;
	deltax = deltay = 0;

	if (monx < tar[0]) deltax = 1 * retreat;
	if (monx > tar[0]) deltax = -1 * retreat;
	if (mony < tar[1]) deltay = 1 * retreat;
	if (mony > tar[1]) deltay = -1 * retreat;

	monster[monsterup].lr = deltax;
	monster[monsterup].pad6_odd = deltay;

goback:
	if (numtry++ > 20) {
		monster[monsterup].target = -1;
		monster[monsterup].movement = 0;
		return FALSE;
	}

	/* Changed in 5.1.5: uses base_tile_515[land_type_515] and tiledef_515[t].solid */
	monhit[0] = monhit[1] = monhit[2] = monhit[3] = base_tile_515[land_type_515];
	monhit[0] = abs(field[monx + fieldx + deltax][mony + fieldy + deltay]);
	if ((size == 1) || (size == 3))
		monhit[1] = abs(field[monx + fieldx + deltax][mony + fieldy + deltay - 1]);
	if (size > 1)
		monhit[2] = abs(field[monx + fieldx + deltax - 1][mony + fieldy + deltay]);
	if (size == 3)
		monhit[3] = abs(field[monx + fieldx + deltax - 1][mony + fieldy + deltay - 1]);

	for (idx = 0; idx <= size; idx++) {
		if ((!deltax) && (!deltay)) goto doshift;
		if ((size == 2) && (idx == 1)) idx++;
		if (monhit[idx] == q[lightthresh]) monhit[idx] = base_tile_515[land_type_515] + 1000;
		if (((monhit[idx] > 999 && tiledef_515[monhit[idx] - 1000].solid != 0) || monhit[idx] < 1000) &&
		    (!size || monhit[idx] < 1000 || (monhit[idx] > 1000 && tiledef_515[monhit[idx] - 1000].solid > 1))) {
doshift:
			shift(monpos[monsterup][0], monpos[monsterup][1], temptarget);
			goto goback;
		}
		tempcost = getmovecost(monhit[idx]);
		if (tempcost > cost) cost = tempcost;
		if (cost > monster[monsterup].movement) goto goback;
	}

	if (monster[monsterup].condition[0]) checkforenemy(2);
	bodyground(monsterup + 10, 0);
	bodyfield(monsterup + 10);
	monpos[monsterup][0] = monx + deltax;
	monpos[monsterup][1] = mony + deltay;
	monster[monsterup].movement -= cost;
	placemonster(monx + deltax, mony + deltay, monsterup);
	drawbody(monsterup + 10, 0, 0);
	if (monster[monsterup].underneath[1][1] > 999)
		sound(tiledef_515[monster[monsterup].underneath[1][1] - 1000].sound);
	collide(q[lightthresh], 0);
	delay(delayspeed / 2);

	if ((fieldx + monx + deltax < 2) || (fieldy + mony + deltay < 2) ||
	    (fieldx + monx + deltax > 87) || (fieldy + mony + deltay > 87)) {
		/* Added in 3.3: bounce back if monster cannot flee off-map */
		if (monster[monsterup].attacks[5][3] == -1) {
			deltax = -deltax;
			deltay = -deltay;
		} else {
			monster[monsterup].movement = monster[monsterup].pad4_a = 0;
			lightthresh--;
			monster[monsterup].attacks[5][1] = 101;
		}
	}

	if ((monpos[monsterup][0] < 1) || (monpos[monsterup][0] > 8) ||
	    (monpos[monsterup][1] < 1) || (monpos[monsterup][1] > 8)) {
		centerfield(monpos[monsterup][0], monpos[monsterup][1]);
	}
	return TRUE;
}
