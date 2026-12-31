/* Realmz 5.1.5 -- updatecharinfo.c */

/****************************** updatecharinfo (CODE 11 + 0x21F0, 1184B) *********************/
/* Populates 6 attributes, effective attack/AC, movement, load, and top 5 conditions */
/* Changed in 5.1.5: TextFont(font); TextSize(16) for staminamax > 999 and load/loadmax. */
void updatecharinfo(void)
{
	GrafPtr oldport;
	char conditionindex = 0;
	short mod;

	GetPort(&oldport);
	SetPort(charstat);
	gCurrent = charstat;
	RGBForeColor(&cyancolor);
	TextSize(20);
	TextFont(font);
	DialogStr(4, "\p");
	DialogNum(5, c[charselectnew].st + c[charselectnew].magst);
	DialogNum(6, c[charselectnew].in);
	DialogNum(7, c[charselectnew].wi);
	DialogNum(8, c[charselectnew].de);
	DialogNum(9, c[charselectnew].co + c[charselectnew].magco);
	DialogNum(10, c[charselectnew].ch + c[charselectnew].maglu);
	mod = 0;
	if (characterl.condition[21]) mod = 15;
	if (characterl.condition[6]) mod -= 15;
	if (characterl.condition[4]) mod += 5;
	if (characterl.condition[3]) mod -= 5;
	if (characterl.condition[2]) mod -= characterl.condition[2];
	if (characterl.condition[36]) mod -= characterl.condition[36];
	mod += (unsigned char)characterl.damage * 5;
	if (mod > 99) TextSize(16);
	DialogNum(11, mod);
	TextSize(20);
	mod = 0;
	if (characterl.condition[24]) mod = 10;
	if (characterl.condition[6]) mod -= 15;
	if (characterl.condition[4]) mod += 5;
	if (characterl.condition[3]) mod -= 5;
	if (characterl.condition[37]) mod -= characterl.condition[37];
	if (characterl.condition[38]) mod += characterl.condition[38];
	if ((short)((unsigned char)characterl.ac + mod) > 99) TextSize(16);
	DialogNum(12, (unsigned char)characterl.ac + mod);
	TextSize(20);
	ForeColor(yellowColor);
	DialogNum(26, c[charselectnew].movementmax + c[charselectnew].movebonus);
	DialogNum(13, (unsigned char)c[charselectnew].damage);
	if (c[charselectnew].staminamax > 999) TextSize(16);
	DialogNum(16, c[charselectnew].stamina);
	DialogNum(17, c[charselectnew].staminamax);
	TextSize(20);
	if (c[charselectnew].spellpointsmax) {
		if (c[charselectnew].spellpointsmax > 999) TextSize(16);
		DialogNum(14, c[charselectnew].spellpoints);
		DialogNum(15, c[charselectnew].spellpointsmax);
	} else {
		DialogStr(14, "\p");
		DialogStr(15, "\p");
	}
	TextSize(20);
	DialogNum(18, (unsigned char)c[charselectnew].ac);
	DialogNum(19, (unsigned char)c[charselectnew].magres);
	DialogNum(20, c[charselectnew].tohit);
	TextSize(16);
	DialogNum(25, c[charselectnew].load);
	DialogNum(28, c[charselectnew].loadmax);
	TextSize(14);
	RGBForeColor(&cyancolor);
	for (t = 29; t < 34; t++) DialogStr(t, "\p");
	for (t = 0; t < 40; t++) {
		if (c[charselectnew].condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(29 + conditionindex++, tempstr);
			if (conditionindex == 5) return;
		}
	}
	SetPort(oldport);
}
