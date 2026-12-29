/* Realmz 2.0.4 -- loadsavedgame.c */
/****************************** loadlog (CODE 06 + 0x4780, 156B) *****************************/
/* Load party log entry `id` (or currentlog if id == 0) from :Data Files:Log. */
void loadlog(short id)
{
	FILE *fp = NULL;

	if (id) currentlog = id;
	if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(99);
	fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
	fread(&logdata, sizeof(logdata), 1, fp);
	fclose(fp);
	if (!id) logloaded = 1;
	if (look && !id) {
		stub_seg11_187();
		sound(30005);
	}
}

/****************************** savelog (CODE 06 + 0x481C, 300B) *****************************/
/* mode 1: write current log record into :Data Files:Log; mode 2: export entire log file. */
void savelog(mode, destname)
char mode;
char *destname;
{
	FILE *fp = NULL, *fp2;

	if (mode == 1) {
		if ((fp = fopen(":Data Files:Log", "r+b")) == NULL) scratch(100);
		fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
		fwrite(&logdata, sizeof(logdata), 1, fp);
		fclose(fp);
	}
	if (mode == 2) {
		if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(101);
		if ((fp2 = fopen(destname, "wb")) == NULL) scratch(102);
		while (fread(&logdata, sizeof(logdata), 1, fp)) {
			if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch(103);
		}
		fclose(fp);
		fclose(fp2);
		setftype(destname, "TEXT");
		if (logloaded) loadlog(0);
	}
}
