/* Realmz 6.1.2 -- menuinit.c */

/****************************** MenuInit (0xA0054FD4, 2094B) ***************************/
/* Updated for 6.1.2: 21 blank map items, doreg()->-6003+setfree(), updatescenarioavail(),
 * 20 music items, CheckItem(musicmenu, 1, 1-nomusic), currentscenario=10,
 * prefer items 10..16 (incl. The Family Jewels & Character Editor 6.0..7.1.0). */
void MenuInit(void)
{
	register short t = 0;
	short menucounter;
	char savedver[256];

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
	gMenu145 = GetMHandle(145);
	if (gMenu145 == 0L) {
		gMenu145 = GetMenu(145);
		if (gMenu145 != 0L) InsertMenu(gMenu145, 0);
	}
	gSound = GetMenu(135);
	InsertMenu(gSound, -1);
	gSpeed = GetMenu(134);
	InsertMenu(gSpeed, -1);

	for (t = 1; t < 21; t++) {
		AppendMenu(gScenario, "\p------------");
		DisableItem(gScenario, t + 3);
	}

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Trim trailing blank NUL placeholder items (items 23..31 in MENU 130)
	 * so STR# -6003 community scenarios appear right below Half Truth
	 * separated by a clean divider.
	 */
	while (CountMItems(gGame) > 22) {
		GetItem(gGame, CountMItems(gGame), tempstr);
		if (tempstr[0] == 0 || (tempstr[0] == 1 && (tempstr[1] == 0 || tempstr[1] == ' ')))
			DelMenuItem(gGame, CountMItems(gGame));
		else
			break;
	}
	/* *** END CHANGES *** */

	if (checkreg_515()) {
		short added_custom = 0;
		for (menucounter = 1; menucounter < 100; menucounter++) {
			GetIndString(tempstr, 3, 1);
			GetIndString(tempstr, -6003, menucounter);
			if (StringWidth(tempstr)) {
				/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
				 * Use AppendMenu("\p ") + SetItem so scenario names containing
				 * Classic Mac menu metacharacters (e.g. '(' in "Knewsland (Windows)")
				 * are preserved verbatim, and disable the newly appended item
				 * (CountMItems, not off-by-one menucounter + 23) before
				 * updatescenarioavail() enables installed scenarios.
				 */
				if (!added_custom) {
					AppendMenu(gGame, "\p(-");
					added_custom = 1;
				}
				AppendMenu(gGame, "\p ");
				SetItem(gGame, CountMItems(gGame), tempstr);
				DisableItem(gGame, CountMItems(gGame));
				/* *** END CHANGES *** */
			}
		}
		setfree(regserial);
	} else {
		if (!seenit) {
			shareware();
			seenit = 1;
		}
	}

	updatescenarioavail();

	DisableItem(gScenario, 0);
	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, volume + 2, 19);
	SetItemMark(gSound, musicvol + 12, 19);
	for (t = 0; t < 17; t++) {
		SetItemMark(gMenu145, t + 8, (musictoggle[t] == 2) ? 0xD7 : (musictoggle[t] ? 19 : 0));
	}
	CheckItem(gMenu145, 1, 1 - nomusic);

	currentscenario = 10;
	if (lastscenario_515 > 10) currentscenario = lastscenario_515;
	CheckItem(gGame, currentscenario, true);

	/* Item 10: Realmz */
	GetItem(prefer, 10, tempstr);
	PtoCstr(tempstr);
	{
		short prevRes = CurResFile();
		if (Appl_Rsrc_Fork_Ref_Num > 0) UseResFile(Appl_Rsrc_Fork_Ref_Num);
		getversion(1);
		UseResFile(prevRes);
	}
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	SetItem(prefer, 10, tempstr);

	/* Item 11: Data ID (Items) */
	itemrefnum = OpenResFile("\p:Data Files:Data ID");
	GetItem(prefer, 11, tempstr);
	getversion(5);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	if (itemrefnum != -1) strcat((char *)tempstr, (char *)versionstr);
	else strcat((char *)tempstr, "Unknown");
	CtoPstr((char *)tempstr);
	SetItem(prefer, 11, tempstr);

	/* Item 12: Data S (Spells) */
	temp = OpenResFile("\p:Data Files:Data S");
	GetItem(prefer, 12, tempstr);
	getversion(6);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	if (temp != -1) strcat((char *)tempstr, (char *)versionstr);
	else strcat((char *)tempstr, "Unknown");
	CtoPstr((char *)tempstr);
	SetItem(prefer, 12, tempstr);
	if (temp != -1) CloseResFile(temp);

	/* Item 13: Data Race */
	temp = OpenResFile("\p:Data Files:Data Race");
	GetItem(prefer, 13, tempstr);
	getversion(7);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	if (temp != -1) strcat((char *)tempstr, (char *)versionstr);
	else strcat((char *)tempstr, "Unknown");
	CtoPstr((char *)tempstr);
	SetItem(prefer, 13, tempstr);
	if (temp != -1) CloseResFile(temp);

	/* Item 14: Data Caste */
	temp = OpenResFile("\p:Data Files:Data Caste");
	GetItem(prefer, 14, tempstr);
	getversion(8);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	if (temp != -1) strcat((char *)tempstr, (char *)versionstr);
	else strcat((char *)tempstr, "Unknown");
	CtoPstr((char *)tempstr);
	SetItem(prefer, 14, tempstr);
	if (temp != -1) CloseResFile(temp);

	/* Item 15: The Family Jewels */
	GetItem(prefer, 15, tempstr);
	{
		short prevRes = CurResFile();
		if (jewelsrefnum > 0) UseResFile(jewelsrefnum);
		getversion(9);
		UseResFile(prevRes);
	}
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	SetItem(prefer, 15, tempstr);

	/* Item 16: Character Editor (8r1: 6.0..6.1.2 + 10.0/10.0.1/10.1 DEMO) */
	GetItem(prefer, 16, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Character Editor 6.0");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.0.1");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.0.2");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.0.3");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.1.0");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.1.1");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.1.2");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 10.0 DEMO");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 10.0.1 DEMO");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 10.1 DEMO");
	if (temp == -1) temp = OpenResFile("\p:Character Editor 6.0 DEMO");
	if (temp != -1) {
		getversion(1);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Unknown");
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 16, tempstr);

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Append dual-viewport (800x600 / 640x480) and music sample rate
	 * (44 kHz / 22 kHz) toggles to the Preferences menu.
	 */
	AppendMenu(prefer, "\p(-");
	AppendMenu(prefer, "\p800x600 Screen Size");
	gScreenSizeMenuItem = CountMItems(prefer);
	CheckItem(prefer, gScreenSizeMenuItem, pref_screensize);
	if (width < 800 || depth < 580)
		DisableItem(prefer, gScreenSizeMenuItem);
