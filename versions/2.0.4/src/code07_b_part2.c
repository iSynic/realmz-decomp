/*
 * Realmz 2.0.4 -- CODE 7 Part B2 (moveicon @ 0xA0071FC4, scrollitems @ 0xA00714C6).
 *
 * Interactive shop/inventory drag-and-drop item transfer and control scroll callback.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern short ischar;
extern char cl, cr;
extern short shop;
extern short skip;
extern char displaytag;
extern short skiptest;
extern char autojoin;
extern char autocash;
extern char shopdir;
extern short middle;
extern short curControlValue, maxControlValue, minControlValue;
extern short gshopitem;
extern short shopindex;
extern short shop_step;
extern short leftscroll;
extern short shopselection;
extern short identified;
extern short shop_inflation;
extern short GlobalLeft, GlobalTop;
extern short theshop_id[1000];
extern char theshop_num[1000];
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert, shopitemsvert;
extern RGBColor greencolor;
extern CCrsrHandle stop;

extern void loaditem(short id);
extern void itemcost(short mode);
extern void string(short number);
extern short getselection(short id);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void showiteminfo(short id, short ident, short charge, short mode);
extern void Showitems(short mode);
extern void warn(short id);
extern short twixt(short val, short left, short right);
extern void movecalc(short who);
extern void ploticon(short id, short mode);
extern void ploticon2(short id);
extern void showcharge2(short chg);
extern void updateshop(void);
extern void Display(short mode);
extern void ScrollProc(short code);
extern short checkforitem(short id, short mode, short who);

void moveicon(void);
pascal void scrollitems(ControlHandle dummycontrol, short theCode);

/****************************** moveicon (0xA0071FC4, 6002B) ***************************/
/* Handles drag-and-drop and shift-click item transfers between shop and party inventories. */
void moveicon(void)
{
	float charge1, charge2 = 0;
	register short valu, max;
	Rect iconpict, iconnp, iconop, iconstore, store;
	Point oldpoint;
	Boolean isneg = 0;
	Boolean empty = 0;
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
	TextMode(1);

	if (gCurCtrl != charitemsvert) gCurCtrl = shopitemsvert;
	curControlValue = GetCtlValue(gCurCtrl);
	shopindex = gshopitem + curControlValue;
	leftvalue = GetCtlValue(charitemsvert);

	if (point.h <= 320) {
		tempid = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].id;
		charge1 = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].charge;
		identified = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].ident;
	}
	if (point.h > 320) {
		if (cr > -1) {
			tempid = characterr.items[gshopitem + GetCtlValue(shopitemsvert) - 1].id;
			identified = characterr.items[gshopitem + GetCtlValue(shopitemsvert) - 1].ident;
		} else {
			tempid = theshop_id[shopselection + shopindex - 1];
			identified = 1;
		}
	}

	loaditem(tempid);
	if (item.pad1a[1] < 0) isneg = 1;
	item.pad1a[1] = abs(item.pad1a[1]);
	charge2 = item.pad1a[2];

	if (point.h > 320) {
		if (cr > -1)
			item.pad1a[2] = characterr.items[gshopitem + GetCtlValue(shopitemsvert) - 1].charge;
	} else {
		item.pad1a[2] = charge1;
	}

	RGBForeColor(&cyancolor);
	MoveTo(212, 427);
	string(item.pad1a[0] + item.pad1a[2] * item.pad60[0]);

	if (cr != -1) item.pad1a[1] = 0;

	if ((point.h > 320) && (cr == -1)) {
		ForeColor(yellowColor);
		MoveTo(109, 427);
		itemcost(0);
		string(item.pad1a[1]);
	} else if (logloaded) {
		if (item.pad1a[2] > 0) charge1 = item.pad1a[2];
		else charge1 = 0;
		item.pad1a[1] /= 2;
		charge2 = item.pad1a[2] / charge2;
		item.pad1a[1] = item.pad1a[1] * charge2;
		if (cr == -1) {
			MoveTo(159, 427);
			RGBForeColor(&greencolor);
			itemcost(1);
			string(item.pad1a[1]);
		} else {
			item.pad1a[1] = 0;
		}
	}

	skip = 0;
	iconstore.top = 395;
	iconstore.left = 68;
	iconstore.right = 100;
	iconstore.bottom = 427;

	iconpict.top = 40 * gshopitem - 24;
	iconpict.left = 390 - 380 * ischar;
	iconpict.right = iconpict.left + 32;
	iconpict.bottom = iconpict.top + 32;

	iconnp.top = point.v;
	iconnp.left = point.h;
	iconnp.bottom = iconnp.top + 32;
	iconnp.right = iconnp.left + 32;
	iconop = iconpict;

	RGBBackColor(&greycolor);
	TextMode(0);
	MoveTo(iconstore.left + 4, iconstore.bottom + 20);
	DrawString("\p                                                ");
	MoveTo(iconstore.left + 4, iconstore.bottom + 20);
	ForeColor(yellowColor);
	TextSize(13);
	GetIndString(tempstr, getselection(item.itemid) + identified, item.pad08);
	if (item.pad1a[3]) {
		GetIndString(tempstr, getselection(item.itemid) + identified, item.pad1a[3]);
		if ((cr == -1) && (point.h > 320))
			GetIndString(tempstr, getselection(item.itemid) + identified, item.pad08);
	}
	DrawString(tempstr);
	TextSize(16);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (point.h <= 320) {
		if (cr != -1) {
			if (!item.race[characterr.race - 1]) prob = 1;
			if (!item.caste[characterr.caste - 1]) prob = 1;
		}
	} else {
		if (!item.race[characterl.race - 1]) prob = 1;
		if (!item.caste[characterl.caste - 1]) prob = 1;
	}

	if (BitAnd(gTheEvent.modifiers, optionKey)) {
		ShowCursor();
		if ((point.h > 320) && (cr == -1))
			showiteminfo(item.itemid, identified, item.pad1a[2], 1);
		else
			showiteminfo(item.itemid, identified, item.pad1a[2], 0);
		SetPort(gshop);
		Showitems(2);
		RGBBackColor(&greycolor);
		ForeColor(yellowColor);
		TextMode(0);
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
		return;
	}

	if (prob) {
		SetCCursor(stop);
		sound(674);
	} else {
		HideCursor();
		sound(130);
	}

	ploticon3(item.icon, iconstore);
	OffsetRect(&iconpict, GlobalLeft, GlobalTop);

	if ((shop_inflation == 0) && (item.pad1a[2] > -1) && (cr == -1) && (point.h <= 320)) {
		ShowCursor();
		warn(80);
		RGBBackColor(&greycolor);
		ForeColor(yellowColor);
		EraseRect(&iconstore);
		MoveTo(159, 425);
		DrawString("\p        ");
		MoveTo(211, 425);
		DrawString("\p        ");
		return;
	}

	if (BitAnd(gTheEvent.modifiers, shiftKey) || shopdir) {
		GetMouse(&point);
		FlushEvents(everyEvent, 0);
		if (point.h <= 320) point.h = 500;
		else point.h = 35;
	} else {
		CopyBits(&screenBits, *gbuff2, &iconpict, &store, 0, 0L);
		if (isneg && (cr != -1)) {
			if (point.h <= 320) {
				if (checkforitem(item.itemid, 0, cr)) {
					ShowCursor();
					warn(79);
					return;
				}
			} else {
				if (checkforitem(item.itemid, 0, cl)) {
					ShowCursor();
					warn(79);
					return;
				}
			}
		}

		while (StillDown()) {
			GetMouse(&point);
			if ((point.h != oldpoint.h) || (point.v != oldpoint.v)) {
				iconnp.top = point.v;
				iconnp.left = point.h;
				iconnp.bottom = iconnp.top + 32;
				iconnp.right = iconnp.left + 32;
				OffsetRect(&iconnp, GlobalLeft, GlobalTop);
				OffsetRect(&iconop, GlobalLeft, GlobalTop);
				CopyBits(*gbuff2, &screenBits, &store, &iconop, 0, 0L);
				CopyBits(&screenBits, *gbuff2, &iconnp, &store, 0, 0L);
				CopyBits(&screenBits, &screenBits, &iconpict, &iconnp, 36, 0L);
				OffsetRect(&iconnp, -GlobalLeft, -GlobalTop);
				iconop = iconnp;
				oldpoint = point;
			}
		}
		OffsetRect(&iconop, GlobalLeft, GlobalTop);
		CopyBits(*gbuff2, &screenBits, &store, &iconop, 0, 0L);
	}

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
	if (cr == -1) {
		MoveTo(107, 425);
		DrawString("\p        ");
		MoveTo(159, 425);
		DrawString("\p        ");
	}
	MoveTo(211, 425);
	DrawString("\p        ");
	BackColor(whiteColor);
	ForeColor(blackColor);
	SetCCursor(sword);
	ShowCursor();

	if (((point.h <= 320) &&
	    (((characterl.numitems == 30) && (!ischar)) ||
	     (((unsigned short)(characterl.load + item.pad1a[0] + (item.pad60[0] * item.pad1a[2])) > characterl.loadmax) && (!ischar)))) ||
	    (((point.h > 320) && (cr != -1)) &&
	     ((characterr.numitems == 30) ||
	      ((unsigned short)(characterr.load + item.pad1a[0] + (item.pad60[0] * item.pad1a[2])) > characterr.loadmax)))) {
		ShowCursor();
		warn(19);
		return;
	}

	if ((point.h > 320) && ischar && (cr > -1)) {
		if (abs(item.type) == 13) {
			for (t = 0; t < characterr.numitems; t++) {
				if (twixt(characterr.items[t].id, 800, 802)) {
twoscrolls:
					ShowCursor();
					warn(32);
					return;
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
						ploticon(tempid, 0);
						item = tempitem;
						shopequip = 0;
						showcharge2(characterr.items[t].charge);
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
				ploticon(tempid, 0);
				item = tempitem;
				showcharge2(characterr.items[temp].charge);
			}
			characterr.numitems++;
			if (characterr.numitems > 9) SetCtlMax(shopitemsvert, characterr.numitems - 9);
			shop_step = 21;
			if (valu < max) skip = 0;
			ScrollProc(shop_step);
		}
	}

	if ((point.h < 250) && (!ischar)) {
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
					return;
				}
			} else {
				ShowCursor();
				warn(37);
				return;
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
						ploticon(tempid, 0);
						item = tempitem;
						shopequip = 0;
						showcharge2(characterl.items[t].charge);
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
				ploticon(tempid, 0);
				item = tempitem;
				showcharge2(characterl.items[temp].charge);
			}
		}
		skip = 0;
	}

	if (empty) {
		icon.top = gshopitem * 40 - 24;
		icon.left = 390;
		icon.bottom = icon.top + 32;
		icon.right = icon.left + 250;
		EraseRect(&icon);
		gCurCtrl = shopitemsvert;
		ploticon2(2000);
	}

	if ((point.h < 250) && (!ischar) && (cr != -1)) {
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
		skiptest = 1;
		if (characterr.numitems - leftscroll > 9) displaytag = 2;
		Display(0);
		displaytag = 0;
		skiptest = 0;
	}

	if ((point.h > 320) && ischar) {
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
		if (doupdateshop) skip = 1;
		if (characterl.numitems - leftscroll > 9) displaytag = 2;
		Display(0);
		displaytag = 0;
	}

	if (doupdateshop) {
		gCurCtrl = shopitemsvert;
		shop = 1;
		skip = 0;
		Display(0);
	}
}

