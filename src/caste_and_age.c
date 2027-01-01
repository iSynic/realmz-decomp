/* Realmz 5.1.5 -- new_515_seg03.c */

/****************************** checklayout_grid (CODE 03 + 0x2748, 326B) ******************/
/* Checks scenario Layout grid (8x16 shorts) for adjacent land level when crossing map edge. */
short checklayout_grid(long cur_land)
{
	FILE *fp;
	short cur_id, row, col;

	cur_id = -1;
	if (cur_land != 0) cur_id = (short)cur_land;
	getfilename("Layout");
	fp = fopen(filename, "rb");
	if (!fp) return -2;
	fread(mapgrid_515, 256, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapShorts(mapgrid_515, 128);
#endif

	for (row = 0; row < 8; row++) {
		for (col = 0; col < 16; col++) {
			if (cur_id == mapgrid_515[row][col]) goto found;
		}
	}
	return -2;
found:
	if (deltax != 0) {
		if (lookx == 0) col--;
		if (lookx == 9) col++;
	}
	if (deltay != 0) {
		if (looky == 0) row--;
		if (looky == 9) row++;
	}
	if (col < 0 || row < 0 || col > 15 || row > 7) return -2;
	if (mapgrid_515[row][col] == 0 || mapgrid_515[row][col] == cur_id) return -2;
	if (mapgrid_515[row][col] == -1) return 0;
	return mapgrid_515[row][col];
}

/****************************** count_party_item_charges (CODE 03 + 0x3472, 102B) ******************/
/* Counts total charges of item `itemid` across all party members. */
short count_party_item_charges(short itemid)
{
	short total = 0;
	short i, j;

	for (i = 0; i <= charnum; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == itemid)
				total += c[i].items[j].charge;
		}
	}
	return total;
}

