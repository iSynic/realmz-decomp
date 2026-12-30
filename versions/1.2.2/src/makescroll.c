/* Realmz 1.2.2 -- makescroll.c */

/****************************** makescroll (CODE 06 + 0x1AB6, 2028B) *************************/
/* Interactive scroll-scribing dialog (DLOG 155): displays 5 scrollcase slots & parchment (ID 806). */
void makescroll(void)
{
	GrafPtr oldport;
	char numparch;
	Boolean free;

	scribing = inscroll = 1;
	sound(647);
	in_func();
	GetPort(&oldport);
	scroll = GetNewDialog(155, 0L, (WindowPtr)-1L);

bustout:
	gCurrent = scroll;
	gStop = numparch = 0;
	SetCCursor(sword);
	SetPort(scroll);
	TextFont(font);
	TextSize(16);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	DialogStr(26, "");
	ploticon3(c[charselectnew].portrait, itemRect);
	CtoPstr(c[charselectnew].name);
	DialogStr(27, c[charselectnew].name);
	PtoCstr((StringPtr)c[charselectnew].name);

	iconhand = 0L;
	for (t = 0; t < 5; t++) {
		GetDItem(scroll, t + 2, &itemType, &itemHandle, &itemRect);
		if (c[charselectnew].scrollcase[t].powerlevel)
			iconhand = GetCIcon(167 + c[charselectnew].scrollcase[t].powerlevel);
		else
			iconhand = GetCIcon(176);
		if (iconhand) {
			PlotCIcon(&itemRect, iconhand);
			DisposCIcon(iconhand);
		}
		if (c[charselectnew].scrollcase[t].powerlevel) {
			GetIndString(tempstr, 1000 * c[charselectnew].scrollcase[t].castcaste + c[charselectnew].scrollcase[t].castlevel, c[charselectnew].scrollcase[t].castnum);
			DialogStr(t + 21, (char *)tempstr);
		} else {
			DialogStr(t + 21, "");
		}
	}

	iconhand = 0L;
	iconhand = GetCIcon(608);
	GetDItem(scroll, 13, &itemType, &itemHandle, &itemRect);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	for (t = 0; t < c[charselectnew].numitems; t++) {
		if (c[charselectnew].items[t].id == 806)
			numparch += c[charselectnew].items[t].charge;
	}
	iconhand = 0L;
	if (numparch > 7) numparch = 7;
	if (numparch) iconhand = GetCIcon(167 + numparch);
	else iconhand = GetCIcon(176);
	GetDItem(scroll, 14, &itemType, &itemHandle, &itemRect);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	while (!gQuit) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(scroll, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 12 || itemHit == 1) {
			ploticon3(129, buttonrect);
			goto out;
		}
		if (itemHit == 16 || itemHit == 17) {
			ploticon3(135, buttonrect);
			sound(141);
			do {
				charselectnew++;
				if (itemHit == 16) charselectnew -= 2;
				if (charselectnew > charnum) charselectnew = 0;
				if (charselectnew < 0) charselectnew = charnum;
			} while (!c[charselectnew].armor[13]);
			ploticon3(136, buttonrect);
			goto bustout;
		}
		if (itemHit == 19) {
			ploticon3(129, buttonrect);
#ifdef REALMZ_UNIFIED_BUILD
			viewcharacter(charselectnew, 0);
#else
			viewcharacter(charselectnew);
#endif
			needupdate = 1;
			updatemain(0, -1);
			needupdate = 1;
			goto bustout;
		}
		if (itemHit == 15) {
			free = 0;
			for (t = 0; t < 5; t++) {
				if (!c[charselectnew].scrollcase[t].powerlevel) free = 1;
			}
			if (!free) {
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(28);
				SetPort(scroll);
				goto bustout;
			}
			if (!numparch) {
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(14);
				SetPort(scroll);
				goto bustout;
			}
			ploticon3(129, buttonrect);
			scribing = 2;
			castspell();
			updatemain(1, 0);
			needupdate = 1;
			if (castnum > -1) {
				for (t = 0; t < 5; t++) {
					if (!c[charselectnew].scrollcase[t].powerlevel) {
						sound(600 + spellinfo[21]);
						c[charselectnew].scrollcase[t].castnum = castnum + 1;
						c[charselectnew].scrollcase[t].castcaste = castcaste + 1;
						c[charselectnew].scrollcase[t].castlevel = castlevel;
						c[charselectnew].scrollcase[t].powerlevel = powerlevel;
						for (tt = 0; tt < c[charselectnew].numitems; tt++) {
							if (c[charselectnew].items[tt].id == 806) {
								c[charselectnew].load--;
								c[charselectnew].items[tt].charge--;
								if (!c[charselectnew].items[tt].charge)
									dropitem(charselectnew, 806, tt, 0);
								goto bustout;
							}
						}
						goto bustout;
					}
				}
			}
			goto bustout;
		}
	}

out:
	sound(647);
	DisposDialog(scroll);
	inscroll = 0;
	inspell = 0;
	scribing = 0;
	updatemain(1, -1);
	scroll = 0L;
	SetPort(oldport);
}
