/* Realmz 6.1.2 -- files.c */

/****************************** fixup_char_read_612 / fixup_char_write_612 ***************/
/* Original 6.1.2 CW68k packs spellbook[7][12] at +0x20B and name[30] at +0x25F (with 1 pad */
/* byte at +0x27D), whereas THINK C 5.0.1 pads +0x20B so spellbook starts at +0x20C and     */
/* name at +0x260. Shift 0x72 bytes on read/write under THINK C; CW68k stays native.        */
void fixup_char_read_612(CharRecord *ch)
{
#ifndef __MWERKS__
	unsigned char *p = (unsigned char *)ch;
	short i;
	for (i = 0x71; i >= 0; i--) p[0x20C + i] = p[0x20B + i];
	p[0x20B] = 0;
#else
	(void)ch;
#endif
}

void fixup_char_write_612(CharRecord *ch)
{
#ifndef __MWERKS__
	unsigned char *p = (unsigned char *)ch;
	short i;
	for (i = 0; i < 0x72; i++) p[0x20B + i] = p[0x20C + i];
	p[0x27D] = 0;
#else
	(void)ch;
#endif
}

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
			loaditem_515(c[who].items[t].id);
			if (item.type == 25 || item.type == 23 || item.type < 0) {
				item.type = abs(item.type);
				dropitem(who, c[who].items[t].id, t, 0, TRUE);
			}
		}
		tempchar = c[who];
		c[who] = tempsave;
	}

	deletechar(tempchar.name, 1);
	addcharlist(tempchar.name, tempchar.level);

	if (checkreg_515() || tempchar.level < 4) {
		strcpy(filename, ":Character Files:");
		strcat(filename, tempchar.name);
		if ((fp = fopen(filename, "w+b")) == NULL) scratch(2);
		fixup_char_write_612(&tempchar);
#ifdef REALMZ_SDL_BUILD
		BE_SwapCharRecord(&tempchar);
		fwrite(&tempchar, sizeof(tempchar), 1, fp);
		BE_SwapCharRecord(&tempchar);
#else
		fwrite(&tempchar, sizeof(tempchar), 1, fp);
#endif
		if (fp) fclose(fp);
		setfilekind(filename, tempchar.caste);
	}
}

/****************************** setfiletype (0xA00220D6, 92B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code. Changed in 5.1.5: restores C-string via PtoCstr. */
void setfiletype(char *name, char *type)
{
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Realmz Castle fix: copy `name` into a writable local buffer instead of
	 * mutating caller string literals in-place via CtoPstr, and copy exactly 4
	 * bytes into fdType/fdCreator (original strcpy overflowed fdCreator by 1 byte).
	 */
	Str255 pbuf;
	size_t nlen;

	if (!name || !type) return;
	nlen = strlen(name);
	if (nlen > 255) nlen = 255;
	pbuf[0] = (unsigned char)nlen;
	if (nlen > 0) BlockMove(name, &pbuf[1], (long)nlen);
	GetFInfo(pbuf, 0, &gFInfo);
	BlockMove(type, &gFInfo.fdType, 4L);
	BlockMove("RLMZ", &gFInfo.fdCreator, 4L);
	SetFInfo(pbuf, 0, &gFInfo);
	/* *** END CHANGES *** */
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
