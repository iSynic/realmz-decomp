/* Realmz 5.1.5 -- portrait-picklock.c */
/****************************** pickportrait (CODE 8 + 0x4630, 2596B) ************************/
/* Full character portrait gallery dialog (DLOG 170) with 24-icon paging & race icons. */
void pickportrait(short mode)
{
	DialogPtr portrait;
	short page = 0, racebase, lastclick = 3;
	Boolean endpage = FALSE;
	GrafPtr oldport;
	rmz_s32 grow;

	templong = MaxMem(&grow);
	GetPort(&oldport);
	ParamText("\pSelect Character Portrait", "\p", "\p", "\p");
	portrait = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = portrait;
	SetPort(portrait);
	BackPixPat(gBackPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = 1;
	MoveWindow(portrait, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(portrait);
	EraseRect(&gCurrent->portRect);
	DrawDialog(portrait);

	GetDItem(portrait, 72, &itemType, &itemHandle, &itemRect);
	pict(213, itemRect);
	GetDItem(portrait, 69, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(portrait, 70, &itemType, &itemHandle, &buttonrect);
	downbutton(0);

	for (;;) {
		racebase = characterl.race * 6 - 6;
		if (characterl.gender == 1) DialogStr(73, "\pMale");
		else DialogStr(73, "\pFemale");
		GetIndString(tempstr, 129, characterl.race);
		DialogStr(74, tempstr);
		GetIndString(tempstr, 131, characterl.caste);
		DialogStr(75, tempstr);

		for (t = 3; t < 9; t++) {
			GetDItem(portrait, t, &itemType, &itemHandle, &buttonrect);
			iconhand = GetCIcon(racebase + t + 254);
			if (iconhand != 0L) {
				if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, 6, 6);
				PlotCIcon(&buttonrect, iconhand);
				if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, -6, -6);
				DisposCIcon(iconhand);
			}
			upbutton(0);
			if (racebase + t + 254 == characterl.portrait) {
				downbutton(0);
				lastclick = t;
			}
		}

		gStop = 0;
		if (!mode) {
			for (t = 0; t <= charnum; t++) {
				GetDItem(portrait, 45 + t, &itemType, &itemHandle, &itemRect);
				plotportrait(c[t].portrait, itemRect, c[t].caste, -1);
				GetDItem(portrait, 51 + t, &itemType, &itemHandle, &itemRect);
				ploticon3(c[t].iconid, itemRect);
				if (t == charselectnew) {
					GetDItem(portrait, 33 + t, &itemType, &itemHandle, &itemRect);
					ploticon3(129, itemRect);
				}
				CtoPstr(c[t].name);
				ForeColor(yellowColor);
				DialogStr(t + 63, (StringPtr)c[t].name);
				PtoCstr((StringPtr)c[t].name);
				GetDItem(portrait, 57 + t, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
			}
		} else {
			GetDItem(portrait, 33, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(portrait, 45, &itemType, &itemHandle, &itemRect);
			plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
			CtoPstr(characterl.name);
			ForeColor(yellowColor);
			DialogStr(63, (StringPtr)characterl.name);
			PtoCstr((StringPtr)characterl.name);
			GetDItem(portrait, 57, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
		}

draw_page:
		for (tt = 76; tt < 80; tt++) {
			GetIndString(tempstr, 129, tt + (page / 24) * 4 - 75);
			DialogStr(tt, tempstr);
		}
		if (page == 96) DialogStr(79, "\pMisc. Humanoid");

		for (t = 9; t < 33; t++) {
			GetDItem(portrait, t, &itemType, &itemHandle, &buttonrect);
			iconhand = GetCIcon(page + t + 248);
			EraseRect(&buttonrect);
			if (iconhand == 0L) {
				endpage = TRUE;
			} else {
				if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, 6, 6);
				PlotCIcon(&buttonrect, iconhand);
				if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, -6, -6);
				DisposCIcon(iconhand);
			}
			upbutton(0);
			if (page + t + 248 == characterl.portrait) {
				downbutton(0);
				lastclick = t;
			}
		}

		BeginUpdate(portrait);
		EndUpdate(portrait);

		while (!gStop) {
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
			if (itemHit < 3) {
				GetDItem(portrait, 2, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				gStop = 1;
			}
			if (itemHit > 2 && itemHit < 9) {
				GetDItem(portrait, lastclick, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
				GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
				sound(130);
				characterl.portrait = racebase + itemHit + 254;
				GetDItem(portrait, charselectnew + 33, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(portrait, charselectnew + 45, &itemType, &itemHandle, &itemRect);
				plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
				lastclick = itemHit;
			}
			if (itemHit > 8 && itemHit < 33) {
				GetDItem(portrait, lastclick, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
				GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
				sound(130);
				characterl.portrait = page + itemHit + 248;
				GetDItem(portrait, charselectnew + 33, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(portrait, charselectnew + 45, &itemType, &itemHandle, &itemRect);
				plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
				lastclick = itemHit;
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
				GetDItem(portrait, lastclick, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
				GetDItem(portrait, charselectnew + 33, &itemType, &itemHandle, &itemRect);
				ploticon3(130, itemRect);
				GetDItem(portrait, itemHit, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
				c[charselectnew] = characterl;
				charselectnew = itemHit - 33;
				characterl = c[charselectnew];
				GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
				lastclick = characterl.portrait - 254;
				break;
			}
		}

		if (gStop) break;
	}

	sound(141);
	c[charselectnew] = characterl;
	DisposDialog(portrait);
	SetPort(oldport);
}

/****************************** picklock (CODE 8 + 0x3F8A, 846B) *****************************/
/* Interactive tumbler lock-picking dialog with countdown timer and color progress bars. */
short picklock(short who, short type)
{
	GrafPtr oldPort;
	Rect r1, temprect;
	short delta, jump, temp2 = -1, one[6];
	long start, limit;
	register short temp, tumblers, chance, yellow, green;

	/* Added in 6.1.2: bounds check character index */
	if (who < 0 || who > charnum) return 0;

	tumblers = thief_tumblers;
	if (tumblers > 6) tumblers = 6;
	chance = c[who].spec[type] + thief_mod[type];
	jump = 20;
	if (chance > 90) chance = 90;
	if (jump < 5) jump = 5;

	GetPort(&oldPort);
	yellow = 200 - 2 * chance;
	green = 200 - chance;
	for (t = 0; t < 6; t++) one[t] = 8 + yellow / 2;

	gGeneration = GetNewDialog(142, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	gCurrent = gGeneration;
	EraseRect(&thePort->portRect);
	ForeColor(yellowColor);
	SizeWindow(gGeneration, 215, 35 + 35 * tumblers, FALSE);
	MoveWindow(gGeneration, GlobalLeft + 35, GlobalTop + 5, FALSE);
	ShowWindow(gGeneration);
	DrawDialog(gGeneration);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &temprect);

	/* Added in 6.1.2: wait for mouse button release before starting countdown */
	while (Button()) ;
	FlushEvents(everyEvent, 0);
	start = TickCount();
	limit = (start + tumblers * 120) + 180;

	while (!Button()) {
		delay(2);
		temp = (unsigned long)(limit - TickCount()) / 60;
		ForeColor(yellowColor);
		if (temp != temp2) {
			DialogNum(15, temp);
			sound(10129);
		}
		temp2 = temp;
		if (!temp) goto out;

		for (t = 0; t < tumblers; t++) {
			if (one[t] < green) {
				GetDItem(gGeneration, 1 + t, &itemType, &itemHandle, &r1);
				temprect = r1;
				RGBForeColor(&greycolor);
				delta = Rand(jump);
				if (Rand(100) <= 55) {
					one[t] += delta;
					if (one[t] > 208) one[t] = 208;
				} else {
					one[t] -= delta;
					if (one[t] < 10) one[t] = 10;
					temprect.left = one[t];
					EraseRect(&temprect);
				}

				ForeColor(redColor);
				r1.right = 8 + one[t];
				if (r1.right > yellow) r1.right = yellow;
				PaintRect(&r1);

				if (one[t] > yellow) {
					ForeColor(yellowColor);
					r1.right = 8 + one[t];
					if (r1.right > green) r1.right = green;
					r1.left = yellow;
					PaintRect(&r1);
				}

				if (one[t] >= green) {
					ForeColor(greenColor);
					r1.right = 208;
					r1.left = green;
					PaintRect(&r1);
				}
			}
		}
	}

out:
	delay(50);
	reply = TRUE;
	for (t = 0; t < tumblers; t++) {
		if (one[t] < yellow) reply = FALSE;
	}
	DisposDialog(gGeneration);
	SetPort(oldPort);
	return reply;
}

/****************************** checkformismatch (0xA006A95E, 306B) *************************/
/* Added in 6.1.2: reconcile serial number between app file and preferences. */
short checkformismatch(void)
{
	Boolean matched = FALSE;
	char pathbuf[256];

	getappname();
	strcpy(pathbuf, (char *)tempstr);
	if ((gfp = fopen(pathbuf, "rb")) != NULL) {
		fread(&appnum, 4, 1, gfp);
		fclose(gfp);
#ifdef REALMZ_SDL_BUILD
		BE_Swap32(&appnum);
#endif
	}
	if (showserial == appnum) {
		matched = TRUE;
	} else if (appnum > 0) {
		matched = FALSE;
		serial = appnum;
		BitSet(&serial, 8);
		BitSet(&serial, 6);
		Name_String[0] = 0;
		showserial = appnum;
	}
	appnum = showserial;
	getappname();
	strcpy(pathbuf, (char *)tempstr);
	if ((gfp = fopen(pathbuf, "r+b")) != NULL) {
#ifdef REALMZ_SDL_BUILD
		rmz_s32 appnum_be = appnum;
		BE_Swap32(&appnum_be);
		fwrite(&appnum_be, 4, 1, gfp);
#else
		fwrite(&appnum, 4, 1, gfp);
#endif
		fclose(gfp);
	}
	if (!matched) savepref();
	return 0;
}
