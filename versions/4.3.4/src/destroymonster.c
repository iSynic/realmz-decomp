/* Realmz 4.3.4 -- destroymonster.c */
/*********************** destroymonster (CODE 15 + 0x3A76, 372B) *************************/
void destroymonster(short tt)
{
	short ttt, sz;
	Rect r;

	monster33[tt].stamina = 1;
	center_who(tt + 10);
	monster33[tt].stamina = 0;
	sz = monster33[tt].size;
	r.top = monpos[tt][1] * 32;
	r.left = monpos[tt][0] * 32;
	/* Changed in 4.3.4: only count enemy monsters (traiter != 0) toward killmon */
	if (monster33[tt].traiter) killmon++;
	monster33[tt].traiter = 0;
	monster33[tt].movement = 0;
	for (ttt = 0; ttt < 40; ttt++) monster33[tt].condition[ttt] = 0;

	r.bottom = r.top + 32;
	r.right = r.left + 32;

	if ((sz == 1) || (sz == 3)) r.top -= 32;
	if (sz > 1) r.left -= 32;

	SetPort(look);
	iconhand = 0L;
	iconhand = GetCIcon(2015 + sz);
	if (iconhand) {
		PlotCIcon(&r, iconhand);
		DisposCIcon(iconhand);
	}

	for (ttt = 1; ttt < 110; ttt++) {
		if (q[ttt] == (tt + 10)) q[ttt] = -1;
	}

	showresults(tt + 10, -14, tt + 10);
	bodyground(tt + 10, 0);
	bodyfield(tt + 10);

	for (ttt = 0; ttt < nummon33; ttt++) {
		if (monster33[ttt].target == tt) monster33[ttt].target = -1;
	}
}
