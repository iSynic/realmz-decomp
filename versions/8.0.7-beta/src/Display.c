/* Realmz 5.1.5 -- Display.c */

/***************************** Display (CODE 04 + 0x771A, 530B) ****************************/
void Display(short mode)
{
	short t, charge;
	short start, stop;
	long grow;

	freemem = MaxMem(&grow);
	/* Added in 3.3: update/play shop music track 8 */
	playmusic(-2, 8);
	SetPort(gshop);
	updateshop();
	updateshopwings((short)cl, (short)cr);

	if (gCurCtrl != charitemsvert) gCurCtrl = shopitemsvert;
	curControlValue = GetCtlValue(gCurCtrl);

	icon.left = 390;
	start = 0;
	stop = 9;

	if ((displaytag) && (!mode))
	{
		start = gshopitem - 1;
		if (displaytag == 1) stop = gshopitem;
	}
	displaytag = 0;

	for (t = start; t < stop; t++)
	{
		charge = 0;
		if (gCurCtrl == shopitemsvert)
		{
			if (shop)
			{
				tempid = shopitems[shopselection + t + curControlValue];
				if (tempid < 0) return;
				if (tempid < 2000)
				{
					loaditem_515(tempid);
					charge = item.pad1a[2];
				}
				lg = TRUE;
			}
			else
			{
				tempid = characterr.items[curControlValue + t].id;
				if (t > characterr.numitems - 1) tempid = 0;
				lg = characterr.items[curControlValue + t].ident;
				charge = characterr.items[curControlValue + t].charge;
				shopequip = characterr.items[curControlValue + t].equip;
			}
		}
		else
		{
			icon.left = 10;
			tempid = characterl.items[curControlValue + t].id;
			if (t > characterl.numitems - 1) tempid = 0;
			lg = characterl.items[curControlValue + t].ident;
			charge = characterl.items[curControlValue + t].charge;
			shopequip = characterl.items[curControlValue + t].equip;
		}

		icon.top = 16 + t * 40;
#ifdef REALMZ_UNIFIED_BUILD
		if ((cr == -1) && (gCurCtrl == shopitemsvert)) plotitem(tempid, TRUE);
		else plotitem(tempid, FALSE);
#else
		if ((cr == -1) && (gCurCtrl == shopitemsvert)) ploticon(tempid, TRUE);
		else ploticon(tempid, FALSE);
#endif
		if (tempid) showcharge2(charge, lg);
		shopequip = FALSE;
	}
}
