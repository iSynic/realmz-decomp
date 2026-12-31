/* Realmz 5.1.5 -- addcharlist.c */

/****************************** addcharlist (CODE 8 + 0x4322, 230B) **************************/
/* Append (name[30], race) into the first empty 32-byte slot of :Character Files:Data CD. */
void addcharlist(char *name, short race)
{
	FILE *fp;
	short t;
	char tempname[30];
	short zero = 0;

	/* Changed in 5.1.5: fallback to w+b if Data CD is missing, scratch2(10) on failure */
	if ((fp = fopen(":Character Files:Data CD", "r+b")) == NULL) {
		if ((fp = fopen(":Character Files:Data CD", "w+b")) == NULL) scratch2(10);
	}
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fread(tempname, 30, 1, fp);
		fread(&zero, 2, 1, fp);
		if (!(short)strlen(tempname)) {
			fseek(fp, (long)(t * 32), SEEK_SET);
			fwrite(name, 30, 1, fp);
#ifdef REALMZ_SDL_BUILD
			BE_Swap16(&race);
			fwrite(&race, 2, 1, fp);
			BE_Swap16(&race);
#else
			fwrite(&race, 2, 1, fp);
#endif
			fclose(fp);
			return;
		}
	}
	fclose(fp);
}

/****************************** deletechar (CODE 8 + 0x3704, 304B) ***************************/
/* Remove character from :Character Files:Data CD and (if mode == 0) delete character file. */
void deletechar(name, mode)
char *name;
char mode;
{
	FILE *fp;
	short t;
	char tempname[30];
	short zero = 0;

	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if (!mode) remove(filename);
	/* Changed in 5.1+: fallback to w+b if Data CD is missing, scratch2(10) on failure */
	if ((fp = fopen(":Character Files:Data CD", "r+b")) == NULL) {
		if ((fp = fopen(":Character Files:Data CD", "w+b")) == NULL) scratch2(10);
	}
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fseek(fp, (long)(t * 32), SEEK_SET);
		if (fread(tempname, 30, 1, fp)) {
			fread(&zero, 2, 1, fp);
			if (!strcmp(tempname, name)) {
				strcpy(tempname, "");
				fseek(fp, (long)(t * 32), SEEK_SET);
				fwrite(tempname, 30, 1, fp);
				fwrite(&zero, 2, 1, fp);
				fclose(fp);
				return;
			}
		} else {
			fclose(fp);
			return;
		}
	}
	fclose(fp);
}
