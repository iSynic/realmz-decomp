/* Realmz 2.0.4 -- ploticon.c */

/****************************** ploticon (CODE 8 + 0x1814, 86B) ******************************/
/* Draw 32x32 cicn `id` at global `icon` rect (top, left). */
#ifdef REALMZ_UNIFIED_BUILD
void ploticon(id)
short id;
#else
void ploticon(short id)
#endif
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

/****************************** ploticon3 (CODE 8 + 0x186A, 56B) *****************************/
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

/****************************** plotitem (CODE 8 + 0x18A2, 396B) *****************************/
/* Draw item icon and name in the shop/swap list (unidentified items use outline TextFace). */
void plotitem(short id, short showcurse)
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
		GetIndString(tempstr, getitemstr(item.itemid) + identified, item.pad08);
		if (item.pad1a[3] && !inshop && !showcurse) {
			GetIndString(tempstr, getitemstr(item.itemid) + identified, item.pad1a[3]);
		}
		if (!identified) TextFace(outline);
		if (initems) SetPort(itemswindow);
		DrawString(tempstr);
	}
	TextFace(0);
	identified = 0;
}

/****************************** plotportrait (CODE 8 + 0x1A2E, 326B) *************************/
/* Draw character portrait cicn (insetting 44px portraits) and optional caste label overlay. */
void plotportrait(id, where, caste)
short id;
Rect where;
char caste;
{
	short oldfont;
	Style oldstyle;
	short oldmode, oldsize;

	where.right = where.left + 32;
	where.bottom = where.top + 32;
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if ((**iconhand).iconBMap.bounds.bottom == 44) InsetRect(&where, -6, -6);
	if (iconhand) {
		PlotCIcon(&where, iconhand);
		DisposCIcon(iconhand);
	}
	if (showcaste) {
		oldfont = thePort->txFont;
		oldstyle = thePort->txFace;
		oldsize = thePort->txSize;
		oldmode = thePort->txMode;
		MoveTo(where.left, where.bottom - 3);
		TextFont(1);
		TextMode(1);
		TextFace(bold);
		TextSize(10);
		ForeColor(whiteColor);
		switch (caste) {
			case 1: DrawString("\pFighter"); break;
			case 2: DrawString("\pMonk"); break;
			case 3: DrawString("\pPaladin"); break;
			case 4: DrawString("\pRanger"); break;
			case 5: DrawString("\pThief"); break;
			case 6: DrawString("\pMagic User"); break;
			case 7: DrawString("\pCleric"); break;
			case 8: DrawString("\pEnchanter"); break;
		}
		TextFont(oldfont);
		TextFace(oldstyle);
		TextSize(oldsize);
		TextMode(oldmode);
	}
}

/****************************** updateport (CODE 8 + 0x1B74, 280B) ***************************/
/* Redraw left/right party portrait thumbnails in the shop/swap window. */
void updateport(void)
{
	short t;
	CIconHandle portrait;
	Rect checkrect;

	SetPort(gshop);
	checkrect.top = 388;
	checkrect.left = 262;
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
}
