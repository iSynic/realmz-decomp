/* Realmz 5.1.5 -- ploticon.c */

/****************************** ploticon (CODE 8 + 0x315E, 86B) ******************************/
/* Draw 32x32 cicn `id` at global `icon` rect (top, left). */
void ploticon(short id)
{
	icon.right = icon.left + 32;
	icon.bottom = icon.top + 32;
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand) {
		PlotCIcon(&icon, iconhand);
		DisposCIcon(iconhand);
	}
}

void ploticon2(short id)
{
	ploticon(id);
}

/****************************** ploticon3 (CODE 8 + 0x31B4, 56B) *****************************/
/* Draw cicn `id` scaled to `r` and immediately dispose the handle. */
void ploticon3(short id, Rect r)
{
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand) {
		PlotCIcon(&r, iconhand);
		DisposCIcon(iconhand);
	}
}

/****************************** plotitem (CODE 8 + 0x3212, 480B) *****************************/
/* Draw item icon and name in the shop/swap list (unidentified items use outline TextFace). */
void plotitem(short id, short showcurse)
{
	short curse_base;

	loaditemnotype(id);
	if (gCurCtrl == gRightCtrl) {
		icon.left = 390 + gHOffset / 2;
		if (!id && cr != -1) item.icon = 0;
	} else {
		icon.left = 10;
		if (!id) item.icon = 0;
	}
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 250;
	MoveTo(icon.left + 34, icon.bottom - 15);
	/* Added in 3.3: restore patterned background before erasing */
	BackPixPat(whitepat);
	EraseRect(&icon);
	icon.right = icon.left + 32;
	if (item.icon) {
		/* Equipped item backdrop: cicn 131 for quest/special/cursed, cicn 176 for normal equipped */
		if (shopequip) {
			if (item.type == 25 || item.type == 23 || item.type < 0) ploticon3(131, icon);
			else ploticon3(176, icon);
		}
		iconhand = 0L;
		/* Changed in 3.3: resolve icon via getitemicon(item.icon, identified) */
		iconhand = GetCIcon(getitemicon(item.icon, identified));
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
		ForeColor(blackColor);
		/* Changed in 3.3: resolve itemstr_offset before GetIndString (avoid C arg eval-order UB) */
		getitemstr(item.itemid);
		GetIndString(tempstr, itemstr_offset + identified, item.itemid - itemstr_offset + 1);
		if (identified && tempstr[0] == 0) {
			GetIndString(tempstr, itemstr_offset, item.itemid - itemstr_offset + 1);
		}
		/* Changed in 7.1/8.0.7: cursed/hidden disguise item ID is resolved via getselection() */
		if (item.pad1a[3] && !shopequip && !showcurse) {
			curse_base = getselection(item.pad1a[3]);
			GetIndString(tempstr, curse_base + identified, item.pad1a[3] - curse_base + 1);
		}
		if (initems) SetPort(itemswindow);
		TextSize(16);
		/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
		 * Realmz Castle PR #314: Keep outline TextFace active while drawing
		 * unidentified item names, then reset afterward.
		 */
		TextFace(identified ? 0 : outline);
		/* *** END CHANGES *** */
		DrawString(tempstr);
	}
	TextFace(0);
}

/* Note: 5.1.5 4-arg plotportrait (plotportrait) is now defined in race.c. */

/****************************** updateport (CODE 8 + 0x350E, 296B) ***************************/
/* Redraw left/right party portrait thumbnails in the shop/swap window. */
void updateport(void)
{
	short t;
	CIconHandle portrait;
	Rect checkrect;

	SetPort(gshop);
	/* Added in 3.3: set patterned background */
	BackPixPat(gBackPat);
	checkrect.top = 388;
	checkrect.left = 262 + gHOffset / 2;
	checkrect.right = checkrect.left + 22;
	checkrect.bottom = checkrect.top + 22;
	RGBBackColor(&greycolor);
	for (t = 0; t <= charnum; t++) {
		if (t == 3) OffsetRect(&checkrect, 24, -71);
		portrait = 0L;
		portrait = GetCIcon(c[t].portrait);
		if (portrait) {
			EraseRect(&checkrect);
			if (t != cr) PlotCIcon(&checkrect, portrait);
		}
		if (t == cl) ploticon3(145, checkrect);
		OffsetRect(&checkrect, 52, 0);
		if (portrait) {
			EraseRect(&checkrect);
			if (t != cl) PlotCIcon(&checkrect, portrait);
		}
		if (t == cr) ploticon3(145, checkrect);
		if (portrait) DisposCIcon(portrait);
		OffsetRect(&checkrect, -52, 24);
	}
	/* Added in 3.3: restore patterned background */
	BackPixPat(whitepat);
}
