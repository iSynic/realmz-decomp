/* Realmz 1.2.2 -- loadsavedgame.c */

/****************************** savelog (CODE 06 + 0x0B60, 274B) *****************************/
/* mode 1: write current log record into :Data Files:Log; mode 2: export entire log file. */
void savelog(mode, destname)
char mode;
char *destname;
{
	FILE *fp, *fp2;

	if (mode == 1) {
		if ((fp = fopen(":Current:CS", "r+b")) == NULL) scratch();
		fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
		fwrite(&logdata, sizeof(logdata), 1, fp);
		fclose(fp);
	}
	if (mode == 2) {
		if ((fp = fopen(":Current:CS", "rb")) == NULL) scratch();
		if ((fp2 = fopen(destname, "wb")) == NULL) scratch();
		while (fread(&logdata, sizeof(logdata), 1, fp)) {
			if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch();
		}
		fclose(fp);
		fclose(fp2);
		setftype(destname, "TEXT");
		if (logloaded) loadlog(0);
	}
}

/****************************** loadlog (CODE 06 + 0x0C72, 148B) *****************************/
/* Load party log entry `id` (or currentlog if id == 0) from :Data Files:Log. */
void loadlog(short id)
{
	FILE *fp;

	if (id) currentlog = id;
	if ((fp = fopen(":Current:CS", "rb")) == NULL) scratch();
	fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
	fread(&logdata, sizeof(logdata), 1, fp);
	fclose(fp);
	if (!id) logloaded = 1;
	if (look && !id) {
		updatecontrols();
		sound(30005);
	}
}

/****************************** loadsavedgame (CODE 06 + 0x0D06, 2566B) **********************/
/* Prompt for save slot A-E, restore belowA5 state + c[6], and copy Data A1..H1 into :Current:. */
short loadsavedgame(void)
{
	FILE *fp, *op;
	short choice, t;
	char hold[88];
	char fname[80];

	strcpy(hold, ":Save:Game ");
	choice = fileprep(1);
	DrawDialog(background);
	gCurrent = background;
	if (!choice) return 0;

	gCurrent = background;
	SetPort(background);
	TextFont(font);
	TextSize(32);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, (char *)"\pLoading......Please wait.");
	if (currentscenario < 5) currentscenario = 5;
	CheckItem(gGame, currentscenario, 0);

	switch (choice) {
		case 1: strcat(hold, "A:"); break;
		case 2: strcat(hold, "B:"); break;
		case 3: strcat(hold, "C:"); break;
		case 4: strcat(hold, "D:"); break;
		case 5: strcat(hold, "E:"); break;
	}

	strcpy(fname, hold);
	strcat(fname, "Data I1");
	if ((fp = fopen(fname, "rb")) == NULL) {
		warn(11);
		return 0;
	}

#ifdef REALMZ_UNIFIED_BUILD
	{
		SaveShorts122 ss;
		SaveFloats122 sf;
		SaveBytes122 sb;
		SaveLongs122 sl;
		fread(&ss, sizeof(ss), 1, fp);
		fread(&sf, sizeof(sf), 1, fp);
		fread(&sb, sizeof(sb), 1, fp);
		fread(&sl, sizeof(sl), 1, fp);
		currentscenario = ss.currentscenario;
		howhard = ss.howhard;
		fat = ss.fat;
		for (t = 0; t < 10; t++) partycondition[t] = ss.partycondition[t];
		percent = sf.percent;
		hardpercent = sf.hardpercent;
		deltax = sb.deltax;
		deltay = sb.deltay;
		memcpy(scenarioname, sb.scenarioname, 50);
		killparty = sb.killparty;
		charnum = sb.charnum;
		currentlog = sb.currentlog;
		memcpy(quest, sb.quest, 128);
		commandkey = sb.commandkey;
		cl = sb.cl;
		cr = sb.cr;
		charselectnew = sb.charselectnew;
		memcpy(map_e808, sb.map_e808, 10);
		memcpy(map_e812, sb.map_e812, 10);
		inscroll = sb.inscroll;
		indung = sb.indung;
		editon = sb.editon;
		incamp = sb.incamp;
		initems = sb.initems;
		inswap = sb.inswap;
		inbooty = sb.inbooty;
		logloaded = sb.logloaded;
		campavail = sb.campavail;
		intemple = sb.intemple;
		inshop = sb.inshop;
		templeavail = sb.templeavail;
		canshop = sb.canshop;
		shopequip = sb.shopequip;
		x = sl.x_save;
		dunglevel = sl.dunglevel;
		lookx = sl.lookx;
		looky = sl.looky;
		reclevel[0] = sl.reclevel[0];
		maxlevel = reclevel[1] = sl.reclevel[1];
		landlevel = reclevel[2] = sl.reclevel[2];
		partyx = reclevel[3] = sl.reclevel[3];
		partyy = reclevel[4] = sl.reclevel[4];
		fieldx = sl.fieldx;
		fieldy = sl.fieldy;
		floorx = sl.floorx;
		floory = sl.floory;
		moneypool[0] = sl.moneypool[0];
		moneypool[1] = sl.moneypool[1];
		moneypool[2] = sl.moneypool[2];
	}
#else
	fread(&currentscenario, 2, 13, fp);
	fread(&percent, 4, 2, fp);
	fread(&deltax, 1, 240, fp);
	fread(&x, 4, 19, fp);
#endif
	fread(&tyme, 18, 1, fp);
	fread(c, 0xC30, 1, fp);
	fclose(fp);

	if (!checkdemo() && currentscenario > 5) {
		CheckItem(gGame, 5, 1);
		currentscenario = 5;
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		warn(65);
		return 0;
	}

	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	strcpy(fname, (char *)tempstr);
	if (!openscenario((char *)tempstr, 0)) {
		CheckItem(gGame, 5, 1);
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		currentscenario = 5;
		warn(69);
		return 0;
	}

	CheckItem(gGame, currentscenario, 1);
	killparty = 0;
	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1 || c[t].condition[25]) killparty++;
	}

	if (partycondition[0]) seg09_2396(partycondition[0] / 30 + 1);
	else seg09_2396(0);

	strcpy(fname, hold);
	strcat(fname, "Data H1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CT", "w+b")) == NULL) scratch();
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch();
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CE", "w+b")) == NULL) scratch();
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, op)) scratch();
		for (t = 0; t < 4; t++) {
			if (!fwrite(str_buf[t], 80, 1, op)) scratch();
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data G1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CE2", "w+b")) == NULL) scratch();
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, op)) scratch();
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, op)) scratch();
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data D1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:DN", "w+b")) == NULL) scratch();
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:WN", "w+b")) == NULL) scratch();
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data B1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CD", "w+b")) == NULL) scratch();
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch();
		if (!fwrite(&field, sizeof(field), 1, op)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data A1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CL", "w+b")) == NULL) scratch();
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch();
		if (!fwrite(&field, sizeof(field), 1, op)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	if ((op = fopen(":Current:CS", "w+b")) == NULL) scratch();
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	while (fread(&logdata, sizeof(logdata), 1, fp)) {
		if (!fwrite(&logdata, sizeof(logdata), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);

	charselectnew = 0;
	charselectold = 0;
	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 1);
	if (logloaded) loadlog(0);
	loadmonstermenu(currentscenario);
	setspellsmenu();
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "");
	BackColor(whiteColor);
	ForeColor(blackColor);
	return 1;
}
