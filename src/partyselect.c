/* Realmz 5.1.5 -- partyselect.c */

/****************************** iconselect (CODE 05 + 0x6548, 2522B) *********/
/* Character combat icon picker dialog (DLOG 170, paged 24-icon gallery + 6 race icons). */
void iconselect(short mode)
{
	GrafPtr oldport;
	DialogPtr win;
	short page = 0, racebase = 0, oldicon = 0;
	Boolean endpage = FALSE;
	rmz_s32 grow;

	freemem = MaxMem(&grow);
	GetPort(&oldport);
	if (mode != 2) ParamText("\pSelect Character Combat Icon", "\p", "\p", "\p");
	win = GetNewDialog(170, 0L, (WindowPtr)-1L);
	SetPort(win);
	BackPixPat(greyPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = TRUE;
	MoveWindow(win, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);
	gCurrent = win;
	if (mode == 2) DialogStr(70, "\p");
	DrawDialog(win);

	if (mode != 2) {
		GetDItem(win, 70, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
		GetDItem(win, 72, &itemType, &itemHandle, &itemRect);
		pict(213, itemRect);
	}

	for (;;) {
		GetDItem(win, 69, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);

		if (mode != 2) {
			racebase = characterl.race * 6 - 6;
			if (characterl.gender == 1) DialogStr(73, "\pMale");
			else DialogStr(73, "\pFemale");
			GetIndString(tempstr, 129, characterl.race);
			DialogStr(74, tempstr);
			GetIndString(tempstr, 131, characterl.caste);
			DialogStr(75, tempstr);

			for (t = 3; t < 9; t++) {
				GetDItem(win, t, &itemType, &itemHandle, &buttonrect);
				iconhand = GetCIcon(racebase + t + 8997);
				EraseRect(&buttonrect);
				upbutton(FALSE);
				if (iconhand) {
					if ((*iconhand)->iconBMap.bounds.bottom == 32)
						InsetRect(&buttonrect, 6, 6);
					PlotCIcon(&buttonrect, iconhand);
					if ((*iconhand)->iconBMap.bounds.bottom == 32)
						InsetRect(&buttonrect, -6, -6);
					DisposeCIcon(iconhand);
				}
			}
		}

		gStop204 = FALSE;
		if (!mode) {
			for (t = 0; t <= charnum; t++) {
				GetDItem(win, t + 51, &itemType, &itemHandle, &itemRect);
				plotportrait(c[t].portrait, itemRect, c[t].caste, -1);
				GetDItem(win, t + 45, &itemType, &itemHandle, &itemRect);
				ploticon3(c[t].iconid, itemRect);
				if (charselectnew == t) {
					GetDItem(win, t + 33, &itemType, &itemHandle, &itemRect);
					ploticon3(129, itemRect);
				}
				CtoPstr(c[t].name);
				ForeColor(yellowColor);
				DialogStr(t + 63, (unsigned char *)c[t].name);
				PtoCstr((unsigned char *)c[t].name);
				GetDItem(win, t + 57, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
			}
		} else if (mode == 2) {
			GetDItem(win, 45, &itemType, &itemHandle, &itemRect);
			ploticon3(horseicon + 9000, itemRect);
		} else {
			GetDItem(win, 33, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(win, 51, &itemType, &itemHandle, &itemRect);
			plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
			GetDItem(win, 45, &itemType, &itemHandle, &itemRect);
			ploticon3(characterl.iconid, itemRect);
			CtoPstr(characterl.name);
			ForeColor(yellowColor);
			DialogStr(63, (unsigned char *)characterl.name);
			PtoCstr((unsigned char *)characterl.name);
			GetDItem(win, 57, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
		}

draw_page:
		for (tt = 76; tt < 80; tt++) {
			GetIndString(tempstr, 129, tt + (page / 24) * 4 - 75);
			DialogStr(tt, tempstr);
		}
		if (page == 96) DialogStr(79, "\pMisc. Humanoid");

		for (t = 9; t < 33; t++) {
			GetDItem(win, t, &itemType, &itemHandle, &buttonrect);
			iconhand = GetCIcon(page + t + 8991);
			EraseRect(&buttonrect);
			upbutton(FALSE);
			if (!iconhand) {
				endpage = TRUE;
			} else {
				if ((*iconhand)->iconBMap.bounds.bottom == 32)
					InsetRect(&buttonrect, 6, 6);
				PlotCIcon(&buttonrect, iconhand);
				if ((*iconhand)->iconBMap.bounds.bottom == 32)
					InsetRect(&buttonrect, -6, -6);
				DisposeCIcon(iconhand);
			}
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

			if (itemHit > 2 && itemHit < 33) {
				if (mode == 2 && itemHit > 8) {
					sound(130);
					horseicon = page + itemHit - 9;
					GetDItem(win, 45, &itemType, &itemHandle, &itemRect);
					EraseRect(&itemRect);
					ploticon3(horseicon + 9000, itemRect);
				} else if (mode != 2) {
					sound(130);
					if (itemHit < 9) characterl.iconid = racebase + itemHit + 8997;
					else characterl.iconid = page + itemHit + 8991;
					GetDItem(win, charselectnew + 33, &itemType, &itemHandle, &itemRect);
					pict(154, itemRect);
					GetDItem(win, charselectnew + 45, &itemType, &itemHandle, &itemRect);
					EraseRect(&itemRect);
					ploticon3(characterl.iconid, itemRect);
					oldicon = itemHit;
				}
			}

			if (itemHit == 71) {
				sound(130);
				if (endpage || page > 95) page = 0;
				else page += 24;
				endpage = FALSE;
				goto draw_page;
			}

			if (itemHit > 32 && itemHit < 39 && !mode) {
				sound(141);
				GetDItem(win, oldicon, &itemType, &itemHandle, &buttonrect);
				GetDItem(win, charselectnew + 33, &itemType, &itemHandle, &itemRect);
				ploticon3(130, itemRect);
				GetDItem(win, itemHit, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
				c[charselectnew] = characterl;
				charselectnew = itemHit - 33;
				characterl = c[charselectnew];
				break;
			}
		}

		if (gStop204) break;
	}

	sound(141);
	if (mode != 2) c[charselectnew] = characterl;
	DisposDialog(win);
	SetPort(oldport);
}

/****************************** viewrestrictions (0xA006818E, 394B) **********/
/* Displays scenario race/caste/party-size/level restrictions (DLOG -7931). */
void viewrestrictions(void)
{
	DialogPtr restrict_dlg;

	restrict_dlg = GetNewDialog(-7931, 0L, (WindowPtr)-1L);
	SetPort(restrict_dlg);
	gCurrent = restrict_dlg;
	DrawDialog(restrict_dlg);
	DrawControls(restrict_dlg);

	DialogStr(4, (StringPtr)scen_ri_desc_515);
	if (scen_maxchar_515) DialogNum(65, scen_maxchar_515);
	else DialogStr(65, "\p");
	if (scen_maxlvl_515) DialogNum(66, scen_maxlvl_515);
	else DialogStr(66, "\p");

	for (t = 0; t < 30; t++) {
		GetDItem(gCurrent, t + 5, &itemType, &itemHandle, &itemRect);
		SetCtlValue((ControlHandle)itemHandle, (short)scen_banrace_515[t]);

		GetDItem(gCurrent, t + 35, &itemType, &itemHandle, &itemRect);
		SetCtlValue((ControlHandle)itemHandle, (short)scen_bancaste_515[t]);

		GetIndString(tempstr, 129, t + 1);
		DialogStr(t + 67, tempstr);

		GetIndString(tempstr, 131, t + 1);
		DialogStr(t + 97, tempstr);
	}

	BeginUpdate(restrict_dlg);
	EndUpdate(restrict_dlg);

	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	DisposDialog(restrict_dlg);
}
