/* Realmz 6.1.2 -- beast.c */
/**************************** beast (0xA002573C, 2470B) ****************************/
void beast(short who, short mode, short specific)
{
	FILE *fp;
	short index, t;
	Str255 des;
	Boolean winjump = 0;
	GrafPtr oldport;

	GetPort(&oldport);
	fp = NULL;
	SetCCursor(sword);
	if (mode) winjump++;

	for (t = 0; t <= numchannel33; t++) quiet(t);
	if (!reducesound33) sound(133);

	compactheap();
	maxmonsters = CountMItems(gBeast);
	needdungeonupdate = TRUE;
	in();

	gGeneration = GetNewDialog(163 - 5 * winjump, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	BackPixPat(base);
	TextFont(defaultfont);
	ForeColor(yellowColor);

	if (winjump) {
		MoveWindow(gGeneration, backrect.left + 142 + gHOffset, backrect.top + 40 + gVOffset, FALSE);
		ShowWindow(gGeneration);
	} else {
		MoveWindow(gGeneration, backrect.left + 80 + gHOffset, backrect.top + 333 + gVOffset, FALSE);
		ShowWindow(gGeneration);
	}

	EraseRect(&gGeneration->portRect);
	DrawDialog(gGeneration);
	DialogStr(42, (StringPtr)"\p");

	if (mode == 2) pict(154, itemRect);
	else pict(142, itemRect);

	if (mode == 1) {
		getfilename("Data MD");
		if (monsterset) {
			NumToString((long)monsterset, tempstr);
			PtoCstr(tempstr);
			strcat(filename, (char *)tempstr);
		}
		if ((fp = fopen(filename, "rb")) == NULL) {
			if (monsterset) {
				monsterset = 0;
				warn(102);
				goto out;
			} else {
				scratch(4);
			}
		}
		if (specific) fseek(fp, (long)specific * sizeof(monpick), 0);
		else fseek(fp, (long)(menupos[who] - 1) * sizeof(monpick), 0);
		fread(&monpick, sizeof(monpick), 1, fp);
		fclose(fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapMonsterRec(&monpick);
#endif
		index = who;
	} else {
		monpick = monster33[who - 10];
	}

	if (mode) {
		for (t = 29; t < 42; t++) DialogStr(t, (StringPtr)"\p");
		for (t = 44; t < 49; t++) DialogStr(t, (StringPtr)"\p");
	}

backup:
	strcpy(gotword, monpick.monname);
	CtoPstr(gotword);
	DialogStr(7, (StringPtr)gotword);

	if (mode == 1) {
		getfilename("Data DES");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(5);
		if (specific) fseek(fp, (long)specific * 256, 0);
		else fseek(fp, (long)(menupos[index] - 1) * 256, 0);
		fread(&des, 256, 1, fp);
		fclose(fp);
		GetDItem(gGeneration, 28, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, (StringPtr)des);
	}

	DialogStr(6, (StringPtr)"\p");
	if (monpick.size < 2) InsetRect(&itemRect, 16, 0);
	if ((monpick.size == 0) || (monpick.size == 2)) InsetRect(&itemRect, 0, 16);

	iconhand = GetCIcon(monpick.iconid);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	if (monpick.weapon > 0) {
		loaditem(monpick.weapon);
		for (t = 11; t < 23; t++) DialogStr(t, (StringPtr)"\p");
		/* Changed in 4.1.2: single Weapon damage line instead of Vs. Sm/Md + Vs. Large */
		DialogStr(8, (StringPtr)"\pWeapon");
		DialogStr(9, (StringPtr)"\p");
		DialogStr(10, (StringPtr)"\p");
		DialogNum(18, item_vssmall + monpick.damplus);
		DialogNum(13, monpick.damplus + 1);
	} else if (monpick.weapon) {
		DialogStr(8, (StringPtr)"\p    By");
		DialogStr(9, (StringPtr)"\pWeapon");
		DialogStr(10, (StringPtr)"\p   Type");
		for (t = 11; t < 23; t++) DialogStr(t, (StringPtr)"\p");
	} else {
		for (t = 0; t < 5; t++) {
			if (monpick.attacks[t][0]) {
				DialogNum(t + 13, monpick.attacks[t][0]);
				DialogNum(t + 18, monpick.attacks[t][1]);
				GetIndString(tempstr, 128, monpick.attacks[t][2] - 31);
				DialogStr(t + 8, tempstr);
			} else {
				DialogStr(t + 13, (StringPtr)"\p");
				DialogStr(t + 18, (StringPtr)"\p");
				DialogStr(t + 8, (StringPtr)"\p");
			}
		}
	}

	DialogStr(27, (StringPtr)"\pNo Special Attacks");
	for (t = 0; t < 5; t++) {
		if (monpick.attacks[t][3]) {
			GetIndString(tempstr, 137, monpick.attacks[t][3] + 1);
			DialogStr(27, tempstr);
		}
	}

	DialogNum(26, monpick.magres);
	DialogNum(43, monpick.hd);
	DialogNum(25, monpick.ac);
	DialogNum(24, monpick.movementmax);
	/* Changed in 4.1.2: display monpick.noofmagattacks directly (was abs(condition[10])) */
	DialogNum(23, monpick.noofmagattacks);

	if (mode) {
		GetDItem(gGeneration, 29, &itemType, &itemHandle, &itemRect);
		/* Changed in 4.1.2: 6 type lights instead of 7 */
		for (t = 0; t < 6; t++) {
			if (monpick.type[t]) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
		GetDItem(gGeneration, 36, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 6; t++) {
			if (monpick.immune[t]) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
		GetDItem(gGeneration, 44, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 5; t++) {
			if (monpick.save[t] < 0) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		if (mode != 1) goto out;
		if ((itemHit == 1) || (itemHit == 4)) goto out;
		if ((itemHit == 2) || (itemHit == 3)) {
			sound(141);
			ploticon3(135, buttonrect);
			if (itemHit == 3) index += 2;
			index--;
			if (index < 1) index = 1;
			if (index > maxmonsters) index = maxmonsters;

			getfilename("Data MD");
			if ((fp = fopen(filename, "rb")) == NULL) {
				monsterset = 0;
				warn(102);
				goto out;
			}
			if (specific) fseek(fp, (long)specific * sizeof(monpick), 0);
			else fseek(fp, (long)(menupos[index] - 1) * sizeof(monpick), 0);
			fread(&monpick, sizeof(monpick), 1, fp);
			fclose(fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapMonsterRec(&monpick);
#endif
			ploticon3(136, buttonrect);
			goto backup;
		}
	}

out:
	GetDItem(gGeneration, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	if (!reducesound33) sound(133);
	SetPort(oldport);
	DisposDialog(gGeneration);
	out();
}
