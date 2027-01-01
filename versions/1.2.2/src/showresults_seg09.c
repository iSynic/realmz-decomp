/* Realmz 1.2.2 -- showresults_seg09.c */

/****************************** showpartyinfo (CODE 9 + 0x1D9C, 680B) ************************/
/* Popup menu (MENU 131) showing conditions (mode 0) or quick-equip inventory (mode 1) */
short showpartyinfo(start, end, mode)
char start;
char end;
char mode;
{
	short count = 0;
	Boolean changed = 0;
	Boolean single = 1;
	MenuHandle menu;
	short mark;

	sound(609);
	if (BitAnd(gTheEvent.modifiers, cmdKey)) {
		start = 0;
		end = charnum;
		single = 0;
	}
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	for (tt = start; tt <= end; tt++) {
		CtoPstr(c[tt].name);
		AppendMenu(menu, (StringPtr)c[tt].name);
		PtoCstr((StringPtr)c[tt].name);
		count++;
		SetItemIcon(menu, count, c[tt].portrait);
		switch (mode) {
			case 0:
				for (t = 0; t < 40; t++) {
					if (c[tt].condition[t]) {
						count++;
						GetIndString(tempstr, 133, t + 1);
						AppendMenu(menu, tempstr);
						if (c[tt].condition[t] > 0) SetItemMark(menu, count, -41);
						else SetItemMark(menu, count, 19);
					}
				}
				break;
			case 1:
				for (t = 0; t < 30; t++) {
					if (c[tt].items[t].id) {
						count++;
						loaditem(c[tt].items[t].id);
						tempselection = getitemstr(item.itemid) + c[tt].items[t].ident;
						GetIndString(tempstr, tempselection, item.type);
						AppendMenu(menu, tempstr);
						if (c[tt].items[t].equip) SetItemMark(menu, count, 19);
					}
				}
				break;
		}
		AppendMenu(menu, "\p(-");
		count++;
	}
	count = PopUpMenuSelect(menu, 50, 400, 0);
	GetItemMark(menu, count, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)menu);
	temp = c[start].armor[2];
	if (mode && count > 1 && single) {
		switch (mark) {
			case 19:
				if (removeitem(start, count - 2, 1, 0)) {
					updatecharshort(start, 3);
					changed = 1;
				}
				break;
			case 0:
				if (wear(start, count - 2, 1)) {
					c[start].items[count - 2].equip = 1;
					updatecharshort(start, 3);
					changed = 1;
				}
				break;
		}
	} else {
		sound(607);
	}
	if (incombat && changed) {
		combatupdate2(start);
		updatecontrols();
	}
	return count - 2;
}

/****************************** showmoninfo (CODE 9 + 0x2044, 416B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	GetIndString(tempstr, 5000, monster[mon].pict + 1);
	AppendMenu(menu, tempstr);
	count++;
	SetItemIcon(menu, count, monster[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster[mon].condition[t]) {
					count++;
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster[mon].items[t]) {
					count++;
					loaditem(abs(monster[mon].items[t]));
					GetIndString(tempstr, getitemstr(item.itemid), item.type);
					AppendMenu(menu, tempstr);
					if (monster[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x21E4, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster[target - 10].size;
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
		case 162:
			ForeColor(blackColor);
			sound(645);
			break;
		case 163:
			ForeColor(blackColor);
			sound(686);
			break;
		case 164:
			sound(681);
			break;
		case 165:
			sound(640);
			break;
		case 166:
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

/****************************** seg09_2396 (CODE 9 + 0x2396, 98B) ****************************/
/* Loads a 0x2880-byte tile/graphic table block from :Data Files:Data X */
void seg09_2396(short id)
{
	long idx = id;
	FILE *fp;

#ifdef REALMZ_UNIFIED_BUILD
	fp = fopen(":Data Files:Data BM", "rb");
#else
	fp = fopen(":Data Files:Data X", "rb");
#endif
	if (!fp) scratch();
	fseek(fp, idx * 0x2880L, 0);
	fread(buf_ed1c, 0x2880, 1, fp);
	fclose(fp);
	maskbits.baseAddr = buf_ed1c;
	maskbits.rowBytes = 36;
	SetRect(&maskbits.bounds, 0, 0, 288, 288);
}
