/* Realmz 5.1.5 -- new_515_seg08.c */
/*
 * Brand-new CODE 08 functions in Realmz 5.1.5:
 *   - clamp_515             (CODE 08 + 0x0A96, 38 B, JT #130)
 *   - equip_start_items_515 (CODE 08 + 0x0ABC, 232 B)
 *   - pickrace_515          (CODE 08 + 0x5A9E, 2008 B, JT #149)
 */

/************************ clamp_515 (CODE 08 + 0x0A96, 38 B) ******************/
short clamp_515(short val, short lo, short hi)
{
	if (val < lo) val = lo;
	if (val > hi) val = hi;
	return val;
}

/******************* equip_start_items_515 (CODE 08 + 0x0ABC, 232 B) **********/
void equip_start_items_515(void)
{
	short i, slot = 0;
	short *start_items = (short *)(caste_rec_515 + 0x182);
	short start_gold = *(short *)(caste_rec_515 + 0x180);

	for (i = 0; i < 20; i++) {
		if (start_items[i] != 0) {
			characterl.numitems++;
			loaditem_515(start_items[i]);
			if ((unsigned short)(item.pad1a[0] + characterl.load + item.pad1a[2] * item.pad60[0]) <= characterl.loadmax) {
				characterl.items[slot].id = start_items[i];
				characterl.items[slot].ident = 1;
				characterl.items[slot].equip = 0;
				characterl.items[slot].charge = item.pad1a[2];
				characterl.load += item.pad1a[0] + item.pad1a[2] * item.pad60[0];
				slot++;
			}
		}
	}

	c[0] = characterl;
	for (i = 0; i < c[0].numitems; i++) {
		wear(0, i, 0);
	}
	characterl = c[0];
	characterl.money[0] = start_gold;
	characterl.load += start_gold;
}

