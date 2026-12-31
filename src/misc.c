/* Realmz 6.1.2 -- misc.c */

/****************************** usercheck2 (0xA005A164, 10B) *******************************/
/* Added in 6.1.2: development menu access stub (always returns 1). */
short usercheck2(void)
{
	return 1;
}

/****************************** updatescenarioavail (0xA005A17C, 332B) *********************/
/* Added in 6.1.2: probe scenarios 7..19, enable installed ones, append version to prefer menu. */
void updatescenarioavail(void)
{
	short i;

	for (i = 7; i < 20; i++) {
		GetIndString(tempstr, 3, 1);
		GetItem(gGame, i, tempstr);
		if (StringWidth(tempstr)) {
			PtoCstr(tempstr);
			if (selectscenario((char *)tempstr, FALSE)) {
				EnableItem(gGame, i);
				GetItem(gGame, i, tempstr);
				getversion(2, 0);
				PtoCstr(tempstr);
				PtoCstr(versionstr);
				strcat((char *)tempstr, " - ");
				if (temp == -1) strcat((char *)tempstr, "Unknown");
				else strcat((char *)tempstr, (char *)versionstr);
				CtoPstr((char *)tempstr);
				AppendMenu(prefer, tempstr);
			}
		}
	}
	GetItem(gGame, 10, tempstr);
	PtoCstr(tempstr);
	selectscenario((char *)tempstr, FALSE);
}