/****************************** scrollitems (0xA00714C6, 1774B) ************************/
/* Control action callback for scrolling shop and character inventory item lists. */
pascal void scrollitems(ControlHandle dummycontrol, short theCode)
{
	Rect rect;
	register Boolean isshop = 0;
	register short scroll;
	register short charge;

	curControlValue = GetCtlValue(gCurCtrl);
	maxControlValue = GetCtlMax(gCurCtrl);
	minControlValue = GetCtlMin(gCurCtrl);

	rect.left = 390;
	if (gCurCtrl == charitemsvert)
		rect.left = 10;
	rect.right = rect.left + 250;

	switch (theCode)
	{
	case inPageDown:
		rect.top = 16;
		rect.bottom = 386;
		for (tt = 0; tt < 9; tt++)
		{
			charge = 0;
			if (curControlValue < maxControlValue)
			{
				curControlValue++;
				ScrollRect(&rect, 0, -40, 0L);
				icon.top = 336;
				if (shop == TRUE)
				{
					tempid = theshop_id[shopselection + curControlValue + 8];
					if (tempid < 2000)
					{
						loaditem(tempid);
						isshop = 1;
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				if ((shop == FALSE) && (cr > -1))
				{
					tempid = characterr.items[curControlValue + 8].id;
					identified = characterr.items[curControlValue + 8].ident;
					charge = characterr.items[curControlValue + 8].charge;
					shopequip = characterr.items[curControlValue + 8].equip;
				}
				if (gCurCtrl == charitemsvert)
				{
					tempid = characterl.items[curControlValue + 8].id;
					identified = characterl.items[curControlValue + 8].ident;
					charge = characterl.items[curControlValue + 8].charge;
					shopequip = characterl.items[curControlValue + 8].equip;
					isshop = 0;
				}
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[curControlValue - 1].ident;
					charge = characterl.items[curControlValue - 1].charge;
					shopequip = characterl.items[curControlValue - 1].equip;
				}
				ploticon(tempid, isshop);
				if (tempid) showcharge2(charge);
				shopequip = FALSE;
			}
		}
		break;

	case inDownButton:
		rect.top = 16;
		rect.bottom = 386;
		if ((curControlValue < maxControlValue) || (skip == TRUE))
		{
			curControlValue++;
			scroll = TRUE;
			if ((gCurCtrl == charitemsvert) && (characterl.numitems < 10))
				scroll = FALSE;
			if ((gCurCtrl == shopitemsvert) && (characterr.numitems < 9) && (cr != -1))
				scroll = FALSE;
			if (scroll == TRUE)
				for (t = 0; t < 4; t++)
					ScrollRect(&rect, 0, -10, 0L);
			icon.top = 336;
			if (gCurCtrl == shopitemsvert)
			{
				if (cr == -1)
				{
					tempid = theshop_id[shopselection + curControlValue + 8];
					if (tempid < 2000)
					{
						isshop = 1;
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				else
				{
					icon.top = 16 + 40 * characterr.numitems;
					if (icon.top > 336)
						icon.top = 336;
					tempid = characterr.items[8 + middle + curControlValue].id;
					identified = characterr.items[8 + middle + curControlValue].ident;
					charge = characterr.items[8 + middle + curControlValue].charge;
					shopequip = characterr.items[8 + middle + curControlValue].equip;
				}
			}
			else
			{
				icon.top = 40 * characterl.numitems - 24;
				if (icon.top > 336)
					icon.top = 336;
				tempid = characterl.items[8 + middle + curControlValue].id;
				identified = characterl.items[8 + middle + curControlValue].ident;
				charge = characterl.items[8 + middle + curControlValue].charge;
				shopequip = characterl.items[8 + middle + curControlValue].equip;
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[characterl.numitems - 1].ident;
					charge = characterl.items[characterl.numitems - 1].charge;
				}
			}
			ploticon(tempid, isshop);
			if (tempid) showcharge2(charge);
			shopequip = FALSE;
		}
		break;

	case inUpButton:
		rect.top = 6;
		rect.bottom = 368;
		if ((curControlValue > minControlValue) || (skip == TRUE))
		{
			curControlValue--;
			for (t = 0; t < 4; t++)
				ScrollRect(&rect, 0, 10, 0L);
			icon.top = 16;
			if (shop == TRUE)
			{
				tempid = theshop_id[shopselection + curControlValue];
				if (tempid < 2000)
				{
					isshop = 1;
					loaditem(tempid);
					charge = item.pad1a[2];
				}
				identified = TRUE;
			}
			if ((shop == FALSE) && (cr > -1))
			{
				tempid = characterr.items[curControlValue].id;
				identified = characterr.items[curControlValue].ident;
				charge = characterr.items[curControlValue].charge;
				shopequip = characterr.items[curControlValue].equip;
			}
			if (gCurCtrl == charitemsvert)
			{
				tempid = characterl.items[curControlValue].id;
				identified = characterl.items[curControlValue].ident;
				charge = characterl.items[curControlValue].charge;
				shopequip = characterl.items[curControlValue].equip;
			}
			ploticon(tempid, isshop);
			if (tempid) showcharge2(charge);
			shopequip = FALSE;
		}
		break;

	case inPageUp:
		rect.top = 6;
		rect.bottom = 368;
		for (tt = 0; tt < 9; tt++)
		{
			charge = 0;
			if (curControlValue > minControlValue)
			{
				curControlValue--;
				ScrollRect(&rect, 0, 40, 0L);
				icon.top = 16;
				if (shop == TRUE)
				{
					tempid = theshop_id[shopselection + curControlValue];
					if (tempid < 2000)
					{
						isshop = 1;
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				if ((shop == FALSE) && (cr > -1))
				{
					tempid = characterr.items[curControlValue].id;
					identified = characterr.items[curControlValue].ident;
					charge = characterr.items[curControlValue].charge;
					shopequip = characterr.items[curControlValue].equip;
				}
				if (gCurCtrl == charitemsvert)
				{
					tempid = characterl.items[curControlValue].id;
					identified = characterl.items[curControlValue].ident;
					charge = characterl.items[curControlValue].charge;
					shopequip = characterl.items[curControlValue].equip;
					isshop = 0;
				}
				ploticon(tempid, isshop);
				if (tempid) showcharge2(charge);
				shopequip = FALSE;
			}
		}
		break;
	}

	SetCtlValue(gCurCtrl, curControlValue);
}
