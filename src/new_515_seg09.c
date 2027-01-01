/* Realmz 5.1.5 -- new_515_seg09.c
 * New CODE 09 functions in Realmz 5.1.5:
 * - getmovecost_515 (0xA009566C, 80 B): tile movement cost from tiledef_515[tile].movecost
 * - popup_strlist   (0xA0095E56, 132 B): popup menu built from STR# resource
 * - canuseitem      (0xA0096950, 454 B): caste/race/item-type usability check
 * - showiteminfo_515(0xA0096B16, 4128 B): 5.1.5 item info dialog (DLOG 149)
 */

/****************************** getmovecost_515 (CODE 9 + 0x566C, 80B) ***********************/
short getmovecost_515(short tile)
{
	short cost;

	if (tile > 999) tile -= 1000;
	cost = (tiledef_515[tile].movecost / 2) - 1;
	if (cost < 1) cost = 0;
	if (deltax) cost++;
	if (deltay) cost++;
	return cost;
}

/****************************** popup_strlist (CODE 9 + 0x5E56, 132B) ************************/
short popup_strlist(short strListID)
{
	MenuHandle mh;
	long sel;
	short mark;

	mh = GetMenu(131);
	InsertMenu(mh, -1);
	for (t = 1; t < 100; t++) {
		GetIndString(tempstr, strListID, t);
		AppendMenu(mh, tempstr);
	}
	sel = PopUpMenuSelect(mh, 400, 50, 0);
	GetItemMark(mh, found_item_slot_515, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)mh);
	return (short)sel;
}

/****************************** canuseitem (CODE 9 + 0x6950, 454B) ***************************/
short canuseitem(short itemid, short race, short caste)
{
	short i;
	unsigned char *item_bytes = (unsigned char *)&item;
	short caste_only = *(short *)(item_bytes + 0x30);
	short race_only = *(short *)(item_bytes + 0x32);
	short caste_group;

	load_race_caste_515(race, caste);
	if (itemid > 0) loaditem_515(itemid);

	canuse_race_err_515 = 0;
	canuse_caste_err_515 = 0;

	if (caste_only != 0 && race != caste_only)
		canuse_caste_err_515 = 1;
	if (race_only != 0 && caste != race_only)
		canuse_race_err_515 = 1;

	if (canuse_caste_err_515) return 0;

	for (i = 0; i < 58; i++) {
		if (BitTst(item_bytes + 0x24, i)) break;
	}

	if (!BitTst(caste_rec_515 + 0x1B4, i) || !BitTst(race_rec_515 + 0x150, i)) {
		if (!BitTst(caste_rec_515 + 0x1B4, i))
			canuse_race_err_515 = 1;
		else
			canuse_caste_err_515 = 1;
		return 0;
	}

	for (i = 0; i < 9; i++) {
		if (BitTst(item_bytes + 0x2C, i) && BitTst(race_rec_515 + 0x158, i))
			canuse_caste_err_515 = 1;
	}
	for (i = 0; i < 9; i++) {
		if (BitTst(item_bytes + 0x34, i) && !BitTst(race_rec_515 + 0x158, i))
			canuse_caste_err_515 = 1;
	}

	caste_group = *(short *)(caste_rec_515 + 0xF8);
	for (i = 0; i < 7; i++) {
		if (BitTst(item_bytes + 0x2E, i) && (caste_group - 1) == i)
			canuse_race_err_515 = 1;
	}
	if (*(short *)(item_bytes + 0x36) != 0) {
		if (!BitTst(item_bytes + 0x36, caste_group - 1))
			canuse_race_err_515 = 1;
	}

	if (canuse_caste_err_515 || canuse_race_err_515) return 0;
	return 1;
}

