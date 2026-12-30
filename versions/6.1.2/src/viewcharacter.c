/* Realmz 4.1.2 -- viewcharacter.c */

/****************************** viewcharacter (CODE 11 + 0x602E, 1744B) **********************/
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
	/* Added in 3.3: BackPixPat, EraseRect, and SetCCursor(sword) */
	BackPixPat(greypat);
	MoveWindow(gGeneration, GlobalLeft + 24, GlobalTop + 15, false);
	ShowWindow(gGeneration);
	EraseRect(&gGeneration->portRect);
	DrawDialog(gGeneration);
	BeginUpdate(gGeneration);
	EndUpdate(gGeneration);
	gCurrent = gGeneration;
	SetCCursor(sword);
	calcw(view);
	characterl = c[view];
	templong = MaxMem(&grow);
	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(c[view].portrait, itemRect, c[view].caste, view);
	for (t = 0; t <= charnum; t++) {
		GetDItem(gGeneration, 73 + t, &itemType, &itemHandle, &itemRect);
		if (t == view) ploticon3(129, itemRect);
		InsetRect(&itemRect, 9, 9);
		plotportrait(c[t].portrait, itemRect, c[t].caste, t);
	}
	ShowStats(1);
	charselectnew = view;

recheck:
	statptr = &characterl.st;
	for (t = 0; t < 7; t++) {
		holdval = *statptr++;
		/* Changed in 4.1.2: skip t == 5 (Charisma removed), renamed attributes */
		if (((holdval < 3) || (holdval > 25)) && (t != 5)) {
			switch (t) {
				case 0:
					flashmessage("\pThis characters Brawn is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 1:
					flashmessage("\pThis characters Knowledge is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 2:
					flashmessage("\pThis characters Judgment is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 3:
					flashmessage("\pThis characters Agility is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 4:
					flashmessage("\pThis characters Vitality is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 6:
					flashmessage("\pThis characters Luck is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
			}
			getnumber();
			StringToNum((StringPtr)gotword, &templong);
			if ((templong > 2) && (templong < 26)) {
				holdval = *statptr--;
				*statptr++ = templong;
				c[charselectnew] = characterl;
				ShowStats(1);
				savecharacter(charselectnew, 0);
			} else {
				warn(86);
				goto recheck;
			}
		}
	}
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		/* Changed in 3.3: gate condition/special buttons on look != NULL */
		if (itemHit == 3 && look) {
			downbutton(0);
			if (showcondition(charselectnew, charselectnew, 1, 0, charselectnew) > -1) {
				characterl = c[charselectnew];
				ShowStats(1);
			}
			upbutton(0);
		}
		if (itemHit == 2 && look) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 0, 0, charselectnew);
			upbutton(0);
		}
		if (itemHit == 4 && look) {
			downbutton(0);
			characterl = c[charselectnew];
			showspecial();
			gCurrent = gGeneration;
			ShowStats(1);
		}
		if (itemHit == 5 && look) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 2, 0, charselectnew);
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
			plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, charselectnew);
			calcw(charselectnew);
			characterl = c[charselectnew];
			ShowStats(1);
			goto recheck;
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
