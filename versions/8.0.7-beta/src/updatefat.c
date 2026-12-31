/* Realmz 8.0.7 Beta -- updatefat.c */

/****************************** updatefat (0xA00755B8, 542B) *******************************/
/* Updated in 8.0.7 Beta: 800x600 extrax/extray HUD offsets */
void updatefat(show, num, erase)
char show, num, erase;
{
	if ((FrontWindow() == look) || (FrontWindow() == campwindow)) {
		SetPort(mainwin);
		BackPixPat(greypat);
		if (erase) {
			buttonrect.top = 300 + extray;
			buttonrect.bottom = 321 + extray;
			buttonrect.left = 321 + extrax;
			buttonrect.right = 640 + extrax;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		if (incombat) return;
		if (num < 0) {
			buttonrect.top = 304 + extray;
			buttonrect.bottom = 318 + extray;
			buttonrect.left = 500 + extrax;
			buttonrect.right = 501 + extrax + fat;
			RGBBackColor(&greycolor);
			EraseRect(&buttonrect);
		}
		fat += num;
		if (fat > 135) fat = 135;
		if (fat < 4) fat = 4;
		if (show) {
			buttonrect.top = 300 + extray;
			buttonrect.bottom = 321 + extray;
			buttonrect.left = 321 + extrax;
			buttonrect.right = 640 + extrax;
			pict(199, buttonrect);
		}
		buttonrect.top = 304 + extray;
		buttonrect.bottom = 317 + extray;
		buttonrect.left = 500 + extrax;
		buttonrect.right = 500 + extrax + fat;
		RGBBackColor(&greycolor);
		if (fat > 70) BackPixPat(yellowpat);
		if (fat > 105) BackPixPat(redpat);
		EraseRect(&buttonrect);
		downbutton(1);
		BackPixPat(greypat);
		if (!num) xy(0);
	}
}
