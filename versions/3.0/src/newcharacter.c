/* Realmz 3.3 -- newcharacter.c */

/****************************** newcharacter (CODE 8 + 0x0A42, 3244B) ********************/
/* Interactive character stat roller dialog (race/caste tables, saves, levelup). */
void newcharacter(register short level)
{
#ifdef REALMZ_UNIFIED_BUILD
	char racebonus[9][7] = {
		{  0,   0,   0,   0,   0,   0,   0},
		{  0,   0,   0,   1,   0,  -2,   0},
		{ -1,   0,   0,   1,  -1,   1,   0},
		{  2,  -1,   0,  -1,   1,  -2,   0},
		{ -1,   0,   0,   1,   0,   0,   2},
		{  0,   1,   0,  -1,   0,   0,   0},
		{  1,   0,   0,  -1,   1,  -1,   0},
		{  0,   0,   0,   1,   0,   0,  -1},
		{  1,   0,   0,  -1,   1,  -1,  -1}
	};
	char castesave[5][8] = {
		{ 45,  50,  50,  55,  55,  40,  35,  50},
		{ 50,  45,  45,  55,  55,  60,  45,  50},
		{ 60,  40,  35,  40,  55,  60,  65,  50},
		{ 55,  45,  45,  45,  55,  65,  65,  50},
		{ 55,  40,  35,  40,  55,  65,  65,  50}
	};
	char castemin[8][7] = {
		{  9,   5,   6,   6,   7,   6,   0},
		{ 15,   6,  15,  15,  11,   6,   0},
		{ 12,   9,  13,   6,   9,  17,   0},
		{ 13,  13,  14,   6,  14,   6,   0},
		{  6,   6,   5,   9,   5,   5,   7},
		{  5,   9,   6,   6,   5,   6,   0},
		{  6,   6,   9,   5,   5,   6,   0},
		{  5,   9,   6,   6,   5,   6,   0}
	};
	char racemin[9][7] = {
		{  6,   5,   5,   5,   5,   5,   3},
		{  5,   8,   5,   7,   5,   8,   3},
		{  5,   8,   5,   7,   5,   8,   3},
		{  9,   5,   5,   5,  15,   5,   3},
		{  6,   6,   5,   8,  15,   5,   8},
		{  6,   7,   5,   5,   8,   5,   3},
		{  8,   5,   5,   5,  12,   5,   3},
		{  5,   4,   5,   5,   5,   5,   3},
		{  6,   5,   5,   5,  13,   5,   3}
	};
#else
	char racebonus[9][7] = {
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0}
	};
	char castesave[5][8] = {
		{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0}
	};
	char castemin[8][7] = {
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0}
	};
	char racemin[9][7] = {
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0}
	};
#endif
	register short i, staminadice;
	register char statval;

	for (i = 0; i < 7; i++) {
		characterl.pad3b[i] = 0;
		for (tt = 0; tt < 12; tt++) characterl.spellbook[i][tt] = 0;
	}
	for (i = 0; i < 15; i++) (&characterl.f1f1)[i] = 0;
	for (i = 0; i < 20; i++) characterl.armor[i] = 0;
	for (i = 0; i < 40; i++) characterl.condition[i] = 0;
	for (tt = 0; tt < 12; tt++) characterl.special[tt] = 0;
	for (i = 0; i < 30; i++) {
		characterl.items[i].equip = 0;
		characterl.items[i].ident = 0;
		characterl.items[i].id = characterl.items[i].charge = 0;
	}

	characterl.weaponsound = characterl.gender * 8 + 30;
	gGeneration = GetNewDialog(128, 0L, (WindowPtr)-1L);
	MoveWindow(gGeneration, GlobalLeft + 12, GlobalTop + 15, 0);
	ShowWindow(gGeneration);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(gGeneration);
