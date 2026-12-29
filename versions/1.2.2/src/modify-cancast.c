/* Realmz 1.2.2 -- modify-cancast.c */

/****************************** modify (0xA0070EF4, 302B) ******************************/
/* Loads selected party member's character file, updates portrait or icon, and saves. */
#ifdef REALMZ_UNIFIED_BUILD
short modify(mode)
short mode;
#else
void modify(short mode)
#endif
{
	FILE *fp;
	char name[256];

	strcpy(name, c[charselectnew].name);
	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fread(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	in();

	switch (mode) {
		case 1:
			portrait();
			c[charselectnew].portrait = characterl.portrait;
			updatepictbox(charselectnew, 0);
			in();
			break;
		case 2:
			iconpicture();
			c[charselectnew].iconid = characterl.iconid;
			break;
	}

	if ((fp = fopen(filename, "w+b")) == NULL) scratch();
	fwrite(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	warn(20);
	updatemain(1, -1);
}

/****************************** cancast (0xA0071022, 134B) *****************************/
/* Returns TRUE if party member who is able to cast spells right now. */
#ifdef REALMZ_UNIFIED_BUILD
short cancast(who)
short who;
#else
short cancast(short who)
#endif
{
	Boolean ok = TRUE;

	if (who < 10) {
		if (c[who].condition[29] || c[who].condition[39] || c[who].condition[1] ||
		    c[who].condition[5] || c[who].condition[25] ||
		    c[who].spellpoints < 1 || c[who].stamina < 1)
			ok = FALSE;
		if (incombat && c[who].pad1a)
			ok = FALSE;
	}
	return ok;
}
