/* Realmz 1.2.2 -- fileprep.c */

/************************************* fileprep (CODE 05 + 0x1218, 886B) *****/
/* Save/Load slot selector dialog (DLOG 139, slots A..E in 1.2.2). */
short fileprep(short mode)
{
	DialogPtr savewindow;
	char oldchoice;
	FILE *fp;
	char hold[80];
	char fname[80];
	short savedscenario;

	SetCCursor(sword);
	savewindow = GetNewDialog(139, 0L, (WindowPtr)-1L);
	sound(10004);
	gStop = FALSE;
	gCurrent = savewindow;
	SetPort(savewindow);
	ForeColor(yellowColor);
	TextFont(font);

	if (!lastgame) lastgame = 1;
	oldchoice = lastgame;

	DialogStr(8, "\p");
	pict(185 + mode, itemRect);
	DialogStr(lastgame, "\p");
	pict(135, itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(on, &itemRect);

update:
	strcpy(hold, ":Save:Game ");
	switch (oldchoice) {
	case 1: strcat(hold, "A:"); break;
	case 2: strcat(hold, "B:"); break;
	case 3: strcat(hold, "C:"); break;
	case 4: strcat(hold, "D:"); break;
	case 5: strcat(hold, "E:"); break;
	}
	strcpy(fname, hold);
	strcat(fname, "Data I1");

	if ((fp = fopen(fname, "rb")) == NULL) {
		strcpy((char *)tempstr, "No saved game here.");
		CtoPstr((char *)tempstr);
	} else {
		fseek(fp, 0L, SEEK_SET);
		fread(&savedscenario, sizeof(savedscenario), 1, fp);
		fclose(fp);
		GetItem(gGame, savedscenario, tempstr);
	}
	DialogStr(9, tempstr);

	while (gStop == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(savewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 7) {
			ploticon3(129, buttonrect);
			sound(141);
			oldchoice = 0;
			gStop = TRUE;
		} else if (itemHit == 6) {
			ploticon3(129, buttonrect);
			sound(141);
			lastgame = oldchoice;
			gStop = TRUE;
		} else if (itemHit >= 1 && itemHit <= 5) {
			sound(141);
			GetDItem(savewindow, oldchoice, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(non, &itemRect);
			oldchoice = itemHit;
			GetDItem(savewindow, oldchoice, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(on, &itemRect);
			goto update;
		}
	}

	DisposDialog(savewindow);
	return (oldchoice);
}
