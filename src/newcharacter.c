/* Realmz 5.1.5 -- newcharacter.c */

/****************************** newcharacter (CODE 8 + 0x0BA4, 3436B) ********************/
/* Interactive 5.1.5 character stat roller dialog using Data Race & Data Caste records. */
void newcharacter(register short level)
{
	register short i, j, idx;
	short roll, rmod, cmod;
	short *r_short = (short *)race_rec_515;
	short *c_short = (short *)caste_rec_515;
	char *r_age_mods = (char *)(race_rec_515 + 0x102);
	DialogPtr agedlg;

	load_race_caste_515(characterl.race, characterl.caste);

	for (i = 0; i < 7; i++) {
		characterl.pad3b[i] = 0;
		for (tt = 0; tt < 12; tt++) characterl.spellbook[i][tt] = 0;
	}
	for (i = 0; i < 20; i++) characterl.armor[i] = 0;
	for (i = 0; i < 40; i++) characterl.condition[i] = r_short[0x38 + i];
	for (i = 0; i < 40; i++) {
		if (c_short[0x42 + i] == 1) characterl.condition[i] = -1;
	}
	for (i = 0; i < 30; i++) {
		characterl.items[i].equip = 0;
		characterl.items[i].ident = 0;
		characterl.items[i].id = characterl.items[i].charge = 0;
	}

	characterl.weaponsound = characterl.gender * 8 + 30;
	characterl.stat_s12 = (long)(short)(level * level * 10);

	gGeneration = GetNewDialog(128, 0L, (WindowPtr)-1L);
	MoveWindow(gGeneration, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(gGeneration);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	BackPixPat(gBackPat);
	EraseRect(&thePort->portRect);
	DrawDialog(gGeneration);
	BeginUpdate(gGeneration);
	EndUpdate(gGeneration);

	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
	GetDItem(gGeneration, 74, &itemType, &itemHandle, &itemRect);
	ploticon3(characterl.iconid, itemRect);

	for (;;) {
		for (i = 0; i < 15; i++) characterl.spec[i] = 0;
		for (i = 0; i < 12; i++) characterl.special[i] = 0;
		for (i = 0; i < 8; i++) characterl.save[i] = c_short[0x1C + i] + r_short[0x16 + i] + 50;
		for (i = 0; i < 8; i++) characterl.special[i] = r_short[i];

		characterl.pad3b[0] = 0;
		characterl.missile = 0;
		characterl.numitems = 0;
		characterl.nohands = 0;
		characterl.dodge = 0;
		characterl.magres = 0;
		characterl.movebonus = 0;
		characterl.level = 1;
		characterl.inbattle = 1;

		characterl.stat_damtaken = 0;
		characterl.stat_damdealt = 0;
		characterl.stat_hits = 0;
		characterl.stat_timeshit = 0;
		characterl.stat_misses = 0;
		characterl.stat_dodges = 0;
		characterl.stat_kills = 0;
		characterl.stat_deaths = 0;
		characterl.stat_unconscious = 0;
		characterl.stat_spellscast = 0;
		characterl.stat_s10 = 0;
		characterl.stat_s11 = 0;

		characterl.normattacks = c_short[0x82] + r_short[0x66];
		characterl.pad3b_odd = characterl.normattacks;
		NEW_515_seg02_1348(level + 1, characterl.caste, -1);

		characterl.pad6a2 = c_short[0x76];
		characterl.ac = 0;
		characterl.magst = 0;
		characterl.maglu = 0;
		characterl.tohit = c_short[0x72];
		characterl.load = 0;
		characterl.money[0] = 0;
		characterl.money[1] = 0;
		characterl.money[2] = 0;
		characterl.damage = 0;

		for (i = 0; i < 7; i++) {
			idx = (i == 6) ? 5 : i;
			roll = randrange(1, 18);
			rmod = r_short[0x1E + idx];
			cmod = c_short[0x24 + idx];
			roll = clamp_515(roll + rmod + cmod, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
			roll = clamp_515(roll, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
			switch (i) {
				case 0: characterl.st = (char)roll; break;
				case 1: characterl.in = (char)roll; break;
				case 2: characterl.wi = (char)roll; break;
				case 3: characterl.de = (char)roll; break;
				case 4: characterl.co = (char)roll; break;
				case 5: characterl.ch = (char)roll; break;
			}
		}

		if (characterl.st > 25) {
			warn(111);
			exit(0);
		}

		if (characterl.gender == 2) {
			characterl.st--;
			characterl.de++;
			characterl.wi++;
		} else {
			characterl.st++;
			characterl.de--;
		}

		/* Realmz Castle Tier 3: apply base strength to-hit & damage bonuses before aging */
		getcharrange(characterl.st);
		characterl.damage += damage;
		characterl.tohit += temp;

		characterl.agegroup = 0;
		NEW_515_seg03_535A(characterl.race, 1, 1);
		if (c_short[0x7D] > 1) NEW_515_seg03_535A(characterl.race, 1, 2);
		if (c_short[0x7D] > 2) NEW_515_seg03_535A(characterl.race, 1, 3);
		if (c_short[0x7D] > 3) NEW_515_seg03_535A(characterl.race, 1, 4);
		if (c_short[0x7D] > 4) NEW_515_seg03_535A(characterl.race, 1, 5);

		for (i = 0; i < 7; i++) {
			idx = (i == 6) ? 5 : i;
			switch (i) {
				case 0:
					characterl.st = (char)clamp_515(characterl.st, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
					characterl.st = (char)clamp_515(characterl.st, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
					break;
				case 1:
					characterl.in = (char)clamp_515(characterl.in, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
					characterl.in = (char)clamp_515(characterl.in, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
					break;
				case 2:
					characterl.wi = (char)clamp_515(characterl.wi, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
					characterl.wi = (char)clamp_515(characterl.wi, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
					break;
				case 3:
					characterl.de = (char)clamp_515(characterl.de, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
					characterl.de = (char)clamp_515(characterl.de, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
					break;
				case 4:
					characterl.co = (char)clamp_515(characterl.co, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
					characterl.co = (char)clamp_515(characterl.co, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
					break;
				case 5:
					characterl.ch = (char)clamp_515(characterl.ch, c_short[0x36 + idx * 2], c_short[0x37 + idx * 2]);
					characterl.ch = (char)clamp_515(characterl.ch, r_short[0x24 + idx * 2], r_short[0x25 + idx * 2]);
					break;
			}
		}

		if (Rand(100) > 80) characterl.special[randrange(0, 7)]++;
		if (Rand(100) > 90) characterl.special[randrange(0, 7)]++;
		if (Rand(100) > 95) characterl.special[randrange(0, 7)]++;

		characterl.version = -3;
		roll = Rand(c_short[0x6C]);
		temp = 0;
		if (characterl.co > 16) {
			temp = characterl.co - 16;
			if (temp > c_short[0x81]) temp = c_short[0x81];
		}
		characterl.staminamax = roll + temp;

		characterl.magres = ((characterl.wi + characterl.in) / 10) * c_short[0x7F];
		characterl.ac = 0;
		if (characterl.de > 14) characterl.ac = (14 - characterl.de) * -2;
		characterl.dodge = c_short[0x70] + characterl.de * 2;
		characterl.age = randrange(r_short[0x75 + c_short[0x7D] * 2], r_short[0x76 + c_short[0x7D] * 2]);
		characterl.magres += r_short[0x63];
		characterl.pad0c = c_short[0x80] + r_short[0x64];
		characterl.missile = c_short[0x74] + r_short[0x65];
		if (!c_short[0x6A]) characterl.missile = 0;
		characterl.movementmax = c_short[0x7E] + r_short[0x62];

		for (i = 0; i < 8; i++) {
			if (characterl.save[i] < -99) characterl.save[i] = -99;
			if (characterl.save[i] > 120) characterl.save[i] = 120;
		}
		characterl.age *= 365;

		characterl.spellpointsmax = 0;
		characterl.spellpoints = 0;
		characterl.spellcaste = 0;
		if (c_short[0x2B]) {
			characterl.spellcaste = 1;
			if (c_short[0x2B] <= level + 1)
				characterl.spellpointsmax = Rand(characterl.wi) + characterl.in + 4;
		}
		if (c_short[0x2E]) {
			characterl.spellcaste = 2;
			if (c_short[0x2E] <= level + 1)
				characterl.spellpointsmax = Rand(characterl.in) + characterl.wi + 4;
		}
		if (c_short[0x31]) {
			characterl.spellcaste = 3;
			if (c_short[0x31] <= level + 1)
				characterl.spellpointsmax = Rand(characterl.in + characterl.wi) + 10;
		}

		movecalc(-1);
		characterl.stamina = characterl.staminamax;
		characterl.spellpoints = characterl.spellpointsmax;
		updatespec(characterl.caste, 1);

		c[0] = characterl;
		if (level) {
			for (i = 0; i < level; i++) levelup(0, 1);
		}
		characterl = c[0];

		for (;;) {
			ShowStats(0);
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
				continue;
			}
			if (itemHit == 70) {
				sound(3000);
				load_race_caste_515(c[charselectnew].race, 0);
				agedlg = GetNewDialog(191, 0L, (WindowPtr)-1L);
				SetPort(agedlg);
				MoveWindow(agedlg, GlobalLeft, GlobalTop, FALSE);
				ShowWindow(agedlg);
				EraseRect(&thePort->portRect);
				TextFace(bold);
				TextFont(font);
				ForeColor(yellowColor);
				BackPixPat(gBackPat);
				TextSize(18);
				DrawDialog(agedlg);
				BeginUpdate(agedlg);
				EndUpdate(agedlg);
				gCurrent = agedlg;
				DialogStr(7, "\pYouth");
				DialogStr(8, "\pYoung");
				DialogStr(9, "\pPrime");
				DialogStr(10, "\pAdult");
				DialogStr(11, "\pSenior");
				for (i = 0; i < 5; i++) {
					temp = (short)(c[charselectnew].age / 365);
					if (twixt(temp, r_short[0x77 + i * 2], r_short[0x78 + i * 2]))
						ForeColor(whiteColor);
					else
						ForeColor(yellowColor);
					TextSize(16);
					DialogNum(i * 17 + 12, r_short[0x77 + i * 2]);
					DialogNum(i * 17 + 13, r_short[0x78 + i * 2]);
					TextSize(18);
					for (j = 0; j < 15; j++) {
						DialogSignedNum(i * 17 + 14 + j, (short)r_age_mods[i * 15 + j]);
					}
				}
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				DisposDialog(agedlg);
				SetPort(gGeneration);
				EraseRect(&thePort->portRect);
				DrawDialog(gGeneration);
				GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
				plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
				GetDItem(gGeneration, 74, &itemType, &itemHandle, &itemRect);
				ploticon3(characterl.iconid, itemRect);
				BeginUpdate(gGeneration);
				EndUpdate(gGeneration);
				continue;
			}
			if (itemHit == 18) break;
		}
		ploticon3(133, buttonrect);
		ploticon3(134, buttonrect);
	}
}
