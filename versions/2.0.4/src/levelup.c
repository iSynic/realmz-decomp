/* Realmz 2.0.4 -- levelup.c */

/****************************** levelup (CODE 06 + 0x30F4, 1984B) ***************************/
/* Advance `character` by one level. If `mode` == 0, play fanfare and show DLOG 150. */
short levelup(character, mode)
char character;
char mode;
{
	DialogPtr levelup;
	Boolean alive = 1;
	short temp;
	char tohit, spellpoints, stamina, magres;

	if (!mode) sound(3002);
	c[character].level++;
	characterl = c[character];
	spellpoints = tohit = 0;
	needupdate = 1;
	templong = characterl.age;
	templong = templong / 365;

	/********** award caste-specific bonuses, attacks, and spells **********/
	switch (characterl.caste) {
		case 1: /* Fighter */
			tohit = 5;
			characterl.missile += Rand(4);
			characterl.dodge++;
			characterl.spec[2] += randrange(0, 1);
			switch (characterl.level) {
				case 5: characterl.normattacks++; break;
				case 10: characterl.normattacks++; break;
				case 15: characterl.normattacks++; break;
				case 20: characterl.normattacks++; break;
			}
			break;
		case 2: /* Martial Artist */
			tohit = 4;
			characterl.missile += Rand(3);
			characterl.f1ef += 2;
			characterl.dodge++;
			characterl.spec[2] += randrange(0, 2);
			switch (characterl.level) {
				case 4: characterl.normattacks++; break;
				case 5:
					if (characterl.condition[15] > 0) characterl.condition[15] = -1;
					else characterl.condition[15]--;
					break;
				case 7: characterl.normattacks++; break;
				case 10:
					if (characterl.condition[14] > 0) characterl.condition[14] = -1;
					else characterl.condition[14]--;
					break;
				case 11: characterl.normattacks++; break;
				case 15:
					characterl.normattacks++;
					if (characterl.condition[10] > 0) characterl.condition[10] = -1;
					else characterl.condition[10]--;
					break;
				case 19: characterl.normattacks++; break;
				case 23: characterl.normattacks++; break;
			}
			break;
		case 3: /* Crusader */
			tohit = 5;
			characterl.dodge++;
			characterl.spec[2] += randrange(0, 1);
			if (characterl.level > 6) spellpoints = characterl.level + Rand(characterl.wi + 3);
			addspells(3, characterl.level);
			switch (characterl.level) {
				case 6: characterl.normattacks++; break;
				case 12: characterl.normattacks++; break;
				case 18: characterl.normattacks++; break;
				case 24: characterl.normattacks++; break;
			}
			break;
		case 4: /* Archer */
			tohit = 5;
			characterl.spec[2] += randrange(0, 1);
			characterl.dodge++;
			characterl.missile += Rand(6) + 1;
			switch (characterl.level) {
				case 5: characterl.normattacks++; break;
				case 11: characterl.normattacks++; break;
				case 17: characterl.normattacks++; break;
				case 23: characterl.normattacks++; break;
			}
			break;
		case 5: /* Rogue */
			tohit = 3;
			characterl.dodge++;
			characterl.missile += Rand(4);
			break;
		case 6: /* Sorcerer */
			tohit = 2;
			characterl.missile += Rand(2);
			addspells(6, characterl.level);
			spellpoints = characterl.level + Rand(characterl.in + (characterl.wi / 2));
			break;
		case 7: /* Priest */
			tohit = 4;
			addspells(7, characterl.level);
			spellpoints = characterl.level + Rand(characterl.wi + (characterl.in / 2));
			break;
		case 8: /* Enchanter */
			tohit = 3;
			characterl.missile += Rand(2);
			addspells(8, characterl.level);
			spellpoints = characterl.level + Rand(characterl.wi + (characterl.in / 2));
			break;
	}

	characterl.tohit += tohit;
	characterl.spellpoints += spellpoints;
	characterl.spellpointsmax += spellpoints;

	/********** roll stamina gain + Constitution bonuses **********/
	temp = 10;
	if (characterl.caste == 8 || characterl.caste == 6) temp = 4;
	if (characterl.caste == 4 || characterl.caste == 7) temp = 8;
	if (characterl.caste == 5 || characterl.caste == 2) temp = 6;
	stamina = Rand(temp);
	if (characterl.co > 15) stamina++;
	if (characterl.co > 16) stamina++;
	if (characterl.co > 17 && characterl.caste != 8 && characterl.caste != 6) stamina++;
	if (characterl.co > 18 && characterl.caste < 5) {
		stamina += characterl.co - 18;
	}
	characterl.stamina += stamina;
	characterl.staminamax += stamina;

	/********** roll magic resistance increase **********/
	temp = characterl.wi + characterl.in + characterl.co;
	magres = (Rand(100) <= temp);
	characterl.magres += magres;

	/********** display level-up summary dialog (DLOG 150) **********/
	if (!mode) {
		levelup = GetNewDialog(150, 0L, (WindowPtr)-1L);
		MoveWindow(levelup, GlobalLeft + 18, GlobalTop + 44, 0);
		ShowWindow(levelup);
		SetPort(levelup);
		gCurrent = levelup;
		TextFace(bold);
		TextFont(font);
		TextSize(16);
		ForeColor(yellowColor);
		DrawDialog(levelup);
		BeginUpdate(levelup);
		EndUpdate(levelup);
		GetDItem(levelup, 2, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.portrait, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		DialogStr(4, characterl.name);
		PtoCstr((StringPtr)characterl.name);
		DialogNum(5, stamina);
		DialogNum(6, spellpoints);
		DialogNum(7, magres);
		DialogNum(8, 5);
		if (characterl.normattacks > 8) characterl.normattacks = 8;
#ifdef REALMZ_UNIFIED_BUILD
		switch (characterl.normattacks) {
			case 0: DialogStr(9, "\p0 / 1"); break;
			case 1: DialogStr(9, "\p1 / 2"); break;
			case 2: DialogStr(9, "\p1 / 1"); break;
			case 3: DialogStr(9, "\p3 / 2"); break;
			case 4: DialogStr(9, "\p2 / 1"); break;
			case 5: DialogStr(9, "\p5 / 2"); break;
			case 6: DialogStr(9, "\p3 / 1"); break;
			case 7: DialogStr(9, "\p7 / 2"); break;
			case 8: DialogStr(9, "\p4 / 1"); break;
		}
#else
		switch (characterl.normattacks) {
			case 0: DialogStr(9, "0 / 1"); break;
			case 1: DialogStr(9, "1 / 2"); break;
			case 2: DialogStr(9, "1 / 1"); break;
			case 3: DialogStr(9, "3 / 2"); break;
			case 4: DialogStr(9, "2 / 1"); break;
			case 5: DialogStr(9, "5 / 2"); break;
			case 6: DialogStr(9, "3 / 1"); break;
			case 7: DialogStr(9, "7 / 2"); break;
			case 8: DialogStr(9, "4 / 1"); break;
		}
#endif
	}

	characterl.dodge++;
	updatespec(characterl.caste, 0);

	if (!mode) {
		FlushEvents(everyEvent, 0);
#ifdef REALMZ_UNIFIED_BUILD
		if (!alive) flashmessage("\pThis character has died of old age!", 30, 100, 0, 612);
#else
		if (!alive) flashmessage("This character has died of old age!", 30, 100, 0, 612);
#endif
		else ModalDialog(0L, &itemHit);
		DisposDialog(levelup);
	}

	c[character] = characterl;
	if (!mode) savechar(character, 0);
	return alive;
}
