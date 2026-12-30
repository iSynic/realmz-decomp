/* Realmz 3.3 -- actionpicker.c */
/******************************** actionpicker (CODE 2 + 0x0004, 940B) ****************/
/* Complex encounter multi-action selection dialog (DLOG 148) */
short actionpicker(void)
{
	FILE *fp = NULL;
	char count = 0;
	char countmax = 0;
	Rect temp;
	CCrsrHandle counter;

	in();
	for (t = 0; t < 8; t++)
		if (enc2_group[t])
			countmax++;
	if (!count)
		count = 1;
	count = countmax;
	counter = GetCCursor(147 + count);
	SetCCursor(counter);
	DisposCCursor(counter);

	gGeneration = GetNewDialog(148, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	/* Added in 3.3: custom PixPat background */
	BackPixPat(myPixPat);
	TextFont(font);
	ForeColor(blackColor);
	BackColor(whiteColor);
	MoveWindow(gGeneration, backrect.left + 407, backrect.top + 4, 0);
	ShowWindow(gGeneration);
	/* Added in 3.3: erase dialog rect with background pattern */
	EraseRect(&gGeneration->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif

	GetDItem(gGeneration, 9, &itemType, &itemHandle, &temp);
	pict(156, temp);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &itemRect);
	pict(179, itemRect);

	itemRect = temp;
	for (t = 1; t < 8; t++) {
		itemRect.top += 50;
		itemRect.bottom += 50;
		CopyBits(&gGeneration->portBits, &gGeneration->portBits, &temp, &itemRect, 0, 0L);
	}
	itemRect = temp;
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	for (t = 0; t < 8; t++) {
		actiontaken[t] = 0;
		MoveTo(itemRect.left + 30, itemRect.top + 30);
		itemRect.top += 50;
		DialogStr(19 + t, (StringPtr)str_buf[t]);
	}

	for (;;) {
	over:
		if (count < 0)
			counter = GetCCursor(147);
		else
			counter = GetCCursor(147 + count);
		SetCCursor(counter);
		DisposCCursor(counter);

		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 17) {
			if (count) {
				SetPort(look);
				warn(58);
				SetPort(gGeneration);
				goto over;
			} else {
				ploticon3(129, buttonrect);
				reply = 1;
				goto out;
			}
		}

		if (itemHit == 18) {
			ploticon3(129, buttonrect);
			reply = 0;
			goto out;
		} else {
			GetDItem(gGeneration, itemHit - 8, &itemType, &itemHandle, &itemRect);
			itemRect.top += 2;
			itemRect.left += 2;
			itemRect.right -= 2;
			itemRect.bottom -= 2;
			if (actiontaken[itemHit - 9]) {
				DrawPicture(picLightYellow, &itemRect);
				sound(144);
				actiontaken[itemHit - 9] = 0;
				count++;
			} else {
				DrawPicture(picLightGreen, &itemRect);
				sound(145);
				actiontaken[itemHit - 9] = 1;
				count--;
			}
		}
	}
out:
	DisposDialog(gGeneration);
	SetCCursor(sword);
	out();
	return reply;
}
