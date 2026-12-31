/* Realmz 4.1.2 -- makescroll.c */

/****************************** makescroll (CODE 06 + 0x4D06, 2140B) *************************/
/* Interactive scroll-scribing dialog (DLOG 155): displays 5 scrollcase slots & parchment (ID 806). */
/* Changed in 4.1.2: added ForeColor(yellowColor) after plotportrait. */
void makescroll(void)
{
	GrafPtr oldport;
	Size grow;
	char numparch;
	short t;
	Boolean free;

	scribing_w = inscroll_b = 1;
	for (t = 0; t <= numchannel; t++) quiet(t);
	templong = MaxMem(&grow);
	if (!reducesound) sound(647);
	in_func();
	GetPort(&oldport);
	scroll = GetNewDialog(155, 0L, (WindowPtr)-1L);

bustout:
	gStop_w = numparch = 0;
	SetCCursor(sword);
	SetPort(scroll);
	BackPixPat(gBackPat);
	TextFont(font);
	TextSize(16);
	TextFace(bold);
	RGBBackColor(&greycolor);
	MoveWindow(scroll, GlobalLeft + 356, GlobalTop + 9, 0);
	ShowWindow(scroll);
	EraseRect(&scroll->portRect);
	DrawDialog(scroll);

redraw:
	ForeColor(yellowColor);
	gCurrent = scroll;
	DialogStr(19, "");
	pict(0, itemRect);
	DialogStr(26, "");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(27, c[charselectnew].name);
	PtoCstr((StringPtr)c[charselectnew].name);

	for (t = 0; t < 5; t++) {
		iconhand = 0L;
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

	/* Added in 4.2: reset numparch on redraw when switching characters */
	numparch = 0;
	for (t = 0; t < c[charselectnew].numitems; t++) {
		if (c[charselectnew].items[t].id == 806)
			numparch += c[charselectnew].items[t].charge;
	}
	iconhand = 0L;
	if (numparch > 7) iconhand = GetCIcon(179);
	else if (numparch) iconhand = GetCIcon(167 + numparch);
	else iconhand = GetCIcon(176);
	GetDItem(scroll, 14, &itemType, &itemHandle, &itemRect);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(scroll, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 12 || itemHit == 1) {
			ploticon3(129, buttonrect);
			sound(141);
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
			goto redraw;
		}
		if (itemHit == 19) {
			ploticon3(129, buttonrect);
			sound(141);
#ifdef REALMZ_UNIFIED_BUILD
			viewcharacter(charselectnew, 0);
#else
			viewcharacter(charselectnew);
#endif
			needupdate = 1;
			updatemain(0, -1);
			SelectWindow(scroll);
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
				goto redraw;
			}
			ploticon3(129, buttonrect);
			scribing_w = 2;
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
	DisposDialog(scroll);
	scribing_w = inspell_w = inscroll_b = 0;
	updatemain(1, -1);
	scroll = 0L;
	SetPort(oldport);
}
