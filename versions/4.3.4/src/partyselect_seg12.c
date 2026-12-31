/* Realmz 4.1.2 -- partyselect_seg12.c */

/****************************** selectportrait (CODE 12 + 0x14BC, 480B) **********************/
/* Changed in 4.1.2: records characterl.level = itemHit - 3 on selection */
short selectportrait(void)
{
	register short sel = 0;
	register Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop33 = 0;
	SetPort(gGeneration);
	BackPixPat(base);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	MoveWindow(gGeneration, GlobalLeft + 206, GlobalTop + 134, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif
	while (!gStop33)
	{
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15)
		{
			sound(130);
			if (itemHit > 3 && !checkdemo())
			{
				warn(103);
				warn(104);
				goto checkok;
			}
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			characterl.level = itemHit - 3;
			if (sel != itemHit && !first)
			{
				GetDItem(gGeneration, sel, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
			}
			first = 0;
			sel = itemHit;
		}
	checkok:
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
