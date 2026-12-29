/* Realmz 1.2.2 -- showspellinfo_seg10.c */

/****************************** spellinfoupdate (CODE 10 + 0x1128, 716B) ****************************/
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
	TextFont(0);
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
}
