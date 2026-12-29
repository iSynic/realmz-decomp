/* Realmz 1.2.2 -- partyselect_seg08.c */
/****************************** partyselect (CODE 8 + 0x0004, 4640B) *************************/
/* Party selection and difficulty dialog (DLOG 145): add/drop/import/inspect characters. */
#ifdef REALMZ_UNIFIED_BUILD
void partyselect(mode)
short mode;
#else
void partyselect(short mode)
#endif
{
	short filepick, oldcharpick, newcharpick, i, index, level, totallevel;
	float total, required;
	FILE *fp;
	char name[30];

	oldcharpick = newcharpick = index = filepick = totallevel = required = 0;
	party = GetNewDialog(145, 0L, (WindowPtr)-1L);
	sound(10004);
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fread(&reclevel, sizeof(long), 1, fp);
	fread(&maxlevel, sizeof(long), 1, fp);
	fclose(fp);
	if (doreg()) maxlevel = 999;
	charselectnew = 0;
	if (mode) {
		maxlevel = 0;
		for (i = 0; i <= charnum; i++) maxlevel += c[i].level;
	}
bigupdate:
	SetPort(party);
	gCurrent = party;
	for (i = 85; i < 88; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}
	GetDItem(party, 67, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 69, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	for (i = 80; i < 85; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
update:
	SetPort(party);
	shortupdate(1);
shortupdate:
	gCurrent = party;
	SetPort(party);
	TextMode(1);
	TextSize(18);
	TextFont(font);
	GetDItem(party, 86, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 87, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	ForeColor(yellowColor);
	DialogStr(35, "\p");
	pict(160, itemRect);
	if (charnum > 4) {
		ploticon3(2019, itemRect);
		charnum = 5;
	}
	GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(picLightGreen, &itemRect);
	GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
	DrawPicture(marker, &itemRect);
	totallevel = 0;
	for (i = 0; i <= charnum; i++) {
		DialogNum(61 + i, c[i].level);
		totallevel += c[i].level;
		deletechar(c[i].name, 1);
	}
	DialogNum(75, totallevel);
	DialogNumLong(74, reclevel);
	DialogNumLong(77, maxlevel);
	total = totallevel;
	required = reclevel;
	if (!mode) {
		hardpercent = 1 + (howhard * 0.25);
		if (total) {
			percent = (hardpercent * (required / total)) * 100;
			temp = percent;
			DialogNum(72, temp);
		} else {
			DialogStr(72, "\p");
		}
		percent /= 100;
	} else {
		temp = hardpercent * 100;
		DialogNum(72, temp);
	}
	if ((fp = fopen(":Data Files:Data CD", "rb")) == NULL) scratch();
	fseek(fp, index * 32, SEEK_SET);
	for (i = 2; i < 21; i++) {
		if (i == filepick) ForeColor(yellowColor);
		else ForeColor(blackColor);
		fread(name, 30, 1, fp);
		fread(&level, 2, 1, fp);
		CtoPstr(name);
		if (!feof(fp)) {
			DialogStr(i, (StringPtr)name);
			if (StringWidth((StringPtr)name)) DialogNum(i + 40, level);
			else DialogStr(i + 40, "\p");
		} else {
			DialogStr(i, "\p");
			DialogStr(i + 40, "\p");
		}
	}
	fclose(fp);
	ForeColor(yellowColor);
	for (;;) {
		gCurrent = party;
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(party, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit > 79 && itemHit < 85) {
			if (!mode) {
				sound(144);
				GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
				InsetRect(&itemRect, 2, 2);
				DrawPicture(picLightYellow, &itemRect);
				howhard = itemHit - 82;
				goto shortupdate;
			} else {
				sound(6000);
			}
		}
		if (itemHit > 37 && itemHit < 40) {
			ploticon3(129, buttonrect);
			sound(141);
			index -= 5;
			if (itemHit == 39) index += 10;
			if (index < 0) index = 0;
			ploticon3(130, buttonrect);
			goto update;
		}
		if (itemHit == 37 && filepick) {
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			ploticon3(130, buttonrect);
			if (!StringWidth(tempstr)) goto update;
			if (yesno(3)) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				deletechar((char *)tempstr, 0);
				SetPort(party);
			}
			filepick = 0;
			goto update;
		}
		if (itemHit == 88) {
			ploticon3(129, buttonrect);
			flashmessage("\pType the characters name you wish to import.", 200, 190, 662, -1);
			SetPort(party);
			getword();
			flashmessage("\p", 200, 190, 662, -1);
			SetPort(party);
			ploticon3(130, buttonrect);
			PtoCstr((StringPtr)demodata);
			strcpy(filename, ":Character Files:");
			strncat(filename, demodata, 30);
			if ((fp = fopen(filename, "rb")) == NULL) {
				SetPort(party);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(38);
				SetPort(party);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
			} else {
				fread(&characterl, sizeof(characterl), 1, fp);
				fclose(fp);
				addcharlist(characterl.name, characterl.level);
			}
			goto update;
		}
		if (itemHit == 34) {
			ploticon3(129, buttonrect);
			if (charnum > -1) sound(26260);
			for (i = 0; i <= charnum; i++) addcharlist(c[i].name, c[i].level);
			DisposDialog(party);
			return;
		}
		if (itemHit < 21) {
			sound(145);
			if (itemHit == filepick) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, ":Character Files:");
				strncat(filename, (char *)tempstr, 30);
				if ((fp = fopen(filename, "rb")) == NULL) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				characterr = c[0];
				fread(&c[0], sizeof(c[0]), 1, fp);
				fclose(fp);
				viewcharacter(0, 1);
				filepick = 0;
				c[0] = characterr;
				goto bigupdate;
			}
			if (!filepick) filepick = itemHit;
			ForeColor(blackColor);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick, tempstr);
			GetDItem(party, filepick + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick + 40, tempstr);
			ForeColor(yellowColor);
			GetDItem(party, itemHit + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit + 40, tempstr);
			GetDItem(party, itemHit, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit, tempstr);
			ForeColor(blackColor);
			PtoCstr(tempstr);
			strcpy(name, (char *)tempstr);
			filepick = itemHit;
		}
		if (itemHit > 21 && itemHit < 23 + charnum) {
			ploticon3(129, buttonrect);
			sound(141);
			newcharpick = charselectnew = itemHit - 22;
			GetDItem(party, oldcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(grey, &itemRect);
			GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(marker, &itemRect);
			if (newcharpick == oldcharpick) {
				ForeColor(yellowColor);
				viewcharacter(newcharpick, 0);
				filepick = 0;
				goto bigupdate;
			}
			oldcharpick = newcharpick;
			ploticon3(130, buttonrect);
		}
		if (itemHit == 36 && charnum > -1) {
			if (mode && !charnum) {
				SetPort(party);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(67);
				SetPort(party);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
			} else {
				ploticon3(129, buttonrect);
				sound(663);
				addcharlist(c[newcharpick].name, c[newcharpick].level);
				ForeColor(yellowColor);
				if (doreg()) savecharacter(newcharpick);
				DialogStr(61 + charnum, "\p");
				if (c[newcharpick].stamina < 1 || c[newcharpick].condition[25]) killparty--;
				for (i = newcharpick; i < charnum; i++) c[i] = c[i + 1];
				GetDItem(party, newcharpick + 22, &itemType, &itemHandle, &itemRect);
				itemRect.top = newcharpick * 50;
				itemRect.bottom = 300;
				itemRect.left -= 10;
				itemRect.right = 640;
				SetPort(party);
				ScrollRect(&itemRect, 0, -50, 0L);
				itemRect.left = 319;
				itemRect.right = 640;
				itemRect.top = 250;
				itemRect.bottom = 300;
				EraseRect(&itemRect);
				charnum--;
				oldcharpick = filepick = 0;
				if (newcharpick > charnum) {
					newcharpick--;
					if (newcharpick < 0) newcharpick++;
				}
				ploticon3(130, buttonrect);
				goto shortupdate;
			}
		}
		if (itemHit == 35 && charnum < 5 && filepick) {
			temp = GetDialogNum(filepick + 40);
			if (total + temp > maxlevel) {
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(64);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
				goto update;
			}
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			if (StringWidth(tempstr)) {
				PtoCstr(tempstr);
				sound(662);
				strcpy(filename, ":Character Files:");
				strcat(filename, (char *)tempstr);
				charnum++;
				if ((fp = fopen(filename, "rb")) == NULL) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				fread(&c[charnum], sizeof(c[0]), 1, fp);
				fclose(fp);
				deletechar(c[charnum].name, 1);
				filepick = 0;
				GetDItem(party, 22 + charnum, &itemType, &itemHandle, &itemRect);
				itemRect.left -= 10;
				pict(1, itemRect);
				updatechar(charnum, 5);
				ploticon3(130, buttonrect);
				if (c[charnum].stamina < 1 || c[charnum].condition[25]) killparty++;
				goto shortupdate;
			}
			ploticon3(130, buttonrect);
		}
	}
}
