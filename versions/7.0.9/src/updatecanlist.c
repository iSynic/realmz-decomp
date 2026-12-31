/* Realmz 7.0.9 (Divine Right 7.0.9) -- updatecanlist.c */

/****************************** updatecanlist (0xA0084170, 332B) ****************************/
/* Scans each living party member's spellbook[7][12] and sets canheal/canidentify/candetect. */
void updatecanlist(void)
{
	short i;

	for (i = 0; i <= charnum; i++) {
		c[i].candetect = 0;
		c[i].canidentify = 0;
		c[i].canheal = 0;
		for (t = 0; t < 7; t++) {
			for (tt = 0; tt < 12; tt++) {
				if (c[i].spellbook[t][tt] != 0 && c[i].spellpointsmax != 0) {
					loadspell((char)c[i].spellcaste, (char)t, (char)tt);
					if (spellinfo[4] == 57) c[i].canheal = 1;
					if (spellinfo[4] == 48) c[i].canidentify = 1;
					if (spellinfo[4] == 63) c[i].candetect = 1;
				}
			}
		}
	}
}
