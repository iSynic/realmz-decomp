/* Realmz 5.1.5 -- showresults.c */

/****************************** showpartyinfo (CODE 9 + 0x5890, 1478B) ************************/
/* Popup menu (MENU 131): conditions (0), inventory (1), specials (2), item types (3), usable PCs (4) */
short showpartyinfo(unused_start, mode, who)
short unused_start;
short mode;
short who;
{
	short count = 0;
	short defitem = 0;
	MenuHandle menu;
	short mark;
	char buf[50];

	(void)unused_start;
	sound(609);
	BitAnd(gTheEvent.modifiers, cmdKey);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	for (tt = 0; tt <= charnum; tt++) {
		if (mode != 4 && mode != 3) {
			CtoPstr(c[tt].name);
			AppendMenu(menu, (StringPtr)c[tt].name);
			PtoCstr((StringPtr)c[tt].name);
			count++;
			SetItemIcon(menu, count, c[tt].portrait);
		}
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
						loaditem_515(c[tt].items[t].id);
						getselection(item.itemid);
						if ((!item.pad1a[3]) || (c[tt].items[t].equip)) {
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.itemid - tempselection + 1);
						} else {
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
						if (c[tt].special[t] > 0) strcpy(buf, " +");
						else strcpy(buf, " ");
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
			case 3:
				load_race_caste_515(c[who].race, c[who].caste);
				AppendMenu(menu, "\pThis character can use items of type:");
				SetItemIcon(menu, 1, c[who].portrait);
				defitem = 1;
				for (t = 0; t < 58; t++) {
					GetIndString(tempstr, 6, t + 1);
					if (StringWidth(tempstr)) {
						if (BitTst(&caste_rec_515[0x1B4], (long)t) && BitTst(&race_rec_515[0x150], (long)t)) {
							AppendMenu(menu, tempstr);
						}
						if (BitTst(&((char *)&item)[0x24], (long)t)) {
							defitem = t + 2;
							SetItemIcon(menu, defitem, 379);
						}
					}
				}
				break;
			case 4:
				defitem = 1;
				gTheEvent.where.v = GlobalTop - 5;
				gTheEvent.where.h = GlobalLeft + 335;
				AppendMenu(menu, "\pCharacters Who Can Use This Item.");
				SetItemIcon(menu, 1, 379);
				for (tt = 0; tt <= charnum; tt++) {
					CtoPstr(c[tt].name);
					AppendMenu(menu, (StringPtr)c[tt].name);
					SetItemIcon(menu, tt + 2, c[tt].portrait);
					PtoCstr((StringPtr)c[tt].name);
					if (!canuseitem(item.itemid, c[tt].race, c[tt].caste)) {
						DisableItem(menu, tt + 2);
					}
				}
				SetItemMark(menu, who + 2, 19);
				break;
		}
	}
	if (mode == 3 || mode == 4) {
		count = PopUpMenuSelect(menu, gTheEvent.where.v, gTheEvent.where.h - 50, defitem);
	} else {
		count = PopUpMenuSelect(menu, 50, 400, defitem);
	}
	GetItemMark(menu, count, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)menu);
	temp = c[0].armor[2];
	sound(607);
	return count - 2;
}
