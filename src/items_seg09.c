/* Realmz 6.1.2 -- items_seg09.c */

/***************************** showiteminfo (0xA0073C4A, 4518B) *****************************/
/* Interactive 6.1.2 item info dialog (DLOG 149) with race/caste conflict and live click-inspect. */
extern short g_booty_list[1000];
extern short g_booty_itemindex;
extern short g_booty_ident_flag;

#ifdef REALMZ_UNIFIED_BUILD
void showiteminfo(short id, short ident, short charge, short flag)
#else
void iteminfo(short id, short ident, short charge, short flag)
#endif
{
	DialogPtr info;
	WindowPtr clickwin;
	char buf[256];
	short line, nextline;
	Boolean any;

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	MoveWindow(info, GlobalLeft + 285 + gHOffset, GlobalTop, FALSE);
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
		if (!item.pad1a[3] || flag) {
			getselection(item.itemid);
			textbox(tempselection + (2 * ident), item.itemid - tempselection + 1, 0, 1, icon);
		} else {
			textbox(getselection(item.itemid) + (2 * ident), item.pad1a[3] + 1, 0, 1, icon);
		}
		if (item.pad1a[3] && !flag) {
			loaditem_515(item.pad1a[3] + getselection(item.itemid));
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
						showpartyinfo(charselectnew, charselectnew, 1, 3, charselectnew);
						continue;
					} else if (itemHit == 1) {
						showpartyinfo(charselectnew, charselectnew, 1, 4, charselectnew);
						continue;
					} else if (itemHit != 0) {
						DisposDialog(info);
						FlushEvents(everyEvent, 0);
						return;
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
					return;
				}
				itemidx = (char)curControlValue + (char)((point.v - 11) / 40);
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
				short brow, bcols;
				bcols = screensize ? 9 : 6;
				SetPort(bootywindow);
				GlobalToLocal(&point);
				nextline = (point.h - 10) / 50;
				brow = ((point.v - 10) / 60) + g_booty_itemindex;
				if (nextline < 0 || nextline >= bcols) goto wait_ev;
				if (!g_booty_list[brow * bcols + nextline]) goto wait_ev;
				loaditem_515(abs(g_booty_list[brow * bcols + nextline]));
				id = item.itemid;
				charge = item.pad1a[2];
				ident = g_booty_ident_flag;
				flag = 0;
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			}
			goto wait_ev;
		}
	}
}
