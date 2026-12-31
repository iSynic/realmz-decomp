/* Realmz 3.3 -- showspellinfo.c */

/****************************** showspellinfo (CODE 10 + 0x09F8, 520B) ****************************/
void showspellinfo(void)
{
	short tempint;

	spellrect2 = spellrect;
	tempint = 10000;
	switch (spellinfo[23]) {
	case 5:
		if (spellinfo[24])
			tempint = 9999 + spellinfo[24];
		else
			tempint = 10215;
		break;
	case 9:
		tempint = 10211;
		break;
	case 10:
		tempint = 10210;
		break;
	case 11:
		tempint = 10212;
		break;
	case 6:
		tempint = 10213;
		break;
	case 4:
		tempint = 9999 + powerlevel;
		break;
	case 3:
		tempint = 9999 + spellinfo[24];
		break;
	case 7:
		tempint = 10214;
		break;
	}
	if (spellinfo[25] == 58)
		tempint = 10013 + spellinfo[24];

	SetPort(mainwin);
	BackColor(whiteColor);
	iconhand = 0L;
	iconhand = GetCIcon(tempint);
	if (iconhand) {
		PlotCIcon(&spellrect, iconhand);
		CopyBits(&(**iconhand).iconBMap, &gmaps,
			&(**iconhand).iconPMap.bounds, &bigspellrect, 0, 0L);
		DisposeCIcon(iconhand);
	}
	if (spellinfo[0] + spellinfo[1] > 0) {
		itemRect = spellrect;
		itemRect.bottom -= 32;
		itemRect.right -= 32;
		OffsetRect(&itemRect, 0, -5);
		iconhand = GetCIcon(14022);
		PlotCIcon(&itemRect, iconhand);
		DisposeCIcon(iconhand);
	}
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	TextSize(14);
	MoveTo(369 + gHOffset, 402 + gVOffset);

	itemused = 0;
	GetIndString(tempstr, 1000 * (castcaste + 1) + castlevel, castnum + 1);
	DrawString(tempstr);
	TextMode(1);
	TextSize(16);
	ForeColor(redColor);
	MoveTo(548 + gHOffset, 385 + gVOffset);
	string(powerlevel);
}

/****************************** spellinfoupdate (CODE 10 + 0x0C00, 834B) **************************/
void spellinfoupdate(void)
{
	short tempint;

	ForeColor(yellowColor);
	DialogNum(13, spellinfo[13] * powerlevel + spellinfo[11]);
	DialogNum(50, spellinfo[14] * powerlevel + spellinfo[12]);

	DialogNum(14, abs(spellinfo[18] * powerlevel + spellinfo[16]));
	DialogNum(15, abs(spellinfo[19] * powerlevel + spellinfo[17]));

	DialogNum(18, abs(spellinfo[15] + spellinfo[22] * powerlevel));

	tempint = 1;
	if (spellinfo[23] < 1)
		tempint = powerlevel;
	DialogNum(19, tempint);

	if (spellinfo[26] < 1) {
		DialogStr(52, "\pVs");
		DialogStr(53, "\p");
	} else {
		if ((spellinfo[8] == 1) || (spellinfo[8] > 2))
			DialogStr(52, "\pNo");
		else if (!spellinfo[9])
			DialogStr(52, "\pYes");
		else
			DialogNum(52, powerlevel * spellinfo[9]);
	}

	if (spellinfo[8] > 1)
		DialogStr(53, "\pNo");
	else if ((!spellinfo[7]) && (!spellinfo[4]))
		DialogStr(53, "\pYes");
	else
		DialogNum(53, spellinfo[4] + powerlevel * spellinfo[7]);

	RGBForeColor(&cyancolor);
	TextSize(26);
	TextFont(font);
	DialogNum(54, powerlevel);
	TextFont(defaultfont);
	TextSize(12);
	ForeColor(yellowColor);

	tempint = 10000;
	switch (spellinfo[23]) {
	case 5:
		if (spellinfo[24])
			tempint = 9999 + spellinfo[24];
		else
			tempint = 10215;
		break;
	case 9:
		tempint = 10211;
		break;
	case 10:
		tempint = 10210;
		break;
	case 11:
		tempint = 10212;
		break;
	case 6:
		tempint = 10213;
		break;
	case 4:
		tempint = 9999 + powerlevel;
		break;
	case 3:
		tempint = 9999 + spellinfo[24];
		break;
	case 7:
		tempint = 10214;
		break;
	}
	GetDItem(gCurrent, 16, &itemType, &itemHandle, &itemRect);
	ploticon3(tempint, itemRect);
	if ((incombat) && (spellinfo[0] + spellinfo[1] > 0)) {
		itemRect.bottom -= 32;
		itemRect.right -= 32;
		OffsetRect(&itemRect, 0, -5);
		iconhand = GetCIcon(14022);
		PlotCIcon(&itemRect, iconhand);
		DisposeCIcon(iconhand);
	}
}

#ifdef REALMZ_UNIFIED_BUILD
void drawspell(void)
{
	if (spellinfo[23] == 5 || !incombat) return;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(oldspellx * 32 + 16, oldspelly * 32 + 16);
	if (gmaps.baseAddr) {
		CopyBits(&gmaps, &look->portBits, &bigspellrect, &showspell, srcXor, 0L);
	}
}
#endif
