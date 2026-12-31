/* Realmz 3.3 -- loadsavedgame_seg06.c */

/****************************** loadsavedgame (CODE 06 + 0x385C, 4192B) **********************/
/* Prompt for save slot A-J, restore belowA5 state + c[6], and copy Data files into :Data Files:. */
/* Changed in 3.3: disk-space check, extended Data I1 state + registration check, 10-level cap, landmap copy. */
short loadsavedgame(void)
{
	FILE *fp = NULL, *op = NULL;
	long serial = 0;
	WindowPtr splash = 0L;
	PicHandle picturehandle;
	short choice, t;
	Boolean showing = 0;
	char hold[80];
	char fname[80];

	strcpy(hold, ":Save:Game ");
	choice = fileprep(1);
	if (background) {
		DrawDialog(background);
		gCurrent = background;
	}
	if (!choice) return 0;

	/* Added in 3.3: low-disk-space check */
	lowdisk = 0;
	GetVInfo(0, tempstr, &temp, &templong);
	if (templong < 512000L) lowdisk = 1;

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

	strcpy(fname, hold);
	strcat(fname, "Data I1");
	if ((fp = fopen(fname, "rb")) == NULL) {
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
		DialogStr(2, (char *)"\pLoading......Please wait.");
	} else {
		if (!incombat_w) centerpict();
		else centerfield(5, 5);
#ifdef REALMZ_UNIFIED_BUILD
		flashmessage("\pReverting to a previously saved game, please wait...", 25, 350, -1, 0);
#else
		flashmessage("Reverting to a previously saved game, please wait...", 25, 350, -1, 0);
#endif
		showing = 1;
		partyloss(1);
	}

	if (currentscenario < 5) currentscenario = 5;
	CheckItem(gGame, currentscenario, 0);
	save_extra3[0] = 0;

	strcpy(fname, hold);
	strcat(fname, "Data I1");
	if ((fp = fopen(fname, "rb")) == NULL) {
		warn(11);
		return 0;
	}

#ifdef REALMZ_UNIFIED_BUILD
	{
		char save_pad[142];
		fread(&currentscenario, 2, 1, fp);
		fread(&howhard, 2, 1, fp);
		fread(&fat, 2, 1, fp);
		fread(partycondition, 2, 10, fp);
		fread(&percent, 4, 1, fp);
		fread(&hardpercent, 4, 1, fp);
		fread(&deltax, 1, 1, fp);
		fread(&deltay, 1, 1, fp);
		fread(scenarioname, 1, 50, fp);
		fread(&indung, 1, 1, fp);
		fread(&charnum, 1, 1, fp);
		fread(&currentlog, 1, 1, fp);
		fread(&logloaded, 1, 1, fp);
		fread(haveitem, 1, 32, fp);
		fread(select, 1, 10, fp);
		fread(save_pad, 1, 142, fp);
		fread(&x, 4, 1, fp);
		fread(&dunglevel, 4, 1, fp);
		fread(&partyx, 4, 1, fp);
		fread(&partyy, 4, 1, fp);
		fread(reclevel, 4, 5, fp);
		fread(&landlevel, 4, 1, fp);
		fread(&lookx, 4, 1, fp);
		fread(&looky, 4, 1, fp);
		fread(&fieldx, 4, 1, fp);
		fread(&fieldy, 4, 1, fp);
		fread(&floorx, 4, 1, fp);
		fread(&floory, 4, 1, fp);
		fread(moneypool, 4, 3, fp);
	}
#else
	fread(&currentscenario, 2, 13, fp);
	fread(&percent, 4, 2, fp);
	fread(&deltax, 1, 240, fp);
	fread(&x, 4, 19, fp);
#endif
	fread(&tyme, 18, 1, fp);
	fread(c, 0xC30, 1, fp);
	/* Changed in 3.3: expanded Data I1 state blocks */
	fread(extra_save33, 1, 30, fp);
	fread(save_extra2, 0x4EC, 1, fp);
	fread(save_extra3, 2, 2, fp);
	fread(&serial, 4, 1, fp);
	fread(&save_flag_c1, 1, 1, fp);
	fread(save_opts, 0x28, 1, fp);
	fread(char_extra6, 6, 1, fp);
	fread(char_extra_1e0, 0x1E0, 1, fp);
	fread(save_buf_3000, 3000, 1, fp);

	if (reg_flag == 'B') {
		if (!fread(reg_name_buf, 0x28, 1, fp)) {
			if (showing) flashmessage("", 25, 350, -1, 0);
			showing = 0;
			warn(125);
			if (!registergame(1)) quitgame(0);
		} else {
			strcpy(reg_name_cur, reg_name_buf);
			checkpiratename();
		}
	}
	if (reg_override) reg_serial = serial;
	if (serial != reg_serial && reg_flag == 'B') {
		warn(110);
		quitgame(0);
	}
	fclose(fp);

	for (t = 0; t < 11; t++) {
		if (!save_opts[t]) CheckItem(gOptionsMenu, t + 8, 1);
		else CheckItem(gOptionsMenu, t + 8, 0);
	}

	viewtype = 1;

	if (!checkdemo() && currentscenario > 5) {
		CheckItem(gGame, 5, 1);
		currentscenario = 5;
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		if (showing) flashmessage("", 10, 10, -1, 0);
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
		if (showing) flashmessage("", 10, 10, -1, 0);
		warn(69);
		if (background) return 0;
		quitgame(0);
	}

	if ((CountResources('RLMZ') - 1 != currentscenario) && (CountResources('RLMZ') != 1)) {
		warn(92);
		scratch(-502);
	}

	picturehandle = GetPicture(32128);
	if (picturehandle) {
		splash = GetNewCWindow(131, 0L, (WindowPtr)-1L);
		if (look) MoveWindow(splash, GlobalLeft, GlobalTop, 0);
		else MoveWindow(splash, GlobalLeft + 160, GlobalTop + 70, 0);
		ShowWindow(splash);
		itemRect.top = itemRect.left = 0;
		itemRect.bottom = itemRect.right = 320;
		SetPort(splash);
		DrawPicture(picturehandle, &itemRect);
		GetIndString(tempstr, 1, 3);
		getversion(2);
		TextSize(18);
		TextFace(bold);
		ForeColor(redColor);
		MoveTo(90, 15);
		DrawString(scenario_title);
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
	if ((fp = fopen(fname, "rb")) == NULL) scratch(66);
	if ((op = fopen(":Data Files:CT", "w+b")) == NULL) scratch(67);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch(68);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data TD3");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(69);
	if ((op = fopen(":Data Files:CTD3", "w+b")) == NULL) scratch(70);
	while (fread(ctd3_buf, sizeof(ctd3_buf), 1, fp) == 1) {
		if (!fwrite(ctd3_buf, sizeof(ctd3_buf), 1, op)) scratch(71);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(72);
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

	strcpy(fname, hold);
	strcat(fname, "Data G1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(76);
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

	strcpy(fname, hold);
	strcat(fname, "Data D1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(80);
	if ((op = fopen(":Data Files:DN", "w+b")) == NULL) scratch(81);
	while (fread(note_buf33, sizeof(note_buf33), 1, fp) == 1) {
		if (!fwrite(note_buf33, sizeof(note_buf33), 1, op)) scratch(82);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(83);
	if ((op = fopen(":Data Files:WN", "w+b")) == NULL) scratch(84);
	while (fread(note_buf33, sizeof(note_buf33), 1, fp) == 1) {
		if (!fwrite(note_buf33, sizeof(note_buf33), 1, op)) scratch(85);
	}
	fclose(op);
	fclose(fp);

	t = 0;
	strcpy(fname, hold);
	strcat(fname, "Data B1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(86);
	if ((op = fopen(":Data Files:CD", "w+b")) == NULL) scratch(87);
	while (fread(&door, sizeof(door), 1, fp) == 1 && t < 10) {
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
	strcpy(fname, hold);
	strcat(fname, "Data A1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(91);
	if ((op = fopen(":Data Files:CL", "w+b")) == NULL) scratch(92);
	while (fread(&door, sizeof(door), 1, fp) == 1 && t < 10) {
		t++;
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		/* Added in 3.3: 90x90 landmap block */
		fread(landmap, 0x1FA4, 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(93);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(94);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(95);
		if (!fwrite(landmap, 0x1FA4, 1, op)) scratch(27);
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	if ((op = fopen(":Data Files:CS", "w+b")) == NULL) scratch(96);
	if ((fp = fopen(fname, "rb")) == NULL) scratch(97);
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
		DialogStr(2, "");
		BackColor(whiteColor);
		ForeColor(blackColor);
		if (showing && background) flashmessage("", 10, 10, -1, 0);
	} else {
		if (showing) flashmessage("", 25, 350, -1, 0);
	}
	if (splash) DisposeWindow(splash);
	return 1;
}
