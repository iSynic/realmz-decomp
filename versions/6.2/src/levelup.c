/* Realmz 5.1.5 -- levelup.c */

/****************************** levelup (CODE 06 + 0x4C4E, 1412B) ***************************/
/* Advance `character` by one level. Data-driven in 5.1.5 via load_race_caste_515(). */
short levelup(character, mode)
char character;
char mode;
{
	DialogPtr levelup;
	short tohit, spellpoints, stamina, co_bonus, magres;
	short i;
	short *c_cond_lvl;

	if (!mode) sound(3002);
	if (c[character].level > 6) {
		if (!checkreg_515()) {
			warn(40);
			return 0;
		}
	}
	c[character].level++;
	characterl = c[character];
	spellpoints = 0;
	needupdate = 1;

	/* Added in 6.1.2: unregistered piracy check on level-up */
	if (Rand(100) < 15) {
		if (!checkreg_515() && currentscenario > 10) scratch(452);
	}

	load_race_caste_515(c[character].race, c[character].caste);

	characterl.normattacks = *(short *)(caste_rec_515 + 0x104) + *(short *)(race_rec_515 + 0xCC);
	for (i = 0; i < 10; i++) {
		if (caste_rec_515[0x1AA + i] != 0 && (char)caste_rec_515[0x1AA + i] <= characterl.level) {
			characterl.normattacks++;
		}
	}

	c_cond_lvl = (short *)(caste_rec_515 + 0x84);
	for (i = 0; i < 40; i++) {
		if (c_cond_lvl[i] == characterl.level) {
			if (characterl.condition[i] < 0) characterl.condition[i]--;
			else characterl.condition[i] = -1;
		}
	}

	if (characterl.normattacks > *(short *)(race_rec_515 + 0xCE) * 2) {
		characterl.normattacks = *(short *)(race_rec_515 + 0xCE) * 2;
	}

	tohit = *(short *)(caste_rec_515 + 0xE6);
	characterl.tohit += tohit;
	characterl.dodge += *(short *)(caste_rec_515 + 0xE2);
	characterl.spec[0] += *(short *)(caste_rec_515 + 0xEE);
	if (*(short *)(caste_rec_515 + 0xEA) != 0) {
		characterl.missile += Rand(*(short *)(caste_rec_515 + 0xEA));
	}

	/* Added in 6.1.2: ensure spellcaste is populated from caste record */
	if (*(short *)(caste_rec_515 + 0x56) != 0)
		characterl.spellcaste = 1;
	else if (*(short *)(caste_rec_515 + 0x5C) != 0)
		characterl.spellcaste = 2;
	else if (*(short *)(caste_rec_515 + 0x62) != 0)
		characterl.spellcaste = 3;

	if (characterl.spellcaste == 1) {
		if (characterl.level >= *(short *)(caste_rec_515 + 0x56) && characterl.level > 1) {
			spellpoints = characterl.level + Rand(characterl.in + (characterl.wi / 2));
		}
	} else if (characterl.spellcaste == 2) {
		if (characterl.level >= *(short *)(caste_rec_515 + 0x5C) && characterl.level > 1) {
			spellpoints = characterl.level + Rand(characterl.wi + (characterl.in / 2));
		}
	} else if (characterl.spellcaste == 3) {
		if (characterl.level >= *(short *)(caste_rec_515 + 0x62) && characterl.level > 1) {
			spellpoints = characterl.level + Rand(characterl.wi + (characterl.in / 2));
		}
	}
	characterl.spellpoints += spellpoints;
	characterl.spellpointsmax += spellpoints;

	stamina = Rand(*(short *)(caste_rec_515 + 0xDA));
	co_bonus = 0;
	if (characterl.co > 16) {
		co_bonus = characterl.co - 16;
		if (co_bonus > *(short *)(caste_rec_515 + 0x102)) {
			co_bonus = *(short *)(caste_rec_515 + 0x102);
		}
	}
	characterl.stamina += stamina + co_bonus;
	characterl.staminamax += stamina + co_bonus;

	magres = (Rand(100) <= (characterl.wi + characterl.in + characterl.co)) ? 1 : 0;
	characterl.magres += magres;

	/********** display level-up summary dialog (DLOG 150) **********/
	if (!mode) {
		levelup = GetNewDialog(150, 0L, (WindowPtr)-1L);
		SetPort(levelup);
		BackPixPat(gBackPat);
		MoveWindow(levelup, GlobalLeft + 18, GlobalTop + 44, 0);
		ShowWindow(levelup);
		EraseRect(&thePort->portRect);
		gCurrent = levelup;
		TextFace(bold);
		TextFont(font);
		TextSize(16);
		ForeColor(yellowColor);
		DrawDialog(levelup);
		BeginUpdate(levelup);
		EndUpdate(levelup);
		GetDItem(levelup, 2, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
		ForeColor(yellowColor);
		CtoPstr(characterl.name);
		DialogStr(4, characterl.name);
		PtoCstr((StringPtr)characterl.name);
		DialogNum(5, stamina + co_bonus);
		DialogNum(6, spellpoints);
		DialogNum(7, magres);
		DialogNum(8, tohit);
		if (characterl.normattacks > 12) characterl.normattacks = 12;
#ifdef REALMZ_UNIFIED_BUILD
		switch (characterl.normattacks) {
			case 0: DialogStr(9, "\p0   1"); break;
			case 1: DialogStr(9, "\p1   2"); break;
			case 2: DialogStr(9, "\p1   1"); break;
			case 3: DialogStr(9, "\p3   2"); break;
			case 4: DialogStr(9, "\p2   1"); break;
			case 5: DialogStr(9, "\p5   2"); break;
			case 6: DialogStr(9, "\p3   1"); break;
			case 7: DialogStr(9, "\p7   2"); break;
			case 8: DialogStr(9, "\p4   1"); break;
			case 9: DialogStr(9, "\p9   2"); break;
			case 10: DialogStr(9, "\p5   1"); break;
			case 11: DialogStr(9, "\p11  2"); break;
			case 12: DialogStr(9, "\p6   1"); break;
		}
#else
		switch (characterl.normattacks) {
			case 0: DialogStr(9, "0   1"); break;
			case 1: DialogStr(9, "1   2"); break;
			case 2: DialogStr(9, "1   1"); break;
			case 3: DialogStr(9, "3   2"); break;
			case 4: DialogStr(9, "2   1"); break;
			case 5: DialogStr(9, "5   2"); break;
			case 6: DialogStr(9, "3   1"); break;
			case 7: DialogStr(9, "7   2"); break;
			case 8: DialogStr(9, "4   1"); break;
			case 9: DialogStr(9, "9   2"); break;
			case 10: DialogStr(9, "5   1"); break;
			case 11: DialogStr(9, "11  2"); break;
			case 12: DialogStr(9, "6   1"); break;
		}
#endif
	}

	updatespec(characterl.caste, 0);

	if (!mode) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		DisposDialog(levelup);
	}

	c[character] = characterl;
	return 1;
}