/******************** pickrace_515 (CODE 08 + 0x5A9E, 2008 B) *****************/
/* Interactive Race Info / Selection dialog (DLOG 190) and Age Table sub-dialog (DLOG 191) */
void pickrace_515(short mode)
{
	DialogPtr dlg, agedlg;
	MenuHandle menu;
	short cond_row;
	short race_icon[30];
	char allow_tbl[30][30];
	short *r_short;
	short i, j;

	if (mode == 0) {
		open_data_races_515();
		for (tt = 0; tt < 30; tt++) {
			fread(race_rec_515, 0x198, 1, race_caste_fp);
			for (t = 0; t < 30; t++) {
				allow_tbl[tt][t] = race_rec_515[0xD0 + t];
			}
		}
		fclose(race_caste_fp);
	} else {
		for (tt = 0; tt < 30; tt++) {
			for (t = 0; t < 30; t++) {
				allow_tbl[tt][t] = 1;
			}
		}
	}

	dlg = GetNewDialog(190, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	DrawDialog(dlg);

	if (mode == 0) {
		characterl.race = 1;
	}

	for (t = 1; t <= 30; t++) {
		load_race_caste_515(t, 0);
		race_icon[t - 1] = *(short *)(race_rec_515 + 0x14E);
	}

redraw:
	BeginUpdate(dlg);
	EndUpdate(dlg);
	GetDItem(dlg, 74, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);

	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(base);
	TextSize(20);

	load_race_caste_515(characterl.race, 0);
	r_short = (short *)race_rec_515;

	/* Stat min/max (items 2..13) */
	for (t = 2; t < 14; t++) {
		DialogNum(t, *(short *)(race_rec_515 + 0x44 + t * 2));
	}
	/* Stat modifiers (items 14..19) */
	for (t = 14; t < 20; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + 0x20 + t * 2));
	}
	/* Save modifiers (items 36..43) */
	for (t = 36; t < 44; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + 0x22 - 0x6A + t * 2));
	}

	cond_row = 0;
	DialogNum(44, *(short *)(race_rec_515 + 0xC4));
	DialogSignedNum(45, *(short *)(race_rec_515 + 0xC6));
	DialogSignedNum(46, *(short *)(race_rec_515 + 0xC8));
	DialogSignedNum(47, *(short *)(race_rec_515 + 0xCA));

	if (race_rec_515[0x14D])
		DialogStr(49, (StringPtr)"\pYes");
	else
		DialogStr(49, (StringPtr)"\pNo");

	switch (*(short *)(race_rec_515 + 0xCC)) {
		case 2:
			DialogNum(50, 1);
			DialogNum(51, 1);
			break;
		case 3:
			DialogNum(50, 3);
			DialogNum(51, 2);
			break;
		case 4:
			DialogNum(50, 2);
			DialogNum(51, 1);
			break;
	}

	DialogNum(73, *(short *)(race_rec_515 + 0xCE));
	TextSize(16);

	/* Special abilities (items 59..72) */
	for (t = 59; t < 73; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + 0x10 + (t - 59) * 2));
	}
	/* Extra modifiers (items 28..35) */
	for (t = 28; t < 36; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + (t - 28) * 2 + 0x2C));
	}

	GetIndString(tempstr, 129, characterl.race);
	DialogStr(58, tempstr);
	TextSize(14);

	for (t = 0; t < 4; t++) {
		DialogStr(52 + t, (StringPtr)"\p");
	}
	for (t = 0; t < 40; t++) {
		if (*(short *)(race_rec_515 + 0x70 + t * 2) != 0) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(52 + cond_row, tempstr);
			cond_row++;
			if (cond_row == 4) break;
		}
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit == 75) {
			/* Age table sub-dialog (DLOG 191) */
			sound(3000);
			agedlg = GetNewDialog(191, 0L, (WindowPtr)-1L);
			SetPort(agedlg);
			MoveWindow(agedlg, GlobalLeft, GlobalTop, FALSE);
			ShowWindow(agedlg);
			EraseRect(&thePort->portRect);
			TextFace(bold);
			TextFont(font);
			ForeColor(yellowColor);
			BackPixPat(base);
			TextSize(18);
			DrawDialog(agedlg);
			BeginUpdate(agedlg);
			EndUpdate(agedlg);
			gCurrent = agedlg;

			DialogStr(7, (StringPtr)"\pYouth");
			DialogStr(8, (StringPtr)"\pYoung");
			DialogStr(9, (StringPtr)"\pPrime");
			DialogStr(10, (StringPtr)"\pAdult");
			DialogStr(11, (StringPtr)"\pSenior");

			for (t = 0; t < 5; t++) {
				short cur_age = (short)(c[charselectnew].age / 365L);
				short lo = *(short *)(race_rec_515 + 0xEE + t * 4);
				short hi = *(short *)(race_rec_515 + 0xF0 + t * 4);
				if (twixt(cur_age, lo, hi))
					ForeColor(whiteColor);
				else
					ForeColor(yellowColor);
				DialogNum(t * 17 + 12, lo);
				DialogNum(t * 17 + 13, hi);
				for (tt = 0; tt < 15; tt++) {
					DialogSignedNum(tt + t * 17 + 14, (short)(signed char)race_rec_515[0x102 + t * 15 + tt]);
				}
			}

			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(agedlg);
			SetPort(dlg);
			gCurrent = dlg;
			DrawDialog(dlg);
			goto redraw;
		}

		if (itemHit == 57 || itemHit == 74) {
			/* Popup race selector menu (MENU 131) */
			menu = GetMenu(131);
			InsertMenu(menu, -1);
			for (t = 1; t <= 30; t++) {
				GetIndString(tempstr, 129, t);
				if (StringWidth(tempstr) != 0) {
					AppendMenu(menu, tempstr);
					SetItemIcon(menu, t, race_icon[t - 1] * 6 + 251);
					if (allow_tbl[t - 1][characterl.caste - 1] == 0) {
						DisableItem(menu, t);
					}
				}
			}
			GetMouse(&point);
			LocalToGlobal(&point);
			itemHit = (short)PopUpMenuSelect(menu, point.v, point.h, 0);
			DeleteMenu(131);
			ReleaseResource((Handle)menu);
			if (itemHit != 0) {
				characterl.race = itemHit;
				load_race_caste_515(characterl.race, 0);
				characterl.portrait = (*(short *)(race_rec_515 + 0x14E)) * 6 + 251;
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
			return;
		}
	}
}
