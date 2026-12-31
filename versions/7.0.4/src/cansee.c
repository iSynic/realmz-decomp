/* Realmz 5.1.5 -- cansee.c */

/**************************** cansee (CODE 15 + 0x213A, 602B) ****************************/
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
		/* Updated in 7.0.4: handle tile IDs > 2000 and > 3000 before opaque lookup */
		if (newhit > 999) {
			short idx = newhit - 1000;
			if (idx > 999) idx = newhit - 2000;
			if (idx > 999) idx -= 1000;
			if (idx > 0 && tiledef_515[idx].opaque != 0)
				return 0;
		}

		party += stepy;
		partx += stepx;

		orig.top = party;
		orig.left = partx;
	}
	return 1;
}

/*************************** cansee2 (CODE 15 + 0x2394, 608B) ****************************/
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
				/* Updated in 6.1.2: bounds-check before reading field[][] */
				if ((partyx + curx >= 0) && (partyx + curx < 90) &&
					(partyy + cury >= 0) && (partyy + cury < 90)) {
					hit = field[partyx + curx][partyy + cury];
					if (hit > 999) {
						hit -= 1000;
						if (hit > 999) hit -= 1000;
						if (hit > 999) hit -= 1000;
					}
					if ((!partycondition[4]) && (tiledef_515[hit].opaque == 1) &&
						(hit > 0) && (cury != fromy)) {
						tt = 10;
					}
					site_buf[partyx + curx][partyy + cury] = 1;
				}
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
				/* Updated in 6.1.2: bounds-check before reading field[][] */
				if ((partyx + curx >= 0) && (partyx + curx < 90) &&
					(partyy + cury >= 0) && (partyy + cury < 90)) {
					hit = field[partyx + curx][partyy + cury];
					if (hit > 999) {
						hit -= 1000;
						if (hit > 999) hit -= 1000;
						if (hit > 999) hit -= 1000;
					}
					if ((!partycondition[4]) && (tiledef_515[hit].opaque == 1) &&
						(hit > 0) && (curx != fromx)) {
						tt = 10;
					}
					site_buf[partyx + curx][partyy + cury] = 1;
				}
				curx += dx;
				cury += dy;
			}
		}
	}
}
