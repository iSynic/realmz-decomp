/* Realmz 3.3 -- loadspell.c */

/****************************** loadspell2 (CODE 06 + 0x4E26, 140B) **************************/
/* Decode packed spell code (CCLLNN) and copy 30-byte spellinfo from in-memory allspells table. */
/* Changed in 3.3: reads from cached RAM array allspells[][][] instead of Data S on disk. */
void loadspell2(short id)
{
	if (id > 1100) {
		castcaste = id / 1000;
		id -= 1000 * castcaste;
		castcaste--;
		castlevel = id / 100;
		id -= 100 * castlevel;
		castlevel--;
		castnum = id - 1;
		spellinfo_s = allspells[castcaste][castlevel][castnum];
	}
}

/****************************** loadspell (CODE 06 + 0x4EB2, 66B) ***************************/
/* Copy 30-byte spellinfo by (caste, level, num) from in-memory allspells table. */
/* Changed in 3.3: reads from cached RAM array allspells[][][] instead of Data S on disk. */
void loadspell(ccaste, clevel, cnum)
char ccaste, clevel, cnum;
{
	spellinfo_s = allspells[ccaste][clevel][cnum];
}
