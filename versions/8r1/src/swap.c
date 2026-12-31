/* Realmz 5.1.5 -- swap.c */

/****************************** swap (CODE 10 + 0x3628, 2620B) ****************************/
/* Changed in 5.1.5: 4-arg plotportrait(..., -1). */
short swap(void)
{
	Rect rect2, rect1;
	long grow;
	short moneytype, looktype = 154;
	char direction, wieght, times;

	whichchar = charselectnew;
	/* Added in 3.3: merge pending money pool */
	if (swap_pending_flag) {
		moneypool[0] += swap_pending[0];
		moneypool[1] += swap_pending[1];
		moneypool[2] += swap_pending[2];
		swap_pending[2] = swap_pending[1] = swap_pending[0] = 0;
	}
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(sword);
#else
	SetCCursor(mouse);
#endif
	for (t = 0; t <= numsound; t++)
		stopsound(t);
	templong = MaxMem(&grow);
	gswap = GetNewDialog(141, 0L, (WindowPtr)-1L);
	gCurrent = gswap;
	SetPort(gswap);
	/* Added in 3.3: set background pixpat */
	BackPixPat(greyppat);
	TextFont(font);
	TextSize(22);
	MoveWindow(gswap, winx + 80 + gHOffset / 2, winy + 5 + gVOffset / 2, FALSE);
	ShowWindow(gswap);
	EraseRect(&gswap->portRect);
	DrawDialog(gswap);

	if ((logloaded) || (templeavail))
		looktype = 0;

	inswap = TRUE;
	if (!nosound)
		sound(3003);

	GetDItem(gswap, 7, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2002, itemRect);

	GetDItem(gswap, 8, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2011, itemRect);

	GetDItem(gswap, 9, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2014, itemRect);

	GetDItem(gswap, 10, &itemType, &itemHandle, &itemRect);
	pict(looktype, itemRect);
	InsetRect(&itemRect, 9, 9);
	ploticon3(2012, itemRect);

	GetDItem(gswap, 4, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);
	GetDItem(gswap, 5, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);
	GetDItem(gswap, 6, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

	ForeColor(blackColor);
	BackColor(whiteColor);
	GetDItem(gswap, 14, &itemType, &itemHandle, &rect1);
	pict(161, rect1);
	rect2 = rect1;

	for (t = 1; t <= charnum; t++) {
		rect2.top += 75;
		rect2.bottom += 75;
		CopyBits(&thePort->portBits, &thePort->portBits, &rect1, &rect2, 0, 0L);
	}

	TextFace(bold);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	for (t = 0; t <= charnum; t++) {
		GetDItem(gswap, 29 + t, &itemType, &itemHandle, &itemRect);
		pict(1, itemRect);
		itemRect.top += 9;
		itemRect.left += 19;
		itemRect.right -= 9;
		itemRect.bottom -= 9;
		plotportrait(c[t].portrait, itemRect, c[t].caste, -1);
	}

	updatemoney(0);
	GetDItem(gswap, 23 + charselectnew, &itemType, &itemHandle, &charselectrect);
	DrawPicture(marker, &charselectrect);

	if ((logloaded) || (templeavail))
		DialogStr(64, "\pMoney Changing is available.");
	else
		DialogStr(64, "\pMoney Changing is not available.");

	for (;;) {
tryover:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gswap, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 2) {
			ploticon3(133, buttonrect);
			pool();
			updatemoney(0);
			ploticon3(134, buttonrect);
		}
		if (itemHit == 3) {
			ploticon3(133, buttonrect);
			share();
			updatemoney(0);
			ploticon3(134, buttonrect);
		}
		if ((itemHit > 16) && (itemHit < 23)) {
			ploticon3(135, buttonrect);
			moneytype = (itemHit - 17) / 2;
			wieght = times = 1;
			if (moneytype == 0)
				times = 5;
			if (moneytype == 2)
				wieght = 15;

			while (Button()) {
				if (((itemHit == 17) || (itemHit == 19) || (itemHit == 21)) &&
					(c[whichchar].money[moneytype] >= times))
					direction = -1;
				else if (((itemHit == 18) || (itemHit == 20) || (itemHit == 22)) &&
					(moneypool[moneytype] >= times))
					direction = 1;
				else
					direction = 0;

				if ((c[whichchar].load + (wieght * times) > c[whichchar].loadmax) &&
					(direction == 1))
					direction = 0;
				moneypool[moneytype] -= direction * times;
				TextSize(22);
				if (direction > 0)
					sound(10051);
				else
					sound(663);
				DialogNumLong(11 + moneytype, moneypool[moneytype]);
				c[whichchar].money[moneytype] += direction * times;
				c[whichchar].load += direction * wieght * times;
				movecalc(whichchar);
				TextSize(14);
				DialogNum(38 + 4 * whichchar, c[whichchar].movementmax);
				DialogNum(35 + moneytype + 4 * whichchar, c[whichchar].money[moneytype]);
			}
			ploticon3(136, buttonrect);
		}

		if (itemHit == 10) {
			if ((!logloaded) && (!templeavail)) {
				sound(6000);
				goto tryover;
			}
			ploticon3(129, buttonrect);
			while ((Button()) && (moneypool[2])) {
				sound(-10129);
				moneypool[2]--;
				moneypool[1] += 5;
				updatemoney(1);
			}
			ploticon3(130, buttonrect);
		}

		if ((itemHit == 8) || (itemHit == 9)) {
			if ((!logloaded) && (!templeavail)) {
				sound(6000);
				goto tryover;
			}
			ploticon3(129, buttonrect);
			while ((Button()) && (moneypool[1])) {
				if (itemHit == 9)
					sound(10129);
				else
					sound(-10129);
				moneypool[1]--;
				moneypool[0] += 100;
				updatemoney(1);
			}
			ploticon3(130, buttonrect);
		}

		if ((itemHit > 28) && (itemHit < 35)) {
			if (itemHit - 29 <= charnum) {
				buttonrect.left += 10;
				ploticon3(129, buttonrect);
				sound(141);
				whichchar = itemHit - 29;
				DrawPicture(grey, &charselectrect);
				GetDItem(gswap, itemHit - 6, &itemType, &itemHandle, &charselectrect);
				DrawPicture(marker, &charselectrect);
				ploticon3(130, buttonrect);
			}
		}

		if (itemHit == 7) {
			if ((!logloaded) && (!templeavail)) {
				sound(6000);
				goto tryover;
			}
			ploticon3(129, buttonrect);
			while ((Button()) && (moneypool[0] > 114)) {
				sound(10129);
				moneypool[0] -= 115;
				moneypool[1]++;
				updatemoney(1);
			}
			ploticon3(130, buttonrect);
		}

		if ((itemHit == 1) || (itemHit == 59)) {
			sound(141);
			ploticon3(133, buttonrect);
			DisposDialog(gswap);
			inswap = FALSE;
			return (0);
		}
	}
}
