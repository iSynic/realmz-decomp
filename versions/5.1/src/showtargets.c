/* Realmz 5.1.5 -- showtargets.c */

/****************************** showtargets (CODE 10 + 0x72FA, 602B) **************************/
/* Draws red (hostile) / cyan (friendly) targeting lines from active combatant until keypress */
/* Changed in 5.1.5: skip targeting lines/wait when inspell != 0; wait for mouseDown/keyDown. */
#ifdef REALMZ_UNIFIED_BUILD
void showrange(void)
#else
void showtargets(void)
#endif
{
	short sx, sy, mx, my;
	char sz;

	for (t = 0; t < nummon; t++) {
		if (monster204[t].stamina > 0) drawbody(t + 10, 1, 0);
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) drawbody(t, 1, 0);
	}
	if (!inspell) {
		sx = pos[charup][0] * 32 + 16;
		sy = pos[charup][1] * 32 + 16;
		SetPort(look);
		PenMode(0);
		for (t = 0; t < nummon; t++) {
			if (monster204[t].stamina > 0) {
				sz = monster204[t].size;
				mx = monpos[t][0] * 32;
				my = monpos[t][1] * 32;
				if (sz < 2) mx += 16;
				if (sz == 2 || sz == 0) my += 16;
				ForeColor(redColor);
				if (!monster204[t].traiter) RGBForeColor(&cyancolor);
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
			if (gTheEvent.what == mouseDown) return;
		} while (gTheEvent.what != keyDown);
	}
}
