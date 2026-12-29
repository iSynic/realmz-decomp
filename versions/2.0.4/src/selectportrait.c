/* Realmz 2.0.4 -- selectportrait.c */

/****************************** selectportrait (CODE 12 + 0x0EF6, 402B) **********************/
/* Modal race/portrait picker (DLOG 161, items 3..14) during character creation */
short selectportrait(void)
{
	short sel = 0;
	Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop204 = 0;
	SetPort(gGeneration);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	MoveWindow(gGeneration, GlobalLeft + 206, GlobalTop + 134, FALSE);
	ShowWindow(gGeneration);
	while (!gStop204)
	{
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15)
		{
			sound(130);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			if (sel != itemHit && !first)
			{
				GetDItem(gGeneration, sel, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
			}
			first = 0;
			sel = itemHit;
		}
		if (itemHit == 1 || itemHit == 29)
		{
			if (sel)
			{
				GetDItem(gGeneration, 29, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				sound(6001);
				DisposDialog(gGeneration);
				deletechar(characterl.name, 1);
				addcharlist(characterl.name, sel - 2);
				return sel - 3;
			}
			else
			{
				sound(6000);
			}
		}
	}
}
