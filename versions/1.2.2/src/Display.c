/* Realmz 1.2.2 -- Display.c */

/***************************** Display ****************************/
void Display(void)
{
	short t, charge;
	short start, stop;

#ifdef REALMZ_UNIFIED_BUILD
	showgold();
#else
	compactheap();
#endif
	if (gCurCtrl != charitemsvert) gCurCtrl = shopitemsvert;
	curControlValue = GetCtlValue(gCurCtrl);

	icon.left = 390;
	start = 0;
	stop = 9;

	if (displaytag)
	{
		start = gshopitem - 1;
		if (displaytag == 1) stop = gshopitem;
	}
	displaytag = 0;

	compactitems(cl);
	compactitems(cr);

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
					loaditem(tempid);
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
		ploticon(tempid);
		if (tempid) showcharge2(charge);
		shopequip = FALSE;
	}

	if ((skiptest) || (skip)) return;

	for (;;)
	{
		switch (shopflag)
		{
		case 1:
			ploticon3(130, buttonrect);
			break;
		case 4:
			itemRect.top = 0;
			itemRect.bottom = 387;
			itemRect.left = 263;
			itemRect.right = itemRect.left + 114;
			pict(170, itemRect);
			HideControl(charitemsvert);
			HideControl(shopitemsvert);
			ShowControl(charitemsvert);
			ShowControl(shopitemsvert);
			break;
		case 2:
			ploticon3(136, (*shopbtn1)->contrlRect);
			break;
		case 3:
			ploticon3(136, (*shopbtn2)->contrlRect);
			break;
		}
		shopflag = 0;

		WaitNextEvent(everyEvent, &gTheEvent, 0, NIL);
		switch (gTheEvent.what)
		{
		case osEvt:
			if ((gTheEvent.message >> 24) == 1)
			{
				if (suspended)
				{
					sound(20003);
					suspended = FALSE;
		#ifdef REALMZ_UNIFIED_BUILD
			updatemain(TRUE, 0);
#else
			updatemain(TRUE);
#endif
					FlushEvents(everyEvent, 0);
				}
				else suspended = TRUE;
			}
			break;
		case mouseDown:
			handleshopevent(0);
			break;
		case keyDown:
			t = gTheEvent.message;
			gCurCtrl = NIL;
			handleshopevent(t);
			break;
		}
	}
}
