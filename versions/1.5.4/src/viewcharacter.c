/* Realmz 2.0.4 -- viewcharacter.c */

/****************************** viewcharacter (CODE 11 + 0x231C, 1688B) **********************/
/* Modal character sheet viewer (DLOG 138) with portrait strip, stat validation, & popups */
void viewcharacter(view, mode)
char view, mode;
{
	short oldchar;
	long grow;
	char *statptr;

	oldchar = charselectnew;
	if (!reducesound) sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	MoveWindow(gGeneration, GlobalLeft + 24, GlobalTop + 15, false);
	ShowWindow(gGeneration);
	DrawDialog(gGeneration);
	BeginUpdate(gGeneration);
	EndUpdate(gGeneration);
	gCurrent = gGeneration;
	calcw(view);
	characterl = c[view];
	templong = MaxMem(&grow);
	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(c[view].portrait, itemRect, c[view].caste);
	for (t = 0; t <= charnum; t++) {
		GetDItem(gGeneration, 73 + t, &itemType, &itemHandle, &itemRect);
		if (t == view) ploticon3(129, itemRect);
		InsetRect(&itemRect, 9, 9);
		plotportrait(c[t].portrait, itemRect, c[t].caste);
	}
	ShowStats();
	charselectnew = view;

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit == 3) {
			downbutton(0);
			if (showcondition(charselectnew, charselectnew, 1) > -1) {
				characterl = c[charselectnew];
				ShowStats();
			}
			upbutton(0);
		}
		if (itemHit == 2) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 0);
			upbutton(0);
		}
		if (itemHit == 4) {
			downbutton(0);
			characterl = c[charselectnew];
			showspecial();
			gCurrent = gGeneration;
			ShowStats();
		}
		if (itemHit == 5) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 2);
			upbutton(0);
		}
		SetPort(gGeneration);
		if ((itemHit > 72) && (itemHit < 79) && (mode != 1) && ((itemHit - 73) <= charnum)) {
			GetDItem(gGeneration, 73 + charselectnew, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			ploticon3(129, buttonrect);
			sound(141);
			charselectnew = itemHit - 73;
			GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
			plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
			calcw(charselectnew);
			characterl = c[charselectnew];
			ShowStats();
		}
		if ((itemHit == 72) || (itemHit == 1)) {
			GetDItem(gGeneration, 72, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
		out:
			sound(141);
			DisposDialog(gGeneration);
			charselectnew = oldchar;
			return;
		}
	}
}
