/* Realmz 1.2.2 -- partyselect.c */

/****************************** iconselect (CODE 05 + 0x3FC2, 528B) **********/
/* Character icon browser dialog (DLOG 146, CIcon IDs 9000..9070). */
void iconselect(void)
{
	GrafPtr oldport;
	DialogPtr win;
	short curicon;

	GetPort(&oldport);
	ParamText("\pSelect a character icon.", "\p", "\p", "\p");
	win = GetNewDialog(146, 0L, (WindowPtr)-1L);
	SetPort(win);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(win);
#endif
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);

	GetDItem(win, 8, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	curicon = characterl.iconid;
	ploticon3(curicon, itemRect);

	gStop = FALSE;
	while (gStop == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit < 3) {
			gStop = TRUE;
			GetDItem(win, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
		}
		if (itemHit > 3) {
			ploticon3(135, buttonrect);
			sound(130);
			iconhand = 0L;
			while (iconhand == 0L) {
				if (itemHit == 4) curicon--;
				if (itemHit == 5) curicon++;
				if (curicon > 9070) curicon = 9000;
				if (curicon < 9000) curicon = 9070;
				iconhand = GetCIcon(curicon);
			}
			characterl.iconid = curicon;
			GetDItem(win, 8, &itemType, &itemHandle, &itemRect);
			EraseRect(&itemRect);
#ifdef REALMZ_UNIFIED_BUILD
			DrawDialog(win);
#endif
			if (iconhand) {
				PlotCIcon(&itemRect, iconhand);
				DisposeCIcon(iconhand);
			}
			ploticon3(136, buttonrect);
		}
	}

	sound(6001);
	DisposDialog(win);
	SetPort(oldport);
}
