/* Realmz 2.4 -- menuinit.c */

/****************************** MenuInit (CODE 11 + 0x03EE, 510B) ****************************/
/* Builds the menu bar, populates map/scenario menus, checks registration & sound/speed marks */
void MenuInit(void)
{
	short t = 0;
	FILE *fp = NULL;

	copywright = GetNewMBar(129);
	SetMenuBar(copywright);
	copy_menu = GetMHandle(133);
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
	GetItem(prefer, 7, tempstr);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	CtoPstr((char *)versionstr);
	SetItem(prefer, 7, tempstr);
	if (doreg()) {
		for (t = 5; t < 20; t++) {
			GetIndString(tempstr, 3, 1);
			GetItem(gGame, t, tempstr);
			if (StringWidth(tempstr)) {
				PtoCstr(tempstr);
				if (testscenario((char *)tempstr, 0)) EnableItem(gGame, t);
				else DisableItem(gGame, t);
			}
		}
	} else {
		if (!seenit) aboutrealmz();
		seenit = 1;
	}
	DisableItem(gScenario, 0);
	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, volume + 1, 19);
	currentscenario = 5;
}

/****************************** updatemonstermenu (CODE 11 + 0x05EC, 938B) *******************/
/* Loads or rebuilds and alphabetically sorts the scenario bestiary menu (Data MENU / Data MD) */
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
					if (monpick.hd) {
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
				if (count > 200) goto finish;
				if (monpick.hd) {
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
			setfileinfo("scen", filename);
			flashmessage("\p", 50, 70, -1, 0);
			lastload = -1;
			goto updatenewfile;
			lastload = -1;
		}
	}
}
