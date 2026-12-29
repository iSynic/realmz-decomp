/* Realmz 1.2.2 -- loadspell.c */

/****************************** loadspell2 (CODE 06 + 0x1972, 202B) **************************/
/* Decode packed spell code (CCLLNN) and read 30-byte spellinfo from scenario Data S. */
void loadspell2(short id)
{
	FILE *fp;

	castcaste = id / 1000;
	id -= 1000 * castcaste;
	castcaste--;
	castlevel = id / 100;
	id -= 100 * castlevel;
	castlevel--;
	castnum = id - 1;

	getfilename("Data S");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, (castcaste * 105 + castlevel * 15 + castnum) * (long)sizeof(spellinfo), SEEK_SET);
	fread(&spellinfo, sizeof(spellinfo), 1, fp);
	fclose(fp);
}

/****************************** loadspell (CODE 06 + 0x1A3C, 122B) ***************************/
/* Load 30-byte spellinfo by (caste, level, num) from scenario Data S. */
void loadspell(ccaste, clevel, cnum)
char ccaste, clevel, cnum;
{
	FILE *fp;

	getfilename("Data S");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, (ccaste * 105 + clevel * 15 + cnum) * (long)sizeof(spellinfo), SEEK_SET);
	fread(&spellinfo, sizeof(spellinfo), 1, fp);
	fclose(fp);
}