/****************************** showiteminfo_515 (CODE 9 + 0x6B16, 4128B) ********************/
short showiteminfo_515(short id, short ident, short charge, short flag)
{
	DialogPtr info;
	WindowPtr clickwin;
	char buf[256];
	short line, nextline;
	Boolean any;

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	MoveWindow(info, GlobalLeft + 285, GlobalTop, FALSE);
	ShowWindow(info);
	BackPixPat(backpat);
	DrawDialog(info);

	for (;;) {
		SetPort(info);
		gCurrent = info;
		ForeColor(yellowColor);
		TextFont(defaultfont);
		loaditem_515(id);

		GetDItem(info, 4, &itemType, &itemHandle, &icon);
		if (item.pad1a[3] && !flag) {
			temp = getselection(item.pad1a[3]);
			textbox(temp + (2 * ident), item.pad1a[3] - temp + 1, 0, 1, icon);
		} else {
			getselection(item.itemid);
			textbox(tempselection + (2 * ident), item.itemid - tempselection + 1, 0, 1, icon);
		}
		if (item.pad1a[3] && !flag) {
			temp = item.icon;
			loaditem_515(item.pad1a[3]);
			item.icon = temp;
		}

		TextFont(defaultfont);
		TextSize(12);
		TextFace(0);
		RGBForeColor(&greencolor);
		DialogNum(18, item.pad1a[0] + item.pad60[0] * charge);
		if (item.nohands) DialogNum(21, item.nohands);

		RGBForeColor(&cyancolor);
		if (item.caste[9]) DialogNum(29, item.caste[9]);

		line = 5;
		if (ident) {
			ForeColor(whiteColor);
			if (item.sp1 > 19) {
				GetIndString(tempstr, 136, item.sp1 - 19);
				DialogStr(line++, tempstr);
			}
			if (item.sp1 == -10) {
				strcpy(buf, "This item inflicts the condition:   ");
				GetIndString(tempstr, 133, item.sp3 - 19);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp2 > 1100) {
				loadspell2(item.sp2);
				strcpy(buf, "This item stores the spell:   ");
				GetIndString(tempstr, (spell_caste_idx + 1) * 1000 + spell_lvl_idx, spell_num_idx + 1);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp1 == 122 && item.sp2 > 0) {
				if (item.sp2 == 1)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra 1/2 Attack Per Round");
				else if (item.sp2 == 2)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra Attack Per Round");
				else if (item.sp2 == 3)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra 1 and 1/2 Attacks Per Round");
				else if (item.sp2 == 4)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra 2 Attacks Per Round");
			}
			if (item.caste[11] + item.caste[12] + item.caste[13] +
			    item.caste[14] + item.caste[15] + item.caste[16]) {
				DialogStr(line++, (StringPtr)"\pThis weapon does special damage.");
			}
			if (item.type < 0 || item.type == 25 || item.type == 23) {
				DialogStr(line++, (StringPtr)"\pThis special item is only available in this scenario.  It will not transfer to other scenarios.");
			}
			if (item.sp1 == 121) {
				DialogStr(line++, (StringPtr)"\pThis weapon gains double magical plus to hit during combat.  Example: A +2 weapon will hit as a +4 weapon but do damage as a +2 weapon.");
			}
			if (item.sp1 == 120) {
				DialogStr(line++, (StringPtr)"\pThis weapon ALWAYS hits in combat.");
			}
			if (item.sp3 < 0) {
				strcpy(buf, "");
				if (item.sp5 > 0) strcpy(buf, "+");
				NumToString(item.sp5, tempstr);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				GetIndString(tempstr, 132, abs(item.sp3));
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp3 > 0 && item.sp3 < 16) {
				strcpy(buf, "");
				if (item.sp5 > 0) strcpy(buf, "+");
				NumToString(item.sp5, tempstr);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				strcat(buf, " to ");
				GetIndString(tempstr, 1201, item.sp3);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp4 > 0 && item.sp4 < 16) {
				strcpy(buf, "");
				if (item.sp5 > 0) strcpy(buf, "+");
				NumToString(item.sp5, tempstr);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				strcat(buf, " to ");
				GetIndString(tempstr, 1201, item.sp4);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}

			RGBForeColor(&greencolor);
			if (item.damage) DialogNum(15, item.damage);
			if (item.st) DialogNum(16, item.st);
			if (item.lu) DialogNum(17, item.lu);
			if (item.ac) DialogNum(19, item.ac);
			if (item.movement) DialogNum(20, item.movement);
			if (item.magres) DialogNum(22, item.magres);
			if (item.spellpoints) DialogNum(23, item.spellpoints);

			RGBForeColor(&cyancolor);
			if (item.caste[11]) DialogNum(9, item.caste[11]);
			if (item.caste[12]) DialogNum(10, item.caste[12]);
			if (item.caste[13]) DialogNum(11, item.caste[13]);
			if (item.caste[14]) DialogNum(12, item.caste[14]);
			if (item.caste[15]) DialogNum(13, item.caste[15]);
			if (item.caste[16]) DialogNum(14, item.caste[16]);

			GetDItem(info, 27, &itemType, &itemHandle, &icon);
			if (item.pad1a[1] < 0) DrawPicture(on, &icon);
			else DrawPicture(non, &icon);
		}

		ForeColor(whiteColor);
		TextFont(defaultfont);
		TextSize(12);
		TextFace(bold);
		if (canuseitem(-1, c[charselectnew].race, c[charselectnew].caste)) {
			DialogStr(25, (StringPtr)"\pY");
		} else {
			if (canuse_caste_err_515) DialogStr(26, (StringPtr)"\pRacial Conflict");
			if (canuse_race_err_515) DialogStr(28, (StringPtr)"\pCaste Conflict");
			ForeColor(redColor);
			DialogStr(25, (StringPtr)"\pN");
		}

		ForeColor(whiteColor);
		TextFace(0);
		{
			unsigned char *ib = (unsigned char *)&item;
			short r_only = *(short *)(ib + 0x32);
			short c_only = *(short *)(ib + 0x30);
			if (r_only) {
				strcpy(buf, "Usable Only To A ");
				GetIndString(tempstr, 131, r_only);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (c_only) {
				strcpy(buf, "Usable Only To A ");
				GetIndString(tempstr, 129, c_only);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (*(short *)(ib + 0x2E)) {
				any = FALSE;
				strcpy(buf, "This item is not usable by ");
				for (t = 0; t < 7; t++) {
					if (BitTst(ib + 0x2E, t)) {
						GetIndString(tempstr, 141, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line++, (StringPtr)buf);
				}
			}
			if (*(short *)(ib + 0x2C)) {
				any = FALSE;
				strcpy(buf, "This item is not usable by ");
				for (t = 0; t < 9; t++) {
					if (BitTst(ib + 0x2C, t)) {
						GetIndString(tempstr, 130, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line++, (StringPtr)buf);
				}
			}
			if (*(short *)(ib + 0x36)) {
				any = FALSE;
				strcpy(buf, "This is usable only by ");
				for (t = 0; t < 7; t++) {
					if (BitTst(ib + 0x36, t)) {
						GetIndString(tempstr, 141, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line++, (StringPtr)buf);
				}
			}
			if (*(short *)(ib + 0x34)) {
				any = FALSE;
				strcpy(buf, "This is usable only by ");
				for (t = 0; t < 9; t++) {
					if (BitTst(ib + 0x34, t)) {
						GetIndString(tempstr, 130, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line, (StringPtr)buf);
				}
			}
		}

		GetDItem(info, 24, &itemType, &itemHandle, &icon);
		ploticon(lookupicon(item.icon, ident));

		for (;;) {
			BeginUpdate(info);
			EndUpdate(info);
			FlushEvents(everyEvent, 0);

wait_ev:
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if (IsDialogEvent(&gTheEvent)) {
				if (DialogSelect(&gTheEvent, &dummyDialog, &itemHit)) {
					if (itemHit == 2) {
						load_race_caste_515(0, c[charselectnew].caste);
						showcondition(charselectnew, charselectnew, 3, 1, charselectnew);
						continue;
					} else if (itemHit == 1) {
						showcondition(charselectnew, charselectnew, 4, 1, charselectnew);
						continue;
					} else if (itemHit != 0) {
						DisposDialog(info);
						FlushEvents(everyEvent, 0);
						return 0;
					}
				}
				goto wait_ev;
			}

			if (gTheEvent.what != mouseDown) goto wait_ev;

			thePart = FindWindow(gTheEvent.where, &clickwin);
			point = gTheEvent.where;

			if (clickwin == gitems) {
				SetPort(gitems);
				GlobalToLocal(&point);
				if (point.h > 279) {
					DisposDialog(info);
					FlushEvents(everyEvent, 0);
					return 0;
				}
				itemidx = (char)incr + (char)((point.v - 11) / 40);
				if (itemidx >= c[charselectnew].numitems) goto wait_ev;
				id = c[charselectnew].items[itemidx].id;
				ident = c[charselectnew].items[itemidx].ident;
				charge = c[charselectnew].items[itemidx].charge;
				flag = c[charselectnew].items[itemidx].equip;
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			} else if (clickwin == gshop) {
				SetPort(gshop);
				GlobalToLocal(&point);
				if (point.h > 279) goto wait_ev;
				itemidx = (char)GetCtlValue(charitemsvert) + (char)((point.v - 11) / 40);
				SetPort(gshop);
				id = characterl.items[itemidx].id;
				ident = characterl.items[itemidx].ident;
				charge = characterl.items[itemidx].charge;
				flag = characterl.items[itemidx].equip;
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			} else if (clickwin == bootywindow) {
				SetPort(bootywindow);
				GlobalToLocal(&point);
				nextline = (point.h - 10) / 50;
				if (nextline > 5) goto wait_ev;
				/* booty grid click refreshes item info */
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			}
			goto wait_ev;
		}
	}
}
