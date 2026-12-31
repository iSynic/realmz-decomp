/* Realmz 7.1.2 -- updatecanlist.c
 * Updates per-character canheal / canidentify / candetect flags from spellbook.
 * Reconstructed to 100% binary parity from Realmz 7.1.2 CODE 1 (0xA0082B1C, 332B).
 */

/****************************** updatecanlist (0xA0082B1C, 332B) ***************************/
void updatecanlist(void)
{
	short loop;

	for (loop = 0; loop <= charnum; loop++)
	{
		c[loop].canheal = c[loop].canidentify = c[loop].candetect = 0;
		for (t = 0; t < 7; t++)
		{
			for (tt = 0; tt < 12; tt++)
			{
				if ((c[loop].spellbook[t][tt]) && (c[loop].spellcaste))
				{
					loadspell(c[loop].spellcaste - 1, t, tt);
					if (spellinfo2.special == 57) c[loop].canheal = TRUE;
					if (spellinfo2.special == 48) c[loop].canidentify = TRUE;
					if (spellinfo2.special == 63) c[loop].candetect = TRUE;
				}
			}
		}
	}
}
