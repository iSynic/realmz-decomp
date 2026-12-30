/* Realmz 6.1.2 -- spellselect.c */

/****************************** Spellselect (0xA00775A8, 2336B) ****************************/
/* Spell Selection Dialog (DLOG 135): lets a character choose known spells across levels 1-7. */
short Spellselect(void)
{
	short cost[7] = { 1, 3, 6, 10, 15, 21, 28 };
	short points, maxlvl;
	short spelllevel, oldlevel;
	short t, tt, definelevel, definespell;
	Rect light;
	DialogPtr spellwin;
	CharRecord lock;
	Boolean skiptest;

	sound(3000);
	points = getnumspells(characterl.spellcaste, characterl.caste, characterl.level);
	oldlevel = 0;
	lock = characterl;
	maxlvl = *(short *)(caste_rec_515 + 0x58) + *(short *)(caste_rec_515 + 0x5E) + *(short *)(caste_rec_515 + 0x64);

	spellwin = GetNewDialog(135, 0L, (WindowPtr)-1L);
	MoveWindow(spellwin, GlobalLeft + 1, GlobalTop + 1, FALSE);
	ShowWindow(spellwin);
	SetPort(spellwin);
	BackPixPat(base);
	EraseRect(&thePort->portRect);
	gCurrent = spellwin;
	ForeColor(yellowColor);
	DrawDialog(spellwin);
	BeginUpdate(spellwin);
	EndUpdate(spellwin);

	GetDItem(spellwin, 34, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);

	ForeColor(yellowColor);
	TextSize(20);
	TextFont(font);
	CtoPstr(characterl.name);
	DialogStr(33, (StringPtr)characterl.name);
	PtoCstr((StringPtr)characterl.name);
	TextSize(12);
	TextFont(defaultfont);

	for (t = 0; t < 7; t++) DialogNum(24 + t, cost[t]);

	spelllevel = 0;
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
	DialogStr(36, (StringPtr)"\p");

	for (t = 0; t < 12; t++) {
		GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.top--;
		if (characterl.spellbook[spelllevel][t]) {
			DrawPicture(on, &light);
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

	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < 12; tt++) {
			if (characterl.spellbook[t][tt] && ((points - cost[t]) > -1)) {
				points -= cost[t];
			} else if (characterl.spellbook[t][tt]) {
				characterl.spellbook[t][tt] = 0;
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
			if (points) {
				if (!question(17)) goto over;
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
				if (characterl.spellbook[spelllevel][t]) {
					downbutton(FALSE);
					DrawPicture(on, &light);
				} else {
					upbutton(FALSE);
					ForeColor(yellowColor);
				}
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

			if (((!lock.spellbook[spelllevel][itemHit - 10]) && (characterl.spellbook[spelllevel][itemHit - 10])) ||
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
				DrawPicture(non, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 0;
				points += cost[spelllevel];
				DialogNum(40, points);
				characterl.pad3b[spelllevel]++;
				skiptest = TRUE;
			}
			if ((characterl.spellbook[spelllevel][itemHit - 10] == 0) && (points >= cost[spelllevel]) && (!skiptest)) {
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
				DrawPicture(on, &light);
				points -= cost[spelllevel];
				DialogNum(40, points);
				characterl.spellbook[spelllevel][itemHit - 10] = 1;
				characterl.pad3b[spelllevel]--;
			}
		}
	}

out:
	characterl.has_spec_spell[0] = characterl.has_spec_spell[1] = characterl.has_spec_spell[2] = 0;
	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < 12; tt++) {
			if (characterl.spellbook[t][tt]) {
				loadspell(characterl.spellcaste - 1, t, tt);
				if (spellinfo[25] == 57) characterl.has_spec_spell[0] = 1;
				if (spellinfo[25] == 48) characterl.has_spec_spell[1] = 1;
				if (spellinfo[25] == 63) characterl.has_spec_spell[2] = 1;
			}
		}
	}

	for (t = 0; t < 10; t++) {
		definelevel = characterl.quickspell_515[t][1];
		definespell = characterl.quickspell_515[t][2];
		if (!characterl.spellbook[definelevel][definespell]) {
			characterl.quickspell_515[t][0] = 0;
			characterl.quickspell_515[t][1] = 0;
			characterl.quickspell_515[t][2] = 0;
			characterl.quickspell_515[t][3] = 0;
		}
	}

	DisposDialog(spellwin);
	return 0;
}
