/* Realmz 2.0.4 -- save-direction-order.c */
/****************************** savegame (CODE 9 + 0x0004, 2718B) ****************************/
/* Copies active :Data Files: working files and party state into :Save:Game A..J: */
void savegame(short mode)
{
	FILE *op = NULL;
	FILE *fp = NULL;
	short choice = 0;
	char hold[80];

	choice = CountResources('RLMZ') - 1;
	if ((choice != currentscenario) && (choice)) {
		warn(92);
		scratch(-501);
	}
	if (!indung) saveland(landlevel);
	else saveland(dunglevel);
	if (inshop) savelog(1, "");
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

	/* Notes (DN->D1, WN->C1), timed encounters (CTD3->TD3), journal, treasure (CT->H1) */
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
	strcat(filename, "Journal");
	if ((fp = fopen(":Data Files:Journal", "rb")) != NULL) {
		if ((op = fopen(filename, "w+b")) == NULL) scratch(395);
		while (fread(&tempstr, 256, 1, fp) == 1) {
			fwrite(&tempstr, 256, 1, op);
		}
		fclose(fp);
		fclose(op);
		setfiletype(filename, "save");
	}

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

	/* Core game state & 6-character party array -> Data I1 */
	strcpy(filename, hold);
	strcat(filename, "Data I1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(147);
#ifdef REALMZ_UNIFIED_BUILD
	{
		SaveShorts204 ss;
		SaveFloats204 sf;
		SaveBytes204 sb;
		SaveLongs204 sl;
		memset(&ss, 0, sizeof(ss));
		memset(&sf, 0, sizeof(sf));
		memset(&sb, 0, sizeof(sb));
		memset(&sl, 0, sizeof(sl));
		ss.currentscenario = currentscenario;
		ss.howhard = howhard;
		ss.fat = fat;
		for (t = 0; t < 10; t++) ss.partycondition[t] = partycondition[t];
		sf.percent = percent;
		sf.hardpercent = hardpercent;
		sb.deltax = deltax;
		sb.deltay = deltay;
		memcpy(sb.scenarioname, scenarioname, 50);
		sb.killparty = killparty;
		sb.charnum = charnum;
		sb.currentlog = currentlog;
		memcpy(sb.quest, quest, 128);
		sb.commandkey = commandkey;
		sb.cl = cl;
		sb.cr = cr;
		sb.charselectnew = charselectnew;
		memcpy(sb.map_e808, map_e808, 10);
		memcpy(sb.map_e812, map_e812, 10);
		sb.inscroll = inscroll;
		sb.indung = indung;
		sb.editon = editon;
		sb.incamp = incamp;
		sb.initems = initems;
		sb.inswap = inswap;
		sb.inbooty = inbooty;
		sb.logloaded = logloaded;
		sb.campavail = campavail;
		sb.intemple = intemple;
		sb.inshop = inshop;
		sb.templeavail = templeavail;
		sb.canshop = canshop;
		sb.shopequip = shopequip;
		sl.x_save = x;
		sl.dunglevel = dunglevel;
		sl.lookx = lookx;
		sl.looky = looky;
		sl.reclevel[0] = reclevel[0];
		sl.reclevel[1] = maxlevel;
		sl.reclevel[2] = landlevel;
		sl.reclevel[3] = partyx;
		sl.reclevel[4] = partyy;
		sl.fieldx = fieldx;
		sl.fieldy = fieldy;
		sl.floorx = floorx;
		sl.floory = floory;
		sl.moneypool[0] = moneypool[0];
		sl.moneypool[1] = moneypool[1];
		sl.moneypool[2] = moneypool[2];
		fwrite(&ss, sizeof(ss), 1, op);
		fwrite(&sf, sizeof(sf), 1, op);
		fwrite(&sb, sizeof(sb), 1, op);
		fwrite(&sl, sizeof(sl), 1, op);
	}
#else
	fwrite(&currentscenario, 2, 13, op);
	fwrite(&percent, 4, 2, op);
	fwrite(&deltax, 1, 240, op);
	fwrite(&x, 4, 19, op);
#endif
	fwrite(&tyme, 18, 1, op);
	fwrite(c, 0xC30, 1, op);
	fwrite(&extra_save_a9d2, 1, 10, op);
	fclose(op);
	setfiletype(filename, "save");

	/* Dungeon (CD->B1) & land (CL->A1) map levels, then reload active level */
	strcpy(filename, hold);
	strcat(filename, "Data B1");
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(148);
	if ((op = fopen(":Data Files:CD", "rb")) == NULL) scratch(149);
	while (fread(&door, sizeof(door), 1, op) == 1) {
		fread(&field, sizeof(field), 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		fwrite(&door, sizeof(door), 1, fp);
		fwrite(&field, sizeof(field), 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data A1");
	if ((op = fopen(":Data Files:CL", "rb")) == NULL) scratch(150);
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(151);
	while (fread(&door, sizeof(door), 1, op) == 1) {
		fread(&field, sizeof(field), 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		fwrite(&door, sizeof(door), 1, fp);
		fwrite(&field, sizeof(field), 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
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
}

/****************************** saveland (CODE 9 + 0x0AA2, 182B) *****************************/
/* Writes the current 20,844-byte (0x516C) land or dungeon map level back to :Data Files: */
void saveland(long num)
{
	FILE *fp = NULL;

	if (indung) {
		if ((fp = fopen(":Data Files:CD", "r+b")) == NULL) scratch(152);
	} else {
		if ((fp = fopen(":Data Files:CL", "r+b")) == NULL) scratch(153);
	}
	fseek(fp, num * 0x516cL, 0);
	fwrite(&door, 4000, 1, fp);
	fwrite(&field, sizeof(field), 1, fp);
	fwrite(&randlevel, sizeof(randlevel), 1, fp);
	fclose(fp);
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

/****************************** order (CODE 9 + 0x0D40, 200B) ********************************/
/* Prompts player to reorder party marching slots and redraws the party roster */
void order(void)
{
	CharRecord tempc[6];
	short i;

	textmsg(3, 33, 0, 0);
	getorder(charnum + 1, 1, 1);
	for (i = 0; i <= charnum; i++) tempc[i] = c[i];
	for (i = 0; i <= charnum; i++) c[orderlist[i] - 1] = tempc[i];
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
