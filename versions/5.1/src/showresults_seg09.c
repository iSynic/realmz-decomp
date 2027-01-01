/* Realmz 3.3 -- showresults_seg09.c */

/****************************** showmoninfo (CODE 9 + 0x2BEE, 466B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	for (t = 0; t <= numhandles_a49b; t++) dispose_handle_idx(t);
	templong = MaxMem(&templong);
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	strcpy(demodata, monster204[mon].name);
	CtoPstr(demodata);
	AppendMenu(menu, (StringPtr)demodata);
	count++;
	SetItemIcon(menu, count, monster204[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster204[mon].condition[t]) {
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster204[mon].items[t]) {
					count++;
					loaditem(monster204[mon].items[t]);
					GetIndString(tempstr, getselection(item.itemid), item.itemid - tempselection + 1);
					AppendMenu(menu, tempstr);
					if (monster204[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x2DC0, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster204[target - 10].size;
		resultrect.top = monpos[target - 10][1] * 32;
		resultrect.left = monpos[target - 10][0] * 32;
	} else {
		resultrect.top = pos[target][1] * 32;
		resultrect.left = pos[target][0] * 32;
	}
	if ((sz == 1) || (sz == 3)) resultrect.top -= 16;
	if (sz > 1) resultrect.left -= 16;
	resultrect.bottom = resultrect.top + 32;
	resultrect.right = resultrect.left + 32;
	SetPort(look);
	ploticon3(iconid, resultrect);
	ForeColor(whiteColor);
	switch (iconid) {
		case 159:
			ForeColor(redColor);
			break;
		case 162:
			ForeColor(blackColor);
			sound(645);
			break;
		case 163:
			ForeColor(blackColor);
			sound(686);
			break;
		case 164:
			ForeColor(blackColor);
			sound(681);
			break;
		case 165:
			ForeColor(whiteColor);
			sound(640);
			break;
		case 166:
			ForeColor(whiteColor);
			sound(630);
			break;
		case 167:
			ForeColor(blackColor);
			sound(644);
			break;
	}
	MoveTo(resultrect.left + (resultrect.right - resultrect.left) / 2 - 8,
	       resultrect.top + (resultrect.bottom - resultrect.top) / 2 + 3);
	TextSize(12);
	TextFace(bold);
	if (val > 9) TextSize(10);
	string(val);
}

/****************************** seg09_2396 (CODE 9 + 0x2F72, 106B) ***************************/
/* Loads a 0x2880-byte tile/graphic table block from :Data Files:Data BM */
void seg09_2396(short id)
{
	FILE *fp = NULL;
	long idx = id;

	fp = fopen(":Data Files:Data BM", "rb");
	if (!fp) scratch(196);
	fseek(fp, idx * 0x2880L, 0);
	fread(buf_ed1c, 0x2880, 1, fp);
	fclose(fp);
	maskbits.baseAddr = buf_ed1c;
	maskbits.rowBytes = 36;
	SetRect(&maskbits.bounds, 0, 0, 288, 288);
}
