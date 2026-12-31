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
		fwrite(&logdata, sizeof(logdata), 1, fp);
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
		else centerfield(7, 6);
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
	for (t = 0; t < 6; t++) fixup_char_read_612(&c[t]);
#ifdef REALMZ_UNIFIED_BUILD
	{
		struct {
			short s_currentscenario, s_howhard, s_fat, s_partycondition[10];
			float s_percent, s_hardpercent;
			char s_deltax, s_deltay, s_scenarioname[50], s_indung, s_charnum, s_currentlog, s_logloaded, s_haveitem[32], s_select[10], s_pad[348];
			long s_x, s_dunglevel, s_partyx, s_partyy, s_reclevel[5], s_landlevel, s_lookx, s_looky, s_fieldx, s_fieldy, s_floorx, s_floory, s_moneypool[3];
		} sb;
		fread(&sb, sizeof(sb), 1, fp);
		currentscenario = sb.s_currentscenario; howhard = sb.s_howhard; fat = sb.s_fat;
		BlockMove(sb.s_partycondition, partycondition, 20L);
		percent = sb.s_percent; hardpercent = sb.s_hardpercent;
		deltax = sb.s_deltax; deltay = sb.s_deltay;
		BlockMove(sb.s_scenarioname, scenarioname, 50L);
		indung = sb.s_indung; charnum = sb.s_charnum; currentlog = sb.s_currentlog; logloaded = sb.s_logloaded;
		BlockMove(sb.s_haveitem, haveitem, 32L); BlockMove(sb.s_select, select, 10L);
		x = sb.s_x; dunglevel = sb.s_dunglevel; partyx = sb.s_partyx; partyy = sb.s_partyy;
		BlockMove(sb.s_reclevel, reclevel, 20L);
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
	fread(save_extra2, 0x1068, 1, fp);
	fread(save_extra3, 2, 2, fp);
	fread(&serial, 4, 1, fp);
	fread(&save_flag_c1, 1, 1, fp);
	fread(save_opts, 0x28, 1, fp);
	fread(char_extra6, 6, 1, fp);
	fread(char_extra_1e0, 0x1E0, 1, fp);
	fread(save_buf_3000, 3000, 1, fp);
	fread(save_block_88ec, 2, 10, fp);
	fread(save_block_4442, 0x438, 1, fp);
	fread(save_block_487a, 12, 1, fp);
	fread(save_block_7f04, 0x28, 1, fp);
	fread(&checksum, 4, 1, fp);
	fclose(fp);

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

	for (t = 0; t < 20; t++) {
		if (save_opts[t] == 0) SetItemMark(gOptionsMenu, t + 8, 0);
		else if (save_opts[t] == 1) SetItemMark(gOptionsMenu, t + 8, 0x13);
		else if (save_opts[t] == 2) SetItemMark(gOptionsMenu, t + 8, -41);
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
	while (fread(&door, sizeof(door), 1, fp) == 1 && t < 20) {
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
	while (fread(&door, sizeof(door), 1, fp) == 1 && t < 20) {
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
