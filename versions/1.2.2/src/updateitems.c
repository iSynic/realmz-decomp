/* Realmz 1.2.2 -- updateitems.c */

/****************************** updateitems (CODE 11 + 0x1BE6, 380B) *************************/
/* Redraws visible inventory rows [top..bottom] and selection marker in itemswindow */
void updateitems(top, bottom)
char top, bottom;
{
	short t;

	SetPort(itemswindow);
	TextSize(15);
	ForeColor(blackColor);
	characterl = c[charselectnew];
	for (t = top; t < bottom + 1; t++) {
		icon.top = 15 + 40 * t;
		icon.bottom = icon.top + 32;
		if (characterl.items[t + incr].id) {
			shopequip = characterl.items[t + incr].equip;
			lg = characterl.items[t + incr].ident;
			ploticon(characterl.items[t + incr].id);
			showcharge2(characterl.items[t + incr].charge);
		} else {
			icon.left = 10;
			icon.right = 283;
			EraseRect(&icon);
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
