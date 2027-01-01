/* Realmz 4.1.2 -- charconvert_412.c (CODE 16 new functions) */
/*
 * Brand-new CODE 16 functions added in Realmz 4.1.2:
 *   - SetIndString   (CODE 16 + 0x0004, 276 B, static)
 *   - editspellnames (CODE 16 + 0x0118, 1526 B, JT #322)
 *   - editracenames  (CODE 16 + 0x070E, 534 B, JT #323)
 *   - convertchars   (CODE 16 + 0x0A94, 682 B, JT #325)
 */

/******************* SetIndString (CODE 16 + 0x0004, 276 B) ******************/
OSErr SetIndString(StringPtr theString, short strListID, short index)
{
	Handle h;
	short count, i;
	long offset, oldSize, newSize;
	unsigned char *p;

	h = GetResource('STR#', strListID);
	if (ResError() != noErr) return ResError();
	if (!h || !*h) return resNotFound;

	HLock(h);
	HNoPurge(h);
	BlockMove(*h, &count, 2L);
	if (index > count) return resNotFound;

	offset = 2L;
	p = (unsigned char *)(*h) + 2;
	for (i = 1; i < index; i++) {
		offset += (long)(*p) + 1L;
		p += (*p) + 1;
	}

	oldSize = GetHandleSize(h);
	newSize = oldSize - (long)(*p) + (long)theString[0];
	HUnlock(h);
	SetHandleSize(h, newSize);
	if (MemError() != noErr) {
		ReleaseResource(h);
		return -1;
	}

	HLock(h);
	p = (unsigned char *)(*h) + offset;
	BlockMove(p + (*p) + 1,
	          p + theString[0] + 1,
	          oldSize - offset - (long)(*p) - 1L);
	BlockMove(theString, p, (long)theString[0] + 1L);
	ChangedResource(h);
	WriteResource(h);
	HPurge(h);
	ReleaseResource(h);
	return ResError();
}

