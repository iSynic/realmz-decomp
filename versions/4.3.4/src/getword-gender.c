/* Realmz 3.3 -- getword-gender.c */
/******************************** getword (CODE 05 + 0x328C, 224B) ***********/
/* Prompt player for a keyword in DLOG 157 and store Pascal string in gotword. */
void getword(void)
{
	DialogPtr win;
	CCrsrHandle edit;

	edit = GetCCursor(155);
	SetCCursor(edit);
	DisposCCursor(edit);

	win = GetNewDialog(157, 0L, (WindowPtr)-1L);
	SetPort(win);
	BackPixPat(greyPat);
	TextFont(defaultfont);
	TextSize(18);
	ForeColor(yellowColor);
	MoveWindow(win, GlobalLeft + 30, GlobalTop + 110, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(win);
#endif

	do {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	} while (itemHit != 4);

	GetDItem(win, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, (unsigned char *)gotword);
	DisposDialog(win);
	SetCCursor(sword);
}

/***************************** Gender (CODE 05 + 0x336C, 652B) ***************/
/* Character generation gender picker dialog (DLOG 133). */
void Gender(void)
{
	short oldhit;

	oldhit = 2;
	gGeneration = GetNewDialog(133, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	BackPixPat(greyPat);
	TextSize(22);
	ForeColor(yellowColor);
	TextFont(font);
	gStop204 = FALSE;
	MoveWindow(gGeneration, GlobalLeft + 147, GlobalTop + 125, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif

	GetDItem(gGeneration, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	DrawPicture(gen, &itemRect);
	MoveTo(itemRect.left + 30, itemRect.top + 25);
	DrawString("\pMale");

	GetDItem(gGeneration, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	DrawPicture(gen, &itemRect);
	MoveTo(itemRect.left + 30, itemRect.top + 25);
	DrawString("\pFemale");

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit != 6 && itemHit != 1) {
			GetDItem(gGeneration, itemHit + 5, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
			sound(130);
			GetDItem(gGeneration, oldhit + 2, &itemType, &itemHandle, &itemRect);
			DrawPicture(non, &itemRect);
			characterl.gender = itemHit - 1;
			GetDItem(gGeneration, itemHit + 2, &itemType, &itemHandle, &itemRect);
			DrawPicture(on, &itemRect);
			oldhit = itemHit;
			upbutton(FALSE);
		} else if ((itemHit == 6 || itemHit == 1) && characterl.gender != 0) {
			GetDItem(gGeneration, 6, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			gStop204 = TRUE;
		} else if (itemHit == 6 || itemHit == 1) {
			sound(6000);
		}
	}

	DisposDialog(gGeneration);
}
