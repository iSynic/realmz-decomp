/* Realmz 3.3 -- loadsavedgame.c */
/****************************** loadlog (CODE 06 + 0x48BC, 156B) *****************************/
/* Load shop/log entry `id` (or currentlog if id == 0) from :Data Files:CS. */
void loadlog(short id)
{
	FILE *fp = NULL;

	if (id) currentlog = id;
#ifdef REALMZ_UNIFIED_BUILD
	if ((fp = fopen(":Data Files:CS", "rb")) == NULL) scratch(99);
#else
	if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(99);
#endif
	fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
	fread(&logdata, sizeof(logdata), 1, fp);
	fclose(fp);
	if (!id) logloaded = 1;
	if (look && !id) {
		updatecontrols();
		sound(30005);
	}
}

/****************************** savelog (CODE 06 + 0x4958, 300B) *****************************/
/* mode 1: write current shop/log record into :Data Files:CS; mode 2: export entire file. */
void savelog(mode, destname)
char mode;
char *destname;
{
	FILE *fp = NULL, *fp2;

	if (mode == 1) {
#ifdef REALMZ_UNIFIED_BUILD
		if ((fp = fopen(":Data Files:CS", "r+b")) == NULL) scratch(100);
#else
		if ((fp = fopen(":Data Files:Log", "r+b")) == NULL) scratch(100);
#endif
		fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
		fwrite(&logdata, sizeof(logdata), 1, fp);
		fclose(fp);
	}
	if (mode == 2) {
#ifdef REALMZ_UNIFIED_BUILD
		if ((fp = fopen(":Data Files:CS", "rb")) == NULL) scratch(101);
#else
		if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(101);
#endif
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
