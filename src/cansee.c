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
		/* Updated in 7.1.2: clear fog/secret bits 1 & 2 and multi-thousand offset */
		BitClr(&newhit, 1);
		BitClr(&newhit, 2);
		if (newhit > 999) {
			newhit -= 1000;
			if (newhit > 999) newhit -= 1000;
			if (newhit > 999) newhit -= 1000;
			/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
			 * Guard tiledef_515[] index upper bound (0..200) against CIcon IDs (>200).
			 */
			if ((newhit > 0) && (newhit <= 200) && (tiledef_515[newhit].opaque != 0))
				return 0;
			/* *** END CHANGES *** */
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
					/* Updated in 7.1.2: clear bits 1 & 2 before decoding tile ID */
					BitClr(&hit, 1);
					BitClr(&hit, 2);
					if (hit > 999) {
						hit -= 1000;
						if (hit > 999) hit -= 1000;
						if (hit > 999) hit -= 1000;
					}
					if (hit > 399) hit = tile_base_515[land_type_515];
					/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
					 * Check (hit > 0 && hit <= 200) BEFORE indexing tiledef_515[hit] so
					 * negative CIcon IDs never read out of bounds before the heap buffer.
					 */
					if ((!partycondition[4]) && (hit > 0) && (hit <= 200) &&
						(tiledef_515[hit].opaque == 1) && (cury != fromy)) {
						tt = 10;
					}
					/* *** END CHANGES *** */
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
					/* Updated in 7.1.2: clear bits 1 & 2 before decoding tile ID */
					BitClr(&hit, 1);
					BitClr(&hit, 2);
					if (hit > 999) {
						hit -= 1000;
						if (hit > 999) hit -= 1000;
						if (hit > 999) hit -= 1000;
					}
					if (hit > 399) hit = tile_base_515[land_type_515];
					/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
					 * Check (hit > 0 && hit <= 200) BEFORE indexing tiledef_515[hit].
					 */
					if ((!partycondition[4]) && (hit > 0) && (hit <= 200) &&
						(tiledef_515[hit].opaque == 1) && (curx != fromx)) {
						tt = 10;
					}
					/* *** END CHANGES *** */
					site_buf[partyx + curx][partyy + cury] = 1;
				}
				curx += dx;
				cury += dy;
			}
		}
	}
}
