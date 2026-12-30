/* Realmz 3.3 -- class.c */

/****************************** chooseclass (CODE 3 + 0x5BE6, 614B) **************************/
/* Run character creation caste-selection dialog (DLOG 131). */
void chooseclass(void)
{
	short oldhit = 2;

	gGeneration = GetNewDialog(131, 0L, (WindowPtr)-1L);
	gStop_s = false;
	SetPort(gGeneration);
	/* Added in 3.3: background PixPat and EraseRect */
	BackPixPat(gBackPixPat);
	TextSize(21);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, winx_a4c8 + 240, winy_a4c6 + 72, false);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif

	for (t = 2; t < 10; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 131, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
	}

	while (!gStop_s) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit != 18 && itemHit != 1) {
			GetDItem(gGeneration, itemHit + 17, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			GetDItem(gGeneration, oldhit + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightYellow, &itemRect);
			characterl.caste = itemHit - 1;
			GetDItem(gGeneration, itemHit + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightGreen, &itemRect);
			oldhit = itemHit;
			upbutton_1(0);
		}
		if (itemHit == 18 || itemHit == 1) {
			if (characterl.caste) {
				GetDItem(gGeneration, 18, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				gStop_s = true;
				sound(6001);
			} else {
				sound(6000);
			}
		}
	}

	DisposDialog(gGeneration);
}
