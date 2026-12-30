/* Realmz 1.2.2 -- save-direction-order.c */
/****************************** savegame (CODE 9 + 0x0004, 2028B) ****************************/
/* Copies active :Current: working files and party state into :Save:Game A..E: */
void savegame(void)
{
	FILE *fp, *op;
	short choice, t;
	char hold[80];
	char fname[80];

	saveland(landlevel);
	if (inshop) savelog(1, "");
	strcpy(hold, ":Save:Game ");
	choice = fileprep(0);
	centerpict(0);
	if (!choice) return;

	flashmessage((char *)"\pSaving Game ~ Please Wait.", 30, 100, -1, 0);
	if (indung) saveland(dunglevel);
	else saveland(landlevel);

	switch (choice) {
		case 1: strcat(hold, "A:"); break;
		case 2: strcat(hold, "B:"); break;
		case 3: strcat(hold, "C:"); break;
		case 4: strcat(hold, "D:"); break;
		case 5: strcat(hold, "E:"); break;
	}

	/* Save notes (DN->D1, WN->C1), treasure (CT->H1), encounters (CE->F1, CE2->G1) */
	strcpy(fname, hold);
	strcat(fname, "Data D1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:DN", "rb");
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:WN", "rb");
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data H1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:CT", "rb");
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:CE", "rb");
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, op)) scratch();
		for (t = 0; t < 4; t++) {
			if (!fwrite(str_buf[t], 80, 1, op)) scratch();
		}
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data G1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:CE2", "rb");
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, op)) scratch();
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, op)) scratch();
		}
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	/* Save core game state & 6-character party array (0xC30 = 6 * 520B) -> Data I1 */
	strcpy(fname, hold);
	strcat(fname, "Data I1");
	op = fopen(fname, "w+b");
#ifdef REALMZ_UNIFIED_BUILD
	{
		SaveShorts122 ss;
		SaveFloats122 sf;
		SaveBytes122 sb;
		SaveLongs122 sl;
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
	fclose(op);
	setfiletype(fname, "save");

	/* Save dungeon (CD->B1) & land (CL->A1) map levels, then reload current level */
	strcpy(fname, hold);
	strcat(fname, "Data B1");
	fp = fopen(fname, "w+b");
	op = fopen(":Current:CD", "rb");
	while (fread(&door, sizeof(door), 1, op) == 1) {
		fread(&field, sizeof(field), 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		if (!fwrite(&door, sizeof(door), 1, fp)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp)) scratch();
	}
	fclose(op);
	fclose(fp);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data A1");
	op = fopen(":Current:CL", "rb");
	fp = fopen(fname, "w+b");
	while (fread(&door, sizeof(door), 1, op) == 1) {
		fread(&field, sizeof(field), 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		if (!fwrite(&door, sizeof(door), 1, fp)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp)) scratch();
	}
	fclose(op);
	fclose(fp);
	setfiletype(fname, "save");

	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 0);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	savelog(2, fname);
	flashmessage("", 30, 100, -1, 0);
}

/****************************** saveland (CODE 9 + 0x07F0, 152B) *****************************/
/* Writes the current 20,844-byte (0x516C) land or dungeon map level back to disk */
void saveland(long num)
{
	FILE *fp;

#ifdef REALMZ_UNIFIED_BUILD
	if (indung) fp = fopen(":Current:CD", "r+b");
	else fp = fopen(":Current:CL", "r+b");
#else
	if (indung) fp = fopen(":Data Files:Data MD", "r+b");
	else fp = fopen(":Data Files:Data M", "r+b");
#endif
	fseek(fp, num * 0x516cL, 0);
	fwrite(&door, 4000, 1, fp);
	fwrite(&field, sizeof(field), 1, fp);
	fwrite(&randlevel, sizeof(randlevel), 1, fp);
	fclose(fp);
}

/****************************** direction (CODE 9 + 0x0888, 488B) ****************************/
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

/****************************** order (CODE 9 + 0x0A70, 200B) ********************************/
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

/****************************** save_0b38 (CODE 9 + 0x0B38, 174B) ****************************/
/* Writes an editor/data record back to :Data Files:Data Q (mode 1) or Data P */
void save_0b38(short id, short mode)
{
	FILE *fp;

	if (mode == 1) {
#ifdef REALMZ_UNIFIED_BUILD
		fp = fopen(":Current:CE", "r+b");
#else
		fp = fopen(":Data Files:Data Q", "r+b");
#endif
		if (!fp) scratch();
		fseek(fp, (long)id * 0x1aa, 0);
		fwrite(rec1_0b38, 0x6a, 1, fp);
		fclose(fp);
	} else {
#ifdef REALMZ_UNIFIED_BUILD
		fp = fopen(":Current:CE2", "r+b");
#else
		fp = fopen(":Data Files:Data P", "r+b");
#endif
		if (!fp) scratch();
		fseek(fp, (long)id * 0x208, 0);
		fwrite(rec2_0b38, 0xa0, 1, fp);
		fclose(fp);
	}
}