#endif
	DialogStr(15, "\p");
	pict(154, itemRect);
	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste);

	for (;;) {
		characterl.spellpointsmax = 0;
		characterl.pad3b[0] = 0;
		characterl.pad0c = 0;
		characterl.numitems = 0;
		characterl.nohands = 0;
		characterl.missile = 0;
		characterl.magres = 0;
		characterl.inbattle = 1;
		characterl.level = 1;
		characterl.f1ef = 2;
		characterl.pad3b_odd = 2;
		characterl.normattacks = 2;
		getexp(level + 1, characterl.caste, -1);

		for (i = 0; i < 8; i++) {
			characterl.special[i] = 0;
			characterl.save[i] = 0;
		}
		characterl.damage = 0;
		characterl.magres = 0;
		characterl.tohit = 0;
		characterl.money[2] = 0;
		characterl.money[1] = 0;
		characterl.load = Rand(150);
		characterl.money[0] = characterl.load;

		for (i = 0; i < 7; i++) {
			temp = racemin[characterl.race - 1][i];
			if (temp < castemin[characterl.caste - 1][i])
				temp = castemin[characterl.caste - 1][i];
			statval = racebonus[characterl.race - 1][i] + randrange(temp, 18);
			/* Changed in 3.3: explicit switch instead of pointer increment */
			switch (i) {
				case 0: characterl.st = statval; break;
				case 1: characterl.in = statval; break;
				case 2: characterl.wi = statval; break;
				case 3: characterl.de = statval; break;
				case 4: characterl.co = statval; break;
				case 5: characterl.lu = statval; break;
				case 6: characterl.ch = statval; break;
			}
		}
		/* Added in 3.3: sanity check on strength > 25 */
		if (characterl.st > 25) {
			warn(111);
			exit(0);
		}

		if (characterl.gender == 2) {
			characterl.st--;
			characterl.de++;
		} else {
			characterl.st++;
			characterl.de--;
		}

		if (Rand(100) > 70) characterl.special[randrange(0, 7)]++;
		if (Rand(100) > 85) characterl.special[randrange(0, 7)]++;
		if (Rand(100) > 92) characterl.special[randrange(0, 7)]++;

		staminadice = 10;
		if ((characterl.caste == 8) || (characterl.caste == 6)) staminadice = 4;
		if ((characterl.caste == 4) || (characterl.caste == 7)) staminadice = 8;
		if ((characterl.caste == 5) || (characterl.caste == 2)) staminadice = 6;
		characterl.staminamax = Rand(staminadice);
		if (characterl.co > 15) characterl.staminamax++;
		if (characterl.co > 16) characterl.staminamax++;
		if ((characterl.co > 17) && (characterl.caste != 8) && (characterl.caste != 6))
			characterl.staminamax++;
		if ((characterl.co > 18) && (characterl.caste < 5))
			characterl.staminamax += characterl.co - 18;

		strength(characterl.st);
		characterl.damage += damage;
		characterl.tohit += temp;
		characterl.magres = (characterl.wi + characterl.in) / 10;
		if (characterl.caste > 5) characterl.magres *= 2;

		characterl.ac = 20;
		if (characterl.de < 6) characterl.ac = 26 - characterl.de;
		else if (characterl.de > 14) characterl.ac = 34 - characterl.de;
		characterl.dodge = characterl.de * 2;

		/* Changed in 3.3: wider starting age ranges */
		switch (characterl.race) {
			case 1:
				characterl.age = randrange(15, 45);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				break;
			case 2:
				characterl.magres += 3;
				characterl.age = randrange(75, 200);
				for (i = 0; i < level; i++) characterl.age += Rand(24);
				characterl.save[0] += 25;
				characterl.save[2] -= 10;
				break;
			case 3:
				characterl.missile += 5;
				characterl.pad0c = -5;
				characterl.magres += 3;
				characterl.age = randrange(75, 200);
				for (i = 0; i < level; i++) characterl.age += Rand(24);
				characterl.save[0] += 25;
				characterl.save[2] -= 5;
				characterl.save[4] -= 5;
				break;
			case 4:
				characterl.missile = -5;
				characterl.pad0c = 10;
				characterl.age = randrange(15, 40);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				characterl.save[0] -= 10;
				characterl.save[1] += 5;
				characterl.save[2] += 5;
				characterl.save[4] += 5;
				characterl.save[6] -= 5;
				break;
			case 5:
				characterl.missile += 10;
				characterl.pad0c = -10;
				characterl.magres += 6;
				characterl.age = randrange(25, 90);
				for (i = 0; i < level; i++) characterl.age += Rand(6);
				characterl.save[2] += 10;
				characterl.save[6] += 5;
				break;
			case 6:
				characterl.missile -= 5;
				characterl.pad0c = 5;
				characterl.magres += 4;
				characterl.age = randrange(80, 155);
				for (i = 0; i < level; i++) characterl.age += Rand(10);
				characterl.save[2] += 10;
				characterl.save[3] -= 10;
				characterl.save[4] += 5;
				characterl.save[6] += 5;
				break;
			case 7:
				characterl.missile -= 5;
				characterl.pad0c = 5;
				characterl.magres += 5;
				characterl.age = randrange(100, 185);
				for (i = 0; i < level; i++) characterl.age += Rand(16);
				characterl.save[6] += 10;
				characterl.save[4] += 15;
				characterl.save[3] -= 10;
				break;
			case 8:
				characterl.magres += 2;
				characterl.age = randrange(30, 100);
				for (i = 0; i < level; i++) characterl.age += Rand(6);
				characterl.save[0] = 45;
				break;
			case 9:
				characterl.age = randrange(13, 30);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				characterl.save[0] -= 10;
				characterl.save[1] += 5;
				characterl.save[2] += 5;
				characterl.save[4] += 5;
				characterl.save[6] -= 5;
				break;
		}

		switch (characterl.caste) {
			case 1:
				characterl.missile += 5;
				characterl.tohit += 5;
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[0][i];
				break;
			case 2:
				characterl.missile += 4;
				characterl.save[5] += 10;
				characterl.tohit += 4;
				characterl.f1ef = 4;
				characterl.staminamax += Rand(staminadice);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[1][i];
				break;
			case 3:
				characterl.missile = 0;
				characterl.condition[22] = -1;
				characterl.tohit += 5;
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[0][i];
				break;
			case 4:
				characterl.tohit += 5;
				characterl.missile += 15;
				characterl.staminamax += Rand(staminadice);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[0][i];
				break;
			case 5:
				characterl.missile += 4;
				characterl.tohit += 3;
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[1][i];
				break;
			case 6:
				characterl.tohit = 2;
				characterl.missile += 3;
				characterl.spellpointsmax = Rand(characterl.wi) + characterl.in + 4;
				addspells(6, 1);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[2][i];
				break;
			case 7:
				characterl.tohit += 4;
				characterl.missile = 0;
				characterl.spellpointsmax = Rand(characterl.in) + characterl.wi + 4;
				addspells(7, 1);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[3][i];
				break;
			case 8:
				characterl.tohit += 3;
				characterl.missile += 3;
				characterl.spellpointsmax = Rand(characterl.in + characterl.wi) + 10;
				addspells(8, 1);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[4][i];
				break;
		}

		characterl.age *= 365;
		characterl.spellpoints = characterl.spellpointsmax;
		movecalc(-1);
		characterl.stamina = characterl.staminamax;
		updatespec(characterl.caste, 1);
		/* Added in 3.3: sync characterl through c[0] */
		c[0] = characterl;
		characterl = c[0];

		if (level) {
			c[0] = characterl;
			for (i = 0; i < level; i++) {
				levelup(0, 1);
				characterl = c[0];
				updatespec(characterl.caste, 0);
			}
		}

		ShowStats();
		for (;;) {
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			sound(130);
			if ((itemHit == 17) || (itemHit == 1)) {
				ploticon3(133, buttonrect);
				return;
			}
			if (itemHit == 4) {
				downbutton(0);
				showspecial();
				SetPort(gGeneration);
				gCurrent = gGeneration;
				ShowStats();
				continue;
			}
			if (itemHit == 18) break;
		}
		ploticon3(133, buttonrect);
		ploticon3(134, buttonrect);
	}
}
