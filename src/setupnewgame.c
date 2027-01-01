/* Realmz 5.1.5 -- setupnewgame.c */
/****************************** initscenario (CODE 9 + 0x48CC, 2812B) ************************/
/* Stages fresh scenario map/shop/treasure/encounter files into :Data Files: and resets state */
void initscenario(void)
{
	FILE *fp1 = NULL, *fp2 = NULL, *fp3 = NULL, *fp4 = NULL;

	/* Updated in 6.1.2: only verify 'RLMZ' resource count for built-in scenarios (< 20), matching loadsavedgame.c */
	t = CountResources('RLMZ') - 1;
	if ((currentscenario < 20) && (t != currentscenario - 5) && (t != 0)) {
		warn(92);
		scratch(-502);
	}

	DrawDialog(background);
	gCurrent = background;
	SetPort(background);
	TextFont(font2);
	TextSize(32);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\pBuilding.....Please wait.");
	EnableItem(gSpellMenu, 0);
	EnableItem(gParty, 0);
	DisableItem(gParty, 5);
	/* Added in 3.3: clear 90x90 seen fog-of-war map and check free disk space */
	for (t = 0; t < 90; t++) {
		for (tt = 0; tt < 90; tt++) seen[t][tt] = 0;
	}
	flag_3c71 = 0;
	GetVInfo_glue(0, (char *)tempstr, &temp, &templong);
	if (templong < 512000L) flag_3c71 = 1;
	flag_3343 = 0;
	nummon = 0;
	for (t = 0; t < 10; t++) {
		partycondition[t] = 0;
		map_e808[t] = 0;
		map_e812[t] = 0;
	}
	map_e808[0] = 1;
	journal_idx = 1;
	for (t = 0; t < 3000; t++) journal_seen[t] = 0;
	load_dark_mask(0);
	/* Changed in 4.1.2: calls setspellsmenu() instead of loadpixmap() */
	setspellsmenu();

	if ((fp1 = fopen(":Data Files:DN", "w+b")) == NULL) scratch2(156);
	fclose(fp1);
	if ((fp1 = fopen(":Data Files:WN", "w+b")) == NULL) scratch(157);
	fclose(fp1);

	/* Merge scenario land (DD+LD+RD -> CL, plus 90x90 seen map) and dungeon (DDD+DL+RDD -> CD) */
	if ((fp2 = fopen(":Data Files:CL", "w+b")) == NULL) scratch(158);
	getfilename("Data DD");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(159);
	getfilename("Data LD");
	if ((fp3 = fopen(filename, "rb")) == NULL) scratch(160);
	getfilename("Data RD");
	if ((fp4 = fopen(filename, "rb")) == NULL) scratch(161);
	while (fread(&door, 4000, 1, fp1) == 1) {
		fread(&field, 0x3F48, 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, 4000, 1, fp2)) scratch(162);
		if (!fwrite(&field, 0x3F48, 1, fp2)) scratch(163);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch(164);
		if (!fwrite(seen, 0x1FA4, 1, fp2)) scratch(164);
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	if ((fp2 = fopen(":Data Files:CD", "w+b")) == NULL) scratch(165);
	getfilename("Data DDD");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(166);
	getfilename("Data DL");
	if ((fp3 = fopen(filename, "rb")) == NULL) scratch(167);
	getfilename("Data RDD");
	if ((fp4 = fopen(filename, "rb")) == NULL) scratch(168);
	while (fread(&door, 4000, 1, fp1) == 1) {
		fread(&field, 0x3F48, 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, 4000, 1, fp2)) scratch(169);
		if (!fwrite(&field, 0x3F48, 1, fp2)) scratch(170);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch(171);
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	/* Copy scenario shops (SD->CS), treasure (TD2->CT), timed enc (TD3->CTD3), enc (ED/ED2) */
	getfilename("Data SD");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(172);
	if ((fp2 = fopen(":Data Files:CS", "w+b")) == NULL) scratch(173);
	while (fread(&logdata, 3002, 1, fp1) == 1) {
		if (!fwrite(&logdata, 3002, 1, fp2)) scratch(174);
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data TD2");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(175);
	if ((fp2 = fopen(":Data Files:CT", "w+b")) == NULL) scratch(176);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp1) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, fp2)) scratch(177);
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data TD3");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(178);
	if ((fp2 = fopen(":Data Files:CTD3", "w+b")) == NULL) scratch(179);
	while (fread(&dotime_buf, sizeof(dotime_buf), 1, fp1) == 1) {
		if (!fwrite(&dotime_buf, sizeof(dotime_buf), 1, fp2)) scratch(180);
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(181);
	if ((fp2 = fopen(":Data Files:CE", "w+b")) == NULL) scratch(182);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp1) == 1) {
		for (tt = 0; tt < 4; tt++) {
			GetIndString((unsigned char *)str_buf[tt], 3, 1);
			fread(str_buf[tt], 80, 1, fp1);
		}
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, fp2)) scratch(183);
		for (tt = 0; tt < 4; tt++) {
			if (!fwrite(str_buf[tt], 80, 1, fp2)) scratch(184);
		}
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED2");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(185);
	if ((fp2 = fopen(":Data Files:CE2", "w+b")) == NULL) scratch(186);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp1)) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp1);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, fp2)) scratch(187);
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, fp2)) scratch(188);
		}
	}
	fclose(fp1);
	fclose(fp2);

	for (t = 0; t < 6; t++) {
		lastspell[t][0] = 0;
		lastspell[t][1] = 0;
		c[t].inbattle = 1;
	}
	flag_3c71 = 0;

	/* Read scenario header (reclevel[5]), initialize quest flags, and load starting land */
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(189);
	fread(reclevel, 4, 5, fp1);
	fread(scen_extra1_515, 20, 1, fp1);
	fread(scen_extra2_515, 20, 1, fp1);
	fclose(fp1);
#ifdef REALMZ_SDL_BUILD
	BE_SwapLongs(reclevel, 5);
#endif
	maxlevel = reclevel[1];
	landlevel = reclevel[2];
	partyx = reclevel[3];
	partyy = reclevel[4];

	for (t = 0; t < 128; t++) {
		if (t <= templong) quest[t] = 0;
		else quest[t] = -1;
	}
	quest[0] = -1;
	updatemonstermenu(currentscenario);
	fat = 4;
	moneypool[0] = moneypool[1] = moneypool[2] = 0;
	heldover = 0;
	updatedir = 1;
	viewtype = 1;
	multiview = 0;
	inboat = 0;
	flag_07cc = 1;
	flag_07c1 = 1;
	campavail = 1;
	save_flag_88ec = 0;
	var_56a6[0] = 0;
	indung = 0;
	editon = 0;
	killparty = 0;
	incombat = 0;
	incamp = 0;
	inspell204 = 0;
	logloaded = 0;
	canshop = 0;
	looky = 0;
	var_51a8 = 0;
	lookx = 0;
	nomagic_party_515 = 0;
	no_regen_515 = 0;
	nomagic_mon_515 = 0;
	hidexy_515 = 0;
	lr_party = 0;
	loadland(landlevel, 1);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\p");
	BackColor(whiteColor);
	ForeColor(blackColor);
}
