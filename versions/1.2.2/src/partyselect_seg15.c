/* Realmz 1.2.2 -- partyselect_seg15.c */

/****************************** selectportrait (CODE 15 + 0x0A8C, 352B) **********************/
/* Modal race/portrait picker (DLOG 161, items 3..14) during character creation */
short selectportrait(void)
{
	short sel = 0;
	Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop = 0;
	SetPort(gGeneration);
	ForeColor(yellowColor);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15) {
			sound(130);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			if (sel != itemHit && !first) {
				GetDItem(gGeneration, sel, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
			}
			first = 0;
			sel = itemHit;
		}
		if (itemHit == 1 || itemHit == 29) {
			if (sel) {
				GetDItem(gGeneration, 29, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				sound(6001);
				DisposDialog(gGeneration);
				deletechar(characterl.name, 1);
				addcharlist(characterl.name, sel - 2);
				return sel - 3;
			} else {
				sound(6000);
			}
		}
	}
}
