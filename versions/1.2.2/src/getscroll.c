/* Realmz 1.2.2 -- getscroll.c */

/************************ getscroll (CODE 05 + 0x268A, 2060B) ****************/
/* Scroll-case dialog (DLOG 154) allowing a character to cast from a scroll. */
short getscroll(void)
{
	GrafPtr oldport;
	short loc_hit;
	short loc_t;
	Boolean first;

	first = TRUE;
	GetPort(&oldport);
	sound(647);
	inscroll = TRUE;
	if (!initems) in_func();

	scroll = GetNewDialog(154, 0L, (WindowPtr)-1L);
	SetPort(scroll);
	gStop = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);

	if (incombat) charselectnew = charup;
	if (!checkfortype(charselectnew, 13, FALSE)) goto more;
	first = FALSE;

over:
	SetPort(scroll);
	RGBBackColor(&greycolor);
	gStop = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	EraseRect(&scroll->portRect);
	DrawDialog(scroll);

over2:
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(19, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	DialogStr(13, "\p");
	pict(0, itemRect);
	DialogStr(16, "\p");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
	ForeColor(yellowColor);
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

	SetPort(scroll);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &loc_hit);
		GetDItem(scroll, loc_hit, &itemType, &itemHandle, &buttonrect);

		if (loc_hit == 13) {
			ploticon3(129, buttonrect);
			sound(141);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, 0);
			if (incombat) {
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
			inspell = 0;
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
			goto over2;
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
			if (incombat && charselectnew != charup) {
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

			if (!incombat && !spellinfo[29] && !encountflag) {
				if (question(-5)) c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
				goto over;
			}
			if (incombat && !spellinfo[28]) {
				if (question(-5)) c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
				goto over;
			}

			c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
			DisposDialog(scroll);
			inscroll = FALSE;
			SetPort(oldport);
			if (encountflag) return (castcaste * 1000 + castlevel * 100 + castnum + 1);
			castspell();
			return (1);
		}
	}

out:
	DisposDialog(scroll);
	inscroll = FALSE;
	SetPort(oldport);
	return (0);
}
