/* Realmz 2.0.4 -- cansee.c */

/***************************** cansee (CODE 2 + 0x674A, 630B) *******************************/
/* Raycasts between two combat grid tiles to test line-of-sight */
short cansee(fromx, fromy, tox, toy)
char fromx, fromy, tox, toy;
{
	register short t;
	register char newhit;
	Rect orig, dest, pad;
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

	for (t = 0; t < delayspeed + 128; t++) {
		newhit = field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32];
		if (check_43a(newhit, f70e_a, f70f_b))
			return 0;

		party += stepy;
		partx += stepx;

		orig.top = party;
		orig.left = partx;
	}
	return 1;
}
