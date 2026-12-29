/* Realmz 1.2.2 -- spelllist.c */

/****************************** spelllist (CODE 10 + 0x0862, 1690B) ****************************/
/* Spell selection dialog (1.2.2 spellselect.c) */
#ifdef REALMZ_UNIFIED_BUILD
short spelllist(lockflag)
#else
void spelllist(lockflag)
#endif
Boolean lockflag;
{
	short spelllevel, oldlevel;
	short oldhit, t;
	Rect light;
	DialogPtr spellwin;
	CharRecord lock;
	Boolean skiptest;

	sound(3000);
	oldlevel = 0;
	lock = characterl;
	spellwin = GetNewDialog(135, 0L, (WindowPtr)-1L);
	DrawDialog(spellwin);
	SetPort(spellwin);
	gCurrent = spellwin;
	ForeColor(yellowColor);
	DialogStr(34, "\p");
	ploticon3(characterl.portrait, itemRect);
	TextSize(20);
	TextFont(font);
	CtoPstr(characterl.name);
	DialogStr(33, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);
	TextSize(12);
	TextFont(0);

	for (t = 0; t < 7; t++)
		DialogNum(24 + t, characterl.pad3b[t]);

	spelllevel = 0;
	oldhit = 10;
	GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
	SetIText(itemHandle, "\p");
	pict(131, light);
	DialogStr(37, "\p");
	GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
	pict(130, itemRect);
	GetDItem(spellwin, 2, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

	gQuit = FALSE;
	light.top += 3;
	light.left = 152;
	light.right = 161;
	light.bottom = light.top + 9;
	DialogStr(36, "\p");

	for (t = 0; t < 12; t++) {
		GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.top--;
		if (characterl.spellbook[spelllevel][t]) {
			DrawPicture(picLightGreen, &light);
			downbutton(FALSE);
			if (lockflag)
				DrawPicture(picLightRed, &light);
		} else {
			upbutton(FALSE);
			ForeColor(yellowColor);
		}
		GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, t + 1);
		DialogStr(10 + t, tempstr);
		light.top += 17;
		light.bottom += 17;
	}

	while (!gQuit) {
over:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(spellwin, itemHit, &itemType, &itemHandle, &buttonrect);
		if ((itemHit == 1) || (itemHit == 32)) {
			for (t = 0; t < 7; t++) {
				if (characterl.pad3b[t]) {
					sound(6000);
					goto over;
				}
			}
			ploticon3(129, buttonrect);
			goto out;
		}
		if ((itemHit < 9) && (itemHit > 1)) {
			GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
			pict(130, itemRect);
			downbutton(FALSE);
			sound(137);
			spelllevel = itemHit - 2;
			GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
			pict(131, light);
			light.top += 2;
			light.bottom = light.top + 9;
			light.left = 152;
			light.right = 161;
			ForeColor(yellowColor);
			for (t = 0; t < 12; t++) {
				GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
				buttonrect.left -= 2;
				buttonrect.top--;
				if (characterl.spellbook[spelllevel][t])
					downbutton(FALSE);
				else {
					upbutton(FALSE);
					ForeColor(yellowColor);
				}
				if ((lock.spellbook[spelllevel][t]) && (lockflag))
					DrawPicture(picLightRed, &light);
				else if (characterl.spellbook[spelllevel][t])
					DrawPicture(picLightGreen, &light);
				light.top += 17;
				light.bottom += 17;
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, t + 1);
				DialogStr(10 + t, tempstr);
			}
		}
		if ((itemHit > 9) && (itemHit < 22)) {
			GetIText(itemHandle, tempstr);
			skiptest = FALSE;
			if (((!lock.spellbook[spelllevel][itemHit - 10]) &&
				(characterl.spellbook[spelllevel][itemHit - 10]) && (lockflag)) ||
				((!lockflag) && (characterl.spellbook[spelllevel][itemHit - 10]))) {
				buttonrect.left -= 2;
				buttonrect.top--;
				upbutton(FALSE);
				ForeColor(yellowColor);
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				sound(144);
				light.top = 85 + (itemHit - 10) * 17;
				light.left = 152;
				light.right = 161;
				light.bottom = light.top + 9;
				DrawPicture(picLightYellow, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 0;
				characterl.pad3b[spelllevel]++;
				DialogNum(24 + spelllevel, characterl.pad3b[spelllevel]);
				skiptest = TRUE;
			}
			if ((characterl.spellbook[spelllevel][itemHit - 10] == 0) &&
				(characterl.pad3b[spelllevel] > 0) && (!skiptest)) {
				buttonrect.left -= 2;
				buttonrect.top--;
				downbutton(FALSE);
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				ForeColor(yellowColor);
				sound(145);
				light.top = 85 + (itemHit - 10) * 17;
				light.bottom = light.top + 9;
				light.left = 152;
				light.right = 161;
				DrawPicture(picLightGreen, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 1;
				characterl.pad3b[spelllevel]--;
				DialogNum(24 + spelllevel, characterl.pad3b[spelllevel]);
			}
		}
	}
out:
	DisposDialog(spellwin);
}
