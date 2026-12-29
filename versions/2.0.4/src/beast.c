/* Realmz 2.0.4 -- beast.c */
/******************************** beast (CODE 2 + 0x28CA, 2036B) **********************/
/* Monster / Bestiary inspection dialog (DLOG 163 / 158) */
void beast(short who, short mode)
{
	FILE *fp;
	short index, t;
	char pad_local;
	Str255 des;
	Boolean winjump = 0;
	long grow;

	fp = NULL;
	SetCCursor(sword);
	if (mode) winjump++;
	for (t = 0; t <= numchannel_204; t++) quiet(t);
	if (!reducesound_204) sound(133);
	templong = MaxMem(&grow);
	maxmonsters = CountMItems(gBeast);
	needdungeonupdate_204 = 1;
	in();

	gGeneration = GetNewDialog(163 - 5 * winjump, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	TextFont(font);
	ForeColor(yellowColor);

	if (winjump) {
		MoveWindow(gGeneration, backrect.left + 142, backrect.top + 40, 0);
		ShowWindow(gGeneration);
	} else {
		MoveWindow(gGeneration, backrect.left + 80, backrect.top + 333, 0);
		ShowWindow(gGeneration);
	}

	DialogStr(42, (StringPtr)"\p");

	if (mode == 2) pict(154, itemRect);
	else pict(142, itemRect);

	if (mode == 1) {
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch2(4);
		fseek(fp, (long)(menupos[who] - 1) * sizeof(monpick), 0);
		fread(&monpick, sizeof(monpick), 1, fp);
		fclose(fp);
		index = who;
	} else {
		monpick = MON2[who - 10];
	}

	if (mode) {
		for (t = 29; t < 42; t++)
			DialogStr(t, (StringPtr)"\p");
	}

backup:
	strcpy(gotword, monpick.monname);
	CtoPstr(gotword);
	DialogStr(7, (StringPtr)gotword);

	if (mode == 1) {
		getfilename("Data DES");
		if ((fp = fopen(filename, "rb")) == NULL) scratch2(5);
		fseek(fp, (long)(menupos[index] - 1) * 256, 0);
		fread(&des, 256, 1, fp);
		fclose(fp);
		DialogStr(28, (StringPtr)des);
	}

	DialogStr(6, (StringPtr)"\p");

	if (monpick.size < 2) InsetRect(&itemRect, 16, 0);
	if ((monpick.size == 0) || (monpick.size == 2)) InsetRect(&itemRect, 0, 16);

	iconhand = 0L;
	iconhand = GetCIcon(monpick.iconid);
	if (!iconhand) iconhand = GetCIcon(131);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	if (monpick.weapon > 0) {
		loaditem(monpick.weapon);
		for (t = 11; t < 23; t++)
			DialogStr(t, (StringPtr)"\p");
		DialogStr(8, (StringPtr)"\pVs. Sm/Md");
		DialogStr(9, (StringPtr)"\pVs. Large");
		DialogStr(10, (StringPtr)"\p");
		DialogNum(18, ITEM_VSSMALL + monpick.damplus);
		DialogNum(19, ITEM_VSLARGE + monpick.damplus);
		DialogNum(13, monpick.damplus + 1);
		DialogNum(14, monpick.damplus + 1);
	} else if (monpick.weapon) {
		DialogStr(8, (StringPtr)"\p    By");
		DialogStr(9, (StringPtr)"\pWeapon");
		DialogStr(10, (StringPtr)"\p   Type");
		for (t = 11; t < 23; t++)
			DialogStr(t, (StringPtr)"\p");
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

	DialogStr(27, (StringPtr)"\pNo Special Atacks");
	for (t = 0; t < 5; t++) {
		if (monpick.attacks[t][3]) {
			GetIndString(tempstr, 137, monpick.attacks[t][3] + 1);
			DialogStr(27, tempstr);
		}
	}

	DialogNum(26, monpick.movementmax);
	DialogNum(43, monpick.f00);
	DialogNum(25, monpick.ac);
	DialogNum(24, monpick.hd);
	DialogNum(23, abs(monpick.condition[10]));

	if (mode) {
		GetDItem(gGeneration, 29, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 7; t++) {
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
			if ((fp = fopen(filename, "rb")) == NULL) scratch2(6);
			fseek(fp, (long)(menupos[index] - 1) * sizeof(monpick), 0);
			fread(&monpick, sizeof(monpick), 1, fp);
			fclose(fp);
			ploticon3(136, buttonrect);
			goto backup;
		}
	}
out:
	GetDItem(gGeneration, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	if (!reducesound_204) sound(133);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	out();
}