/****************************** view_caste_info (CODE 03 + 0x4598, 1844B) *****************/
/* Interactive Caste Info browser dialog (DLOG 131 + popup MENU 131). */
short view_caste_info(short mode)
{
	DialogPtr dlg;
	MenuHandle popup;
	short icons[30];
	short cond_cnt, val;
	short *crec;
	long sel;

	dlg = GetNewDialog(131, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	DrawDialog(dlg);
	BeginUpdate(dlg);
	EndUpdate(dlg);

	if (mode == 0) {
		characterl.caste = 1;
		characterl.portrait = 257;
	}
	for (t = 0; t < 30; t++) {
		load_race_caste_515(0, t + 1);
		icons[t] = *(short *)(caste_rec_515 + 0x1BC);
	}

redraw:
	GetDItem(dlg, 74, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(gBackPat);
	TextSize(20);
	load_race_caste_515(0, characterl.caste);
	crec = (short *)caste_rec_515;

	for (t = 2; t < 14; t++)
		DialogNum(t, *(short *)(caste_rec_515 + 0x68 + t * 2));
	for (t = 14; t < 20; t++)
		DialogSignedNum(t, *(short *)(caste_rec_515 + 0x2C + t * 2));

	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(58, tempstr);
	cond_cnt = 0;
	DialogSignedNum(44, *(short *)(caste_rec_515 + 0xFC));
	DialogNum(45, *(short *)(caste_rec_515 + 0xFE));
	DialogSignedNum(46, *(short *)(caste_rec_515 + 0x100));

	TextSize(16);
	val = *(short *)(caste_rec_515 + 0xFA);
	switch (val) {
		case 2: DialogStr(47, "\pYoung"); break;
		case 3: DialogStr(47, "\pPrime"); break;
		case 4: DialogStr(47, "\pAdult"); break;
		case 5: DialogStr(47, "\pSenior"); break;
		default: DialogStr(47, "\pYouth"); break;
	}

	val = *(short *)(caste_rec_515 + 0x104);
	switch (val) {
		case 1: DialogStr(49, "\p1/2"); break;
		case 2: DialogStr(49, "\p1"); break;
		case 3: DialogStr(49, "\p1 1/2"); break;
		case 4: DialogStr(49, "\p2"); break;
		default: DialogStr(49, "\p0"); break;
	}

	TextSize(20);
	DialogNum(50, *(short *)(caste_rec_515 + 0x106));
	DialogNum(51, *(short *)(caste_rec_515 + 0x102));

	if (*(short *)(caste_rec_515 + 0xD4)) DialogStr(37, "\pYes");
	else DialogStr(37, "\pNo");
	if (*(short *)(caste_rec_515 + 0xD6)) DialogStr(38, "\pYes");
	else DialogStr(38, "\pNo");

	DialogNum(39, *(short *)(caste_rec_515 + 0xD8));
	DialogNum(89, *(short *)(caste_rec_515 + 0xDA));
	DialogNum(40, *(short *)(caste_rec_515 + 0xE4));
	DialogNum(90, *(short *)(caste_rec_515 + 0xE6));
	DialogNum(41, *(short *)(caste_rec_515 + 0xE8));
	DialogNum(91, *(short *)(caste_rec_515 + 0xEA));
	DialogNum(42, *(short *)(caste_rec_515 + 0xE0));
	DialogNum(92, *(short *)(caste_rec_515 + 0xE2));
	DialogNum(43, *(short *)(caste_rec_515 + 0xEC));
	DialogNum(93, *(short *)(caste_rec_515 + 0xEE));

	if (*(short *)(caste_rec_515 + 0x54)) {
		DialogNum(94, *(short *)(caste_rec_515 + 0x56));
		DialogNum(97, *(short *)(caste_rec_515 + 0x58));
	} else {
		DialogStr(94, "\p");
		DialogStr(97, "\p");
	}
	if (*(short *)(caste_rec_515 + 0x5A)) {
		DialogNum(95, *(short *)(caste_rec_515 + 0x5C));
		DialogNum(98, *(short *)(caste_rec_515 + 0x5E));
	} else {
		DialogStr(95, "\p");
		DialogStr(98, "\p");
	}
	if (*(short *)(caste_rec_515 + 0x60)) {
		DialogNum(96, *(short *)(caste_rec_515 + 0x62));
		DialogNum(99, *(short *)(caste_rec_515 + 0x64));
	} else {
		DialogStr(96, "\p");
		DialogStr(99, "\p");
	}

	for (t = 59; t < 73; t++) {
		DialogNum(t, *(short *)(caste_rec_515 + (t - 59) * 2));
		DialogSignedNum(t + 16, *(short *)(caste_rec_515 + 0x1C + (t - 59) * 2));
	}

	TextSize(16);
	for (t = 28; t < 36; t++)
		DialogSignedNum(t, crec[t]);

	TextSize(14);
	for (t = 0; t < 4; t++) {
		DialogStr(t + 52, "\p");
		DialogStr(t + 100, "\p");
	}
	for (t = 0; t < 40; t++) {
		if (*(short *)(caste_rec_515 + 0x84 + t * 2)) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(cond_cnt + 52, tempstr);
			DialogNum(cond_cnt + 100, *(short *)(caste_rec_515 + 0x84 + t * 2));
			cond_cnt++;
			if (cond_cnt == 4) break;
		}
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 57 || itemHit == 74) {
			popup = GetMenu(131);
			InsertMenu(popup, -1);
			for (t = 1; t < 31; t++) {
				GetIndString(tempstr, 131, t);
				if (StringWidth(tempstr)) {
					AppendMenu(popup, tempstr);
					SetItemIcon(popup, t, (unsigned char)icons[t - 1]);
				}
			}
			GetMouse(&point);
			LocalToGlobal(&point);
			sel = PopUpMenuSelect(popup, point.v, point.h, 0);
			itemHit = (short)sel;
			if (itemHit) characterl.portrait = icons[itemHit - 1];
			DeleteMenu(131);
			ReleaseResource((Handle)popup);
			if (itemHit) {
				characterl.caste = itemHit;
				goto redraw;
			}
		}
		if (itemHit == 56 || itemHit == 1) {
			GetDItem(dlg, 56, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			if (background) SetPort(background);
			DisposDialog(dlg);
			if (background) DrawDialog(background);
			return 0;
		}
	}
}

/****************************** apply_age_mods (CODE 03 + 0x535A, 282B) ******************/
/* Applies (sign = +1) or reverses (sign = -1) racial age-group stat modifiers to characterl. */
short apply_age_mods(short race, short agegroup, short sign)
{
	signed char *mods;
	short i;

	load_race_caste_515(race, 0);
	characterl.agegroup = agegroup;
	getcharrange(characterl.st);
	characterl.tohit -= temp;
	characterl.damage -= damage;

	mods = (signed char *)(race_rec_515 + 0x102 + (agegroup - 1) * 15);
	characterl.st += (char)(mods[0] * sign);
	getcharrange(characterl.st);
	characterl.tohit += temp;
	characterl.damage += damage;

	characterl.in += (char)(mods[1] * sign);
	characterl.wi += (char)(mods[2] * sign);
	characterl.de += (char)(mods[3] * sign);
	characterl.co += (char)(mods[4] * sign);
	characterl.ch += (char)(mods[5] * sign);
	characterl.ch += (char)(mods[6] * sign);
	characterl.movebonus += (char)(mods[7] * sign);
	characterl.movementmax += (char)(mods[8] * sign);
	if (characterl.movementmax < 2) characterl.movementmax = 2;

	for (i = 0; i < 7; i++) {
		characterl.save[i] += (char)(mods[8 + i] * sign);
	}
	return 0;
}

/****************************** check_age_group (CODE 03 + 0x4FC4, 168B) ******************/
/* Checks whether `age` (in days) crosses a racial age-group boundary for `race`. */
short check_age_group(long age, short race, short cur_agegroup)
{
	short years, i, grp;
	short *ranges;

	load_race_caste_515(race, 0);
	years = (short)(age / 365L);
	ranges = (short *)(race_rec_515 + 0xEE);

	for (i = 0; i < 5; i++) {
		if (twixt(years, ranges[i * 2], ranges[i * 2 + 1])) {
			grp = i + 1;
			if (cur_agegroup != grp) {
				if (cur_agegroup < grp && cur_agegroup < 5) {
					characterl.agegroup++;
					apply_age_mods(race, characterl.agegroup, 1);
					return 1;
				}
				if (grp < cur_agegroup && cur_agegroup > 1) {
					apply_age_mods(race, characterl.agegroup, -1);
					characterl.agegroup--;
					return -1;
				}
			}
		}
	}
	return 0;
}

/****************************** show_age_group_dialog (CODE 03 + 0x506C, 750B) ******************/
/* Displays character age-group transition dialog (DLOG 192). */
short show_age_group_dialog(short who, short agegroup, short younger)
{
	DialogPtr dlg;
	signed char *mods;
	short i;

	dlg = GetNewDialog(192, 0L, (WindowPtr)-1L);
	gCurrent = dlg;
	SetPort(dlg);
	BackPixPat(gBackPat);
	ForeColor(yellowColor);
	TextFont(defaultfont);
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	DrawDialog(dlg);

	switch (agegroup) {
		case 1: DialogStr(10, "\pYouth"); DialogStr(14, "\pYouth"); break;
		case 2: DialogStr(10, "\pYoung"); DialogStr(14, "\pYoung"); break;
		case 3: DialogStr(10, "\pPrime"); DialogStr(14, "\pPrime"); break;
		case 4: DialogStr(10, "\pAdult"); DialogStr(14, "\pAdult"); break;
		case 5: DialogStr(10, "\pSenior"); DialogStr(14, "\pSenior"); break;
	}

	DialogNum(15, *(short *)(race_rec_515 + 0xEA + agegroup * 4));
	DialogNum(16, *(short *)(race_rec_515 + 0xEC + agegroup * 4));
	GetIndString(tempstr, 129, c[who].race);
	DialogStr(32, tempstr);

	GetDItem(dlg, 5, &itemType, &itemHandle, &itemRect);
	plotportrait(c[who].portrait, itemRect, c[who].caste, who);
	GetDItem(dlg, 7, &itemType, &itemHandle, &itemRect);
	ploticon3(c[who].iconid, itemRect);

	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(gBackPat);
	TextSize(20);
	load_race_caste_515(c[who].race, 0);

	CtoPstr(c[who].name);
	DialogStr(13, (StringPtr)c[who].name);
	PtoCstr((StringPtr)c[who].name);

	if (younger == 0) {
		mods = (signed char *)(race_rec_515 + 0x102 + (agegroup - 1) * 15);
		for (i = 0; i < 15; i++)
			DialogSignedNum(i + 17, (short)mods[i]);
	} else {
		mods = (signed char *)(race_rec_515 + 0x102 + agegroup * 15);
		for (i = 0; i < 15; i++)
			DialogSignedNum(i + 17, (short)(-mods[i]));
	}

	BeginUpdate(dlg);
	EndUpdate(dlg);
	sound(10002);
	do {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	} while (itemHit == 0);

	DisposDialog(dlg);
	return 0;
}
