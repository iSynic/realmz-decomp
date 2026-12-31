/* Realmz 3.3 -- modify-cancast.c */
/****************************** modify (0xA0070004, 346B) ******************************/
/* Loads selected party member's character file, updates portrait or icon, and saves. */
#ifdef REALMZ_UNIFIED_BUILD
short modify(short mode)
#else
void modify(short mode)
#endif
{
	FILE *fp = NULL;
	char name[256];

	strcpy(name, c[charselectnew].name);
	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if ((fp = fopen(filename, "rb")) == NULL) scratch(119);
	fread(&characterl, sizeof(characterl), 1, fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapCharRecord(&characterl);
#endif
	fixup_char_read_612(&characterl);
	fclose(fp);
	in();

	switch (mode) {
		case 1:
			characterl = c[charselectnew];
			portrait(0);
			updatemain(FALSE, 0);
			in();
			break;
		case 2:
			characterl = c[charselectnew];
			iconpicture(0);
			updatemain(FALSE, 0);
			in();
			break;
	}

	if ((fp = fopen(filename, "w+b")) == NULL) scratch(120);
	fixup_char_write_612(&characterl);
#ifdef REALMZ_SDL_BUILD
	BE_SwapCharRecord(&characterl);
	fwrite(&characterl, sizeof(characterl), 1, fp);
	BE_SwapCharRecord(&characterl);
#else
	fwrite(&characterl, sizeof(characterl), 1, fp);
#endif
	fixup_char_read_612(&characterl);
	fclose(fp);
	warn(20);
	updatemain(TRUE, -1);
}

/****************************** cancast (0xA007015E, 188B) *****************************/
/* Returns TRUE if party member who is able to cast spells right now. */
short cancast(short who, short quiet)
{
	short ok = TRUE;

	if (who < 0 || who > charnum) return FALSE;
	if (nomagic_party_515 && !quiet) {
		warn(113);
		return FALSE;
	}
	if (who < 6) {
		if (c[who].condition[29] || c[who].condition[39] || c[who].condition[1] ||
		    c[who].condition[5] || c[who].condition[25] ||
		    c[who].spellpoints < 1 || c[who].stamina < 1)
			ok = FALSE;
		if (incombat_w) {
			if (c[who].pad1a) ok = FALSE;
			if (c[who].spells_cast_round >= c[who].max_spells_round) ok = FALSE;
		}
	}
	return ok;
}
