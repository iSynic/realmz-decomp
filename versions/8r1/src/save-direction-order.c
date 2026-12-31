/* Realmz 4.1.2 -- save-direction-order.c */
/****************************** savegame (CODE 9 + 0x0004, 2876B) ****************************/
/* Copies active :Data Files: working files and party state into :Save:Game A..J: */
/* Changed in 3.3: checks free disk space, drops Journal, saves extra state & land seen map. */
void savegame(short mode)
{
	FILE *op = NULL;
	FILE *fp = NULL;
	short choice = 0;
	char hold[80];

	choice = CountResources('RLMZ') - 1;
	/* Realmz 8r1: exact binary check (currentscenario < 20 && choice != currentscenario - 5 && choice != 0) */
	if (currentscenario < 20 && choice != currentscenario - 5 && choice != 0) {
		warn(92);
		scratch(-501);
	}
	flag_3c71 = 0;
	GetVInfo_glue(0, (char *)tempstr, &temp, &templong);
	if (templong < 512000L) flag_3c71 = 1;
	if (!indung) saveland(landlevel);
	else saveland(dunglevel);
	if (inshop) savelog(1, "");
	saveback();
	choice = fileprep(mode);
	centerpict(0);
	if (!choice) return;

	strcpy(hold, ":Save:Game ");
	flashmessage((char *)"\pSaving Game ~ Please Wait.", 30, 100, -1, 0);

	switch (choice) {
		case 4: strcat(hold, "A:"); break;
		case 5: strcat(hold, "B:"); break;
		case 6: strcat(hold, "C:"); break;
		case 7: strcat(hold, "D:"); break;
		case 8: strcat(hold, "E:"); break;
		case 9: strcat(hold, "F:"); break;
		case 10: strcat(hold, "G:"); break;
		case 11: strcat(hold, "H:"); break;
		case 12: strcat(hold, "I:"); break;
		case 13: strcat(hold, "J:"); break;
	}

	/* Notes (DN->D1, WN->C1), timed encounters (CTD3->TD3), treasure (CT->H1) */
	strcpy(filename, hold);
	strcat(filename, "Data D1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(135);
	if ((fp = fopen(":Data Files:DN", "rb")) == NULL) scratch(136);
	while (fread(&note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		fwrite(&note_buf204, sizeof(note_buf204), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data C1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(137);
	if ((fp = fopen(":Data Files:WN", "rb")) == NULL) scratch(138);
	while (fread(&note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		fwrite(&note_buf204, sizeof(note_buf204), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data TD3");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(139);
	if ((fp = fopen(":Data Files:CTD3", "rb")) == NULL) scratch(140);
	while (fread(&dotime_buf, sizeof(dotime_buf), 1, fp) == 1) {
		fwrite(&dotime_buf, sizeof(dotime_buf), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data H1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(141);
	if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(142);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		fwrite(&treasure_buf, sizeof(treasure_buf), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	/* Encounters (CE->F1, CE2->G1) */
	strcpy(filename, hold);
	strcat(filename, "Data F1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(143);
	if ((fp = fopen(":Data Files:CE", "rb")) == NULL) scratch(144);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		fwrite(&enc_buf, sizeof(enc_buf), 1, op);
		for (t = 0; t < 4; t++) fwrite(str_buf[t], 80, 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data G1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(145);
	if ((fp = fopen(":Data Files:CE2", "rb")) == NULL) scratch(146);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		fwrite(&enc2_buf, sizeof(enc2_buf), 1, op);
		for (t = 0; t < 9; t++) fwrite(str_buf[t], 40, 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	/* Core game state & 6-character party array -> Data I1 (5.1.5 format) */
	{
		long checksum;
		short ci;
		checksum = landlevel + dunglevel + partyx + partyy + lookx + looky + fieldx;
		for (ci = 0; ci <= charnum; ci++) NEW_515_seg02_373A(ci);
		strcpy(filename, hold);
		strcat(filename, "Data I1");
		if ((op = fopen(filename, "w+b")) == NULL) scratch(147);
		for (ci = 0; ci < 6; ci++) fixup_char_write_612(&c[ci]);
		fwrite(c, sizeof(CharRecord), 6, op);
		for (ci = 0; ci < 6; ci++) fixup_char_read_612(&c[ci]);
#ifdef REALMZ_UNIFIED_BUILD
		{
			struct {
				short s_currentscenario, s_howhard, s_fat, s_partycondition[10];
				float s_percent, s_hardpercent;
				char s_deltax, s_deltay, s_scenarioname[50], s_indung, s_charnum, s_currentlog, s_logloaded, s_haveitem[32], s_select[10], s_pad[348];
				long s_x, s_dunglevel, s_partyx, s_partyy, s_reclevel[5], s_landlevel, s_lookx, s_looky, s_fieldx, s_fieldy, s_floorx, s_floory, s_moneypool[3];
			} sb;
			memset(&sb, 0, sizeof(sb));
			sb.s_currentscenario = currentscenario; sb.s_howhard = howhard; sb.s_fat = fat;
			BlockMove(partycondition, sb.s_partycondition, 20L);
			sb.s_percent = percent; sb.s_hardpercent = hardpercent;
			sb.s_deltax = deltax; sb.s_deltay = deltay;
			BlockMove(scenarioname, sb.s_scenarioname, 50L);
			sb.s_indung = indung; sb.s_charnum = charnum; sb.s_currentlog = currentlog; sb.s_logloaded = logloaded;
			BlockMove(haveitem, sb.s_haveitem, 32L); BlockMove(select, sb.s_select, 10L);
			sb.s_x = x; sb.s_dunglevel = dunglevel; sb.s_partyx = partyx; sb.s_partyy = partyy;
			BlockMove(reclevel, sb.s_reclevel, 20L);
			sb.s_landlevel = landlevel; sb.s_lookx = lookx; sb.s_looky = looky;
			sb.s_fieldx = fieldx; sb.s_fieldy = fieldy; sb.s_floorx = floorx; sb.s_floory = floory;
			BlockMove(moneypool, sb.s_moneypool, 12L);
			fwrite(&sb, sizeof(sb), 1, op);
		}
#else
		fwrite(&currentscenario, 2, 13, op);
		fwrite(&percent, 4, 2, op);
		fwrite(&deltax, 1, 0x1BE, op);
		fwrite(&x, 4, 19, op);
#endif
		fwrite(&tyme, 18, 1, op);
		fwrite(var_5196, 1, 0x1E, op);
		fwrite(var_51ba, 0x1068, 1, op);
		fwrite(var_56a6, 2, 2, op);
		fwrite(&regserial, 4, 1, op);
		fwrite(&flag_07c1, 1, 1, op);
		fwrite(var_07d8, 0x28, 1, op);
		fwrite(var_3560, 6, 1, op);
		fwrite(charrects, 0x1E0, 1, op);
		fwrite(var_081c, 3000, 1, op);
		fwrite(save_block_88ec, 2, 10, op);
		fwrite(save_block_4442, 0x438, 1, op);
		fwrite(save_block_487a, 0x0C, 1, op);
		fwrite(var_41da, 0x28, 1, op);
		fwrite(&checksum, 4, 1, op);
		fclose(op);
		setfiletype(filename, "save");
	}

	/* Dungeon (CD->B1, max 20 levels in 5.1.5) & land (CL->A1, with seen map) */
	strcpy(filename, hold);
	strcat(filename, "Data B1");
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(148);
	if ((op = fopen(":Data Files:CD", "rb")) == NULL) scratch(149);
	choice = 0;
	while ((fread(&door, 4000, 1, op) == 1) && (choice < 20)) {
		fread(&field, 0x3F48, 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		fwrite(&door, 4000, 1, fp);
		fwrite(&field, 0x3F48, 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
		choice++;
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data A1");
	if ((op = fopen(":Data Files:CL", "rb")) == NULL) scratch(150);
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(151);
	while (fread(&door, 4000, 1, op) == 1) {
		fread(&field, 0x3F48, 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		if (!indung) fread(seen, 0x1FA4, 1, op);
		fwrite(&door, 4000, 1, fp);
		fwrite(&field, 0x3F48, 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
		if (!indung) fwrite(seen, 0x1FA4, 1, fp);
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 0);

	strcpy(filename, hold);
	strcat(filename, "Data E1");
	savelog(2, filename);
	flashmessage("", 30, 100, -1, 0);
	flag_3c71 = 0;
}

/****************************** saveland (CODE 9 + 0x0B50, 278B) *****************************/
/* Writes land (0x7110B incl. seen[90][90]) or dungeon (0x516CB) map level to :Data Files: */
/* Changed in 3.3: bounds-checks num > 10 and saves 90x90 seen fog-of-war map for land. */
short saveland(long num)
{
	FILE *fp = NULL;

	if (num > 20) scratch2(8);
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "r+b")) == NULL) scratch(152);
	} else {
		if ((fp = fopen(":Data Files:CL", "r+b")) == NULL) scratch(153);
	}
	if (!indung) fseek(fp, num * 0x7110L, 0);
	else fseek(fp, num * 0x516cL, 0);
	fwrite(&door, 4000, 1, fp);
	fwrite(&field, 0x3F48, 1, fp);
	fwrite(&randlevel, sizeof(randlevel), 1, fp);
	if (!indung) fwrite(seen, 0x1FA4, 1, fp);
	fclose(fp);
	return 0;
}

/****************************** direction (CODE 9 + 0x0B58, 488B) ****************************/
/* Maps (dx, dy) vector to 8-way compass index 0 (N) .. 7 (NW); uses SANE floats */
short direction(dx, dy)
float dx;
float dy;
{
	char dir;

	if (dx > 0 && dy < 0) dir = 1;
	if (dx > 0 && dy == 0) dir = 2;
	if (dx > 0 && dy > 0) dir = 3;
	if (dx == 0 && dy > 0) dir = 4;
	if (dx < 0 && dy > 0) dir = 5;
	if (dx < 0 && dy == 0) dir = 6;
	if (dx < 0 && dy < 0) dir = 7;
	if (dx == 0 && dy < 0) dir = 0;
	return dir;
}

/****************************** order (CODE 9 + 0x0E4E, 270B) ********************************/
/* Prompts player to reorder party marching slots and redraws the party roster */
/* Changed in 3.3: zeroes each character's 10 cached UI rects while reordering. */
#ifdef REALMZ_UNIFIED_BUILD
short order(void)
#else
void order(void)
#endif
{
	CharRecord tempc[6];
	short i, j;

	textmsg(3, 33, 0, 0);
	getorder(charnum + 1, 1, 1);
	for (i = 0; i <= charnum; i++) {
		tempc[i] = c[i];
		for (j = 0; j < 10; j++) {
			charrects[i][j].top = charrects[i][j].left = charrects[i][j].bottom = charrects[i][j].right = 0;
			quickspells[i][j].caste = 0;
			quickspells[i][j].level = 0;
			quickspells[i][j].num = 0;
			quickspells[i][j].power = 0;
		}
	}
	for (i = 0; i <= charnum; i++) {
		c[orderlist[i] - 1] = tempc[i];
		for (j = 0; j < 10; j++) {
			quickspells[orderlist[i] - 1][j].caste = tempc[i].quickspell_515[j][0];
			quickspells[orderlist[i] - 1][j].level = tempc[i].quickspell_515[j][1];
			quickspells[orderlist[i] - 1][j].num = tempc[i].quickspell_515[j][2];
			quickspells[orderlist[i] - 1][j].power = tempc[i].quickspell_515[j][3];
		}
	}
	SetPort(mainwin);
	EraseRect(&maprect);
	drawparty(0);
	updatecontrols();
}

/****************************** save_0b38 (CODE 9 + 0x0E08, 188B) ****************************/
/* Writes an encounter record back to :Data Files:CE (mode 1) or :Data Files:CE2 */
void save_0b38(short id, short mode)
{
	FILE *fp = NULL;

	if (mode == 1) {
		fp = fopen(":Data Files:CE", "r+b");
		if (!fp) scratch(154);
		fseek(fp, (long)id * 0x1aa, 0);
		fwrite(rec1_0b38, 0x6a, 1, fp);
		fclose(fp);
	} else {
		fp = fopen(":Data Files:CE2", "r+b");
		if (!fp) scratch(155);
		fseek(fp, (long)id * 0x208, 0);
		fwrite(rec2_0b38, 0xa0, 1, fp);
		fclose(fp);
	}
}
