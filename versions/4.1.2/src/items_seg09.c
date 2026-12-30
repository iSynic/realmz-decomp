/* Realmz 4.1.2 -- items_seg09.c */

/***************************** iteminfo (CODE 9 + 0x35FE, 1284B) ****************************/
/* Show item properties, bonuses, and class/race restrictions in DLOG 149. */
/* Changed in 3.3: moved from CODE 6; adds BackPixPat, spell/special-ability display, icon lookup. */
#ifdef REALMZ_UNIFIED_BUILD
void showiteminfo(short id, short ident, short charge, short flag)
#else
void iteminfo(short id, short ident, short charge, short flag)
#endif
{
	DialogPtr info;
	char buf[256];

	loaditem(id);

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	/* Added in 4.1.2: set explicit font/size/face */
	TextSize(12);
	TextFace(0);
	TextFont(3);
	gCurrent = info;
	ForeColor(yellowColor);

	GetDItem(info, 2, &itemType, &itemHandle, &icon);
	MoveWindow(info, leftshift + 285, topshift, 0);
	ShowWindow(info);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
	DrawDialog(info);

	if (item.pad1a[3] && !flag) {
		/* Changed in 4.1.2: cursed/hidden name index is item.pad1a[3] + 1 */
		textbox(getselection(item.itemid) + (2 * ident), item.pad1a[3] + 1, 0, 1, icon);
	} else {
		getselection(item.itemid);
		textbox(tempselection + (2 * ident), item.itemid - tempselection + 1, 0, 1, icon);
	}

	RGBForeColor(&greencolor);
	DialogNum(16, item.pad1a[0] + item.pad60[0] * charge);
	if (item.nohands) DialogNum(19, item.nohands);

	RGBForeColor(&cyancolor);
	/* Changed in 4.1.2: removed item.caste[10] DialogNum(6, ...) */
	if (item.caste[9]) DialogNum(5, item.caste[9]);

	if (ident && !item.pad1a[3]) {
		ForeColor(yellowColor);
		if (item.sp1 > 19) {
			GetIndString(tempstr, 136, item.sp1 - 19);
			DialogStr(23, tempstr);
		}
		if (item.sp1 < 9) {
#ifdef REALMZ_UNIFIED_BUILD
			loadspell2(item.pad60[1]);
#else
			loadspell(item.pad60[1]);
#endif
			GetIndString(tempstr, (spell_caste_idx + 1) * 1000 + spell_lvl_idx, spell_num_idx + 1);
			DialogStr(23, tempstr);
		}
		if (item.pad60[2] < 0) {
			strcpy(buf, "");
			if (item.pad60[4] > 0) strcpy(buf, "+ ");
			else strcpy(buf, "- ");
			NumToString(item.pad60[4], tempstr);
			PtoCstr(tempstr);
			strcat(buf, (char *)tempstr);
			GetIndString(tempstr, 132, abs(item.pad60[2]));
			PtoCstr(tempstr);
			strcat(buf, (char *)tempstr);
			CtoPstr(buf);
			DialogStr(23, (StringPtr)buf);
		}
		RGBForeColor(&greencolor);
		if (item.st) DialogNum(14, item.st);
		if (item.lu) DialogNum(15, item.lu);
		if (item.ac) DialogNum(17, item.ac);
		if (item.movement) DialogNum(18, item.movement);
		if (item.magres) DialogNum(20, item.magres);
		if (item.spellpoints) DialogNum(21, item.spellpoints);
		if (item.damage) DialogNum(13, item.damage);

		RGBForeColor(&cyancolor);
		/* Changed in 4.1.2: dialog item IDs reordered to 10, 11, 12 */
		if (item.caste[14]) DialogNum(10, item.caste[14]);
		if (item.caste[15]) DialogNum(11, item.caste[15]);
		if (item.caste[16]) DialogNum(12, item.caste[16]);
		if (item.caste[11]) DialogNum(7, item.caste[11]);
		if (item.caste[12]) DialogNum(8, item.caste[12]);
		if (item.caste[13]) DialogNum(9, item.caste[13]);

		GetDItem(info, 26, &itemType, &itemHandle, &icon);
		if (item.pad1a[1] < 0) DrawPicture(picLightYellow2, &icon);
	}

	for (t = 27; t < 44; t++) {
		GetDItem(info, t, &itemType, &itemHandle, &icon);
		if (item.race[t - 26] == 0) DrawPicture(picLightYellow, &icon);
	}

	GetDItem(info, 4, &itemType, &itemHandle, &icon);
	ploticon2(item_icon_lookup(item.icon, ident));

	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (gTheEvent.what == mouseDown || gTheEvent.what == keyDown) break;
	}
	DisposDialog(info);
	FlushEvents(everyEvent, 0);
}
