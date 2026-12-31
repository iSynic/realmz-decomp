/* Realmz 5.1.5 -- files.c */

/****************************** savechar (0xA0021F4A, 396B) ****************************/
/* Strips scenario-only/cursed items and writes :Character Files:<name>. */
void savechar(who)
char who;
{
	FILE *fp = NULL;
	short t;
	CharRecord tempchar, tempsave;

	NEW_515_seg02_373A(who);
	if (who < 0) {
		tempchar = characterl;
	} else {
		tempsave = c[who];
		for (t = c[who].numitems - 1; t >= 0; t--) {
#ifdef REALMZ_UNIFIED_BUILD
			loaditem(c[who].items[t].id);
#else
			loaditem_515(c[who].items[t].id);
#endif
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

	if (checkreg_515() || tempchar.level < 4) {
		strcpy(filename, ":Character Files:");
		strcat(filename, tempchar.name);
		if ((fp = fopen(filename, "w+b")) == NULL) scratch(2);
		fwrite(&tempchar, sizeof(tempchar), 1, fp);
		if (fp) fclose(fp);
		setfilekind(filename, tempchar.caste);
	}
}

/****************************** setfiletype (0xA00220D6, 92B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code. Changed in 5.1.5: restores C-string via PtoCstr. */
void setfiletype(char *name, char *type)
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
	PtoCstr((StringPtr)name);
}

/****************************** setfilekind (0xA0022132, 176B) *************************/
/* Maps character caste via caste_rec_515 (+0xF8) to its 4-char Mac Finder file type. */
void setfilekind(name, kind)
char *name;
char kind;
{
	short fkind;

	load_race_caste_515(0, (short)kind);
	fkind = *(short *)(caste_rec_515 + 0xF8);
	switch (fkind) {
		case 0: break;
		case 1: setfiletype(name, "Warr"); break;
		case 2: setfiletype(name, "Rogu"); break;
		case 3: setfiletype(name, "Arch"); break;
		case 4: setfiletype(name, "Sorc"); break;
		case 5: setfiletype(name, "Prie"); break;
		case 6: setfiletype(name, "Entr"); break;
		case 7: setfiletype(name, "WaWi"); break;
	}
}
