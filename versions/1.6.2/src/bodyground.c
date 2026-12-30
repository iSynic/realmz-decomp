/* Realmz 2.0.4 -- bodyground.c */

/******************************** bodyground (CODE 2 + 0x31BE, 344B) ******************/
/* Redraws underlying ground tile(s) beneath a character or monster */
void bodyground(body, where)
char body;
char where;
{
	char x, y;
	short t, tt;
	Rect groundrect;

	if (!incombat) return;
	SetPort(look);

	if (body > 9) {
		body -= 10;
		x = monpos[body][0] - 1;
		y = monpos[body][1] - 1;
		for (t = 0; t < 2; t++) {
			for (tt = 0; tt < 2; tt++) {
				if (MON2[body].underneath[t][tt]) {
					groundrect.top = 32 * (y + tt);
					groundrect.left = 32 * (x + t);
					groundrect.right = groundrect.left + 32;
					groundrect.bottom = groundrect.top + 32;
					fastplot(MON2[body].underneath[t][tt], groundrect, 0, where);
				}
			}
		}
	} else {
		groundrect.top = 32 * pos[body][1];
		groundrect.left = 32 * pos[body][0];
		groundrect.right = groundrect.left + 32;
		groundrect.bottom = groundrect.top + 32;
		fastplot((unsigned char)c[body].pad2_10, groundrect, 0, where);
	}
}
