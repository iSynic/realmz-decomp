/* Realmz 6.1.2 -- plus-minus.c */

/****************************** plus (0xA00690C6, 258B) ********************************/
/* Adds a character name and level entry to the first empty slot in :Character Files:Data CD. */
void plus(char charactername[30], short level)
{
	short loc_t;
	FILE *op;
	char name[30];
	short temp_lvl = 0;

	if ((op = fopen(":Character Files:Data CD", "r+b")) == NULL) {
		if ((op = fopen(":Character Files:Data CD", "w+b")) == NULL)
			scratch2(10);
	}

	for (loc_t = 0; loc_t < 500; loc_t++) {
		strcpy(name, "");
		fread(name, 30, 1, op);
		fread(&temp_lvl, 2, 1, op);
		if (!strlen(name)) {
			fseek(op, (long)loc_t * 32L, SEEK_SET);
			fwrite(charactername, 30, 1, op);
#ifdef REALMZ_SDL_BUILD
			{
				short lvl_be = level;
				BE_Swap16(&lvl_be);
				fwrite(&lvl_be, 2, 1, op);
			}
#else
			fwrite(&level, 2, 1, op);
#endif
			fclose(op);
			return;
		}
	}
	fclose(op);
}

/****************************** minus (0xA00691D0, 374B) *******************************/
/* Removes a character from :Character Files:Data CD (and deletes character file if mode == 0). */
void minus(char name[30], short mode)
{
	short loc_t;
	short temp_lvl = 0;
	FILE *op;
	char name2[30];

	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if (!mode) remove(filename);

	if ((op = fopen(":Character Files:Data CD", "r+b")) == NULL) {
		if ((op = fopen(":Character Files:Data CD", "w+b")) == NULL)
			scratch2(10);
	}

	for (loc_t = 0; loc_t < 500; loc_t++) {
		strcpy(name2, "");
		fseek(op, (long)loc_t * 32L, SEEK_SET);
		if (fread(name2, 30, 1, op)) {
			fread(&temp_lvl, 2, 1, op);
			if (!strcmp(name2, name)) {
				strcpy(name2, "");
				fseek(op, (long)loc_t * 32L, SEEK_SET);
				fwrite(name2, 30, 1, op);
				fwrite(&temp_lvl, 2, 1, op);
				fclose(op);
				return;
			}
		} else {
			fclose(op);
			return;
		}
	}
	fclose(op);
}
