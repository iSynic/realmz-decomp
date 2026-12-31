/* Realmz 4.1.2 -- menuinit.c */

/****************************** MenuInit (0xA00B004A, 1584B) ***************************/
/* Changed in 4.1.2: prefer items shifted +2 (9..12), scenario loop 5..15, Arcana Data check, PC Editor 4.0/DEMO */
void MenuInit(void)
{
	register short t = 0;
	register short refnum;
	FILE *fp = NULL;
	char savedver[256];
	char unused[4];

	copywright = GetNewMBar(129);
	SetMenuBar(copywright);
	copy_menu = GetMHandle(133);
	strcpy(savedver, (char *)versionstr);
	myMenuBar = GetNewMBar(128);
	SetMenuBar(myMenuBar);
	gScenario = GetMHandle(200);
	gApple = GetMHandle(128);
	gFile = GetMHandle(129);
	gGame = GetMHandle(130);
	gOptions = GetMHandle(139);
	gParty = GetMHandle(136);
	gBeast = GetMHandle(132);
	prefer = GetMHandle(137);
	gMenu146 = GetMHandle(146);
	gMenu145 = GetMenu(145);
	currentscenario = 0;
	CheckItem(gGame, 5, true);
	gSound = GetMenu(135);
	InsertMenu(gSound, -1);
	gSpeed = GetMenu(134);
	InsertMenu(gSpeed, -1);
	AddResMenu(gApple, 'DRVR');
	for (t = 1; t < 20; t++) {
		AppendMenu(gScenario, "\p------------");
		DisableItem(gScenario, t + 3);
	}
	GetItem(prefer, 10, tempstr);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	CtoPstr((char *)versionstr);
	SetItem(prefer, 10, tempstr);

	if (checkreg_515()) {
		checkpirate(regserial);
		checkpiratename(regserial);
		checkscenarios();
	} else {
		if (!seenit) shareware();
		seenit = 1;
	}

	for (t = 5; t < 16; t++) {
		GetIndString(tempstr, 3, 1);
		GetItem(gGame, t, tempstr);
		if (StringWidth(tempstr)) {
			PtoCstr(tempstr);
			strcpy(filename, ":Scenarios:");
			strcat(filename, (char *)tempstr);
			strcat(filename, ":Scenario");
			CtoPstr(filename);
			refnum = OpenResFile((StringPtr)filename);
			if (refnum != -1) {
				CtoPstr((char *)tempstr);
				getversion(2);
				if (refnum > 0) CloseResFile(refnum);
				refnum = -1;
				PtoCstr(tempstr);
				PtoCstr(versionstr);
				strcat((char *)tempstr, " - ");
				strcat((char *)tempstr, (char *)versionstr);
				CtoPstr((char *)tempstr);
				AppendMenu(prefer, tempstr);
			} else {
				strcat((char *)tempstr, " - ");
				strcat((char *)tempstr, "Not Installed");
				CtoPstr((char *)tempstr);
				AppendMenu(prefer, tempstr);
				DisableItem(prefer, t + 12);
			}
		}
	}

	GetItem(prefer, 11, tempstr);
	PtoCstr(tempstr);
	getversion(5);
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	SetItem(prefer, 11, tempstr);

	GetItem(prefer, 12, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Data Files:Data S");
	if (temp != -1) {
		getversion(6);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Unknown ???");
		DisableItem(prefer, 12);
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 12, tempstr);

	GetItem(prefer, 13, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Data Files:Data Race");
	if (temp != -1) {
		getversion(20);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Unknown ???");
		DisableItem(prefer, 13);
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 13, tempstr);

	GetItem(prefer, 14, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Data Files:Data Caste");
	if (temp != -1) {
		getversion(21);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Unknown ???");
		DisableItem(prefer, 14);
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 14, tempstr);

	GetItem(prefer, 15, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Character Editor 5.0");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.1");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.2");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.3");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.4");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.5");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.6");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.0.7");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.1");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.1.1");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.1.2");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 5.1.3");
	if (temp == -1) temp = OpenResFile("\p:Character Editor (DEMO)");
	if (temp != -1) {
		getversion(1);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Not Installed");
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 15, tempstr);

	strcpy((char *)versionstr, savedver);
	DisableItem(gScenario, 0);
	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, volume + 2, 19);
	SetItemMark(gSound, musicvol + 12, 19);
	for (t = 0; t < 14; t++) {
		SetItemMark(gMenu145, t + 8, 19);
	}
	currentscenario = 5;
	if (lastscenario_515 > 5) currentscenario = lastscenario_515;
	CheckItem(gGame, currentscenario, true);
}

