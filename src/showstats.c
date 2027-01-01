/* Realmz 5.1.5 -- showstats.c */

/****************************** ShowStats (CODE 10 + 0x198E, 2148B) ****************************/
void ShowStats(short show_score)
{
	short t, it, equipped, attbonus, defbonus;
	ItemRecord saveditem;
	char conditionindex = 0;
	char special[50], specialindex;
	long score;

	gCurrent = gGeneration;
	SetPort(gGeneration);
	/* Added in 3.3: set background pixpat */
	BackPixPat(greyppat);
	if (show_score) {
		TextFont(defaultfont);
		ForeColor(whiteColor);
		TextSize(12);
		TextFace(0);
		DialogNumLong(103, characterl.stat_kills);
		DialogNumLong(104, characterl.stat_damdealt);
		score = ((characterl.stat_damdealt - characterl.stat_damtaken) / 20 +
			characterl.stat_unconscious * -35 + characterl.stat_deaths * -75 +
			characterl.stat_kills * 3 + characterl.stat_s10 * 2 +
			characterl.stat_s11 * 3 + characterl.stat_spellscast * -3 +
			characterl.stat_dodges + characterl.stat_misses * -2 +
			characterl.stat_hits + characterl.stat_timeshit * -2) -
			characterl.stat_s12;
		DialogNumLong(101, score);
	}
	TextFont(font);
	TextSize(20);
	TextFace(bold);
	RGBForeColor(&cyancolor);
	DialogNum(19, characterl.st + characterl.magst);
	DialogNum(20, characterl.in);
	DialogNum(21, characterl.wi);
	DialogNum(22, characterl.de);
	DialogNum(23, characterl.co + characterl.magco);
	/* Changed in 4.1.2: 6 attributes (lu omitted); items 25 & 26 show effective hit/AC */
	DialogNum(24, characterl.ch + characterl.maglu);
	/* Realmz Castle Tier 1: compute accurate Attack & Defense bonus UI values */
	saveditem = item;
	equipped = 0;
	for (it = 0; (it < characterl.numitems) && (it < 30); it++) {
		if (characterl.items[it].equip) {
			loaditem_515(characterl.items[it].id);
			equipped += item.damage;
			if (item.sp1 == 121) equipped += item.damage;
		}
	}
	item = saveditem;

	attbonus = characterl.tohit + (5 * equipped);
	if (characterl.condition[21]) attbonus += 15;
	if (characterl.condition[6])  attbonus -= 15;
	if (characterl.condition[29]) attbonus -= 10;
	if (characterl.condition[27]) attbonus -= 15;
	if (characterl.condition[4])  attbonus += 5;
	if (characterl.condition[3])  attbonus -= 5;
	if (characterl.condition[2])  attbonus -= abs(characterl.condition[2]);
	if (characterl.condition[36]) attbonus -= abs(characterl.condition[36]);
	if (attbonus > 99) TextSize(16);
	DialogNum(25, attbonus);
	TextSize(20);

	defbonus = characterl.ac;
	if (characterl.condition[24]) defbonus += 10;
	if (characterl.condition[6])  defbonus -= 15;
	if (characterl.condition[29]) defbonus -= 10;
	if (characterl.condition[27]) defbonus -= 15;
	if (characterl.condition[4])  defbonus += 5;
	if (characterl.condition[3])  defbonus -= 5;
	if (characterl.condition[2])  defbonus -= abs(characterl.condition[2]);
	if (characterl.condition[37]) defbonus -= abs(characterl.condition[37]);
	if (characterl.condition[38]) defbonus += abs(characterl.condition[38]);
	if (characterl.condition[7])  defbonus += 2 * abs(characterl.condition[7]);
	if (defbonus > 99) TextSize(16);
	DialogNum(26, defbonus);
	TextSize(20);
	templong = characterl.age / 365;
	DialogNumLong(71, templong);

	TextSize(20);
	ForeColor(yellowColor);
	DialogNum(64, characterl.money[0]);
	DialogNum(65, characterl.money[1]);
	DialogNum(66, characterl.money[2]);

	TextSize(16);
	DialogNumLong(45, characterl.exp);
	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(46, tempstr);
	GetIndString(tempstr, 129, characterl.race);
	DialogStr(47, tempstr);
	/* Changed in 4.1.2: item 48 shows movement instead of alignment */
	DialogNum(48, characterl.movementmax);
	if (characterl.gender == 1)
		DialogStr(49, "\pMale");
	else
		DialogStr(49, "\pFemale");

	DialogNum(50, characterl.load);
	DialogNum(51, characterl.loadmax);
	TextSize(20);
	DialogNum(34, characterl.missile);
	DialogNum(35, characterl.dodge);
	TextSize(16);
	RGBForeColor(&cyancolor);
	DialogNum(36, characterl.handtohand);

	TextSize(20);
	DialogNum(32, characterl.level);
	if (characterl.spellpointsmax == 0)
		DialogStr(33, "\p----");
	else
		DialogNum(33, getnumspells(characterl.spellcaste, characterl.caste, characterl.level));

	CtoPstr(characterl.name);
	DialogStr(67, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);

	RGBForeColor(&cyancolor);
	DialogNum(52, characterl.damage);
	DialogNum(53, characterl.tohit);

	if (characterl.spellcaste && characterl.spellpointsmax) {
		if (characterl.spellpointsmax > 999)
			TextSize(16);
		DialogNum(54, characterl.spellpoints);
		DialogNum(55, characterl.spellpointsmax);
	} else {
		DialogStr(54, "\p");
		DialogStr(55, "\p");
	}
	TextSize(20);
	if (characterl.staminamax > 999)
		TextSize(16);
	DialogNum(56, characterl.stamina);
	DialogNum(57, characterl.staminamax);
	TextSize(20);
	DialogNum(58, characterl.ac);
	DialogNum(59, characterl.magres);

	/* Added in 5.1.5: attacks per round display in items 82 & 83 */
	switch (characterl.normattacks + characterl.attackbonus) {
		case 2: DialogNum(82, 1); DialogNum(83, 1); break;
		case 3: DialogNum(82, 3); DialogNum(83, 2); break;
		case 4: DialogNum(82, 2); DialogNum(83, 1); break;
		case 5: DialogNum(82, 5); DialogNum(83, 2); break;
		case 6: DialogNum(82, 3); DialogNum(83, 1); break;
		case 7: DialogNum(82, 7); DialogNum(83, 2); break;
		case 8: DialogNum(82, 4); DialogNum(83, 1); break;
		case 9: DialogNum(82, 9); DialogNum(83, 2); break;
		case 10: DialogNum(82, 5); DialogNum(83, 1); break;
		case 11: DialogNum(82, 11); DialogNum(83, 2); break;
		case 12: DialogNum(82, 6); DialogNum(83, 1); break;
		case 13: DialogNum(82, 13); DialogNum(83, 2); break;
		case 14: DialogNum(82, 7); DialogNum(83, 1); break;
		case 15: DialogNum(82, 15); DialogNum(83, 2); break;
		case 16: DialogNum(82, 8); DialogNum(83, 1); break;
		case 17: DialogNum(82, 17); DialogNum(83, 2); break;
		case 18: DialogNum(82, 9); DialogNum(83, 1); break;
		case 19: DialogNum(82, 19); DialogNum(83, 2); break;
		default:
			if (characterl.normattacks + characterl.attackbonus > 12) {
				DialogStr(82, "\p>");
				DialogNum(83, 10);
			} else {
				DialogNum(82, 1);
				DialogNum(83, 1);
			}
			break;
	}

	TextSize(15);
	ForeColor(yellowColor);
	for (t = 0; t < 8; t++)
		DialogNum(t + 37, characterl.save[t]);

	specialindex = 0;
	for (t = 0; t < 4; t++)
		DialogStr(60 + t, "\p");
	for (t = 0; t < 12; t++) {
		if (characterl.special[t]) {
			strcpy(special, "");
			if (characterl.special[t] > 0)
				strcpy(special, "+");
			else
				strcpy(special, "");
			NumToString(characterl.special[t], tempstr);
			PtoCstr(tempstr);
			strncat(special, (char *)tempstr, 3);
			GetIndString(tempstr, 132, t + 1);
			PtoCstr(tempstr);
			strncat(special, (char *)tempstr, 45);
			CtoPstr(special);
			if (specialindex < 4)
				DialogStr(60 + specialindex++, (unsigned char *)special);
		}
	}
	TextSize(14);
	for (t = 0; t < 5; t++)
		DialogStr(27 + t, "\p");
	for (t = 0; t < 40; t++) {
		if (characterl.condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(27 + conditionindex++, tempstr);
			if (conditionindex == 5)
				return;
		}
	}
}
