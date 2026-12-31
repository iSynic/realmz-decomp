/* Realmz 3.3 -- cansee.c */

/**************************** cansee (CODE 15 + 0x2160, 614B) ****************************/
short cansee(short fromx, short fromy, short tox, short toy)
{
	register short t;
	short newhit;
	Rect orig, dest;
	float deltx, delty, stepx, stepy, partx, party, steps;

	orig.top = fromy * 32;
	orig.left = fromx * 32;

	dest.top = toy * 32;
	dest.left = tox * 32;

	deltx = dest.left - orig.left;
	delty = dest.top - orig.top;

	steps = delayspeed + 128;
	stepx = deltx / steps;
	stepy = delty / steps;

	partx = orig.left;
	party = orig.top;

	for (t = 0; t < 128; t++) {
		newhit = field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32];
		if (twixt(newhit - 1000, mapstats2[12][0], mapstats2[12][1]))
			return 0;

		party += stepy;
		partx += stepx;

		orig.top = party;
		orig.left = partx;
	}
	return 1;
}

/*************************** cansee2 (CODE 15 + 0x23C6, 592B) ****************************/
void cansee2(long fromx, long fromy)
{
	short t, tt, curx, cury, dx, dy, hit;

	for (dy = -1; dy < 2; dy += 2) {
		for (t = 0; t < 10; t++) {
			cury = fromy;
			curx = fromx;
			if (t < 5) dx = -1;
			else if (t < 6) dx = 0;
			else dx = 1;

			for (tt = 0; tt < 6; tt++) {
				if (curx == t) dx = 0;
				hit = field[partyx + curx][partyy + cury];
				if (hit > 999) {
					hit -= 1000;
					if (hit > 999) hit -= 1000;
					if (hit > 999) hit -= 1000;
				}
				if (!partycondition[4]) {
					if ((hit <= (short)mapstats2[6][1]) ||
						(twixt(hit, mapstats2[2][0], mapstats2[2][1]))) {
						if ((tt != 0) && (hit > -1)) tt = 10;
					}
				}
				site_buf[partyx + curx][partyy + cury] = 1;
				curx += dx;
				cury += dy;
			}
		}
	}

	for (dx = -1; dx < 2; dx += 2) {
		for (t = 0; t < 10; t++) {
			cury = fromy;
			curx = fromx;
			if (t < 5) dy = -1;
			else if (t < 6) dy = 0;
			else dy = 1;

			for (tt = 0; tt < 6; tt++) {
				if (cury == t) dy = 0;
				hit = field[partyx + curx][partyy + cury];
				if (hit > 999) {
					hit -= 1000;
					if (hit > 999) hit -= 1000;
					if (hit > 999) hit -= 1000;
				}
				if (!partycondition[4]) {
					if ((hit <= (short)mapstats2[6][1]) ||
						(twixt(hit, mapstats2[2][0], mapstats2[2][1]))) {
						if ((tt != 0) && (hit > -1)) tt = 10;
					}
				}
				site_buf[partyx + curx][partyy + cury] = 1;
				curx += dx;
				cury += dy;
			}
		}
	}
}
