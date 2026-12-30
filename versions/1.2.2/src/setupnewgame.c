/* Realmz 1.2.2 -- setupnewgame.c */

/****************************** initscenario (CODE 9 + 0x0BE6, 1952B) ************************/
/* Stages fresh scenario map/shop/treasure/encounter files into :Current: and resets state */
void initscenario(void)
{
	FILE *fp1, *fp2, *fp3, *fp4;

	DrawDialog(background);
	gCurrent = background;
	SetPort(background);
	TextFont(font);
	TextSize(32);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\pBuilding.....Please wait.");
	EnableItem(gSpellMenu, 0);
	EnableItem(gMenu2216, 0);
	DisableItem(gMenu2216, 5);
	flag_3343 = 0;
	nummon = 0;
	for (t = 0; t < 10; t++) {
		partycondition[t] = 0;
		map_e808[t] = 0;
		map_e812[t] = 0;
	}
	map_e808[0] = 1;
	seg09_2396(0);
#ifndef REALMZ_UNIFIED_BUILD
	loadpixmap();
#endif

	fp1 = fopen(":Current:DN", "w+b");
	fclose(fp1);
	fp1 = fopen(":Current:WN", "w+b");
	fclose(fp1);

	/* Merge scenario land (DD+LD+RD -> CL) and dungeon (DDD+DL+RDD -> CD) layers */
	fp2 = fopen(":Current:CL", "w+b");
	getfilename("Data DD");
	fp1 = fopen(filename, "rb");
	getfilename("Data LD");
	fp3 = fopen(filename, "rb");
	getfilename("Data RD");
	fp4 = fopen(filename, "rb");
	while (fread(&door, sizeof(door), 1, fp1) == 1) {
		fread(&field, sizeof(field), 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, sizeof(door), 1, fp2)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp2)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	fp2 = fopen(":Current:CD", "w+b");
	getfilename("Data DDD");
	fp1 = fopen(filename, "rb");
	getfilename("Data DL");
	fp3 = fopen(filename, "rb");
	getfilename("Data RDD");
	fp4 = fopen(filename, "rb");
	while (fread(&door, sizeof(door), 1, fp1) == 1) {
		fread(&field, sizeof(field), 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, sizeof(door), 1, fp2)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp2)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	/* Copy scenario shops (SD->CS), treasure (TD2->CT), and encounters (ED->CE, ED2->CE2) */
	getfilename("Data SD");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CS", "w+b");
	while (fread(&logdata, sizeof(logdata), 1, fp1) == 1) {
		if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data TD2");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CT", "w+b");
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp1) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CE", "w+b");
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp1) == 1) {
		for (tt = 0; tt < 4; tt++) {
			GetIndString((unsigned char *)str_buf[tt], 3, 1);
			fread(str_buf[tt], 80, 1, fp1);
		}
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, fp2)) scratch();
		for (tt = 0; tt < 4; tt++) {
			if (!fwrite(str_buf[tt], 80, 1, fp2)) scratch();
		}
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED2");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CE2", "w+b");
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp1)) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp1);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, fp2)) scratch();
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, fp2)) scratch();
		}
	}
	fclose(fp1);
	fclose(fp2);

	for (t = 0; t < 6; t++) {
		lastspell[t][0] = 0;
		lastspell[t][1] = 0;
	}

	/* Read scenario header (reclevel[5]), initialize quest flags, and load starting land */
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	fp1 = fopen(filename, "rb");
	fread(reclevel, 4, 5, fp1);
	fclose(fp1);
#ifdef REALMZ_UNIFIED_BUILD
	maxlevel = reclevel[1];
	landlevel = reclevel[2];
	partyx = reclevel[3];
	partyy = reclevel[4];
	lastpix = -1;
#endif

	for (t = 0; t < 128; t++) {
		if (t <= templong) quest[t] = 0;
		else quest[t] = -1;
	}
	quest[0] = -1;
	loadmonstermenu(currentscenario);
	fat = 4;
	campavail = 1;
	indung = 0;
	editon = 0;
	killparty = 0;
	incombat = 0;
	incamp = 0;
	inspell = 0;
	logloaded = 0;
	canshop = 0;
	lookx = looky = (unsigned char)0;
	loadland(landlevel, 1);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\p");
	BackColor(whiteColor);
	ForeColor(blackColor);
}
