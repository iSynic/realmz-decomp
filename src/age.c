/* Realmz 6.1.2 -- age.c */

/****************************** age (0xA0021ADA, 212B) ***************************************/
/* Check if character's age (in days) crosses into a new racial age group and apply changes. */
short age(long ageval, short raceid, short currentagegroup)
{
	short nextyear, i;
	short (*agerange)[2];

	load_race_caste_515(raceid, 0);
	agerange = (short (*)[2])(race_rec_515 + 0xEE);

	nextyear = (short)(ageval / 365L);

	for (i = 0; i < 5; i++) {
		if (twixt(nextyear, agerange[i][0], agerange[i][1])) {
			if ((i + 1) != currentagegroup) {
				if (((i + 1) > currentagegroup) && (currentagegroup < 5)) {
					characterl.agegroup++;
					applyage(raceid, characterl.agegroup, 1);
					return 1;
				}
				if (((i + 1) < currentagegroup) && (currentagegroup > 1)) {
					applyage(raceid, characterl.agegroup, -1);
					characterl.agegroup--;
					return -1;
				}
			}
		}
	}
	return 0;
}

/****************************** showageupdate (0xA0021BB4, 906B) *****************************/
/* Display DLOG 192 showing a character's new age group and stat/save adjustments. */
void showageupdate(short who, short agegroup, short backup)
{
	DialogPtr ageupdate;
	short i;
	short (*agerange)[2];
	char (*agechange)[15];

	ageupdate = GetNewDialog(192, 0L, (WindowPtr)-1L);
	gCurrent = ageupdate;
	SetPort(ageupdate);
	BackPixPat(base);
	ForeColor(yellowColor);
	TextFont(defaultfont);

	MoveWindow(ageupdate, GlobalLeft + gHOffset / 2, GlobalTop + gVOffset / 2, FALSE);
	ShowWindow(ageupdate);
	EraseRect(&thePort->portRect);
	DrawDialog(ageupdate);

	switch (agegroup) {
		case 1:
			DialogStr(10, "\pYouth");
			DialogStr(14, "\pYouth");
			break;
		case 2:
			DialogStr(10, "\pYoung");
			DialogStr(14, "\pYoung");
			break;
		case 3:
			DialogStr(10, "\pPrime");
			DialogStr(14, "\pPrime");
			break;
		case 4:
			DialogStr(10, "\pAdult");
			DialogStr(14, "\pAdult");
			break;
		case 5:
			DialogStr(10, "\pSenior");
			DialogStr(14, "\pSenior");
			break;
	}

	agerange = (short (*)[2])(race_rec_515 + 0xEE);
	agechange = (char (*)[15])(race_rec_515 + 0x102);

	DialogNum(15, agerange[agegroup - 1][0]);
	DialogNum(16, agerange[agegroup - 1][1]);

	GetIndString(tempstr, 129, c[who].race);
	DialogStr(32, (char *)tempstr);

	GetDItem(ageupdate, 5, &itemType, &itemHandle, &itemRect);
	plotportrait(c[who].portrait, itemRect, c[who].caste, who);

	GetDItem(ageupdate, 7, &itemType, &itemHandle, &itemRect);
	ploticon3(c[who].iconid, itemRect);

	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(base);
	TextSize(18);

	load_race_caste_515(c[who].race, 0);

	CtoPstr(c[who].name);
	DialogStr(13, (char *)c[who].name);
	PtoCstr((unsigned char *)c[who].name);

	if (backup) {
		for (i = 0; i < 15; i++)
			DialogSignedNum(i + 17, (short)(-(short)agechange[agegroup][i]));
	} else {
		for (i = 0; i < 15; i++)
			DialogSignedNum(i + 17, (short)agechange[agegroup - 1][i]);
	}

	BeginUpdate(ageupdate);
	EndUpdate(ageupdate);

	sound(3002);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(ageupdate, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit) {
			DisposDialog(ageupdate);
			return;
		}
	}
}

/****************************** applyage (0xA0021F4E, 442B) **********************************/
/* Apply (+1) or revert (-1) racial age-group attribute and saving throw modifiers. */
void applyage(short raceid, short agegroup, short direction)
{
	short i;
	char (*agechange)[15];

	load_race_caste_515(raceid, 0);
	agechange = (char (*)[15])(race_rec_515 + 0x102);

	characterl.agegroup = agegroup;

	strength(characterl.st);
	characterl.tohit -= temp;
	characterl.damage -= damage;

	characterl.st += (char)(direction * agechange[agegroup - 1][0]);

	strength(characterl.st);
	characterl.tohit += temp;
	characterl.damage += damage;

	characterl.in += (char)(direction * agechange[agegroup - 1][1]);
	characterl.wi += (char)(direction * agechange[agegroup - 1][2]);
	characterl.de += (char)(direction * agechange[agegroup - 1][3]);
	characterl.co += (char)(direction * agechange[agegroup - 1][4]);
	characterl.ch += (char)(direction * agechange[agegroup - 1][5]);

	characterl.magres += (char)(direction * agechange[agegroup - 1][6]);
	characterl.movementmax += (char)(direction * agechange[agegroup - 1][7]);

	if (characterl.movementmax < 2) characterl.movementmax = 2;

	for (i = 0; i < 7; i++)
		characterl.save[i] += (char)(direction * agechange[agegroup - 1][8 + i]);
}
