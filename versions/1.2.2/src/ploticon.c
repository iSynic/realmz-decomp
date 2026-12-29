/* Realmz 1.2.2 -- ploticon.c */

/****************************** ploticon (CODE 8 + 0x3758, 86B) ******************************/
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

/****************************** ploticon3 (CODE 8 + 0x37AE, 56B) *****************************/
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

/****************************** plotitem (CODE 8 + 0x37E6, 328B) *****************************/
/* Draw item icon and name in the shop/swap list (unidentified items use outline TextFace). */
void plotitem(short id)
{
	loaditem(id);
	if (gCurCtrl == gRightCtrl) {
		icon.left = 390;
		if (!id && cr != -1) item.icon = 0;
	} else {
		icon.left = 10;
		if (!id) item.icon = 0;
	}
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 250;
	MoveTo(icon.left + 34, icon.bottom - 15);
	EraseRect(&icon);
	icon.right = icon.left + 32;
	if (item.icon) {
		if (inshop) ploticon3(176, icon);
		iconhand = 0L;
		iconhand = GetCIcon(item.icon);
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
		ForeColor(blackColor);
		GetIndString(tempstr, getitemstr(item.itemid) + identified, item.type);
		if (!identified) TextFace(outline);
		DrawString(tempstr);
	}
	TextFace(0);
	identified = 0;
}
