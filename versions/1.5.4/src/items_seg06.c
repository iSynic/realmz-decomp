/* Realmz 2.0.4 -- items_seg06.c */
/***************************** iteminfo (CODE 06 + 0x28B0, 1006B) ****************************/
/* Show item properties, bonuses, and class/race restrictions in DLOG 149. */
void iteminfo(short id, short ident, short charge, short flag)
{
	DialogPtr info;

	loaditem(id);

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	gCurrent = info;
	ForeColor(yellowColor);

	GetDItem(info, 2, &itemType, &itemHandle, &icon);
	MoveWindow(info, GlobalLeft + 285, GlobalTop, 0);
	ShowWindow(info);
	DrawDialog(info);

	if (item.pad1a[3] && !flag)
		textbox(getselection(item.itemid) + (2 * ident), item.pad1a[3], 0, 1, icon);
	else
		textbox(getselection(item.itemid) + (2 * ident), item.pad08, 0, 1, icon);

	RGBForeColor(&greencolor);
	DialogNum(16, item.pad1a[0] + item.pad60[0] * charge);
	if (item.nohands) DialogNum(19, item.nohands);

	RGBForeColor(&cyancolor);
	if (item.caste[9]) DialogNum(5, item.caste[9]);
	if (item.caste[10]) DialogNum(6, item.caste[10]);

	if (ident && !item.pad1a[3]) {
		if (item.sp1 > 19) {
			ForeColor(yellowColor);
			GetDItem(info, 3, &itemType, &itemHandle, &icon);
			textbox(136, item.sp1 - 19, 0, 1, icon);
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
		if (item.caste[14]) DialogNum(11, item.caste[14]);
		if (item.caste[15]) DialogNum(12, item.caste[15]);
		if (item.caste[16]) DialogNum(10, item.caste[16]);
		if (item.caste[11]) DialogNum(7, item.caste[11]);
		if (item.caste[12]) DialogNum(8, item.caste[12]);
		if (item.caste[13]) DialogNum(9, item.caste[13]);

		GetDItem(info, 26, &itemType, &itemHandle, &icon);
		if (item.pad1a[1] > -1) DrawPicture(picLightYellow, &icon);
	}

	for (t = 27; t < 44; t++) {
		GetDItem(info, t, &itemType, &itemHandle, &icon);
		if (item.race[t - 26] == 0) DrawPicture(picLightYellow, &icon);
	}

	GetDItem(info, 4, &itemType, &itemHandle, &icon);
	ploticon2(item.icon);

	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (gTheEvent.what == mouseDown || gTheEvent.what == keyDown) break;
	}
	DisposDialog(info);
	FlushEvents(everyEvent, 0);
}
