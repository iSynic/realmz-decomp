/* Realmz 5.1.5 -- partyselect_seg12.c */

/****************************** selectportrait (CODE 02 + 0x39F0, 472B) **********************/
/* Changed in 5.1.5: uses portrait_base[12] lookup table and checkreg_515(). */
short selectportrait(void)
{
	short portrait_base[12] = { 1, 3, 5, 7, 9, 11, 13, 15, 17, 20, 25, 30 };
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
	DrawDialog(gGeneration);
	while (!gStop33)
	{
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15)
		{
			sound(130);
			if (itemHit > 3 && !checkreg_515())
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
				return portrait_base[sel - 3] - 1;
			}
			else
			{
				sound(6000);
			}
		}
	}
	return 0;
}
