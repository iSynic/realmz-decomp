/* Realmz 6.1.2 -- class.c */

/****************************** chooseclass / Caste (0xA0033510, 2048B) **********************/
/* Updated in 6.1.2: full 30-caste DLOG 131 viewer/selector reading Data Caste profiles. */
void chooseclass(short mode)
{
	DialogPtr dlg;
	short conditionindex;
	short popupcons[30];
	MenuHandle popup;
	short *c_spec;
	short *c_drv;
	short *c_att;
	short *c_spell;
	short *c_minmax;
	short *c_cond;
	short minage, bonusatt;

	dlg = GetNewDialog(131, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	MoveWindow(dlg, GlobalLeft + gHOffset / 2, GlobalTop + gVOffset / 2, FALSE);
	ShowWindow(dlg);
	DrawDialog(dlg);
	BeginUpdate(dlg);
	EndUpdate(dlg);

	if (!mode) {
		characterl.caste = 1;
		characterl.portrait = 257;
	}

	for (t = 0; t < 30; t++) {
		load_race_caste_515(0, t + 1);
		popupcons[t] = *(short *)(caste_rec_515 + 0x1BC);
	}

update:
	GetDItem(dlg, 74, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);

	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(base);
	TextSize(20);

	load_race_caste_515(0, characterl.caste);
	c_spec = (short *)(caste_rec_515 + 0x00);
	c_drv = (short *)(caste_rec_515 + 0x38);
	c_att = (short *)(caste_rec_515 + 0x48);
	c_spell = (short *)(caste_rec_515 + 0x54);
	c_minmax = (short *)(caste_rec_515 + 0x6C);
	c_cond = (short *)(caste_rec_515 + 0x84);

	for (t = 2; t <= 13; t++) DialogNum(t, c_minmax[t - 2]);
	for (t = 14; t <= 19; t++) DialogSignedNum(t, c_att[t - 14]);

	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(58, (char *)tempstr);

	conditionindex = 0;

	DialogSignedNum(44, *(short *)(caste_rec_515 + 0xFC));
	DialogNum(45, *(short *)(caste_rec_515 + 0xFE));
	DialogSignedNum(46, *(short *)(caste_rec_515 + 0x100));

	TextSize(16);

	minage = *(short *)(caste_rec_515 + 0xFA);
	switch (minage) {
		case 2:  DialogStr(47, "\pYoung");  break;
		case 3:  DialogStr(47, "\pPrime");  break;
		case 4:  DialogStr(47, "\pAdult");  break;
		case 5:  DialogStr(47, "\pSenior"); break;
		default: DialogStr(47, "\pYouth");  break;
	}

	bonusatt = *(short *)(caste_rec_515 + 0x104);
	switch (bonusatt) {
		case 1:  DialogStr(49, "\p1/2");   break;
		case 2:  DialogStr(49, "\p1");     break;
		case 3:  DialogStr(49, "\p1 1/2"); break;
		case 4:  DialogStr(49, "\p2");     break;
		default: DialogStr(49, "\p0");     break;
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

	if (c_spell[0]) {
		DialogNum(94, c_spell[1]);
		DialogNum(97, c_spell[2]);
	} else {
		DialogStr(94, "\p");
		DialogStr(97, "\p");
	}

	if (c_spell[3]) {
		DialogNum(95, c_spell[4]);
		DialogNum(98, c_spell[5]);
	} else {
		DialogStr(95, "\p");
		DialogStr(98, "\p");
	}

	if (c_spell[6]) {
		DialogNum(96, c_spell[7]);
		DialogNum(99, c_spell[8]);
	} else {
		DialogStr(96, "\p");
		DialogStr(99, "\p");
	}

	for (t = 59; t <= 72; t++) {
		DialogNum(t, c_spec[t - 59]);
		DialogSignedNum(t + 16, c_spec[14 + (t - 59)]);
	}

	TextSize(16);
	for (t = 28; t <= 35; t++) DialogSignedNum(t, c_drv[t - 28]);

	TextSize(14);
	for (t = 0; t < 4; t++) {
		DialogStr(52 + t, "\p");
		DialogStr(100 + t, "\p");
	}

	for (t = 0; t < 40; t++) {
		if (c_cond[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(52 + conditionindex, (char *)tempstr);
			DialogNum(100 + conditionindex, c_cond[t]);
			conditionindex++;
			if (conditionindex == 4) goto moveon;
		}
	}

moveon:
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if ((itemHit == 57) || (itemHit == 74)) {
			popup = GetMenu(131);
			InsertMenu(popup, -1);

			for (t = 1; t <= 30; t++) {
				GetIndString(tempstr, 131, t);
				if (StringWidth(tempstr)) {
					AppendMenu(popup, tempstr);
					SetItemIcon(popup, t, popupcons[t - 1]);
				}
			}

			GetMouse(&point);
			LocalToGlobal(&point);
			itemHit = (short)PopUpMenuSelect(popup, point.v, point.h, 0);
			if (itemHit) characterl.portrait = popupcons[itemHit - 1];
			DeleteMenu(131);
			ReleaseResource((Handle)popup);

			if (itemHit) {
				characterl.caste = itemHit;
				goto update;
			}
		}

		if ((itemHit == 56) || (itemHit == 1)) {
			GetDItem(dlg, 56, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			goto out;
		}
	}

out:
	if (background != NIL) SetPort(background);
	DisposDialog(dlg);
	if (background != NIL) DrawDialog(background);
}
