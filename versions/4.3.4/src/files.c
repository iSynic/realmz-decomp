/* Realmz 4.1.2 -- files.c */

/****************************** savechar (0xA00B1B86, 402B) ****************************/
/* Strips scenario-only/cursed items (reverse loop in 4.1.2) and writes :Character Files:<name>. */
void savechar(who)
char who;
{
	FILE *fp = NULL;
	short t;
	CharRecord tempchar, tempsave;

	if (who < 0) {
		tempchar = characterl;
	} else {
		tempsave = c[who];
		for (t = c[who].numitems - 1; t >= 0; t--) {
			loaditem(c[who].items[t].id);
			if (item.type == 25 || item.type == 23 || item.type < 0) {
				item.type = abs(item.type);
				dropitem(who, c[who].items[t].id, t, 0);
			}
		}
		tempchar = c[who];
		c[who] = tempsave;
	}

	deletechar(tempchar.name, 1);
	addcharlist(tempchar.name, tempchar.race);

	if (doreg() || tempchar.level < 4) {
		strcpy(filename, ":Character Files:");
		strcat(filename, tempchar.name);
		if ((fp = fopen(filename, "w+b")) == NULL) scratch(2);
		fwrite(&tempchar, sizeof(tempchar), 1, fp);
		if (fp) fclose(fp);
		setfilekind(filename, tempchar.caste);
	}
}

/****************************** setfiletype (0xA00B1CC4, 82B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code. */
void setfiletype(char *name, char *type)
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
}

/****************************** setfilekind (0xA00B1D16, 184B) *************************/
/* Maps character caste (1..8) to its 4-char Mac Finder file type. */
void setfilekind(name, kind)
char *name;
char kind;
{
	switch (kind) {
		case 0: break;
		case 1: setfiletype(name, "Figh"); break;
		case 2: setfiletype(name, "Monk"); break;
		case 3: setfiletype(name, "Pala"); break;
		case 4: setfiletype(name, "Rang"); break;
		case 5: setfiletype(name, "Thie"); break;
		case 6: setfiletype(name, "Magi"); break;
		case 7: setfiletype(name, "Cler"); break;
		case 8: setfiletype(name, "Ench"); break;
	}
}
