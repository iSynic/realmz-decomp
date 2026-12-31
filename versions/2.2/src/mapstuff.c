/* Realmz 2.0.4 -- mapstuff.c */

/****************************** fastplotmap (CODE 06 + 0x55F0, 278B) *************************/
/* Blit 32x32 terrain tile `id` from gthePixels into `destrect` (negative id = overlay cicn). */
void fastplotmap(short id, Rect destrect)
{
	FILE *fp = NULL;
	short unused;

	if (id < 0) {
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		fastplot(155, destrect, 0, 0);
		ploticon3(id, destrect);
		return;
	}
	if (id > 999) {
		BitClr(&id, 1);
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
	}
	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;
	CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, 0, 0L);
}

/****************************** setspellsmenu (CODE 06 + 0x5706, 268B) ***********************/
/* Update Spell menu items from haveitem[] and preload scenario Data A item tables into RAM. */
void setspellsmenu(void)
{
	FILE *fp = NULL;
	short t;

	for (t = 1; t < 20; t++) {
		if (haveitem[t]) GetIndString(tempstr, -102, t);
		else GetIndString(tempstr, -101, t);
		SetItem(gSpellMenu, t + 3, tempstr);
		DisableItem(gSpellMenu, t + 3);
		if (haveitem[t]) EnableItem(gSpellMenu, t + 3);
	}
	getfilename("Data A");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(104);
	fread(allweapons, 20000L, 1, fp);
	fread(allarmor, 20000L, 1, fp);
	fread(allhelms, 20000L, 1, fp);
	fread(allmagic, 20000L, 1, fp);
	fread(allsupply, 20000L, 1, fp);
	fclose(fp);
}

/****************************** showmap (CODE 06 + 0x5812, 1296B) ****************************/
/* Render overview map dialog for `mapnumber` using Data MD2 metadata. */
void showmap(short mapnumber)
{
	FILE *fp = NULL;
	PicHandle picture;
	DialogPtr show;
	Boolean tag = 0;
	Rect temprect;
	short t, tt, mtemp, unused;
	char tempisdung, oldview;

	tempisdung = indung;
	oldview = viewtype;

	in_func();
	getfilename("Data MD2");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(115);
	fseek(fp, mapnumber * (long)sizeof(themap), SEEK_SET);
	fread(&themap, sizeof(themap), 1, fp);
	fclose(fp);

	SelectWindow(look);
	viewtype = -1;

	if (themap.pictid) {
		picture = GetPicture(themap.pictid);
		itemRect = (**picture).picFrame;
		SetPort(look);
		itemRect.left = (320 - itemRect.right) / 2;
		itemRect.right += itemRect.left;
		itemRect.top = (320 - itemRect.bottom) / 2;
		itemRect.bottom += itemRect.top;
		DrawPicture(picture, &itemRect);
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

		if (!indung) {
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
			tag = 1;
		}

		for (t = 0; t < 10; t++) {
			if (themap.icon[t][0]) {
				mtemp = themap.icon[t][2];
				temprect.top = mtemp * themap.iconsize;
				temprect.bottom = temprect.top + themap.iconsize;
				mtemp = themap.icon[t][1];
				temprect.left = mtemp * themap.iconsize;
				temprect.right = temprect.left + themap.iconsize;
				iconhand = 0L;
				iconhand = GetCIcon(themap.icon[t][0]);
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
			if (PtInRect(point, &itemRect) && themap.show) {
				icon.left = (point.h - themap.startx) * themap.iconsize - 20;
				icon.top = (point.v - themap.starty) * themap.iconsize - 24;
				icon.right = icon.left + 64;
				icon.bottom = icon.top + 64;
				ploticon3(138, icon);
			}
		}
	}

	show = GetNewDialog(169, 0L, (WindowPtr)-1L);
	SetPort(show);
	TextFont(defaultfont);
	MoveWindow(show, GlobalLeft - 1, GlobalTop + 321, 0);
	ForeColor(yellowColor);
	ShowWindow(show);
	DrawDialog(show);
	gCurrent = show;
	DialogStr(2, themap.note);

	indung = tempisdung;
	if (!indung) loadland(landlevel, 1);
	else loadland(dunglevel, 1);

#ifdef REALMZ_UNIFIED_BUILD
	flashmessage("\pClick Mouse", 350, 100, 0, 30005);
#else
	flashmessage("Click Mouse", 350, 100, 0, 30005);
#endif
	xy(0);
	DisposeDialog(show);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	viewtype = oldview;
	if (indung && viewtype == 1) UpdateWindow(0);
	updatemain(0, -1);
}
