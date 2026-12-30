/* Realmz 2.0.4 -- loadspell.c */

/****************************** loadspell2 (CODE 06 + 0x4C62, 210B) **************************/
/* Decode packed spell code (CCLLNN) and read 30-byte spellinfo from scenario Data S. */
void loadspell2(short id)
{
	FILE *fp = NULL;

	castcaste = id / 1000;
	id -= 1000 * castcaste;
	castcaste--;
	castlevel = id / 100;
	id -= 100 * castlevel;
	castlevel--;
	castnum = id - 1;

	getfilename("Data S");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(113);
	fseek(fp, (castcaste * 105 + castlevel * 15 + castnum) * (long)sizeof(spellinfo), SEEK_SET);
	fread(&spellinfo, sizeof(spellinfo), 1, fp);
	fclose(fp);
}

/****************************** loadspell (CODE 06 + 0x4D34, 130B) ***************************/
/* Load 30-byte spellinfo by (caste, level, num) from scenario Data S. */
void loadspell(ccaste, clevel, cnum)
char ccaste, clevel, cnum;
{
	FILE *fp = NULL;

	getfilename("Data S");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(114);
	fseek(fp, (ccaste * 105 + clevel * 15 + cnum) * (long)sizeof(spellinfo), SEEK_SET);
	fread(&spellinfo, sizeof(spellinfo), 1, fp);
	fclose(fp);
}
