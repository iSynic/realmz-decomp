/* Realmz 3.3 -- updatecharinfo.c */

/****************************** updatecharinfo (CODE 11 + 0x3766, 972B) **********************/
/* Populates attributes, combat stats, load, and top 5 conditions in the charstat dialog */
void updatecharinfo(void)
{
	GrafPtr oldport;
	char conditionindex = 0;

	GetPort(&oldport);
	SetPort(charstat);
	gCurrent = charstat;
	RGBForeColor(&cyancolor);
	TextSize(20);
	DialogStr(4, "\p");
	DialogNum(5, c[charselectnew].st + c[charselectnew].magst);
	DialogNum(6, c[charselectnew].in);
	DialogNum(7, c[charselectnew].wi);
	DialogNum(8, c[charselectnew].de);
	DialogNum(9, c[charselectnew].co + c[charselectnew].magco);
	DialogNum(10, c[charselectnew].lu);
	DialogNum(11, c[charselectnew].ch + c[charselectnew].maglu);
	/* Changed in 3.3: include movebonus, shrink SP font for >999 SP */
	DialogNum(12, c[charselectnew].movementmax + c[charselectnew].movebonus);
	ForeColor(yellowColor);
	DialogNum(13, c[charselectnew].damage);
	DialogNum(16, c[charselectnew].stamina);
	DialogNum(17, c[charselectnew].staminamax);
	if (c[charselectnew].spellpointsmax) {
		if (c[charselectnew].spellpointsmax > 999) TextSize(16);
		DialogNum(14, c[charselectnew].spellpoints);
		DialogNum(15, c[charselectnew].spellpointsmax);
	} else {
		DialogStr(14, "\p");
		DialogStr(15, "\p");
	}
	TextSize(20);
	DialogNum(18, c[charselectnew].ac);
	DialogNum(19, c[charselectnew].magres);
	DialogNum(20, c[charselectnew].tohit);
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
