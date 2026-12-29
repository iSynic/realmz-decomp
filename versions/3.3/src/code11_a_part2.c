/*
 * Realmz 3.3 -- CODE 11 Slice A Part 2 (0xA00B1E60 .. 0xA00B2559, function 23: scrollitems).
 *
 * Control action callback for scrolling shop and character inventory item lists.
 */

#include "realmz_globals.h"

extern char cr;
extern short shop;
extern short skip;
extern short curControlValue, maxControlValue, minControlValue;
extern short shopselection;
extern short identified;
extern short theshop_id[1000];
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert, shopitemsvert;

extern void loaditem(short id);
extern void ploticon(short id, short mode);
extern void showcharge2(short chg, short ident);

pascal void scrollitems(ControlHandle dummycontrol, short theCode);

/****************************** scrollitems (0xA00B1E60, 1786B) ************************/
/* Changed in 3.3: passes identified to showcharge2(charge, identified) and drops middle offset. */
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
				if (tempid) showcharge2(charge, identified);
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
					tempid = characterr.items[8 + curControlValue].id;
					identified = characterr.items[8 + curControlValue].ident;
					charge = characterr.items[8 + curControlValue].charge;
					shopequip = characterr.items[8 + curControlValue].equip;
				}
			}
			else
			{
				icon.top = 40 * characterl.numitems - 24;
				if (icon.top > 336)
					icon.top = 336;
				tempid = characterl.items[8 + curControlValue].id;
				identified = characterl.items[8 + curControlValue].ident;
				charge = characterl.items[8 + curControlValue].charge;
				shopequip = characterl.items[8 + curControlValue].equip;
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[characterl.numitems - 1].ident;
					charge = characterl.items[characterl.numitems - 1].charge;
				}
			}
			ploticon(tempid, isshop);
			if (tempid) showcharge2(charge, identified);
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
			if (tempid) showcharge2(charge, identified);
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
				if (tempid) showcharge2(charge, identified);
				shopequip = FALSE;
			}
		}
		break;
	}

	SetCtlValue(gCurCtrl, curControlValue);
}
