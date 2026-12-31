/* Realmz 3.3 -- fileprep.c */

/************************************* fileprep (CODE 05 + 0x00DC, 1996B) ****/
/* Save/Load slot selector dialog (DLOG 139, slots A..K with descriptions). */
short fileprep(short mode)
{
	FILE *fp = NULL;
	DialogPtr savewindow;
	char oldchoice;
	Str255 descript;
	char hold[80];
	short savedscenario;

	if (lastgame < 4) lastgame = 4;
	oldchoice = lastgame;
	needdungeonupdate = TRUE;

	if (mode == -1) return (lastgame);

	SetCCursor(sword);
	savewindow = GetNewDialog(139, 0L, (WindowPtr)-1L);
	SetPort(savewindow);
	BackPixPat(greyPat);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	gCurrent = savewindow;
	MoveWindow(savewindow, GlobalLeft + 40 + gHOffset / 2, GlobalTop + 20 + gVOffset / 2, FALSE);
	ShowWindow(savewindow);
	EraseRect(&thePort->portRect);
	DrawDialog(savewindow);
	BeginUpdate(savewindow);
	EndUpdate(savewindow);

	if (!reducesound) sound(10004);
	gStop204 = FALSE;

	GetDItem(savewindow, 3, &itemType, &itemHandle, &itemRect);
	pict(185 + mode, itemRect);
	GetDItem(savewindow, lastgame, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(on, &itemRect);

update:
#ifdef REALMZ_UNIFIED_BUILD
	if ((fp = fopen(":Save:Game Descriptions", "rb")) != NULL) {
#else
	if ((fp = fopen(":Data Files:Save Game Descriptions", "rb")) != NULL) {
#endif
		fseek(fp, ((oldchoice - 4) * sizeof(descript)) + 40, SEEK_SET);
		if (fread(&descript, sizeof(descript), 1, fp))
			DialogStr(41, descript);
		else
			DialogStr(41, "\pNo Game Description");
		fclose(fp);
	} else {
		DialogStr(41, "\pNo Game Description");
#ifdef REALMZ_UNIFIED_BUILD
		if ((fp = fopen(":Save:Game Descriptions", "wb")) != NULL) {
			fclose(fp);
			setfiletype(":Save:Game Descriptions", "save");
			goto update;
		}
#else
		if ((fp = fopen(":Data Files:Save Game Descriptions", "wb")) != NULL) {
			fclose(fp);
			setfiletype(":Data Files:Save Game Descriptions", "save");
			goto update;
		}
#endif
	}

	strcpy(hold, ":Save:Game ");
	switch (oldchoice) {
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
	case 14: strcat(hold, "K:"); break;
	}
	strcpy(filename, hold);
	strcat(filename, "Data I1");

	fp = NULL;
	if ((fp = fopen(filename, "rb")) == NULL) {
		strcpy((char *)tempstr, "No saved game here.");
		CtoPstr((char *)tempstr);
	} else {
		fseek(fp, 0x1470L, SEEK_SET);
		fread(&savedscenario, sizeof(savedscenario), 1, fp);
		fclose(fp);
#ifdef REALMZ_SDL_BUILD
		BE_Swap16(&savedscenario);
#endif
		GetItem(gGame, savedscenario, tempstr);
	}
	DialogStr(43, tempstr);

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(savewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 2) {
			ploticon3(129, buttonrect);
			sound(141);
			oldchoice = 0;
			goto cancel;
		}

		if (((itemHit > 2) && (itemHit < 14)) || (itemHit == 1)) {
			GetDItem(savewindow, 41, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, descript);
#ifdef REALMZ_UNIFIED_BUILD
			if ((fp = fopen(":Save:Game Descriptions", "r+b")) != NULL) {
#else
			if ((fp = fopen(":Data Files:Save Game Descriptions", "r+b")) != NULL) {
#endif
				fseek(fp, ((oldchoice - 4) * sizeof(descript)) + 40, SEEK_SET);
				fwrite(&descript, sizeof(descript), 1, fp);
				fclose(fp);
			}
		}

		if (itemHit == 14) {
			ploticon3(129, buttonrect);
			if (question(12)) {
				strcpy(filename, hold); strcat(filename, "Data A1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data B1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data C1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data D1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data E1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data F1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data G1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data H1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data I1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data TD3"); remove(filename);
			}
			SetPort(savewindow);
			gCurrent = savewindow;
			GetDItem(savewindow, 14, &itemType, &itemHandle, &buttonrect);
			ploticon3(130, buttonrect);
			goto update;
		} else if ((itemHit > 3) && (itemHit < 14)) {
			GetDItem(savewindow, oldchoice, &itemType, &itemHandle, &itemRect);
			pict(179, itemRect);
			sound(-144);
			GetDItem(savewindow, itemHit, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(on, &itemRect);
			oldchoice = itemHit;
			sound(145);
			goto update;
		} else if ((itemHit == 3) || (itemHit == 1)) {
			GetDItem(savewindow, 3, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			sound(141);
			goto out;
		}
	}

out:
	lastgame = oldchoice;
	saveprefs();

cancel:
	if (!reducesound) sound(3000);
	DisposDialog(savewindow);
	if (FrontWindow() == background) {
		SetPort(background);
		gCurrent = background;
		BackColor(blackColor);
	}
	FlushEvents(everyEvent, 0);
	itemHit = 0;
	gTheEvent.message = 0;
	return (oldchoice);
}
