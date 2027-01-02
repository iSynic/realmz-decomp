/* Realmz 6.1.2 -- showcondition.c */

/****************************** showcondition (0xA00727C0, 1766B) ***********************/
/* Popup menu (MENU 131): conditions (0), inventory (1), specials (2), item types (3), usable PCs (4).
 * Supports interactive equip/unequip when type != 0, !showonly, and cmdKey is not held. */
short showcondition(short start, short stop, short type, short showonly, short who)
{
	short t, tt, itemHit, index = 0;
	short startvalue = 0;
	short markresult, curse_base;
	MenuHandle popup;
	Boolean update = FALSE;
	Boolean canequip = TRUE;
	char special[50];

	sound(609);

	if (BitAnd(gTheEvent.modifiers, cmdKey)) {
		start = 0;
		stop = charnum;
		canequip = FALSE;
	}

	popup = GetMenu(131);
	InsertMenu(popup, -1);

	for (tt = start; tt <= stop; tt++) {
		if ((type != 4) && (type != 3)) {
			CtoPstr(c[tt].name);
			AppendMenu(popup, (StringPtr)c[tt].name);
			PtoCstr((StringPtr)c[tt].name);
			index++;
			SetItemIcon(popup, index, c[tt].portrait);
		}

		switch (type) {
		case 0: /* conditions */
			for (t = 0; t < 40; t++) {
				if (c[tt].condition[t]) {
					index++;
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(popup, tempstr);
					if (c[tt].condition[t] > 0) SetItemMark(popup, index, -41);
					else SetItemMark(popup, index, 19);
				}
			}
			break;

		case 1: /* items */
			for (t = 0; t < 30; t++) {
				if (c[tt].items[t].id) {
					index++;
					loaditem_515(c[tt].items[t].id);
					getselection(item.itemid);
					if ((!item.pad1a[3]) || (c[tt].items[t].equip)) {
						GetIndString(tempstr, tempselection + c[tt].items[t].ident,
							item.itemid - tempselection + 1);
						if (c[tt].items[t].ident && tempstr[0] == 0) {
							GetIndString(tempstr, tempselection,
								item.itemid - tempselection + 1);
						}
					} else {
						curse_base = getselection(item.pad1a[3]);
						GetIndString(tempstr, curse_base + c[tt].items[t].ident,
							item.pad1a[3] - curse_base + 1);
					}
					AppendMenu(popup, tempstr);
					if (c[tt].items[t].equip) SetItemMark(popup, index, 19);
				}
			}
			break;

		case 2: /* special abilities */
			for (t = 0; t < 12; t++) {
				if (c[tt].special[t]) {
					strcpy(special, "");
					index++;
					if (c[tt].special[t] > 0) strcpy(special, " +");
					else strcpy(special, " ");
					NumToString(c[tt].special[t], tempstr);
					PtoCstr(tempstr);
					strcat(special, (char *)tempstr);
					GetIndString(tempstr, 132, t + 1);
					PtoCstr(tempstr);
					strcat(special, (char *)tempstr);
					CtoPstr(special);
					AppendMenu(popup, (StringPtr)special);
				}
			}
			break;

		case 3: /* usable items by this PC */
			load_race_caste_515(c[who].race, c[who].caste);
			AppendMenu(popup, "\pThis character can use items of type:");
			SetItemIcon(popup, 1, c[who].portrait);
			startvalue = 1;
			for (t = 0; t < 58; t++) {
				GetIndString(tempstr, 6, t + 1);
				if (StringWidth(tempstr)) {
					if (BitTst(&caste_rec_515[0x1B4], (long)t) &&
						BitTst(&race_rec_515[0x150], (long)t)) {
						AppendMenu(popup, tempstr);
					}
					if (BitTst(&((char *)&item)[0x24], (long)t)) {
						startvalue = t + 2;
						SetItemIcon(popup, t + 2, 379);
					}
				}
			}
			break;

		case 4: /* what PCs can use this item */
			startvalue = 1;
			gTheEvent.where.v = GlobalTop - 5;
			gTheEvent.where.h = GlobalLeft + 335;
			AppendMenu(popup, "\pCharacters Who Can Use This Item.");
			SetItemIcon(popup, 1, 379);
			for (tt = 0; tt <= charnum; tt++) {
				CtoPstr(c[tt].name);
				AppendMenu(popup, (StringPtr)c[tt].name);
				SetItemIcon(popup, tt + 2, c[tt].portrait);
				PtoCstr((StringPtr)c[tt].name);
				if (!canuseitem(item.itemid, c[tt].race, c[tt].caste)) {
					DisableItem(popup, tt + 2);
				}
			}
			SetItemMark(popup, who + 2, 19);
			break;
		}
	}

	if ((type != 3) && (type != 4))
		itemHit = PopUpMenuSelect(popup, 50, 400, startvalue);
	else
		itemHit = PopUpMenuSelect(popup, gTheEvent.where.v, gTheEvent.where.h - 50, startvalue);

	GetItemMark(popup, itemHit, &markresult);
	DeleteMenu(131);
	ReleaseResource((Handle)popup);
	temp = c[start].armor[2];

	if ((type == 1) && (itemHit > 1) && (canequip) && (!showonly)) {
		switch (markresult) {
		case 19:
			if (removeitem(start, itemHit - 2, TRUE, FALSE)) {
				updatechar(start, 3);
				update = TRUE;
			} else {
				return -1;
			}
			break;

		case 0:
			if (wear(start, itemHit - 2, TRUE)) {
				c[start].items[itemHit - 2].equip = 1;
				updatechar(start, 3);
				update = TRUE;
			}
			break;
		}
	} else {
		sound(607);
	}

	if ((incombat) && (update)) {
		combatupdate2(start);
		updatecontrols();
	}
	return itemHit - 2;
}