#ifndef REALMZ_SDL_BUILD
	AppendMenu(prefer, "\p44 kHz High-Quality Music");
	gAudioRateMenuItem = CountMItems(prefer);
	CheckItem(prefer, gAudioRateMenuItem, pref_hq_audio);
#else
	gAudioRateMenuItem = 0;
#endif
	AppendMenu(prefer, "\pMono Music");
	gMonoAudioMenuItem = CountMItems(prefer);
	CheckItem(prefer, gMonoAudioMenuItem, pref_mono_audio);
	/* *** END CHANGES *** */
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
#ifdef REALMZ_SDL_BUILD
	short menupos_tmp[256];
#endif

updatenewfile:
	filecount = count = quickload = 0;
	numofitems = CountMItems(gBeast);
	getfilename("Data MENU");
	if ((fp = fopen(filename, "rb")) == NULL) goto neednewfile;
	if (!fread(&menupos, sizeof(menupos), 1, fp)) {
		fclose(fp);
		goto neednewfile;
	}
#ifdef REALMZ_SDL_BUILD
	BE_SwapMenuPos(&menupos, sizeof(menupos));
#endif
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
					if (fread(&monpick, sizeof(monpick), 1, fp) == 1) {
#ifdef REALMZ_SDL_BUILD
						BE_SwapMonsterRec(&monpick);
#endif
					}
					if (monpick.hd && !monpick.hidden) {
						if (monpick.hd == 255) goto finish;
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
#ifdef REALMZ_SDL_BUILD
				BE_SwapMonsterRec(&monpick);
#endif
				filecount++;
				strcpy(gotword, "");
				if (count > 250) goto finish;
				if (monpick.hd && !monpick.hidden) {
					if (monpick.hd == 255) goto finish;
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
#ifdef REALMZ_SDL_BUILD
			memcpy(menupos_tmp, &menupos, sizeof(menupos));
			BE_SwapMenuPos(menupos_tmp, sizeof(menupos));
			fwrite(menupos_tmp, sizeof(menupos), 1, fp);
#else
			fwrite(&menupos, sizeof(menupos), 1, fp);
#endif
			fclose(fp);
			setfiletype(filename, "scen");
			flashmessage("\p", 50, 70, -1, 0);
			lastload = -1;
			goto updatenewfile;
			lastload = -1;
		}
	}
}
