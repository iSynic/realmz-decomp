/* Realmz 5.1.5 -- updatecharinfo.c */

/****************************** updatecharinfo (CODE 11 + 0x21F0, 1184B) *********************/
/* Populates 6 attributes, effective attack/AC, movement, load, and top 5 conditions */
/* Changed in 5.1.5: TextFont(font); TextSize(16) for staminamax > 999 and load/loadmax. */
void updatecharinfo(void)
{
	GrafPtr oldport;
	char conditionindex = 0;
	short it, equipped, attbonus, defbonus;
	ItemRecord saveditem;
	CharRecord *ch;

	ch = &c[charselectnew];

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
	/* Realmz Castle Tier 1: compute accurate Attack & Defense bonus UI values on c[charselectnew] */
	saveditem = item;
	equipped = 0;
	for (it = 0; (it < ch->numitems) && (it < 30); it++) {
		if (ch->items[it].equip) {
			loaditem_515(ch->items[it].id);
			equipped += item.damage;
			if (item.sp1 == 121) equipped += item.damage;
		}
	}
	item = saveditem;

	attbonus = ch->tohit + (5 * equipped);
	if (ch->condition[21]) attbonus += 15;
	if (ch->condition[6])  attbonus -= 15;
	if (ch->condition[29]) attbonus -= 10;
	if (ch->condition[27]) attbonus -= 15;
	if (ch->condition[4])  attbonus += 5;
	if (ch->condition[3])  attbonus -= 5;
	if (ch->condition[2])  attbonus -= abs(ch->condition[2]);
	if (ch->condition[36]) attbonus -= abs(ch->condition[36]);
	if (attbonus > 99) TextSize(16);
	DialogNum(11, attbonus);
	TextSize(20);

	defbonus = ch->ac;
	if (ch->condition[24]) defbonus += 10;
	if (ch->condition[6])  defbonus -= 15;
	if (ch->condition[29]) defbonus -= 10;
	if (ch->condition[27]) defbonus -= 15;
	if (ch->condition[4])  defbonus += 5;
	if (ch->condition[3])  defbonus -= 5;
	if (ch->condition[2])  defbonus -= abs(ch->condition[2]);
	if (ch->condition[37]) defbonus -= abs(ch->condition[37]);
	if (ch->condition[38]) defbonus += abs(ch->condition[38]);
	if (ch->condition[7])  defbonus += 2 * abs(ch->condition[7]);
	if (defbonus > 99) TextSize(16);
	DialogNum(12, defbonus);
	TextSize(20);
	ForeColor(yellowColor);
	DialogNum(26, c[charselectnew].movementmax);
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
			if (conditionindex == 5) break;
		}
	}
	SetPort(oldport);
}
