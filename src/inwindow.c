/* Realmz 3.3 -- inwindow.c */

/************************* inwindow (CODE 05 + 0x53C6, 130B) *****************/
/* Return 1 if combatant (party 0..8 or monster 10+) is inside the 1..8 viewport. */
short inwindow(who)
char who;
{
	Rect window;
	Point where;

	window.top = window.left = 1;
	window.bottom = screensize ? 11 : 8;
	window.right = screensize ? 13 : 8;

	if (who < 9) {
		where.h = pos[who][0];
		where.v = pos[who][1];
	} else {
		where.h = monpos[who - 10][0];
		where.v = monpos[who - 10][1];
	}

	if (PtInRect(where, &window)) return (1);
	else return (0);
}
