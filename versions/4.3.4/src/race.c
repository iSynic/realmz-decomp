/* Realmz 3.3 -- race.c */
/****************************** pickrace (CODE 8 + 0x4730, 756B) *****************************/
/* Character generation race selection dialog (DLOG 134, STR# 129, 9 races x 8 castes). */
void pickrace(void)
{
	short olditem = 2;
	char canrace[8][9] = {
		{1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 1, 1, 0, 1, 0, 0, 0, 0},
		{1, 1, 1, 0, 1, 1, 1, 0, 0},
		{1, 1, 1, 1, 1, 0, 0, 1, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 1, 1, 0, 1, 1, 0, 1, 0},
		{1, 1, 1, 1, 1, 1, 1, 0, 0},
		{1, 1, 1, 0, 1, 1, 0, 1, 0}
	};

	gGeneration = GetNewDialog(134, 0L, (WindowPtr)-1L);
	gStop = 0;
	SetPort(gGeneration);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextSize(22);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, GlobalLeft + 240, GlobalTop + 25, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif
	for (t = 2; t < 11; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 129, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
		if (!canrace[characterl.caste - 1][t - 2]) {
			GetDItem(gGeneration, t + 9, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightRed, &itemRect);
		}
	}
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 21 || itemHit == 1) {
			GetDItem(gGeneration, 21, &itemType, &itemHandle, &buttonrect);
			if (characterl.race) {
				ploticon3(133, buttonrect);
				sound(6001);
				gStop = 1;
			} else {
				sound(6000);
			}
		} else if (!canrace[characterl.caste - 1][itemHit - 2]) {
			sound(6000);
		} else {
			GetDItem(gGeneration, itemHit + 20, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			GetDItem(gGeneration, olditem + 9, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightYellow, &itemRect);
			characterl.race = itemHit - 1;
			GetDItem(gGeneration, itemHit + 9, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightGreen, &itemRect);
			olditem = itemHit;
			upbutton(0);
		}
	}
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
}
