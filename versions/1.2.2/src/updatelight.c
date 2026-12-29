/* Realmz 1.2.2 -- updatelight.c */

/****************************** updatelight (CODE 11 + 0x1D62, 142B) *************************/
/* Draws combat turn indicator LED (yellow active, green ready, red acted) */
void updatelight(mon, mode)
char mon, mode;
{
	Rect r;

	SetPort(mainwin);
	r.top = mon * 50 + 9;
	r.left = 393;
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
