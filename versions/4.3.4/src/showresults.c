/* Realmz 4.1.2 -- showresults.c */

/****************************** showpartyinfo (CODE 9 + 0x2944, 986B) ************************/
/* Popup menu (MENU 131) showing conditions (0), inventory (1), or special abilities (2) */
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
	char buf[50];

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
						getselection(item.itemid);
						if ((!item.pad1a[3]) || (c[tt].items[t].equip)) {
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.itemid - tempselection + 1);
						} else {
							/* Changed in 4.1.2: cursed/hidden name index is item.pad1a[3] + 1 */
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.pad1a[3] + 1);
						}
						AppendMenu(menu, tempstr);
						if (c[tt].items[t].equip) SetItemMark(menu, count, 19);
					}
				}
				break;
			case 2:
				for (t = 0; t < 12; t++) {
					if (c[tt].special[t]) {
						strcpy(buf, "");
						count++;
						if (c[tt].special[t] > 0) strcpy(buf, "+ ");
						else strcpy(buf, "- ");
						NumToString(c[tt].special[t], tempstr);
						PtoCstr(tempstr);
						strcat(buf, (char *)tempstr);
						GetIndString(tempstr, 132, t + 1);
						PtoCstr(tempstr);
						strcat(buf, (char *)tempstr);
						CtoPstr(buf);
						AppendMenu(menu, (StringPtr)buf);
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
	if ((mode == 1) && (count > 1) && (single)) {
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
		updatecontrols(start);
	}
	return count - 2;
}
