/* Realmz 1.2.2 -- showspellinfo.c */
/****************************** showspellinfo (CODE 10 + 0x0004, 396B) ****************************/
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
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	TextSize(14);
	MoveTo(369, 402);

	itemused = 0;
	GetIndString(tempstr, 1000 * (castcaste + 1) + castlevel, castnum + 1);
	DrawString(tempstr);
	TextMode(1);
	TextSize(16);
	ForeColor(redColor);
	MoveTo(548, 385);
	string(powerlevel);
}
