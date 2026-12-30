/* Realmz 5.1.5 -- spelllist.c */

/****************************** spelllist (CODE 10 + 0x23AC, 2104B) ****************************/
/* Changed in 5.1.5: uses characterl.spellcaste, maxlvl from caste_rec_515, updates has_spec_spell & quickspell. */
#ifdef REALMZ_UNIFIED_BUILD
short spelllist(lockflag)
#else
void spelllist(lockflag)
#endif
Boolean lockflag;
{
	short cost[7] = { 1, 3, 6, 10, 15, 21, 28 };
	short points, maxlvl;
	short spelllevel, oldlevel;
	short oldhit, t;
	Rect light;
	DialogPtr spellwin;
	CharRecord lock;
	Boolean skiptest;

	sound(3000);
	points = getnumspells(characterl.caste, characterl.spellcaste, characterl.level);
	oldlevel = 0;
	lock = characterl;
	maxlvl = *(short *)(caste_rec_515 + 0x58) + *(short *)(caste_rec_515 + 0x5E) + *(short *)(caste_rec_515 + 0x64);
	spellwin = GetNewDialog(135, 0L, (WindowPtr)-1L);
	MoveWindow(spellwin, winx + 1, winy + 1, FALSE);
	ShowWindow(spellwin);
	SetPort(spellwin);
	/* Added in 3.3: fill background pixpat */
	BackPixPat(greyppat);
	EraseRect(&thePort->portRect);
	gCurrent = spellwin;
	ForeColor(yellowColor);
	DrawDialog(spellwin);
	BeginUpdate(spellwin);
	EndUpdate(spellwin);
	GetDItem(spellwin, 34, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
	TextSize(20);
	TextFont(font);
	CtoPstr(characterl.name);
	DialogStr(33, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);
	TextSize(12);
	TextFont(defaultfont);

	for (t = 0; t < 7; t++)
		DialogNum(24 + t, cost[t]);

	spelllevel = 0;
	oldhit = 10;
	GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
	pict(131, light);
	GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
	pict(130, itemRect);
	GetDItem(spellwin, 2, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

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
		} else {
			upbutton(FALSE);
			ForeColor(yellowColor);
		}
		GetIndString(tempstr, 1000 * characterl.spellcaste + spelllevel, t + 1);
		DialogStr(10 + t, tempstr);
		light.top += 17;
		light.bottom += 17;
	}

	/* Added in 4.1.2: deduct already-known spells from point pool */
	for (t = 0; t < 7; t++) {
		for (oldhit = 0; oldhit < 12; oldhit++) {
			if ((characterl.spellbook[t][oldhit]) && (points - cost[t] >= 0)) {
				points -= cost[t];
			} else if (characterl.spellbook[t][oldhit]) {
				characterl.spellbook[t][oldhit] = 0;
			}
		}
	}
	DialogNum(40, points);

	for (;;) {
over:
		SetPort(spellwin);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(spellwin, itemHit, &itemType, &itemHandle, &buttonrect);
		if ((itemHit == 1) || (itemHit == 32)) {
			if (points != 0) {
				if (!question(17))
					goto over;
			}
			ploticon3(129, buttonrect);
			goto out;
		}
		if ((itemHit < 9) && (itemHit > 1)) {
			if (itemHit - 1 > maxlvl) {
				warn(74);
				goto over;
			}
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
				if (characterl.spellbook[spelllevel][t])
					DrawPicture(picLightGreen, &light);
				light.top += 17;
				light.bottom += 17;
				GetIndString(tempstr, 1000 * characterl.spellcaste + spelllevel, t + 1);
				DialogStr(10 + t, tempstr);
			}
		}
		if ((itemHit > 9) && (itemHit < 22)) {
			ForeColor(yellowColor);
			GetIndString(tempstr, -(1000 * characterl.spellcaste + spelllevel), itemHit - 9);
			DialogStr(39, tempstr);
			GetIText(itemHandle, tempstr);
			skiptest = FALSE;
			if (((!lock.spellbook[spelllevel][itemHit - 10]) &&
				(characterl.spellbook[spelllevel][itemHit - 10])) ||
				(characterl.spellbook[spelllevel][itemHit - 10])) {
				buttonrect.left -= 2;
				buttonrect.top--;
				upbutton(FALSE);
				ForeColor(yellowColor);
				GetIndString(tempstr, 1000 * characterl.spellcaste + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				sound(144);
				light.top = 204 + (itemHit - 10) * 17;
				light.left = 152;
				light.right = 161;
				light.bottom = light.top + 9;
				DrawPicture(picLightYellow, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 0;
				points += cost[spelllevel];
				DialogNum(40, points);
				characterl.pad3b[spelllevel]++;
				skiptest = TRUE;
			}
			if ((characterl.spellbook[spelllevel][itemHit - 10] == 0) &&
				(points >= cost[spelllevel]) && (!skiptest)) {
				buttonrect.left -= 2;
				buttonrect.top--;
				downbutton(FALSE);
				GetIndString(tempstr, 1000 * characterl.spellcaste + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				ForeColor(yellowColor);
				sound(145);
				light.top = 204 + (itemHit - 10) * 17;
				light.bottom = light.top + 9;
				light.left = 152;
				light.right = 161;
				DrawPicture(picLightGreen, &light);
				points -= cost[spelllevel];
				DialogNum(40, points);
				characterl.spellbook[spelllevel][itemHit - 10] = 1;
				characterl.pad3b[spelllevel]--;
			}
		}
	}
out:
	characterl.has_spec_spell[0] = 0;
	characterl.has_spec_spell[1] = 0;
	characterl.has_spec_spell[2] = 0;
	for (t = 0; t < 7; t++) {
		for (oldhit = 0; oldhit < 12; oldhit++) {
			if (characterl.spellbook[t][oldhit]) {
				loadspell(characterl.spellcaste - 1, t, oldhit);
				if (spellinfo[25] == 57) characterl.has_spec_spell[0] = 1;
				if (spellinfo[25] == 48) characterl.has_spec_spell[1] = 1;
				if (spellinfo[25] == 63) characterl.has_spec_spell[2] = 1;
			}
		}
	}
	for (t = 0; t < 10; t++) {
		if (!characterl.spellbook[characterl.quickspell_515[t][1]][characterl.quickspell_515[t][2]]) {
			characterl.quickspell_515[t][0] = 0;
			characterl.quickspell_515[t][1] = 0;
			characterl.quickspell_515[t][2] = 0;
			characterl.quickspell_515[t][3] = 0;
		}
	}
	DisposDialog(spellwin);
#ifdef REALMZ_UNIFIED_BUILD
	return 0;
#endif
}
