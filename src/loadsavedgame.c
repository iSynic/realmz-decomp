/* Realmz 3.3 -- loadsavedgame.c */
/****************************** loadlog (CODE 06 + 0x48BC, 156B) *****************************/
/* Load shop/log entry `id` (or currentlog if id == 0) from :Data Files:CS. */
void loadlog(short id)
{
	FILE *fp = NULL;

	if (id) currentlog = id;
#ifdef REALMZ_UNIFIED_BUILD
	if ((fp = fopen(":Data Files:CS", "rb")) == NULL) scratch(99);
#else
	if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(99);
#endif
	fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
	fread(&logdata, sizeof(logdata), 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapShopRec(&logdata);
#endif
	if (!id) logloaded = 1;
	if (look && !id) {
		updatecontrols();
		sound(30005);
	}
}

/****************************** savelog (CODE 06 + 0x4958, 300B) *****************************/
/* mode 1: write current shop/log record into :Data Files:CS; mode 2: export entire file. */
void savelog(mode, destname)
char mode;
char *destname;
{
	FILE *fp = NULL, *fp2;

	if (mode == 1) {
#ifdef REALMZ_UNIFIED_BUILD
		if ((fp = fopen(":Data Files:CS", "r+b")) == NULL) scratch(100);
#else
		if ((fp = fopen(":Data Files:Log", "r+b")) == NULL) scratch(100);
#endif
		fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
#ifdef REALMZ_SDL_BUILD
		BE_SwapShopRec(&logdata);
		fwrite(&logdata, sizeof(logdata), 1, fp);
		BE_SwapShopRec(&logdata);
#else
		fwrite(&logdata, sizeof(logdata), 1, fp);
#endif
		fclose(fp);
	}
	if (mode == 2) {
#ifdef REALMZ_UNIFIED_BUILD
		if ((fp = fopen(":Data Files:CS", "rb")) == NULL) scratch(101);
#else
		if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(101);
#endif
		if ((fp2 = fopen(destname, "wb")) == NULL) scratch(102);
		while (fread(&logdata, sizeof(logdata), 1, fp)) {
			if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch(103);
		}
		fclose(fp);
		fclose(fp2);
		setftype(destname, "TEXT");
		if (logloaded) loadlog(0);
	}
}

/****************************** load (0xA004E92A, 5114B) *************************************/
/* Realmz 6.1.2 saved-game loader with checkforerrors(), 20-option marks, and scenario fallback. */
short load(void)
{
	FILE *fp = NULL, *op = NULL;
	long serial = 0;
	long checksum = 0;
	WindowPtr splash = 0L;
	PicHandle picturehandle;
	short choice, t;
	Boolean showing = 0;
	char hold[256];

	strcpy(hold, ":Save:Game ");
	choice = fileprep(1);
	if (background) {
		DrawDialog(background);
		gCurrent = background;
	}
	if (!choice) return 0;

	lowdisk = 0;
	GetVInfo(0, tempstr, &temp, &templong);
	if (templong < 512000L) lowdisk = 1;

	switch (choice) {
	case 4:  strcat(hold, "A:"); break;
	case 5:  strcat(hold, "B:"); break;
	case 6:  strcat(hold, "C:"); break;
	case 7:  strcat(hold, "D:"); break;
	case 8:  strcat(hold, "E:"); break;
	case 9:  strcat(hold, "F:"); break;
	case 10: strcat(hold, "G:"); break;
	case 11: strcat(hold, "H:"); break;
	case 12: strcat(hold, "I:"); break;
	case 13: strcat(hold, "J:"); break;
	}

	strcpy(filename, hold);
	strcat(filename, "Data I1");
	if ((fp = fopen(filename, "rb")) == NULL) {
		warn(11);
		return 0;
	}
	fclose(fp);

	if (look == 0L) {
		gCurrent = background;
		SetPort(background);
		TextFont(font);
		TextSize(32);
		BackColor(blackColor);
		ForeColor(yellowColor);
		DialogStr(2, (StringPtr)"\pLoading......Please wait.");
	} else {
		if (!incombat_w) centerpict();
		else centerfield(screensize ? 7 : 5, screensize ? 6 : 5);
		flashmessage("\pReverting to a previously saved game, please wait...", 25, 350 + gVOffset, -1, 0);
		showing = 1;
		partyloss(1);
	}

	if (currentscenario < 7) currentscenario = 10;
	CheckItem(gGame, currentscenario, 0);
	save_extra3[0] = 0;

	strcpy(filename, hold);
	strcat(filename, "Data I1");
	if ((fp = fopen(filename, "rb")) == NULL) {
		warn(11);
		return 0;
	}

	moneypool[2] = moneypool[1] = moneypool[0] = 0;
	fread(c, 0x1470, 1, fp);
#ifdef REALMZ_SDL_BUILD
	for (t = 0; t < 6; t++) BE_SwapCharRecord(&c[t]);
#endif
	for (t = 0; t < 6; t++) fixup_char_read_612(&c[t]);
#ifdef REALMZ_UNIFIED_BUILD
	{
#ifdef REALMZ_SDL_BUILD
#pragma pack(push, 2)
#endif
		/* Exact 556-byte Classic Mac Data I1 core block (26 + 8 + 446 + 76 bytes) */
		struct {
			short s_currentscenario, s_howhard, s_fat, s_partycondition[10];
			float s_percent, s_hardpercent;
			char s_deltax, s_deltay;
			char s_scenarioname[256];
			char s_killparty, s_charnum, s_head, s_currentshop;
			char s_quest[128];
			char s_commandkey, s_cl, s_cr, s_charselectnew;
			char s_map[20];
			char s_inscroll, s_indung, s_view, s_editon, s_incamp, s_initems, s_inswap, s_inbooty, s_shopavail, s_campavail;
			char s_intemple, s_inshop, s_swapavail, s_templeavail, s_tradeavail, s_canshop, s_shopequip, s_lastcaste;
			char s_lastspell[6][2];
			char s_combatround, s_lastpix;
			long s_x, s_y, s_wallx, s_wally, s_dunglevel, s_partyx, s_partyy;
			long s_reclevel, s_maxlevel, s_landlevel, s_lookx, s_looky;
			long s_fieldx, s_fieldy, s_floorx, s_floory, s_moneypool[3];
		} sb;
#ifdef REALMZ_SDL_BUILD
#pragma pack(pop)
#endif
		fread(&sb, sizeof(sb), 1, fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapDataI1SB(&sb);
#endif
		currentscenario = sb.s_currentscenario; howhard = sb.s_howhard; fat = sb.s_fat;
		BlockMove(sb.s_partycondition, partycondition, 20L);
		percent = sb.s_percent; hardpercent = sb.s_hardpercent;
		deltax = sb.s_deltax; deltay = sb.s_deltay;
		BlockMove(sb.s_scenarioname, scenarioname, 256L);
		killparty = sb.s_killparty; charnum = sb.s_charnum;
		head = sb.s_head; currentlog = sb.s_currentshop;
		BlockMove(sb.s_quest, quest, 128L);
		commandkey = sb.s_commandkey; cl = sb.s_cl; cr = sb.s_cr; charselectnew = sb.s_charselectnew;
		BlockMove(sb.s_map, haveitem, 20L);
		inscroll = sb.s_inscroll; indung = sb.s_indung; viewtype = sb.s_view; editon = sb.s_editon;
		incamp = sb.s_incamp; initems = sb.s_initems; inswap = sb.s_inswap; inbooty = sb.s_inbooty;
		campavail = sb.s_campavail; intemple = sb.s_intemple; inshop = sb.s_inshop;
		templeavail = sb.s_templeavail; shopequip = sb.s_shopequip; lastcaste = sb.s_lastcaste;
		logloaded = (sb.s_shopavail || sb.s_canshop) ? 1 : 0;
		BlockMove(sb.s_lastspell, lastspell, 12L);
		combatround = sb.s_combatround; lastpix = -1;
		x = sb.s_x; dunglevel = sb.s_dunglevel; partyx = sb.s_partyx; partyy = sb.s_partyy;
		reclevel[0] = sb.s_reclevel; maxlevel = sb.s_maxlevel;
		landlevel = sb.s_landlevel; lookx = sb.s_lookx; looky = sb.s_looky;
		fieldx = sb.s_fieldx; fieldy = sb.s_fieldy; floorx = sb.s_floorx; floory = sb.s_floory;
		BlockMove(sb.s_moneypool, moneypool, 12L);
	}
#else
	fread(&currentscenario, 2, 13, fp);
	fread(&percent, 4, 2, fp);
	fread(&deltax, 1, 0x1BE, fp);
	fread(&x, 4, 19, fp);
#endif
	fread(&tyme, 18, 1, fp);
	fread(extra_save33, 1, 30, fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapTyme(&tyme);
	BE_SwapExtraSave33(extra_save33);
#endif
	multiview = extra_save33[0];
	updatedir = extra_save33[1];
	monsterset = extra_save33[2];
	inbank = extra_save33[3];
	BlockMove(&extra_save33[4], bankmoney, 12L);
	BlockMove(&extra_save33[16], &temple_id, 2L);
	inboat = extra_save33[18];
	flag_07cc = extra_save33[20];
	fread(save_extra2, 0x1068, 1, fp);
	fread(save_extra3, 2, 2, fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapHoldover(save_extra2);
	BE_SwapShorts(save_extra3, 2);
#endif
	heldover = save_extra3[0];
	{
		long savedserial;
		fread(&savedserial, 4, 1, fp);
	}
	fread(&save_flag_c1, 1, 1, fp);
	fread(save_opts, 0x28, 1, fp);
	fread(char_extra6, 6, 1, fp);
	fread(quickspells, 0x1E0, 1, fp);
	fread(save_buf_3000, 3000, 1, fp);
	fread(save_block_88ec, 2, 10, fp);
	fread(save_block_4442, 0x438, 1, fp);
	fread(save_block_487a, 12, 1, fp);
	fread(save_block_7f04, 0x28, 1, fp);
	fread(&checksum, 4, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapQuickSpells(quickspells);
	BE_SwapShorts(save_block_88ec, 10);
	BE_SwapSaveBlock4442(save_block_4442);
	BE_SwapShorts(save_block_487a, 6);
	BE_SwapShorts(save_block_7f04, 20);
	BE_Swap32(&checksum);
#endif

	for (t = 0; t <= charnum; t++) {
		characterl = c[t];
		checkforerrors();
		c[t] = characterl;
	}

	if ((landlevel + floory + floorx + partyy + partyx + looky + lookx) != checksum) {
		scratch2(6);
	}
	GetNextEvent(everyEvent, &gTheEvent);

	if (!checkreg_515()) {
		for (t = 0; t <= charnum; t++) {
			if (c[t].level > 7) scratch(456);
		}
	}

	for (t = 0; t < 17; t++) {
		if (save_opts[t] == 0) SetItemMark(musicmenu, t + 8, 0);
		else if (save_opts[t] == 1) SetItemMark(musicmenu, t + 8, 0x13);
		else if (save_opts[t] == 2) SetItemMark(musicmenu, t + 8, -41);
	}

	viewtype = 1;

	if (!checkreg_515() && currentscenario > 10) {
		CheckItem(gGame, 10, 1);
		currentscenario = 10;
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		if (showing) flashmessage("\p", 10, 10, -1, 0);
		warn(65);
		return 0;
	}

	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	strcpy(filename, (char *)tempstr);
	if (!openscenario((char *)tempstr, 0)) {
		currentscenario += 5;
		GetItem(gGame, currentscenario, tempstr);
		PtoCstr(tempstr);
		strcpy(filename, (char *)tempstr);
		if (!openscenario((char *)tempstr, 0)) {
			CheckItem(gGame, 10, 1);
			strcpy(scenarioname, ":Scenarios:City of Bywater:");
			currentscenario = 10;
			if (showing) flashmessage("\p", 10, 10, -1, 0);
			warn(69);
			if (background) return 0;
			quitgame(0);
		}
	}

	if ((currentscenario < topfantasoftsceanrio) && (CountResources('RLMZ') - 1 != currentscenario - 5) && (CountResources('RLMZ') != 1)) {
		warn(92);
		scratch(-502);
	}

	picturehandle = GetPicture(32128);
	if (picturehandle) {
		splash = GetNewCWindow(131, 0L, (WindowPtr)-1L);
		SizeWindow(splash, 320, 320, 0);
		if (look) MoveWindow(splash, GlobalLeft + gHOffset / 2, GlobalTop + gVOffset / 2, 0);
		else MoveWindow(splash, GlobalLeft + 160, GlobalTop + 70, 0);
		ShowWindow(splash);
		itemRect.top = itemRect.left = 0;
		itemRect.bottom = itemRect.right = 320;
		SetPort(splash);
		DrawPicture(picturehandle, &itemRect);
	}

	CheckItem(gGame, currentscenario, 1);
	killparty = 0;
	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1 || c[t].condition[25]) killparty++;
	}

	if (partycondition[0]) seg09_2396(partycondition[0] / 30 + 1);
	else seg09_2396(0);

	strcpy(filename, hold);
	strcat(filename, "Data H1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(66);
	if ((op = fopen(":Data Files:CT", "w+b")) == NULL) scratch(67);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch(68);
	}
	fclose(op);
	fclose(fp);

	strcpy(filename, hold);
	strcat(filename, "Data TD3");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(69);
	if ((op = fopen(":Data Files:CTD3", "w+b")) == NULL) scratch(70);
	while (fread(ctd3_buf, sizeof(ctd3_buf), 1, fp) == 1) {
		if (!fwrite(ctd3_buf, sizeof(ctd3_buf), 1, op)) scratch(71);
	}
	fclose(op);
	fclose(fp);

	strcpy(filename, hold);
	strcat(filename, "Data F1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(72);
	if ((op = fopen(":Data Files:CE", "w+b")) == NULL) scratch(73);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, op)) scratch(74);
		for (t = 0; t < 4; t++) {
			if (!fwrite(str_buf[t], 80, 1, op)) scratch(75);
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(filename, hold);
	strcat(filename, "Data G1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(76);
	if ((op = fopen(":Data Files:CE2", "w+b")) == NULL) scratch(77);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, op)) scratch(78);
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, op)) scratch(79);
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(filename, hold);
	strcat(filename, "Data D1");
	if ((fp = fopen(filename, "rb")) == NULL) {
		warn(129);
	} else {
		if ((op = fopen(":Data Files:DN", "w+b")) == NULL) scratch(81);
		while (fread(note_buf33, sizeof(note_buf33), 1, fp) == 1) {
			if (!fwrite(note_buf33, sizeof(note_buf33), 1, op)) scratch(82);
		}
		fclose(op);
		fclose(fp);

		strcpy(filename, hold);
		strcat(filename, "Data C1");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(83);
		if ((op = fopen(":Data Files:WN", "w+b")) == NULL) scratch(84);
		while (fread(note_buf33, sizeof(note_buf33), 1, fp) == 1) {
			if (!fwrite(note_buf33, sizeof(note_buf33), 1, op)) scratch(85);
		}
		fclose(op);
		fclose(fp);
	}

	t = 0;
	strcpy(filename, hold);
	strcat(filename, "Data B1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(86);
	if ((op = fopen(":Data Files:CD", "w+b")) == NULL) scratch(87);
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		t++;
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(88);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(89);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(90);
	}
	fclose(fp);
	fclose(op);

	t = 0;
	strcpy(filename, hold);
	strcat(filename, "Data A1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(91);
	if ((op = fopen(":Data Files:CL", "w+b")) == NULL) scratch(92);
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		t++;
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		fread(landmap, 0x1FA4, 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(93);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(94);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(95);
		if (!fwrite(landmap, 0x1FA4, 1, op)) scratch(27);
	}
	fclose(fp);
	fclose(op);

	strcpy(filename, hold);
	strcat(filename, "Data E1");
	if ((op = fopen(":Data Files:CS", "w+b")) == NULL) scratch(96);
	if ((fp = fopen(filename, "rb")) == NULL) scratch(97);
	while (fread(&logdata, sizeof(logdata), 1, fp)) {
		if (!fwrite(&logdata, sizeof(logdata), 1, op)) scratch(98);
	}
	fclose(fp);
	fclose(op);

	lowdisk = 0;
	charselectnew = 0;
	charselectold = 0;
	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 1);
	if (logloaded) loadlog(0);
	updatemonstermenu(currentscenario);
	setspellsmenu();
	updatenpcmenu();

	if (look == 0L) {
		SetPort(background);
		BackColor(blackColor);
		ForeColor(yellowColor);
		DialogStr(2, (StringPtr)"\p");
		BackColor(whiteColor);
		ForeColor(blackColor);
		if (showing && background) flashmessage("\p", 10, 10, -1, 0);
	} else {
		if (showing) flashmessage("\p", 25, 350 + gVOffset, -1, 0);
	}
	NEW_515_seg02_35F4();
	if (splash) DisposeWindow(splash);
	return 1;
}
