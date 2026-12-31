/* Realmz 3.3 -- updateitems.c */

/****************************** updateitems (CODE 11 + 0x4294, 428B) *************************/
/* Redraws visible inventory rows [top..bottom] and selection marker in itemswindow */
void updateitems(top, bottom)
char top, bottom;
{
	short t;

	SetPort(itemswindow);
	box3.left = 10;
	box3.right = 284 + gHOffset;
	TextSize(15);
	TextFont(font);
	ForeColor(blackColor);
	characterl = c[charselectnew];
	if (!curitemswindow) curitemswindow = gitems;
	for (t = top; t < bottom + 1; t++) {
		icon.top = 15 + 40 * t;
		icon.bottom = icon.top + 32;
		icon.left = 10;
		icon.right = 42;
		if (characterl.items[t + incr].id) {
			shopequip = characterl.items[t + incr].equip;
			lg = characterl.items[t + incr].ident;
#ifdef REALMZ_UNIFIED_BUILD
			plotitem(characterl.items[t + incr].id, 0);
#else
			ploticon(characterl.items[t + incr].id, 0);
#endif
			if (characterl.items[t + incr].equip) lg = 1;
			/* Changed in 3.3: showcharge2 takes ident flag as 2nd param */
			showcharge2(characterl.items[t + incr].charge, lg);
		} else {
			icon.left = 10;
			icon.right = 284 + gHOffset;
			EraseRect(&icon);
			icon.right = 42;
		}
	}
	if (characterl.numitems <= itemselectnew) {
		itemselectnew = characterl.numitems - 1;
		if (itemselectnew == -1) itemselectnew++;
		EraseRect(&box3);
		box3.top = 11 + itemselectnew * 40;
		box3.bottom = box3.top + 40;
		DrawPicture(marker, &box3);
	}
	c[charselectnew] = characterl;
}
