/* Realmz 4.1.2 -- showstats.c */

/****************************** ShowStats (CODE 10 + 0x1E5E, 1634B) ****************************/
void ShowStats(void)
{
	short t;
	char conditionindex = 0;
	char special[50], specialindex;

	gCurrent = gGeneration;
	SetPort(gGeneration);
	/* Added in 3.3: set background pixpat */
	BackPixPat(greyppat);
	TextSize(20);
	TextFace(bold);
	TextFont(font);
	RGBForeColor(&cyancolor);
	DialogNum(19, characterl.st + characterl.magst);
	DialogNum(20, characterl.in);
	DialogNum(21, characterl.wi);
	DialogNum(22, characterl.de);
	DialogNum(23, characterl.co + characterl.magco);
	/* Changed in 4.1.2: 6 attributes (lu omitted); items 25 & 26 show effective hit/AC */
	DialogNum(24, characterl.ch + characterl.maglu);
	temp = 0;
	if (characterl.condition[21]) temp = 15;
	if (characterl.condition[6]) temp -= 15;
	if (characterl.condition[4]) temp += 5;
	if (characterl.condition[3]) temp -= 5;
	if (characterl.condition[2]) temp -= characterl.condition[2];
	if (characterl.condition[36]) temp -= characterl.condition[36];
	temp += (unsigned char)characterl.damage * 5;
	if (temp > 99) TextSize(16);
	DialogNum(25, temp);
	TextSize(20);
	temp = 0;
	if (characterl.condition[24]) temp = 10;
	if (characterl.condition[6]) temp -= 15;
	if (characterl.condition[4]) temp += 5;
	if (characterl.condition[3]) temp -= 5;
	if (characterl.condition[37]) temp -= characterl.condition[37];
	if (characterl.condition[38]) temp += characterl.condition[38];
	temp += (unsigned char)characterl.ac;
	if (temp > 99) TextSize(16);
	DialogNum(26, temp);
	TextSize(20);
	templong = characterl.age / 365;
	DialogNumLong(71, templong);

	TextSize(20);
	ForeColor(yellowColor);
	DialogNum(64, characterl.money[0]);
	DialogNum(65, characterl.money[1]);
	DialogNum(66, characterl.money[2]);

	TextSize(16);
	DialogNumLong(45, *(long *)characterl.pad5_44);
	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(46, tempstr);
	GetIndString(tempstr, 129, characterl.race);
	DialogStr(47, tempstr);
	/* Changed in 4.1.2: item 48 shows movement instead of alignment */
	DialogNum(48, characterl.movementmax + characterl.movebonus);
	if (characterl.gender == 1)
		DialogStr(49, "\pMale");
	else
		DialogStr(49, "\pFemale");

	TextSize(20);
	DialogNum(50, characterl.load);
	DialogNum(51, characterl.loadmax);
	DialogNum(34, characterl.missile);
	DialogNum(35, characterl.dodge);
	DialogNum(36, characterl.pad0c);

	RGBForeColor(&cyancolor);
	DialogNum(32, (unsigned char)characterl.level);
	/* Changed in 4.1.2: item 33 shows spell points/picks from getnumspells (was title) */
	if (characterl.spellpointsmax == 0)
		DialogStr(33, "\p");
	else
		DialogNum(33, getnumspells(characterl.caste, (unsigned char)characterl.level));
	for (t = 0; t < 8; t++)
		DialogNum(t + 37, characterl.save[t]);

	CtoPstr(characterl.name);
	DialogStr(67, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);

	RGBForeColor(&cyancolor);
	DialogNum(52, (unsigned char)characterl.damage);
	DialogNum(53, characterl.tohit);

	if (((characterl.caste == 3) || (characterl.caste > 5)) && (characterl.spellpointsmax)) {
		/* Added in 3.3: shrink font for 4-digit spell points */
		if (characterl.spellpointsmax > 999)
			TextSize(16);
		DialogNum(54, characterl.spellpoints);
		DialogNum(55, characterl.spellpointsmax);
	} else {
		DialogStr(54, "\p");
		DialogStr(55, "\p");
	}
	TextSize(20);
	DialogNum(56, characterl.stamina);
	DialogNum(57, characterl.staminamax);
	DialogNum(58, (unsigned char)characterl.ac);
	DialogNum(59, (unsigned char)characterl.magres);

	TextSize(13);
	ForeColor(yellowColor);
	specialindex = 0;
	for (t = 0; t < 4; t++)
		DialogStr(60 + t, "\p");
	for (t = 0; t < 12; t++) {
		if (characterl.special[t]) {
			strcpy(special, "");
			if (characterl.special[t] > 0)
				strcpy(special, "+ ");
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
