/* Realmz 3.3 -- class_seg08.c */

/****************************** pickclass (CODE 8 + 0x4DF6, 742B) ****************************/
/* Character generation social/background class selection dialog (DLOG 130, STR# 130). */
void pickclass(void)
{
	short olditem = 2;
	char canclass[8][7] = {
		{0, 0, 0, 0, 0, 0, 0},
		{1, 0, 0, 0, 0, 0, 1},
		{0, 1, 1, 1, 1, 1, 0},
		{0, 0, 0, 0, 1, 1, 1},
		{1, 1, 1, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 1, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0}
	};

	gGeneration = GetNewDialog(130, 0L, (WindowPtr)-1L);
	gStop = 0;
	SetPort(gGeneration);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextSize(18);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, GlobalLeft + 240, GlobalTop + 72, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif
	for (t = 2; t < 9; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 130, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
		if (canclass[characterl.caste - 1][t - 2]) {
			GetDItem(gGeneration, t + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightRed, &itemRect);
		}
	}
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit != 17 && itemHit != 1) {
			if (!canclass[characterl.caste - 1][itemHit - 2]) {
				GetDItem(gGeneration, itemHit + 16, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
				sound(130);
				GetDItem(gGeneration, olditem + 8, &itemType, &itemHandle, &itemRect);
				DrawPicture(picLightYellow, &itemRect);
				characterl.pad3c_b = itemHit - 1;
				GetDItem(gGeneration, itemHit + 8, &itemType, &itemHandle, &itemRect);
				DrawPicture(picLightGreen, &itemRect);
				olditem = itemHit;
				upbutton(0);
			} else {
				sound(6000);
			}
		} else {
			if (characterl.pad3c_b) {
				GetDItem(gGeneration, 17, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				gStop = 1;
				sound(6001);
			} else {
				sound(6000);
			}
		}
	}
	DisposDialog(gGeneration);
}
