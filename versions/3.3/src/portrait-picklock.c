/* Realmz 3.3 -- portrait-picklock.c */
/****************************** pickportrait (CODE 8 + 0x3912, 1656B) ************************/
/* Full character portrait gallery dialog (DLOG 170) with party member switcher. */
void pickportrait(short mode)
{
	DialogPtr portrait;
	short id, lastclick;
	GrafPtr oldport;
	long grow;

	templong = MaxMem(&grow);
	id = characterl.portrait;
	GetPort(&oldport);
	ParamText("\pSelect Character Portrait", "\p", "\p", "\p");
	portrait = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = portrait;
	SetPort(portrait);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = 1;
	MoveWindow(portrait, GlobalLeft + 15, GlobalTop, FALSE);
	ShowWindow(portrait);
	EraseRect(&gCurrent->portRect);
	DrawDialog(portrait);
	for (t = 3; t < 68; t++) {
		GetDItem(portrait, t, &itemType, &itemHandle, &buttonrect);
		iconhand = GetCIcon(t + 254);
		if (iconhand != 0L) {
			if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, 6, 6);
			PlotCIcon(&buttonrect, iconhand);
			if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, -6, -6);
			DisposCIcon(iconhand);
		}
		upbutton(0);
		if (t + 254 == characterl.portrait) {
			downbutton(0);
			lastclick = t;
		}
	}
	gStop = 0;
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			GetDItem(portrait, 81 + t, &itemType, &itemHandle, &itemRect);
			plotportrait(c[t].portrait, itemRect, c[t].caste);
			GetDItem(portrait, 87 + t, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
			if (t == charselectnew) {
				GetDItem(portrait, 69 + t, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
			}
			CtoPstr(c[t].name);
			ForeColor(yellowColor);
			DialogStr(t + 100, (StringPtr)c[t].name);
			PtoCstr((StringPtr)c[t].name);
			GetDItem(portrait, 93 + t, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
		}
	} else {
		GetDItem(portrait, 69, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(portrait, 81, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.portrait, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		ForeColor(yellowColor);
		DialogStr(100, (StringPtr)characterl.name);
		PtoCstr((StringPtr)characterl.name);
		GetDItem(portrait, 93, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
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
		if (itemHit > 2 && itemHit < 68) {
			GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			characterl.portrait = itemHit + 254;
			GetDItem(portrait, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(portrait, charselectnew + 81, &itemType, &itemHandle, &itemRect);
			plotportrait(characterl.portrait, itemRect, characterl.caste);
			lastclick = itemHit;
		}
		if (itemHit > 68 && itemHit < 75 && !mode) {
			sound(141);
			GetDItem(portrait, lastclick, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			GetDItem(portrait, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			c[charselectnew] = characterl;
			charselectnew = itemHit - 69;
			characterl = c[charselectnew];
			GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			lastclick = characterl.portrait - 254;
		}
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
	short delta, jump, temp2, one[6];
	long start, limit;
	register short temp, tumblers, chance, yellow, green;

	tumblers = thief_tumblers;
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
