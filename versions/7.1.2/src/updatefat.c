/* Realmz 3.3 -- updatefat.c */

/****************************** updatefat (CODE 11 + 0x40F6, 414B) ***************************/
/* Updates and draws the party fatigue bar (grey -> yellow > 70 -> red > 105) */
void updatefat(show, num, erase)
char show, num, erase;
{
	if ((FrontWindow() == look) || (FrontWindow() == campwindow)) {
		SetPort(mainwin);
		/* Changed in 3.3: BackPixPat for grey/yellow/red fatigue bar */
		BackPixPat(greypat);
		if (erase) {
			buttonrect.top = 300;
			buttonrect.bottom = 321;
			buttonrect.left = 321;
			buttonrect.right = 640;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		if (incombat) return;
		if (num < 0) {
			buttonrect.top = 304;
			buttonrect.bottom = 318;
			buttonrect.left = 500;
			buttonrect.right = 501 + fat;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		fat += num;
		if (fat > 135) fat = 135;
		if (fat < 4) fat = 4;
		if (show) {
			buttonrect.top = 300;
			buttonrect.bottom = 321;
			buttonrect.left = 321;
			buttonrect.right = 640;
			pict(199, buttonrect);
		}
		buttonrect.top = 304;
		buttonrect.bottom = 317;
		buttonrect.left = 500;
		buttonrect.right = 500 + fat;
		RGBBackColor(&greycolor);
		if (fat > 70) BackPixPat(yellowpat);
		if (fat > 105) BackPixPat(redpat);
		EraseRect(&buttonrect);
		downbutton(1);
		BackPixPat(greypat);
		if (!num) xy(0);
	}
}
