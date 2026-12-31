/* Realmz 5.1.5 -- mapstuff.c */

/****************************** fastplotmap (CODE 06 + 0x72FC, 344B) *************************/
/* Blit 32x32 terrain tile `id` from gthePixels into `destrect` (negative id = overlay cicn). */
/* Updated in 5.1.5: uses tile_base_515[lastpix] instead of hardcoded 111/155. */
short fastplotmap(short id, Rect destrect)
{
	FILE *fp = NULL;

	if (id < 0) {
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		fastplot(tile_base_515[lastpix], destrect, 0, 0);
		ploticon3(id, destrect);
		return 0;
	}
	if (id > 999) {
		BitClr(&id, 1);
		BitClr(&id, 2);
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
	}
	if (id > 200) {
		fastplot(tile_base_515[lastpix], destrect, 0, 0);
		return 0;
	}
	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;
	CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, 0, 0L);
}

/****************************** setspellsmenu (CODE 02 + 0x390E, 226B) ***********************/
/* Update Spell menu items from haveitem[] and preload scenario Data NI. */
void setspellsmenu(void)
{
	FILE *fp = NULL;
	short t;

	for (t = 1; t < 21; t++) {
		if (haveitem[t - 1]) GetIndString(tempstr, -102, t);
		else GetIndString(tempstr, -101, t);
		SetItem(gSpellMenu, t + 3, tempstr);
		if (haveitem[t - 1]) EnableItem(gSpellMenu, t + 3);
		else DisableItem(gSpellMenu, t + 3);
	}
	getfilename("Data NI");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(104);
	fread(allsupply, 20000L, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapItemTable(allsupply);
#endif
}

/****************************** showmap (CODE 06 + 0x59E6, 1370B) ****************************/
/* Render overview map dialog for `mapnumber` using Data MD2 metadata. */
/* Changed in 3.3: negative themap.show delegates to scrolltext; BackPixPat + EraseRect on DLOG 169. */
void showmap(short mapnumber)
{
	FILE *fp = NULL;
	PicHandle picture;
	DialogPtr show;
	Rect temprect, maprect, margin, dungeonSource;
	short t, tt, mtemp;
	char tempisdung, oldview;
	Boolean tag, centeredmapcontent;

	tag = 0;
	centeredmapcontent = FALSE;

	tempisdung = indung;
	oldview = viewtype;

	in_func();
	getfilename("Data MD2");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(115);
	fseek(fp, mapnumber * (long)sizeof(themap), SEEK_SET);
	fread(&themap, sizeof(themap), 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapMapRec(&themap);
#endif

	SelectWindow(look);
	viewtype = -1;

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Realmz Castle Tier 1: center Classic 320x320 overview map content inside
	 * enlarged 800x600 lookrect and crop margins cleanly.
	 */
	SetRect(&maprect, 0, 0, 320, 320);
	OffsetRect(&maprect,
		lookrect.left + ((lookrect.right - lookrect.left) - 320) / 2,
		lookrect.top + ((lookrect.bottom - lookrect.top) - 320) / 2);
	/* *** END CHANGES *** */

	if (themap.show < 0) {
		movie(themap.show, 129, 0);
	} else {
		if (themap.pictid) {
			SetPort(look);
			picture = GetPicture(themap.pictid);
			if (picture) {
				ForeColor(blackColor);
				PaintRect(&lookrect);
				SetRect(&itemRect, 0, 0, 320, 320);
				if (themap.pad[3] || themap.pad[4]) {
					itemRect.bottom = themap.pad[3];
					itemRect.right = themap.pad[4];
				}
				itemRect.left = (320 - itemRect.right) / 2;
				itemRect.right += itemRect.left;
				itemRect.top = (320 - itemRect.bottom) / 2;
				itemRect.bottom += itemRect.top;
				OffsetRect(&itemRect, maprect.left, maprect.top);
				centeredmapcontent = TRUE;
				DrawPicture(picture, &itemRect);
			}
		} else {
			mtemp = 320 / themap.iconsize;
			if (mtemp * themap.iconsize < 320) mtemp++;
			if (!indung) saveland(landlevel);
			else saveland(dunglevel);
			templong = themap.level;
			indung = themap.isdungeon;
			loadland(templong, 1);
			xy(1);
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			temprect.top = temprect.left = 0;
			temprect.right = temprect.bottom = themap.iconsize;
			centeredmapcontent = TRUE;

			if (!indung) {
				PaintRect(&lookrect);
				OffsetRect(&temprect, maprect.left, maprect.top);
				for (t = themap.starty; t < mtemp + themap.starty; t++) {
					for (tt = themap.startx; tt < themap.startx + mtemp; tt++) {
						fastplotmap(field[tt][t], temprect);
						OffsetRect(&temprect, themap.iconsize, 0);
					}
					OffsetRect(&temprect, -(themap.iconsize * mtemp), themap.iconsize);
				}
			} else {
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				editon = 1;
				centerpict();
				xy(1);
				editon = 0;
				SetPort(look);
				SetRect(&dungeonSource, 0, 0, 320, 320);
				ForeColor(blackColor);
				PaintRect(&lookrect);
				CopyBits(*gbuff2, &look->portBits, &dungeonSource, &maprect, 0, 0L);
				tag = 1;
			}

			for (t = 0; t < 10; t++) {
				if (themap.icon[t][0]) {
					if (!themap.iconsize) themap.iconsize = 32;
					mtemp = themap.icon[t][2];
					temprect.top = mtemp * themap.iconsize;
					temprect.bottom = temprect.top + themap.iconsize;
					mtemp = themap.icon[t][1];
					temprect.left = mtemp * themap.iconsize;
					temprect.right = temprect.left + themap.iconsize;
					iconhand = 0L;
					iconhand = GetCIcon(themap.icon[t][0]);
					if ((themap.icon[t][0] == 137) || (themap.icon[t][0] == 139)) {
						InsetRect(&temprect, -((32 - themap.iconsize) / 2), -((32 - themap.iconsize) / 2));
					}
					if (centeredmapcontent)
						OffsetRect(&temprect, maprect.left, maprect.top);
					if (iconhand) {
						PlotCIcon(&temprect, iconhand);
						DisposeCIcon(iconhand);
					}
				}
			}
		}

		point.h = partyx + lookx;
		point.v = partyy + looky;
		itemRect.left = themap.startx - 1;
		itemRect.top = themap.starty - 1;
		itemRect.right = itemRect.left + 320 / themap.iconsize + 1;
		itemRect.bottom = itemRect.top + 320 / themap.iconsize + 1;

		if (themap.isdungeon == tempisdung) {
			if (((themap.isdungeon) && (themap.level == dunglevel)) ||
			    ((!themap.isdungeon) && (themap.level == landlevel))) {
				if (PtInRect(point, &itemRect)) {
					icon.left = (point.h - themap.startx) * themap.iconsize - 20;
					icon.top = (point.v - themap.starty) * themap.iconsize - 24;
					icon.right = icon.left + 64;
					icon.bottom = icon.top + 64;
					if (centeredmapcontent)
						OffsetRect(&icon, maprect.left, maprect.top);
					ploticon3(138, icon);
				}
			}
		}

		/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
		 * Crop centered 320x320 map cleanly inside enlarged 800x600 lookrect.
		 */
		if (centeredmapcontent && screensize) {
			ForeColor(blackColor);
			margin = lookrect; margin.right = maprect.left; PaintRect(&margin);
			margin = lookrect; margin.left = maprect.right; PaintRect(&margin);
			margin = maprect; margin.top = lookrect.top; margin.bottom = maprect.top; PaintRect(&margin);
			margin = maprect; margin.top = maprect.bottom; margin.bottom = lookrect.bottom; PaintRect(&margin);
		}
		/* *** END CHANGES *** */

		show = GetNewDialog(screensize ? 1169 : 169, 0L, (WindowPtr)-1L);
		SetPort(show);
		BackPixPat(gBackPat);
		TextFont(defaultfont);
		MoveWindow(show, GlobalLeft - 1, GlobalTop + 321 + gVOffset, 0);
		ForeColor(yellowColor);
		gCurrent = show;
		ShowWindow(show);
		EraseRect(&thePort->portRect);
		TextMode(1);
		DrawDialog(show);
		DialogStr(2, themap.note);

		indung = tempisdung;
		if (!indung) loadland(landlevel, 1);
		else loadland(dunglevel, 1);

#ifdef REALMZ_UNIFIED_BUILD
		flashmessage("\pClick Mouse", 350 + gHOffset, 100, 0, 30005);
#else
		flashmessage("Click Mouse", 350 + gHOffset, 100, 0, 30005);
#endif
		xy(0);
		DisposeDialog(show);
	}
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	viewtype = oldview;
	if (indung && viewtype == 1) UpdateWindow(0);
	updatemain(0, -1);
}
