/* Realmz 6.1.2 -- showrange.c */

/****************************** showrange (0xA007521C, 794B) ***************************/
/* Draws line-of-sight range lines from active character to all combatants in look/gedge. */
void showrange(short edgemode)
{
	short x, y, x1, y1, msize;

	GetGWorld(&savedPort33, &savedDevice33);

	if (!edgemode) {
		for (t = 0; t < nummon; t++)
			if (monster[t].stamina > 0) drawbody(t + 10, 1, 0);
		for (t = 0; t <= charnum; t++)
			if (c[t].inbattle) drawbody(t, 1, 0);
	}

	if (inspell) return;

	x = 32 * pos[charup][0] + 16;
	y = 32 * pos[charup][1] + 16;

	if (!edgemode) SetPort(look);
	else SetGWorld((CGrafPtr)gedge, 0L);

	PenMode(0);
	for (t = 0; t < nummon; t++) {
		if (monster[t].stamina > 0) {
			msize = monster[t].size;
			x1 = 32 * monpos[t][0];
			y1 = 32 * monpos[t][1];
			if (msize < 2) x1 += 16;
			if ((msize == 2) || (msize == 0)) y1 += 16;
			ForeColor(redColor);
			if (!monster[t].traiter) RGBForeColor(&greencolor);
			if (monster[t].condition[1]) ForeColor(blueColor);
			MoveTo(x, y);
			LineTo(x1, y1);
		}
	}

	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) {
			RGBForeColor(&greencolor);
			if (c[t].traiter) ForeColor(redColor);
			if (c[t].condition[1]) ForeColor(blueColor);
			MoveTo(x, y);
			LineTo(32 * pos[t][0] + 16, 32 * pos[t][1] + 16);
		}
	}

	ForeColor(blackColor);
	PenMode(2);
	if (!edgemode) {
		sound(137);
	} else {
		SetGWorld(savedPort33, savedDevice33);
		return;
	}

	FlushEvents(everyEvent, 0);
	do {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
	} while ((gTheEvent.what != mouseDown) && (gTheEvent.what != keyDown));
}
