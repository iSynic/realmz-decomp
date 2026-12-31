/* Realmz 3.3 -- partyselect.c */

/****************************** iconselect (CODE 05 + 0x4D62, 1636B) *********/
/* Character combat icon picker dialog (DLOG 170, CIcon IDs 9000..9064). */
void iconselect(short mode)
{
	GrafPtr oldport;
	DialogPtr win;
	short curicon, oldicon;
	long grow;

	freemem = MaxMem(&grow);
	curicon = characterl.iconid;
	GetPort(&oldport);
	if (mode != 2) ParamText("\pSelect Character Combat Icon", "\p", "\p", "\p");
	win = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = win;
	SetPort(win);
	BackPixPat(greyPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = TRUE;
	MoveWindow(win, GlobalLeft + 15, GlobalTop, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);
	DrawDialog(win);

	for (t = 3; t < 68; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &buttonrect);
		iconhand = GetCIcon(t + 8997);
		if (iconhand) {
			if ((*iconhand)->iconBMap.bounds.bottom == 32)
				InsetRect(&buttonrect, 6, 6);
			PlotCIcon(&buttonrect, iconhand);
			if ((*iconhand)->iconBMap.bounds.bottom == 32)
				InsetRect(&buttonrect, -6, -6);
			DisposeCIcon(iconhand);
		}
		upbutton(FALSE);
		if (t + 8997 == characterl.iconid) {
			downbutton(FALSE);
			oldicon = t;
		}
	}

	gStop204 = FALSE;
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			GetDItem(win, t + 87, &itemType, &itemHandle, &itemRect);
			plotportrait(c[t].portrait, itemRect, c[t].caste);
			GetDItem(win, t + 81, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
			if (charselectnew == t) {
				GetDItem(win, t + 69, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
			}
			CtoPstr(c[t].name);
			ForeColor(yellowColor);
			DialogStr(t + 100, (unsigned char *)c[t].name);
			PtoCstr((unsigned char *)c[t].name);
			GetDItem(win, t + 93, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
		}
	} else if (mode != 2) {
		GetDItem(win, 69, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(win, 81, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.iconid, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		ForeColor(yellowColor);
		DialogStr(100, (unsigned char *)characterl.name);
		PtoCstr((unsigned char *)characterl.name);
		GetDItem(win, 93, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	} else {
		GetDItem(win, 87, &itemType, &itemHandle, &itemRect);
		ploticon3(partyicon + 9000, itemRect);
	}

	BeginUpdate(win);
	EndUpdate(win);

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit < 3) {
			GetDItem(win, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			gStop204 = TRUE;
		}

		if (itemHit > 2 && itemHit < 68) {
			if (mode == 2) {
				GetDItem(win, partyicon + 3, &itemType, &itemHandle, &buttonrect);
				upbutton(FALSE);
				GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
				sound(130);
				partyicon = itemHit - 3;
				GetDItem(win, 87, &itemType, &itemHandle, &itemRect);
				EraseRect(&itemRect);
				ploticon3(partyicon + 9000, itemRect);
			} else {
				GetDItem(win, characterl.iconid - 8997, &itemType, &itemHandle, &buttonrect);
				upbutton(FALSE);
				GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
				sound(130);
				characterl.iconid = itemHit + 8997;
				GetDItem(win, charselectnew + 69, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(win, charselectnew + 81, &itemType, &itemHandle, &itemRect);
				plotportrait(characterl.iconid, itemRect, characterl.caste);
			}
			oldicon = itemHit;
		}

		if (itemHit > 68 && itemHit < 75 && !mode) {
			sound(141);
			GetDItem(win, oldicon, &itemType, &itemHandle, &buttonrect);
			upbutton(FALSE);
			GetDItem(win, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			GetDItem(win, itemHit, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			c[charselectnew] = characterl;
			charselectnew = itemHit - 69;
			characterl = c[charselectnew];
			GetDItem(win, characterl.iconid - 8997, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
			oldicon = characterl.iconid - 8997;
		}
	}

	sound(141);
	if (mode != 2) c[charselectnew] = characterl;
	DisposDialog(win);
	SetPort(oldport);
}
