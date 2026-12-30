/* Realmz 1.2.2 -- moveicon.c */
/****************************** moveicon (0xA0071180, 4400B) ***************************/
/* Handles drag-and-drop of items between party characters and shop inventory lists. */
void moveicon(void)
{
	float charge1, charge2 = 0;
	Rect iconpict, iconnp, iconop, iconstore, store;
	Point oldpoint;
	char empty = 0;
	short leftvalue;
	Boolean doupdateshop = 0;
	Boolean prob = 0;
	short valu, max;

	store.top = 0;
	store.bottom = 32;
	store.left = 0;
	store.right = 32;
	TextMode(1);

	if (gCurCtrl != charitemsvert) gCurCtrl = gRightCtrl;
	curControlValue = GetCtlValue(gCurCtrl);
	shopindex = gshopitem + curControlValue;
	leftvalue = GetCtlValue(charitemsvert);

	if (point.h < 320) {
		tempid = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].id;
		charge1 = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].charge;
		identified = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].ident;
	}
	if (point.h > 320) {
		if (cr < 0) {
			tempid = shop_items[shopindex + shopselection];
			identified = 1;
		} else {
			tempid = characterr.items[gshopitem + GetCtlValue(gRightCtrl) - 1].id;
			identified = characterr.items[gshopitem + GetCtlValue(gRightCtrl) - 1].ident;
		}
	}

	loaditem(-tempid);
	charge2 = item.pad1a[2];
	if (point.h <= 320) {
		item.pad1a[2] = charge1;
	} else if (cr >= 0) {
		item.pad1a[2] = characterr.items[gshopitem + GetCtlValue(gRightCtrl) - 1].charge;
	}

	RGBForeColor(&cyancolor);
	MoveTo(212, 427);
	string(item.pad1a[0] + item.pad1a[2] * item.pad60[0]);

	if (cr != -1) item.pad1a[1] = 0;

	if ((point.h > 320) && (cr == -1)) {
		ForeColor(yellowColor);
		MoveTo(109, 427);
		itemcost();
		string(item.pad1a[1]);
	} else if (logloaded) {
		if (item.pad1a[2] > 0) charge1 = item.pad1a[2];
		else charge1 = 0;
		charge2 = item.pad1a[2] / charge2;
		item.pad1a[1] = item.pad1a[1] * charge2;
		if (cr == -1) {
			MoveTo(159, 427);
			RGBForeColor(&greencolor);
			itemcost();
			string(abs(item.pad1a[1]));
		} else {
			item.pad1a[1] = 0;
		}
	}

	skip_flag = 0;
	iconstore.top = 395;
	iconstore.left = 68;
	iconstore.bottom = 427;
	iconstore.right = 100;

	iconpict.top = 40 * gshopitem - 4;
	iconpict.left = 390 - 380 * ischar;
	iconpict.bottom = 40 * gshopitem + 28;
	iconpict.right = 422 - 380 * ischar;

	iconnp.top = point.v;
	iconnp.left = point.h;
	iconnp.bottom = point.v + 32;
	iconnp.right = point.h + 32;
	iconop = iconpict;

	RGBBackColor(&greycolor);
	TextMode(0);
	MoveTo(72, 447);
	DrawString("\p                                                ");
	MoveTo(72, 447);
	ForeColor(yellowColor);
	TextSize(13);
	GetIndString(tempstr, getselection(item.itemid) + identified, item.pad08);
	DrawString(tempstr);
	TextSize(16);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (point.h < 300) {
		if (cr != -1) {
			if (!item.race[characterr.race]) prob = 1;
			if (!item.caste[characterr.caste]) prob = 1;
		}
	} else {
		if (!item.race[characterl.race]) prob = 1;
		if (!item.caste[characterl.caste]) prob = 1;
	}

	if (prob) {
		SetCCursor(stopcursor);
		sound(674);
	} else {
		HideCursor();
		sound(10118);
	}

	ploticon3(item.icon, iconstore);
	CopyBits(&screenBits, *gbuff2, &iconpict, &store, 0, 0L);

	if (BitAnd(gTheEvent.modifiers, optionKey)) {
		ShowCursor();
		showiteminfo(item.itemid, identified, item.pad1a[2]);
		Showitems(1);
	}

	if (!BitAnd(gTheEvent.modifiers, shiftKey) && !shopdir) {
		while (StillDown()) {
			GetMouse(&point);
			if ((point.h != oldpoint.h) || (point.v != oldpoint.v)) {
				iconnp.top = point.v;
				iconnp.left = point.h;
				iconnp.bottom = point.v + 32;
				iconnp.right = point.h + 32;
				CopyBits(*gbuff2, &screenBits, &store, &iconop, 0, 0L);
				CopyBits(&screenBits, *gbuff2, &iconnp, &store, 0, 0L);
				CopyBits(&screenBits, &screenBits, &iconpict, &iconnp, 36, 0L);
				iconop = iconnp;
				oldpoint = point;
			}
		}
	} else {
		GetMouse(&point);
		FlushEvents(everyEvent, 0);
		if (point.h < 310) point.h = 500;
		else point.h = 35;
	}

	CopyBits(*gbuff2, &screenBits, &store, &iconop, 0, 0L);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	EraseRect(&iconstore);
	TextMode(0);
	sound(83);
	MoveTo(iconstore.left + 4, iconstore.bottom + 20);
	DrawString("\p                                                ");
	MoveTo(iconstore.left + 4, iconstore.bottom + 20);
	CtoPstr(c[cl].name);
	DrawString((StringPtr)c[cl].name);
	PtoCstr((unsigned char *)c[cl].name);
	MoveTo(107, 425);
	DrawString("\p        ");
	MoveTo(159, 425);
	DrawString("\p        ");
	MoveTo(211, 425);
	DrawString("\p        ");
	BackColor(whiteColor);
	ForeColor(blackColor);
	SetCCursor(sword);
	ShowCursor();

	if (((point.h < 300) &&
	    (((characterl.numitems == 30) && (!ischar)) ||
	     (((unsigned short)(item.pad60[0] * item.pad1a[2] + item.pad1a[0] + characterl.load) > characterl.loadmax) && (!ischar)))) ||
	    (((point.h > 300) && (cr != -1)) &&
	     ((characterr.numitems == 30) ||
	      ((unsigned short)(item.pad60[0] * item.pad1a[2] + item.pad1a[0] + characterr.load) > characterr.loadmax)))) {
		warn(19);
		return;
	}

	if ((point.h > 300) && ischar && (cr >= 0)) {
		if (item.type == 13) {
			for (t = 0; t < characterr.numitems; t++) {
				if (twixt(characterr.items[t].id, 800, 802)) {
					warn(32);
					return;
				}
			}
			for (t = 0; t < 5; t++) {
				characterr.scrollcase[t] = characterl.scrollcase[t];
				characterl.scrollcase[t].powerlevel = 0;
			}
		}

		gCurCtrl = gRightCtrl;
		valu = GetCtlValue(gRightCtrl);
		max = GetCtlMax(gRightCtrl);
		temp = characterr.numitems;
		characterr.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		characterl.load -= item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		movecalc(-2);
		movecalc(-1);

		if (valu < max) {
			for (t = characterr.numitems; t > valu + 9; t--) {
				characterr.items[t] = characterr.items[t - 1];
			}
			temp = valu + 9;
		}
		characterr.items[temp] = characterl.items[gshopitem + leftvalue - 1];
		characterr.items[temp].equip = 0;

		if (characterr.numitems < 9) {
			icon.top = characterr.numitems * 40 + 16;
			identified = characterr.items[temp].ident;
			drawitemicon(tempid);
			showcharge2(characterr.items[temp].charge);
			shopequip = 0;
		}
		characterr.numitems++;
		if (characterr.numitems > 9) SetCtlMax(gRightCtrl, characterr.numitems - 9);
		shop_step = 21;
		if (valu < max) skip_flag = 0;
		updateshopscroll(21);
	}

	if ((point.h < 250) && (!ischar)) {
		if (item.type == 13) {
			for (t = 0; t < characterl.numitems; t++) {
				if (twixt(characterl.items[t].id, 800, 802)) {
					warn(32);
					return;
				}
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
		if ((long)(moneypool[0] + characterl.money[0]) < (long)item.pad1a[1]) {
			warn(37);
			return;
		}

		if (valu < max) {
			for (t = characterl.numitems; t > valu + 9; t--) {
				characterl.items[t] = characterl.items[t - 1];
			}
			temp = valu + 9;
		}

		moneypool[0] -= item.pad1a[1];
		if (moneypool[0] < 0) {
			characterl.money[0] += moneypool[0];
			characterl.load += moneypool[0];
			moneypool[0] = 0;
		}
		movecalc(-1);
	#ifdef REALMZ_UNIFIED_BUILD
	updatemoney(0);
#else
	updatemoney();
#endif
		characterl.items[temp].equip = 0;
		characterl.numitems++;

		if (cr == -1) {
			valu = GetCtlValue(gRightCtrl) + shopselection + gshopitem - 1;
			characterl.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
			characterl.items[temp].id = item.itemid;
			characterl.items[temp].ident = 1;
			characterl.items[temp].charge = item.pad1a[2];
			if (shop_counts[valu]-- == 1) {
				shop_items[valu] = 0;
				empty = 1;
			}
		} else {
			valu = gshopitem + GetCtlValue(gRightCtrl);
			characterl.items[temp] = characterr.items[valu - 1];
		}

		if (characterl.numitems < 9) {
			icon.top = temp * 40 + 16;
			identified = characterl.items[temp].ident;
			shopequip = 0;
			drawitemicon(tempid);
			showcharge2(characterl.items[temp].charge);
		} else {
			SetCtlMax(charitemsvert, characterl.numitems - 9);
			shop_step = 21;
			skip_flag = (max <= valu);
			updateshopscroll(21);
		}
	}

	skip_flag = 0;
	if (empty) {
		icon.top = gshopitem * 40 - 24;
		icon.left = 390;
		icon.bottom = gshopitem * 40 + 8;
		icon.right = 640;
		EraseRect(&icon);
		gCurCtrl = gRightCtrl;
		redrawshop(2000);
	}

	if ((point.h < 250) && (!ischar) && (cr != -1)) {
		characterl.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		characterr.load -= item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		movecalc(-1);
		movecalc(-2);
		for (t = gshopitem + GetCtlValue(gRightCtrl) - 1; t < characterr.numitems; t++) {
			characterr.items[t] = characterr.items[t + 1];
		}
		gCurCtrl = gRightCtrl;
		max = GetCtlMax(gRightCtrl);
		leftscroll = GetCtlValue(gRightCtrl);
		if (max) SetCtlMax(gRightCtrl, max - 1);
		characterr.numitems--;
		updateshop_flag = 1;
		if (characterr.numitems - leftscroll > 9) shop_mode = 2;
		refreshshop();
		shop_mode = 0;
		updateshop_flag = 0;
	}

	if ((point.h > 330) && ischar) {
		if (cr == -1) {
			moneypool[0] += item.pad1a[1];
			tempid = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].id;
			characterl.load -= item.pad1a[0] + item.pad1a[2] * item.pad60[0];
			getselection(tempid);
			for (t = tempselection; t < tempselection + 200; t++) {
				if (shop_items[t] == tempid) {
					if ((tempselection == shopselection) && (!shop_counts[t])) doupdateshop = 1;
					shop_counts[t]++;
					goto done_sell;
				}
			}
			for (t = tempselection; t < tempselection + 200; t++) {
				if (!shop_counts[t]) {
					shop_counts[t]++;
					doupdateshop = 1;
					shop_items[t] = tempid;
					break;
				}
			}
		}
done_sell:
		ShowCursor();
		for (t = gshopitem + GetCtlValue(charitemsvert) - 1; t < characterl.numitems; t++) {
			characterl.items[t] = characterl.items[t + 1];
		}
		movecalc(-1);
		gCurCtrl = charitemsvert;
		max = GetCtlMax(charitemsvert);
		leftscroll = GetCtlValue(charitemsvert);
		if (max) SetCtlMax(charitemsvert, max - 1);
		characterl.numitems--;
		if (doupdateshop) skip_flag = 1;
		if (characterl.numitems - leftscroll > 9) shop_mode = 2;
		refreshshop();
		shop_mode = 0;
	}

	if (doupdateshop) {
		gCurCtrl = gRightCtrl;
		drawright_flag = 1;
		skip_flag = 0;
		refreshright();
	}
}
