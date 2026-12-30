/* Realmz 2.0.4 -- centerpict.c */

/**************************** animatespell (CODE 3 + 0x14E4, 2468B) ***************************/
/* Animates spell projectile travel across the combat field and resolves hits */
void animatespell(tnum, who)
char tnum;
unsigned char who;
{
	char newhit;
	short t, targetx, targety;
	short times = 128;
	Rect orig, dest, oldorig, store, test, copyrect;
	float deltx, delty, stepx, stepy, partx, party;
	Boolean first, bad;

	store.left = 576;
	store.top = 32;
	store.right = 608;
	store.bottom = 64;

	SetCCursor(sword);
	SetRect(&copyrect, 33, 33, 287, 287);
	blankround = 0;

	center_who(who);

	SetPort(mainwin);
	ForeColor(blackColor);

	if (spellinfo[27] != 9) ploticon3(11992 + spellinfo[19] * 8, spellrect);
	times = 128 + delayspeed;

	if ((showcast) && (spellinfo[23] != 6) && (spellinfo[27] != 9) && (tnum > 1))
		times = 30 + delayspeed;

	curControlValue = spellinfo[10] * powerlevel;
	if (spellinfo[23] == 9) curControlValue = 0;
	if (powerlevel < 1) powerlevel = 1;
	if (spellinfo[23] == 0) curControlValue /= powerlevel;

	for (loop_g = 0; loop_g < tnum; loop_g++) {
		first = bad = 0;
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);

recalc:
		if (who < 9) {
			orig.top = pos[charup][1] * 32;
			orig.left = pos[charup][0] * 32;
		} else {
			orig.top = monpos[monsterup][1] * 32;
			orig.left = monpos[monsterup][0] * 32;
			if ((monster[monsterup].size == 1) || (monster[monsterup].size == 3))
				orig.top -= 16;
			if (monster[monsterup].size > 1)
				orig.left -= 16;
		}
		orig.bottom = orig.top + 32;
		orig.right = orig.left + 32;

		if (first) {
			orig.top += stepy * t;
			orig.left += stepx * t;
			partx = orig.left;
			party = orig.top;
			orig.bottom = orig.top + 32;
			orig.right = orig.left + 32;
			goto returncalc;
		}

		if ((spellinfo[23] > 1) || ((spellinfo[24]) && (spellinfo[23] < 2))) {
			dest.top = target_g[loop_g][1] * 32 - 32 * fieldy;
			dest.left = target_g[loop_g][0] * 32 - 32 * fieldx;
			goto bypass;
		} else {
			if (target_g[loop_g][1] == 2) {
				temp = target_g[loop_g][0] - 10;
				dest.top = monpos[temp][1] * 32;
				dest.left = monpos[temp][0] * 32;
				temp = monster[temp].size;
				if ((temp == 1) || (temp == 3)) dest.top -= 16;
				if (temp > 1) dest.left -= 16;
			} else {
				dest.top = pos[target_g[loop_g][0]][1] * 32;
				dest.left = pos[target_g[loop_g][0]][0] * 32;
			}
		}

bypass:
		targetx = dest.left / 32;
		targety = dest.top / 32;

		dest.bottom = dest.top + 32;
		dest.right = dest.left + 32;

		sound(600 + spellinfo[21]);

		deltx = dest.left - orig.left;
		delty = dest.top - orig.top;

		stepx = deltx / times;
		stepy = delty / times;

		partx = orig.left;
		party = orig.top;

		if (SectRect(&orig, &copyrect, &test))
			CopyBits(&thePort->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);

		oldorig = orig;

		for (t = 0; t < times; t++) {
			newhit = abs(field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32]);

			if ((spellinfo[23] == 6) && (spellinfo[0] + spellinfo[1] > 0)) {
				if (check_43a(newhit, f70e_a, f70f_b)) {
					sound(-10082);
					if (target_g[loop_g][1] < 3) {
#ifdef REALMZ_UNIFIED_BUILD
						bodyground(target_g[loop_g][0], 0);
#else
						bodyground(target_g[loop_g][0]);
#endif
						drawbody(target_g[loop_g][0], 0, 0);
					}
					target_g[loop_g][0] = target_g[loop_g][1] = -1;
					t = 1000;
					bad = 1;
				}
			}

			if (spellinfo[23] == 6) {
				if ((newhit <= 60) && (newhit != q[lightthresh])) {
					if (!track[newhit]) {
						track[newhit] = 1;
						if (SectRect(&oldorig, &copyrect, &test))
							CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);
						resolvespell();
						if (SectRect(&orig, &copyrect, &test))
							CopyBits(&look->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);
						track[newhit] = -1;
					}
				}
			}

			party += stepy;
			partx += stepx;

			orig.top = party;
			orig.left = partx;
			orig.right = orig.left + 32;
			orig.bottom = orig.top + 32;

			if (SectRect(&oldorig, &copyrect, &test))
				CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);

			if (!SectRect(&orig, &copyrect, &test)) {
				if (!first) {
					centerfield(targetx, targety);
					SetPort(look);
					showtargets(0);
					first = 1;
					oldorig = orig;
					goto recalc;
				}
				goto pushon;
			}

returncalc:
			if (SectRect(&orig, &copyrect, &test)) {
				CopyBits(&look->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);
				fastplot(spellinfo[19], orig, 36, 0);
			}
pushon:
			oldorig = orig;
		}

		if (SectRect(&oldorig, &copyrect, &test))
			CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);

#ifdef REALMZ_UNIFIED_BUILD
		if ((spellinfo[23] != 6) && (!bad)) spelltargets(loop_g, -1, 0);
#else
		if ((spellinfo[23] != 6) && (!bad)) spelltargets(loop_g, -1);
#endif

		target_g[loop_g][0] = target_g[loop_g][1] = -1;
		for (t = 0; t < 60; t++) track[t] = 0;
	}
	SetPort(look);
}
