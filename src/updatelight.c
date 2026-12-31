/* Realmz 3.3 -- updatelight.c */

/****************************** updatelight (CODE 11 + 0x4440, 142B) *************************/
/* Draws combat turn indicator LED (yellow active, green ready, red acted) */
void updatelight(mon, mode)
char mon, mode;
{
	Rect r;

	/* Added in 6.1.2: bounds check party index */
	if (mon < 0 || mon > charnum) return;

	SetPort(mainwin);
	r.top = mon * 50 + 9;
	/* Changed in 3.3: r.left = 387 (was 393) */
	r.left = 387 + gHOffset;
	r.right = r.left + 9;
	r.bottom = r.top + 9;
	if (mode) {
		DrawPicture(picLightYellow, &r);
	} else if (c[mon].position >= lightthresh && c[mon].position != -1) {
		DrawPicture(picLightGreen, &r);
	} else {
		DrawPicture(picLightRed, &r);
	}
}
