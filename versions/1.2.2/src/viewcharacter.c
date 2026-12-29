/* Realmz 1.2.2 -- viewcharacter.c */

/****************************** viewcharacter (CODE 11 + 0x22C6, 746B) ***********************/
/* Modal character sheet viewer (DLOG 138) with item/condition/special popups & prev/next */
void viewcharacter(view, mode)
char view, mode;
{
	short oldchar;

	oldchar = charselectnew;
	sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	DrawDialog(gGeneration);
	gCurrent = gGeneration;
	characterl = c[view];
	DialogStr(68, "\p");
	ploticon3(c[view].portrait, itemRect);
	ShowStats();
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
		SetPort(gGeneration);
		if (((itemHit == 5) || (itemHit == 6)) && (mode != 1)) {
			ploticon3(135, buttonrect);
			sound(141);
			charselectnew++;
			if (itemHit == 5) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			DialogStr(68, "\p");
			ploticon3(c[charselectnew].portrait, itemRect);
			characterl = c[charselectnew];
			ShowStats();
			ploticon3(136, buttonrect);
		}
		if ((itemHit == 72) || (itemHit == 1)) {
			ploticon3(129, buttonrect);
			break;
		}
	}
	sound(647);
	DisposDialog(gGeneration);
	charselectnew = oldchar;
}
