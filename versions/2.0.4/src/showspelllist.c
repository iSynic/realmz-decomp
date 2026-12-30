/* Realmz 2.0.4 -- showspelllist.c */

/************************** showspelllist (CODE 3 + 0x13A2, 322B) ***************************/
/* Draws the 12 spell slots for the active caster and spell level */
void showspelllist(void)
{
	short caste, t, base;

	caste = c[charselectnew].caste;
	if (caste == 3) caste = 7;
	caste -= 6;

	for (t = 0, base = 1000 * (caste + 1); t < 12; t++) {
		GetDItem(gCurrent, t + 1, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.right += 2;
		buttonrect.top--;
		if (c[charselectnew].spellbook[castlevel][t]) {
			loadspell(caste, castlevel, t);
			GetIndString(tempstr, base + castlevel, t + 1);
#ifdef REALMZ_UNIFIED_BUILD
			if (((incombat_s) && (spellinfo[28])) || ((!incombat_s) && (spellinfo[29])) ||
#else
			if (((incombat_s) && (spellinfo[22])) || ((!incombat_s) && (spellinfo[23])) ||
#endif
				(scribing_s == 2) || (encountflag)) {
				upbutton(0);
				ForeColor(yellowColor);
				DialogStr(t + 1, tempstr);
			} else {
				downbutton(0);
				DialogStr(t + 1, tempstr);
			}
		} else {
			downbutton(0);
			DialogStr(t + 1, (StringPtr)"\p");
		}
	}
}
