/* Realmz 2.0.4 -- warn_seg09.c */

/****************************** checkdemo (CODE 9 + 0x1FA4, 122B) ****************************/
/* Returns 1 if :Data Files:Data D contains the 40-byte registered user block, else 0 (demo) */
short checkdemo(void)
{
	FILE *fp = NULL;
	short dummy;

	if ((fp = fopen(":Data Files:Data D", "rb")) == NULL) return 0;
	dummy = 1;
	fread(&templong, 4, 1, fp);
	dummy++;
	if (!fread(&demodata, 40, 1, fp)) {
		fclose(fp);
		dummy++;
		return 0;
	}
	fclose(fp);
	dummy = 45;
	return 1;
}
