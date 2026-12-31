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
			buttonrect.top = 300 + gVOffset;
			buttonrect.bottom = 321 + gVOffset;
			buttonrect.left = 321 + gHOffset;
			buttonrect.right = 640 + gHOffset;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		if (incombat) return;
		if (num < 0) {
			buttonrect.top = 304 + gVOffset;
			buttonrect.bottom = 318 + gVOffset;
			buttonrect.left = 500 + gHOffset;
			buttonrect.right = 501 + fat + gHOffset;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		fat += num;
		if (fat > 135) fat = 135;
		if (fat < 4) fat = 4;
		if (show) {
			buttonrect.top = 300 + gVOffset;
			buttonrect.bottom = 321 + gVOffset;
			buttonrect.left = 321 + gHOffset;
			buttonrect.right = 640 + gHOffset;
			pict(199, buttonrect);
		}
		buttonrect.top = 304 + gVOffset;
		buttonrect.bottom = 317 + gVOffset;
		buttonrect.left = 500 + gHOffset;
		buttonrect.right = 500 + fat + gHOffset;
		RGBBackColor(&greycolor);
		if (fat > 70) BackPixPat(yellowpat);
		if (fat > 105) BackPixPat(redpat);
		EraseRect(&buttonrect);
		downbutton(1);
		BackPixPat(greypat);
		if (!num) xy(0);
	}
}
