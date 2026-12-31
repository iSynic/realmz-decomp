/* Realmz 3.3 -- showtargets.c */

/****************************** showtargets (CODE 9 + 0x3608, 590B) **************************/
/* Draws red (hostile) / cyan (friendly) targeting lines from active combatant until keypress */
#ifdef REALMZ_UNIFIED_BUILD
void showrange(void)
#else
void showtargets(void)
#endif
{
	short sx, sy, mx, my;
	char sz, tr;

	for (t = 0; t < nummon; t++) {
		if (monster204[t].stamina > 0) drawbody(t + 10, 1, 0);
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) drawbody(t, 1, 0);
	}
	sx = pos[charup][0] * 32 + 16;
	sy = pos[charup][1] * 32 + 16;
	SetPort(look);
	PenMode(0);
	for (t = 0; t < nummon; t++) {
		if (monster204[t].stamina > 0) {
			sz = monster204[t].size;
			tr = monster204[t].traiter;
			mx = monpos[t][0] * 32;
			my = monpos[t][1] * 32;
			if (sz < 2) mx += 16;
			if (sz == 2 || sz == 0) my += 16;
			ForeColor(redColor);
			if (!tr) RGBForeColor(&cyancolor);
			MoveTo(sx, sy);
			LineTo(mx, my);
		}
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) {
			RGBForeColor(&cyancolor);
			if (c[t].traiter) ForeColor(redColor);
			MoveTo(sx, sy);
			LineTo(pos[t][0] * 32 + 16, pos[t][1] * 32 + 16);
		}
	}
	ForeColor(blackColor);
	PenMode(2);
	sound(137);
	FlushEvents(everyEvent, 0);
	do {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
	} while (gTheEvent.what == updateEvt || gTheEvent.what == nullEvent);
}
