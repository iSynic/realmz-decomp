/* Realmz 5.1.5 -- moveicon.c */
/****************************** moveicon (0xA007036C, 5708B) ***************************/
/* Handles drag-and-drop and shift-click item transfers between shop and party inventories. */
short moveicon(void)
{
	float charge1, charge2 = 0;
	register short valu, max;
	Rect iconpict, iconnp, iconop, iconstore, store, storebg;
	Point oldpoint;
	Boolean empty = 0;
	Boolean haveold = 0;
	register Boolean doupdateshop = 0;
	register Boolean prob = 0;
	register Boolean truejoin = 0;
	short tempshop;
	short leftvalue;
	ItemRecord tempitem;

	store.top = 0;
	store.bottom = 32;
	store.left = 0;
	store.right = 32;
	storebg.top = 0;
	storebg.bottom = 32;
	storebg.left = 32;
	storebg.right = 64;
	TextMode(1);
	TextFont(font);

	if (gCurCtrl != charitemsvert) gCurCtrl = shopitemsvert;
	curControlValue = GetCtlValue(gCurCtrl);
	shopindex = gshopitem + curControlValue;
	leftvalue = GetCtlValue(charitemsvert);

	if (point.h <= 320 + gHOffset / 2) {
		tempid = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].id;
		charge1 = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].charge;
		identified = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].ident;
		/* Added in 6.1.2: shop item-ID range restriction */
		if (((acceptlowrange1 != 0) || (acceptlowrange2 != 0)) && (cr == -1)) {
			if ((!twixt(tempid, acceptlowrange1, accepthighrange1) && acceptlowrange1 != 0) ||
			    (!twixt(tempid, acceptlowrange2, accepthighrange2) && acceptlowrange2 != 0)) {
				ShowCursor();
				warn(140);
				return 0;
			}
		}
	}
	if (point.h > 320 + gHOffset / 2) {
		if (cr > -1) {
			tempid = characterr.items[gshopitem + GetCtlValue(shopitemsvert) - 1].id;
			identified = characterr.items[gshopitem + GetCtlValue(shopitemsvert) - 1].ident;
		} else {
			tempid = theshop_id[shopselection + shopindex - 1];
			identified = 1;
			/* Added in 6.1.2: shop item-ID range restriction */
			if ((acceptlowrange1 != 0) || (acceptlowrange2 != 0)) {
				if ((!twixt(tempid, acceptlowrange1, accepthighrange1) && acceptlowrange1 != 0) ||
				    (!twixt(tempid, acceptlowrange2, accepthighrange2) && acceptlowrange2 != 0)) {
					ShowCursor();
					warn(140);
					return 0;
				}
			}
		}
	}

	loaditem_515(tempid);
	item.pad1a[1] = abs(item.pad1a[1]);
	charge2 = item.pad1a[2];

	if (point.h > 320 + gHOffset / 2) {
		if (cr > -1)
			item.pad1a[2] = characterr.items[gshopitem + GetCtlValue(shopitemsvert) - 1].charge;
	} else {
		item.pad1a[2] = charge1;
	}

	RGBForeColor(&cyancolor);
	MoveTo(212 + gHOffset / 2, 427);
	string(item.pad1a[0] + item.pad1a[2] * item.pad60[0]);

	if (cr != -1) item.pad1a[1] = 0;

	if ((point.h > 320 + gHOffset / 2) && (cr == -1)) {
		ForeColor(yellowColor);
		MoveTo(109 + gHOffset / 2, 427);
		itemcost(0);
		string(item.pad1a[1]);
	} else if (logloaded) {
		if (item.pad1a[2] > 0) charge1 = item.pad1a[2];
		else charge1 = 0;
		/* Changed in 4.1.2: removed item.pad1a[1] /= 2 before charge scaling */
		charge2 = item.pad1a[2] / charge2;
		item.pad1a[1] = item.pad1a[1] * charge2;
		if (cr == -1) {
			MoveTo(159 + gHOffset / 2, 427);
			RGBForeColor(&greencolor);
			itemcost(1);
			if (!identified) item.pad1a[1] /= 50;
			string(item.pad1a[1]);
		} else {
			item.pad1a[1] = 0;
		}
	}

	skip = 0;
	iconstore.top = 395;
	iconstore.left = 68 + gHOffset / 2;
	iconstore.right = iconstore.left + 32;
	iconstore.bottom = 427;

	iconpict.top = 40 * gshopitem - 24;
	iconpict.left = 390 - 380 * ischar;
	if (!ischar) iconpict.left += gHOffset / 2;
	iconpict.right = iconpict.left + 32;
	iconpict.bottom = iconpict.top + 32;

	iconnp.top = point.v;
	iconnp.left = point.h;
	iconnp.bottom = iconnp.top + 32;
	iconnp.right = iconnp.left + 32;
	iconop = iconpict;

	/* Changed in 3.3: uses eraseshopname(0) and item.itemid - tempselection + 1 */
	ForeColor(yellowColor);
	eraseshopname(0);
	TextSize(13);
	GetIndString(tempstr, getselection(item.itemid) + identified, item.itemid - tempselection + 1);
	if (item.pad1a[3]) {
		/* Changed in 4.1.2: item.pad1a[3] + 1 */
		GetIndString(tempstr, getselection(item.itemid) + identified, item.pad1a[3] + 1);
		if ((cr == -1) && (point.h > 320 + gHOffset / 2))
			GetIndString(tempstr, getselection(item.itemid) + identified, item.itemid - tempselection + 1);
	}
	DrawString(tempstr);
	TextSize(16);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (point.h <= 320 + gHOffset / 2) {
		if (cr != -1) {
			if (!canuseitem(-1, characterr.race, characterr.caste)) prob = 1;
		}
	} else {
		if (!canuseitem(-1, characterl.race, characterl.caste)) prob = 1;
	}

	if (BitAnd(gTheEvent.modifiers, optionKey)) {
		ShowCursor();
		if ((point.h > 320 + gHOffset / 2) && (cr == -1)) {
			charselectnew = cl;
			showiteminfo(item.itemid, identified, item.pad1a[2], 1);
		} else if (point.h <= 320 + gHOffset / 2) {
			charselectnew = cl;
			temp = GetCtlValue(charitemsvert) + gshopitem - 1;
			showiteminfo(item.itemid, identified, item.pad1a[2], characterl.items[temp].equip);
		} else {
			charselectnew = cr;
			temp = GetCtlValue(shopitemsvert) + gshopitem - 1;
			showiteminfo(item.itemid, identified, item.pad1a[2], characterr.items[temp].equip);
		}
		openshop(1);
		updateshopwings(-2, -2);
		return 0;
	}

	if (prob) {
		SetCCursor(stop);
		sound(674);
	} else {
		HideCursor();
		sound(130);
	}

	/* Changed in 3.3: resolves icon through lookupicon(item.icon, identified) */
	ploticon3(lookupicon(item.icon, identified), iconstore);
	OffsetRect(&iconpict, GlobalLeft, GlobalTop);

	if ((shop_inflation == 0) && (item.pad1a[2] > -1) && (cr == -1) && (point.h <= 320 + gHOffset / 2)) {
		ShowCursor();
		warn(80);
		RGBBackColor(&greycolor);
		ForeColor(yellowColor);
		EraseRect(&iconstore);
		eraseshopstats(1);
		return 0;
	}

	if (BitAnd(gTheEvent.modifiers, shiftKey)) {
		GetMouse(&point);
		FlushEvents(everyEvent, 0);
		if (point.h <= 320 + gHOffset / 2) point.h = 500;
		else point.h = 35;
	} else {
		/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
		 * Realmz Castle PR #244: Save a pristine copy of the dragged icon in
		 * *gbuff2[0..32] and use *gbuff2[32..64] for the saved background under
		 * the cursor so dragging near the source icon never smears copies onto
		 * itself, and works cleanly on both Classic Mac 68k and SDL3.
		 */
		CopyBits(&screenBits, *gbuff2, &iconpict, &store, 0, 0L);

		while (StillDown()) {
			GetMouse(&point);
			if ((point.h != oldpoint.h) || (point.v != oldpoint.v)) {
				iconnp.top = point.v;
				iconnp.left = point.h;
				iconnp.bottom = iconnp.top + 32;
				iconnp.right = iconnp.left + 32;
				OffsetRect(&iconnp, GlobalLeft, GlobalTop);
				if (haveold) {
					OffsetRect(&iconop, GlobalLeft, GlobalTop);
					CopyBits(*gbuff2, &screenBits, &storebg, &iconop, 0, 0L);
				}
				CopyBits(&screenBits, *gbuff2, &iconnp, &storebg, 0, 0L);
				CopyBits(*gbuff2, &screenBits, &store, &iconnp, 36, 0L);
				OffsetRect(&iconnp, -GlobalLeft, -GlobalTop);
				iconop = iconnp;
				oldpoint = point;
				haveold = 1;
			}
		}
		if (haveold) {
			OffsetRect(&iconop, GlobalLeft, GlobalTop);
			CopyBits(*gbuff2, &screenBits, &storebg, &iconop, 0, 0L);
		}
		/* *** END CHANGES *** */
	}

	/* Changed in 3.3: uses BackPixPat(shopbgpat), eraseshopname, eraseshopstats */
	BackPixPat(shopbgpat);
	EraseRect(&iconstore);
	sound(83);
	ForeColor(yellowColor);
	TextSize(16);
	eraseshopname(0);
	CtoPstr(c[cl].name);
	DrawString((StringPtr)c[cl].name);
	PtoCstr((unsigned char *)c[cl].name);
	if (cr == -1) eraseshopstats(1);
	else eraseshopstats(0);
	SetCCursor(sword);
	ShowCursor();

	if (((point.h <= 320 + gHOffset / 2) &&
	    (((characterl.numitems == 30) && (!ischar)) ||
	     (((unsigned short)(characterl.load + item.pad1a[0] + (item.pad60[0] * item.pad1a[2])) > characterl.loadmax) && (!ischar)))) ||
	    (((point.h > 320 + gHOffset / 2) && (cr != -1)) &&
	     ((characterr.numitems == 30) ||
	      ((unsigned short)(characterr.load + item.pad1a[0] + (item.pad60[0] * item.pad1a[2])) > characterr.loadmax)))) {
		ShowCursor();
		warn(19);
		updateshopwings(-2, -2);
		return 0;
	}

	if ((point.h > 320 + gHOffset / 2) && ischar && (cr > -1)) {
		if (abs(item.type) == 13) {
			for (t = 0; t < characterr.numitems; t++) {
				if (twixt(characterr.items[t].id, 800, 802)) {
twoscrolls:
					ShowCursor();
					warn(32);
					return 0;
				}
			}
			for (t = 0; t < 5; t++) {
				characterr.scrollcase[t] = characterl.scrollcase[t];
				characterl.scrollcase[t].powerlevel = characterl.scrollcase[t].castnum =
					characterl.scrollcase[t].castcaste = characterl.scrollcase[t].castlevel = 0;
			}
		}

		gCurCtrl = shopitemsvert;
		valu = GetCtlValue(shopitemsvert);
		max = GetCtlMax(shopitemsvert);
		temp = characterr.numitems;
		characterr.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		characterl.load -= item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		movecalc(-2);
		movecalc(-1);

		if (autojoin && item.pad60[0]) {
			for (t = 0; t < characterr.numitems; t++) {
				if (characterr.items[t].id == item.itemid) {
					characterr.items[t].charge += item.pad1a[2];
					truejoin = TRUE;
					if ((t - valu < 9) && (t - leftscroll > -1)) {
						icon.top = 16 + 40 * (t - valu);
						identified = characterr.items[t].ident;
						shopequip = characterr.items[t].equip;
						tempitem = item;
#ifdef REALMZ_UNIFIED_BUILD
						plotitem(tempid, 0);
#else
				ploticon(tempid, 0);
#endif
						item = tempitem;
						shopequip = 0;
						showcharge2(characterr.items[t].charge, identified);
					}
					break;
				}
			}
		}

		if (!truejoin) {
			if (valu < max) {
				for (t = characterr.numitems; t > valu + 9; t--) {
					characterr.items[t] = characterr.items[t - 1];
				}
				temp = valu + 9;
			}
			characterr.items[temp] = characterl.items[leftvalue + gshopitem - 1];
			characterr.items[temp].equip = 0;

			if (characterr.numitems < 9) {
				icon.top = characterr.numitems * 40 + 16;
				identified = characterr.items[temp].ident;
				tempitem = item;
#ifdef REALMZ_UNIFIED_BUILD
				plotitem(tempid, 0);
#else
				ploticon(tempid, 0);
#endif
				item = tempitem;
				showcharge2(characterr.items[temp].charge, identified);
			}
			characterr.numitems++;
			updateshopwings(-2, -2);
			if (characterr.numitems > 9) SetCtlMax(shopitemsvert, characterr.numitems - 9);
			shop_step = 21;
			if (valu < max) skip = 0;
			ScrollProc(shop_step);
		}
	}

	if ((point.h < 250 + gHOffset / 2) && (!ischar)) {
		if (abs(item.type) == 13) {
			for (t = 0; t < characterl.numitems; t++) {
				if (twixt(characterl.items[t].id, 800, 802)) goto twoscrolls;
			}
			for (t = 0; t < 5; t++) {
				characterl.scrollcase[t] = characterr.scrollcase[t];
				characterr.scrollcase[t].powerlevel = 0;
			}
		}

		gCurCtrl = charitemsvert;
		valu = GetCtlValue(charitemsvert);
		max = GetCtlMax(charitemsvert);
		temp = characterl.numitems;

trymore:
		if ((long)item.pad1a[1] > (long)(characterl.money[0] + moneypool[0])) {
			if (autocash) {
				if (moneypool[1]) {
					moneypool[1]--;
					moneypool[0] += 100;
					goto trymore;
				} else if (characterl.money[1]) {
					characterl.money[1]--;
					characterl.load--;
					moneypool[0] += 100;
					goto trymore;
				} else if (moneypool[2]) {
					moneypool[2]--;
					moneypool[1] += 5;
					goto trymore;
				} else if (characterl.money[2]) {
					characterl.money[2]--;
					characterl.load -= 15;
					moneypool[1] += 5;
					goto trymore;
				} else {
					ShowCursor();
					warn(37);
					return 0;
				}
			} else {
				ShowCursor();
				warn(37);
				return 0;
			}
			movecalc(-1);
			updateshop();
		}

		if (autojoin && item.pad60[0]) {
			for (t = 0; t < characterl.numitems; t++) {
				if (characterl.items[t].id == item.itemid) {
					characterl.items[t].charge += item.pad1a[2];
					truejoin = TRUE;
					if ((t - valu < 9) && (t - leftscroll > -1)) {
						icon.top = 16 + 40 * (t - valu);
						identified = characterl.items[t].ident;
						shopequip = characterl.items[t].equip;
						tempitem = item;
#ifdef REALMZ_UNIFIED_BUILD
						plotitem(tempid, 0);
#else
				ploticon(tempid, 0);
#endif
						item = tempitem;
						shopequip = 0;
						showcharge2(characterl.items[t].charge, identified);
					}
					break;
				}
			}
		}

		if (!truejoin) {
			if (valu < max) {
				for (t = characterl.numitems; t > valu + 9; t--) {
					characterl.items[t] = characterl.items[t - 1];
				}
				temp = valu + 9;
			}
		}

		moneypool[0] -= item.pad1a[1];
		if (moneypool[0] < 0) {
			characterl.money[0] += moneypool[0];
			characterl.load += moneypool[0];
			moneypool[0] = 0;
		}
		movecalc(-1);
		updateshop();

		if (!truejoin) characterl.items[temp].equip = 0;
		if (!truejoin) characterl.numitems++;
		updateshopwings(-2, -2);

		if (cr == -1) {
			tempshop = shopselection + gshopitem + GetCtlValue(shopitemsvert) - 1;
			characterl.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
			if (!truejoin) {
				characterl.items[temp].id = item.itemid;
				characterl.items[temp].ident = 1;
				characterl.items[temp].charge = item.pad1a[2];
			}
			if (theshop_num[tempshop]-- == 1) {
				theshop_id[tempshop] = 0;
				empty = 1;
			}
		} else {
			characterl.items[temp] = characterr.items[GetCtlValue(shopitemsvert) + gshopitem - 1];
		}

		if (!truejoin) {
			if (characterl.numitems > 8) {
				SetCtlMax(charitemsvert, characterl.numitems - 9);
				shop_step = 21;
				skip = TRUE;
				if (valu < max) skip = FALSE;
				ScrollProc(shop_step);
			} else {
				icon.top = temp * 40 + 16;
				identified = characterl.items[temp].ident;
				tempitem = item;
#ifdef REALMZ_UNIFIED_BUILD
				plotitem(tempid, 0);
#else
				ploticon(tempid, 0);
#endif
				item = tempitem;
				showcharge2(characterl.items[temp].charge, identified);
			}
		}
		skip = 0;
	}

	if (empty) {
		icon.top = gshopitem * 40 - 24;
		icon.left = 390 + gHOffset / 2;
		icon.bottom = icon.top + 32;
		icon.right = icon.left + 250;
		EraseRect(&icon);
		gCurCtrl = shopitemsvert;
		ploticon2(2000);
	}

	if ((point.h < 250 + gHOffset / 2) && (!ischar) && (cr != -1)) {
		characterl.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		characterr.load -= item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		movecalc(-1);
		movecalc(-2);
		for (t = GetCtlValue(shopitemsvert) + gshopitem - 1; t < characterr.numitems; t++) {
			characterr.items[t] = characterr.items[t + 1];
		}
		gCurCtrl = shopitemsvert;
		max = GetCtlMax(shopitemsvert);
		leftscroll = GetCtlValue(shopitemsvert);
		if (max) SetCtlMax(shopitemsvert, max - 1);
		characterr.numitems--;
		updateshopwings(-2, -2);
		skiptest = 1;
		if (characterr.numitems - leftscroll > 9) displaytag = 2;
		Display(0);
		displaytag = 0;
		skiptest = 0;
	}

	if ((point.h > 320 + gHOffset / 2) && ischar) {
		if (cr == -1) {
			moneypool[0] += item.pad1a[1];
			tempid = characterl.items[GetCtlValue(charitemsvert) + gshopitem - 1].id;
			characterl.load -= item.pad1a[0] + item.pad1a[2] * item.pad60[0];
			getselection(tempid);
			for (t = tempselection; t < tempselection + 200; t++) {
				if (theshop_id[t] == tempid) {
					if ((tempselection == shopselection) && (!theshop_num[t])) doupdateshop = 1;
					theshop_num[t]++;
					goto done_sell;
				}
			}
			for (t = tempselection; t < tempselection + 200; t++) {
				if (!theshop_num[t]) {
					theshop_num[t]++;
					doupdateshop = 1;
					theshop_id[t] = tempid;
					break;
				}
			}
		}
done_sell:
		ShowCursor();
		for (t = GetCtlValue(charitemsvert) + gshopitem - 1; t < characterl.numitems; t++) {
			characterl.items[t] = characterl.items[t + 1];
		}
		movecalc(-1);
		gCurCtrl = charitemsvert;
		max = GetCtlMax(charitemsvert);
		leftscroll = GetCtlValue(charitemsvert);
		if (max) SetCtlMax(charitemsvert, max - 1);
		characterl.numitems--;
		updateshopwings(-2, -2);
		if (doupdateshop) skip = 1;
		if (characterl.numitems - leftscroll > 9) displaytag = 2;
		Display(0);
		displaytag = 0;
	}
	updateshopwings(-2, -2);

	if (doupdateshop) {
		gCurCtrl = shopitemsvert;
		shop = 1;
		skip = 0;
		Display(0);
	}
}