/****************************** updatemonstermenu (0xA00B061A, 954B) *******************/
/* Changed in 3.3: filters out monsters with monpick.hidden != 0; max count raised to 250. */
void updatemonstermenu(short currentload)
{
	static short lastload;
	short filecount;
	short numofitems, t, tt, temp;
	char name1[255], name2[255];
	FILE *fp = NULL;
	Boolean quickload;

updatenewfile:
	filecount = count = quickload = 0;
	numofitems = CountMItems(gBeast);
	getfilename("Data MENU");
	if ((fp = fopen(filename, "rb")) == NULL) goto neednewfile;
	if (!fread(&menupos, sizeof(menupos), 1, fp)) {
		fclose(fp);
		goto neednewfile;
	}
	quickload = true;
	fclose(fp);

neednewfile:
	if (lastload != currentload) {
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(116);
		if (quickload) {
			for (t = 0; t < 250; t++) {
				if (menupos[t]) {
					count++;
					fseek(fp, (long)(menupos[t] - 1) * sizeof(monpick), SEEK_SET);
					fread(&monpick, sizeof(monpick), 1, fp);
					if (monpick.hd && !monpick.hidden) {
						if (monpick.hd == -1) goto finish;
						strcpy(gotword, monpick.monname);
						CtoPstr(gotword);
						if (numofitems < count) AppendMenu(gBeast, (StringPtr)gotword);
						else SetItem(gBeast, count, (StringPtr)gotword);
					}
				}
			}
		} else {
			flashmessage("\pLoading and sorting bestiary.", 50, 70, -1, 0);
			while (fread(&monpick, sizeof(monpick), 1, fp)) {
				filecount++;
				strcpy(gotword, "");
				if (count > 250) goto finish;
				if (monpick.hd && !monpick.hidden) {
					if (monpick.hd == -1) goto finish;
					count++;
					menupos[count] = filecount;
					strcpy(gotword, monpick.monname);
					CtoPstr(gotword);
					if (numofitems < count) AppendMenu(gBeast, (StringPtr)gotword);
					else SetItem(gBeast, count, (StringPtr)gotword);
				}
			}
		}
finish:
		fclose(fp);
		lastload = currentload;
		if (!quickload) {
			for (t = 1; t < count; t++) {
				for (tt = 1; tt < count; tt++) {
					GetItem(gBeast, tt, (StringPtr)name1);
					GetItem(gBeast, tt + 1, (StringPtr)name2);
					PtoCstr((StringPtr)name1);
					PtoCstr((StringPtr)name2);
					if (((short)strlen(name1)) && ((short)strlen(name2))) {
						if (strcmp(name1, name2) > 0) {
							temp = menupos[tt];
							menupos[tt] = menupos[tt + 1];
							menupos[tt + 1] = temp;
							CtoPstr(name1);
							CtoPstr(name2);
							SetItem(gBeast, tt + 1, (StringPtr)name1);
							SetItem(gBeast, tt, (StringPtr)name2);
						}
					}
				}
			}
			getfilename("Data MENU");
			if ((fp = fopen(filename, "w+b")) == NULL) scratch(117);
			fwrite(&menupos, sizeof(menupos), 1, fp);
			fclose(fp);
			setfiletype(filename, "scen");
			flashmessage("\p", 50, 70, -1, 0);
			lastload = -1;
			goto updatenewfile;
			lastload = -1;
		}
	}
}
