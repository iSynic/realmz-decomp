/* Realmz 2.0.4 -- loadsavedgame_seg06.c */

/****************************** loadsavedgame (CODE 06 + 0x38B4, 3788B) **********************/
/* Prompt for save slot A-J, restore belowA5 state + c[6], and copy Data files into :Data Files:. */
short loadsavedgame(void)
{
	FILE *fp = NULL, *op = NULL;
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
		centerpict();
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

	strcpy(fname, hold);
	strcat(fname, "Data I1");
	if ((fp = fopen(fname, "rb")) == NULL) {
		warn(11);
		return 0;
	}

#ifdef REALMZ_UNIFIED_BUILD
	{
		SaveShorts204 ss;
		SaveFloats204 sf;
		SaveBytes204 sb;
		SaveLongs204 sl;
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
	fread(extra_save, 1, 10, fp);
	fclose(fp);

	viewtype = 1;

	if (reg_flag == 'B') {
		if (showing) flashmessage("", 25, 350, -1, 0);
		if (background)
#ifdef REALMZ_UNIFIED_BUILD
			flashmessage("\pThis is a registered saved game.", 10, 10, -1, 0);
#else
			flashmessage("This is a registered saved game.", 10, 10, -1, 0);
#endif
		else
#ifdef REALMZ_UNIFIED_BUILD
			flashmessage("\pThis is a registered saved game.", 25, 350, -1, 0);
#else
			flashmessage("This is a registered saved game.", 25, 350, -1, 0);
#endif
		showing = 1;
	}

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
		if (background) return 0;
		exit(0);
	}

	if ((CountResources('RLMZ') - 1 != currentscenario) && (CountResources('RLMZ') != 1)) {
		warn(92);
		scratch(-502);
	}

	if (look) {
		picturehandle = GetPicture(32128);
		if (picturehandle) {
			splash = GetNewCWindow(131, 0L, (WindowPtr)-1L);
			MoveWindow(splash, GlobalLeft, GlobalTop, 0);
			ShowWindow(splash);
			itemRect.top = itemRect.left = 0;
			itemRect.bottom = itemRect.right = 320;
			SetPort(splash);
			DrawPicture(picturehandle, &itemRect);
			GetIndString(tempstr, 1, 3);
			getversion((char *)tempstr, 2);
			TextFace(bold);
			ForeColor(redColor);
			MoveTo(60, 15);
			DrawString(tempstr);
		}
	}

	CheckItem(gGame, currentscenario, 1);
	killparty = 0;
	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1 || c[t].condition[25]) killparty++;
	}

	if (partycondition[0]) seg09_2396(partycondition[0] / 30 + 1);
	else seg09_2396(0);

	strcpy(fname, hold);
	strcat(fname, "Journal");
	if ((fp = fopen(fname, "rb")) != NULL) {
		if ((op = fopen(":Data Files:Journal", "w+b")) == NULL) scratch(398);
		while (fread(tempstr, 256, 1, fp) == 1) {
			if (!fwrite(tempstr, 256, 1, op)) scratch(397);
		}
		fclose(op);
		fclose(fp);
	}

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
	while (fread(note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		if (!fwrite(note_buf204, sizeof(note_buf204), 1, op)) scratch(82);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(83);
	if ((op = fopen(":Data Files:WN", "w+b")) == NULL) scratch(84);
	while (fread(note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		if (!fwrite(note_buf204, sizeof(note_buf204), 1, op)) scratch(85);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data B1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(86);
	if ((op = fopen(":Data Files:CD", "w+b")) == NULL) scratch(87);
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(88);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(89);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(90);
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data A1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(91);
	if ((op = fopen(":Data Files:CL", "w+b")) == NULL) scratch(92);
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(93);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(94);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(95);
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

	charselectnew = 0;
	charselectold = 0;
	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 1);
	if (logloaded) loadlog(0);
	updatemonstermenu(currentscenario);
	setspellsmenu();

	if (look == 0L) {
		if (showing) flashmessage("", 25, 350, -1, 0);
		SetPort(background);
		BackColor(blackColor);
		ForeColor(yellowColor);
		DialogStr(2, "");
		BackColor(whiteColor);
		ForeColor(blackColor);
	} else {
		if (showing) flashmessage("", 25, 350, -1, 0);
	}
	if (splash) DisposeWindow(splash);
	return 1;
}
