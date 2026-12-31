/* Realmz 7.0.4 -- updatecanlist.c */

/****************************** updatecanlist (0xA008257E, 332B) *****************************/
/* Recomputes c[loop].canheal, canidentify, and candetect flags from each character's spellbook. */
void updatecanlist(void)
{
	short loop;

	for (loop = 0; loop <= charnum; loop++) {
		c[loop].canheal = 0;
		c[loop].canidentify = 0;
		c[loop].candetect = 0;
		for (t = 0; t < 7; t++) {
			for (tt = 0; tt < 12; tt++) {
				if (c[loop].spellbook[t][tt] && c[loop].spellcaste) {
					loadspell(c[loop].spellcaste - 1, t, tt);
					if (spellinfo[25] == 57) c[loop].canheal = TRUE;
					if (spellinfo[25] == 48) c[loop].canidentify = TRUE;
					if (spellinfo[25] == 63) c[loop].candetect = TRUE;
				}
			}
		}
	}
}
