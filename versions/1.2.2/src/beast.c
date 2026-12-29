/* Realmz 1.2.2 -- beast.c */

/******************************** beast (CODE 2 + 0x26EA, 1802B) **********************/
/* Monster / Bestiary inspection dialog (DLOG 163 / 158) */
void beast(who, mode)
short who;
char mode;
{
	FILE *fp;
	short index;
	Boolean winjump = 0;

	SetCCursor(sword);
	if (mode) winjump++;
	sound(133);
	in();

	gGeneration = GetNewDialog(163 - 5 * winjump, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	ForeColor(yellowColor);
	DialogStr(42, (StringPtr)"\p");

	if (mode == 2) pict(154, itemRect);
	else pict(142, itemRect);

	if (mode == 1) {
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch();
		fseek(fp, (long)(who - 1) * sizeof(monpick), 0);
		fread(&monpick, sizeof(monpick), 1, fp);
		fclose(fp);
	} else {
		monpick = MON2[who - 10];
	}

	index = who;
	gStop = 0;
	if (mode) {
		for (t = 29; t < 42; t++)
			DialogStr(t, (StringPtr)"\p");
	}

backup:
	GetIndString(tempstr, 5000, monpick.pict + 1);
	DialogStr(7, tempstr);
	GetIndString(tempstr, 5001, monpick.pict + 1);
	DialogStr(28, tempstr);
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

	DialogNum(27, monpick.magres);
	DialogNum(26, monpick.movementmax);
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

	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		if (mode != 1) goto out;
		if ((itemHit == 1) || (itemHit == 4)) gStop = 1;
		if ((itemHit == 2) || (itemHit == 3)) {
			sound(141);
			ploticon3(135, buttonrect);
			index--;
			if (itemHit == 3) index += 2;
			if (index < 1) index = 1;
			if (index > maxmonsters) index = maxmonsters;
			getfilename("Data MD");
			if ((fp = fopen(filename, "rb")) == NULL) scratch();
			fseek(fp, (long)(index - 1) * sizeof(monpick), 0);
			fread(&monpick, sizeof(monpick), 1, fp);
			fclose(fp);
			ploticon3(136, buttonrect);
			goto backup;
		}
	}
out:
	GetDItem(gGeneration, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	sound(133);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	out();
}