/******************* editspellnames (CODE 16 + 0x0118, 1526 B) ***************/
short editspellnames(void)
{
	DialogPtr win;
	short curitem = 10;
	short caste = 1;
	short level = 0;
	short i;

	if (customnames_ref == -1) {
		warn(126);
		return 0;
	}

	sound(3000);
	win = GetNewDialog(130, 0L, (WindowPtr)-1L);
	MoveWindow(win, GlobalLeft + 1, GlobalTop + 1, FALSE);
	ShowWindow(win);
	SetPort(win);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
	gCurrent = win;
	ForeColor(yellowColor);
	DrawDialog(win);
	BeginUpdate(win);
	EndUpdate(win);

	ForeColor(yellowColor);
	TextSize(16);
	GetIndString(tempstr, 131, caste + 5);
	DialogStr(33, tempstr);
	TextSize(12);

	GetDItem(win, 9, &itemType, &itemHandle, &itemRect);
	pict(130, itemRect);
	GetDItem(win, 2, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

	ForeColor(yellowColor);
	for (i = 0; i < 12; i++) {
		GetDItem(win, i + 10, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.top -= 1;
		upbutton(FALSE);
		GetIndString(tempstr, caste * 1000 + level, i + 1);
		DialogStr(i + 10, tempstr);
	}

	GetIndString(tempstr, -(caste * 1000 + level), 1);
	DialogStr(39, tempstr);
	RGBForeColor(&cyancolor);
	GetDItem(win, 10, &itemType, &itemHandle, &buttonrect);
	GetIText(itemHandle, tempstr);
	buttonrect.left -= 2;
	buttonrect.top -= 1;
	downbutton(FALSE);
	DialogStr(10, tempstr);

	for (;;) {
		SetPort(win);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 1 || itemHit == 32) {
			GetDItem(win, curitem, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			SetIndString(tempstr, caste * 1000 + level, curitem - 9);
			ploticon3(129, buttonrect);
			DisposDialog(win);
			return 0;
		}

		if (itemHit == 24 || itemHit == 25) {
			GetDItem(win, curitem, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			SetIndString(tempstr, caste * 1000 + level, curitem - 9);
			ploticon3(135, buttonrect);
			sound(141);
			if (itemHit == 24) caste--;
			else caste++;
			if (caste < 1) caste = 3;
			if (caste > 3) caste = 1;
			ForeColor(yellowColor);
			TextSize(16);
			GetIndString(tempstr, 131, caste + 5);
			DialogStr(33, tempstr);
			TextSize(12);
			ploticon3(136, buttonrect);
			goto refresh_list;
		} else if (itemHit > 1 && itemHit < 9) {
			GetDItem(win, 9, &itemType, &itemHandle, &itemRect);
			pict(130, itemRect);
			downbutton(FALSE);
			sound(137);
			GetDItem(win, curitem, &itemType, &itemHandle, &buttonrect);
			GetIText(itemHandle, tempstr);
			SetIndString(tempstr, caste * 1000 + level, curitem - 9);
			DialogStr(curitem, tempstr);
			level = itemHit - 2;
refresh_list:
			ForeColor(yellowColor);
			for (i = 0; i < 12; i++) {
				GetDItem(win, i + 10, &itemType, &itemHandle, &buttonrect);
				buttonrect.left -= 2;
				buttonrect.top -= 1;
				upbutton(FALSE);
				GetIndString(tempstr, caste * 1000 + level, i + 1);
				DialogStr(i + 10, tempstr);
			}
			GetIndString(tempstr, -(caste * 1000 + level), curitem - 9);
			DialogStr(39, tempstr);
			RGBForeColor(&cyancolor);
			GetDItem(win, curitem, &itemType, &itemHandle, &buttonrect);
			GetIText(itemHandle, tempstr);
			buttonrect.left -= 2;
			buttonrect.top -= 1;
			downbutton(FALSE);
			DialogStr(curitem, tempstr);
		}

		if (itemHit > 9 && itemHit < 22 && itemHit != curitem) {
			TextSize(12);
			ForeColor(yellowColor);
			GetDItem(win, curitem, &itemType, &itemHandle, &buttonrect);
			buttonrect.top -= 1;
			buttonrect.left -= 2;
			upbutton(FALSE);
			GetIText(itemHandle, tempstr);
			SetIndString(tempstr, caste * 1000 + level, curitem - 9);
			DialogStr(curitem, tempstr);

			curitem = itemHit;
			GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
			buttonrect.left -= 2;
			buttonrect.top -= 1;
			downbutton(FALSE);
			GetIndString(tempstr, -(caste * 1000 + level), itemHit - 9);
			DialogStr(39, tempstr);
			RGBForeColor(&cyancolor);
			GetIText(itemHandle, tempstr);
			GetIndString(tempstr, caste * 1000 + level, itemHit - 9);
			DialogStr(itemHit, tempstr);
			sound(144);
		}
	}
}

/******************* editracenames (CODE 16 + 0x070E, 660 B) *****************/
/* Updated in 5.1.5: supports 30 Race Names (STR# 129) and 30 Caste Names (STR# 131) via toggle item 65 */
short editracenames(void)
{
	DialogPtr win;
	short mode = 0;

	if (customnames_ref == -1) {
		warn(126);
		return 0;
	}

	sound(3000);
	win = GetNewDialog(172, 0L, (WindowPtr)-1L);
	gStop = 0;
	gCurrent = win;
	SetPort(win);
	BackPixPat(backpat);
	ForeColor(yellowColor);
	MoveWindow(win, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);
	DrawDialog(win);

	for (;;) {
		if (mode == 0)
			DialogStr(63, (StringPtr)"\pCurrent Race Names.");
		else
			DialogStr(63, (StringPtr)"\pCurrent Caste Names.");

		GetDItem(win, 63, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
		GetDItem(win, 64, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
		GetDItem(win, 65, &itemType, &itemHandle, &buttonrect);
		upbutton(FALSE);

		for (t = 3; t < 33; t++) {
			GetDItem(win, t, &itemType, &itemHandle, &itemRect);
			GetIndString(tempstr, mode * 2 + 129, t - 2);
			SetIText(itemHandle, tempstr);
		}
		BeginUpdate(win);
		EndUpdate(win);

		for (;;) {
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			if (itemHit == 65) break;
			if (itemHit == 1 || itemHit == 2) {
				for (t = 3; t < 33; t++) {
					GetDItem(win, t, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					SetIndString(tempstr, mode * 2 + 129, t - 2);
				}
				DisposDialog(win);
				return 0;
			}
		}

		for (t = 3; t < 33; t++) {
			GetDItem(win, t, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			SetIndString(tempstr, mode * 2 + 129, t - 2);
		}
		sound(141);
		mode = (mode == 0) ? 1 : 0;
	}
}

/******************* convertchars (CODE 16 + 0x0A94, 682 B) ******************/
void convertchars(void)
{
	short tohit_tbl[8];
	short i, j;
	Boolean had_invalid = FALSE;
	Boolean had_converted = FALSE;

	tohit_tbl[0] = 5;
	tohit_tbl[1] = 4;
	tohit_tbl[2] = 5;
	tohit_tbl[3] = 5;
	tohit_tbl[4] = 3;
	tohit_tbl[5] = 2;
	tohit_tbl[6] = 4;
	tohit_tbl[7] = 3;

	setspellsmenu();

	for (i = 0; i <= charnum; i++) {
		if ((unsigned char)c[i].ac > 220) {
			c[i].ac = 0;
		}
		for (j = c[i].numitems - 1; j >= 0; j--) {
			if (c[i].items[j].id != 0) {
				loaditem(c[i].items[j].id);
				if (item.icon == 0) {
					had_invalid = TRUE;
					dropitem(i, c[i].items[j].id, j, FALSE, TRUE);
				}
			}
		}

		if (c[i].version > 0) {
			c[i].version = -1;
			had_converted = TRUE;
			for (j = 0; j <= c[i].numitems; j++) {
				if (c[i].items[j].equip != 0) {
					removeitem(i, j, FALSE, TRUE);
				}
			}

			c[i].maglu = 0;
			c[i].magst = 0;
			c[i].movebonus = 0;
			c[i].damage = 0;
			c[i].ac = 0;
			if (c[i].caste >= 1 && c[i].caste <= 8) {
				c[i].tohit = (short)((unsigned char)c[i].level * tohit_tbl[c[i].caste - 1]);
			}

			if (c[i].spec[3] < 1) c[i].spec[3] = 1;
			if (c[i].spec[4] < 1) c[i].spec[4] = 1;
			if (c[i].spec[5] < 1) c[i].spec[5] = 1;
			if (c[i].spec[6] < 1) c[i].spec[6] = 1;
			if (c[i].spec[8] < 1) c[i].spec[8] = 1;
			if (c[i].spec[10] < 1) c[i].spec[10] = 1;

			if (c[i].de < 6) {
				c[i].ac -= (6 - c[i].de) * 2;
			} else if (c[i].de > 14) {
				c[i].ac -= (14 - c[i].de) * 2;
			}

			strength(c[i].st);
			c[i].damage += (char)damage;
			c[i].tohit += temp;

			characterl = c[i];
			if (getnumspells(characterl.spellcaste, characterl.caste, (unsigned char)characterl.level)) {
				flashmessage((StringPtr)"\pThis character may choose new spells at this time.", 0, 345, -1, 6000);
				spelllist(0, 0);
				flashmessage((StringPtr)"\p", 0, 345, -1, 0);
			}
			c[i] = characterl;

			for (j = 0; j <= c[i].numitems; j++) {
				wear(i, j, FALSE);
			}
		}
	}

	if (had_invalid) {
		flashmessage((StringPtr)"\pSome of these characters have invalid items.  Realmz has deleted those items. (Click)", 40, 50, 0, 5000);
	}
	if (had_converted) {
		flashmessage((StringPtr)"\pSome of these characters are of the old format.  Realmz has converted them to the new format. (Click)", 40, 50, 0, 6000);
	}
}
