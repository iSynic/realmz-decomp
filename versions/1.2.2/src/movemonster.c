/* Realmz 1.2.2 -- movemonster.c */
/****************************** movemonster (0xA00722B0, 1536B) ************************/
/* Advances the active monster one step toward (or fleeing from) its combat target. */
short movemonster(void)
{
	register char retreat = 1;
	short monhit[4];
	char targetx, targety;
	short numtry = 0;
	char tempcost, cost;
	register char monx, mony;
	register short idx;
	register char temptarget;

	if (monster[monsterup].condition[0]) {
		retreat = -1;
		checkforenemy(1);
	}

	tempcost = cost = 0;
	temptarget = monster[monsterup].target;
	if (temptarget < 9) {
		targetx = pos[temptarget][0];
		targety = pos[temptarget][1];
	} else {
		targetx = monpos[temptarget - 10][0];
		targety = monpos[temptarget - 10][1];
	}

	monx = monpos[monsterup][0];
	mony = monpos[monsterup][1];
	size = monster[monsterup].size;
	deltax = deltay = 0;

	if (monx < targetx) deltax = 1 * retreat;
	if (monx > targetx) deltax = -1 * retreat;
	if (mony < targety) deltay = 1 * retreat;
	if (mony > targety) deltay = -1 * retreat;

	monster[monsterup].lr = deltax;
	monster[monsterup].pad6_odd = deltay;

goback:
	if (numtry++ > 20) {
		monster[monsterup].target = -1;
		monster[monsterup].movement = 0;
		return FALSE;
	}

	monhit[0] = monhit[1] = monhit[2] = monhit[3] = f710_base;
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
		if (monhit[idx] == q[lightthresh]) monhit[idx] = f710_base;
		if (monhit[idx] <= (short)f70f_solid) {
			if ((!size) || (monhit[idx] <= (short)f70d_solid2)) {
doshift:
				shift(monpos[monsterup][0], monpos[monsterup][1], temptarget);
				goto goback;
			}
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
	sound(10000);
	collide(q[lightthresh], 0);
	delay(delayspeed / 2);

	if ((fieldx + monx + deltax < 2) || (fieldy + mony + deltay < 2) ||
	    (fieldx + monx + deltax > 87) || (fieldy + mony + deltay > 87)) {
		monster[monsterup].movement = monster[monsterup].pad4_a = 0;
		lightthresh--;
		monster[monsterup].pad2b[1] = 101;
	}

	if ((monpos[monsterup][0] < 1) || (monpos[monsterup][0] > 8) ||
	    (monpos[monsterup][1] < 1) || (monpos[monsterup][1] > 8)) {
		centerfield(monpos[monsterup][0], monpos[monsterup][1]);
	}
	return TRUE;
}
