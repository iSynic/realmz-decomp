/* Realmz 3.3 -- getscroll.c */

/************************ getscroll (CODE 05 + 0x19E2, 2198B) ****************/
/* Scroll-case dialog (DLOG 154) allowing a character to cast from a scroll. */
short getscroll(void)
{
	GrafPtr oldport;
	short loc_hit;
	short loc_t;
	long grow;
	Boolean first;

	first = TRUE;
	GetPort(&oldport);

	for (loc_t = 0; loc_t <= numchannel; loc_t++) quiet(loc_t);
	freemem = MaxMem(&grow);

	if (!reducesound) sound(647);
	inscroll = TRUE;
	if (!initems) in_func();

	scroll = GetNewDialog(154, 0L, (WindowPtr)-1L);
	SetPort(scroll);
	BackPixPat(greyPat);
	gStop204 = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	MoveWindow(scroll, GlobalLeft + 358, GlobalTop + 9, FALSE);
	ShowWindow(scroll);
	EraseRect(&thePort->portRect);

	if (incombat204) charselectnew = charup;
	if (!checkfortype(charselectnew, 13, FALSE)) goto more;
	first = FALSE;

over:
	SetPort(scroll);
	RGBBackColor(&greycolor);
	gStop204 = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	EraseRect(&thePort->portRect);
	DrawDialog(scroll);
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(19, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	DialogStr(13, "\p");
	pict(0, itemRect);
	DialogStr(16, "\p");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
	cleartarget();

	iconhand = 0L;
	for (loc_t = 0; loc_t < 5; loc_t++) {
		GetDItem(scroll, loc_t + 2, &itemType, &itemHandle, &itemRect);
		if (c[charselectnew].scrollcase[loc_t].powerlevel)
			iconhand = GetCIcon(167 + c[charselectnew].scrollcase[loc_t].powerlevel);
		else
			iconhand = GetCIcon(176);

		if (iconhand) {
			PlotCIcon(&itemRect, iconhand);
			DisposeCIcon(iconhand);
		}

		if (c[charselectnew].scrollcase[loc_t].powerlevel) {
			GetIndString(tempstr,
			             1000 * c[charselectnew].scrollcase[loc_t].castcaste +
			             c[charselectnew].scrollcase[loc_t].castlevel,
			             c[charselectnew].scrollcase[loc_t].castnum);
			DialogStr(loc_t + 20, tempstr);
		} else {
			DialogStr(loc_t + 20, "\p");
		}
	}

backup:
	SetPort(scroll);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &loc_hit);
		GetDItem(scroll, loc_hit, &itemType, &itemHandle, &buttonrect);

		if (loc_hit == 13) {
			ploticon3(129, buttonrect);
			sound(141);
#ifdef REALMZ_UNIFIED_BUILD
			viewcharacter(charselectnew, 0);
#else
			viewcharacter(charselectnew);
#endif
			updatemain(FALSE, 0);
			if (incombat204) {
				centerstage(0);
				combatupdate2(charup);
				updatecontrols();
			}
			needupdate = TRUE;
			SelectWindow(scroll);
			goto over;
		}

		if (loc_hit == 12 || loc_hit == 1) {
			ploticon3(129, buttonrect);
			sound(141);
			inspell204 = 0;
			goto out;
		}

		if (loc_hit == 14 || loc_hit == 15) {
			ploticon3(135, buttonrect);
			sound(141);
		more:
			charselectnew++;
			if (loc_hit == 14) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (!checkfortype(charselectnew, 13, FALSE)) goto more;
			if (!first) {
				ploticon3(136, buttonrect);
				first = FALSE;
			}
			goto over;
		}

		if (c[charselectnew].stamina < 1) {
			if (!initems) SetPort(look);
			else SetPort(itemswindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			warn(27);
			goto over;
		}

		if (c[charselectnew].condition[25]) {
			if (!initems) SetPort(look);
			else SetPort(itemswindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			warn(25);
			goto over;
		}

		if (c[charselectnew].scrollcase[loc_hit - 7].powerlevel) {
			if (incombat204 && charselectnew != charup) {
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(10);
				goto over;
			}

			castnum = c[charselectnew].scrollcase[loc_hit - 7].castnum - 1;
			powerlevel = c[charselectnew].scrollcase[loc_hit - 7].powerlevel;
			castcaste = c[charselectnew].scrollcase[loc_hit - 7].castcaste - 1;
			castlevel = c[charselectnew].scrollcase[loc_hit - 7].castlevel;
			loadspell(castcaste, castlevel, castnum);
			usescroll = TRUE;

			if (!incombat204 && !spellinfo[29] && !encountflag) {
				if (question(-5)) c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
				goto over;
			}
			if (incombat204 && !spellinfo[28]) {
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(23);
				goto over;
			}

			c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
			if (!powerlevel) goto backup;
			inspell204 = TRUE;
			goto out;
		}
	}

out:
	if (inspell204) {
		switch (c[charselectnew].caste) {
		case 5:
			if (Rand(100) > c[charselectnew].spec[12]) {
				inspell204 = FALSE;
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(73);
				goto over;
			}
			break;
		case 3:
			if (c[charselectnew].level < 7) {
				inspell204 = FALSE;
				c[charselectnew].scrollcase[loc_hit - 7].powerlevel = powerlevel;
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(74);
				goto over;
			}
			break;
		}
	}

	DisposDialog(scroll);
	if (!initems) updatemain(TRUE, -1);
	SetPort(oldport);
	inscroll = FALSE;
	scroll = 0L;
	if (incombat204) charselectnew = charup;
	return (inspell204);
}
