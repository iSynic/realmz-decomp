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
	short nitems;
	char scenpath[512];
	FILE *fp;

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Probe all Adventure menu scenario entries through CountMItems(gGame)
	 * (not just 7..19) so War in the Sword Lands, Wrath of the Mind Lords,
	 * Half Truth, and all STR# -6003 community scenarios are enabled if
	 * present. Keep Preferences version rows to items < 20 so MENU 137
	 * easter-egg indices and 800x600/44kHz toggles stay within items 1..31.
	 */
	nitems = CountMItems(gGame);
	for (i = 7; i <= nitems; i++) {
		GetIndString(tempstr, 3, 1);
		GetItem(gGame, i, tempstr);
		if (tempstr[0] > 0 && tempstr[1] != 0 && tempstr[1] != '-' && StringWidth(tempstr)) {
			PtoCstr(tempstr);
			if (i < 20) {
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
			} else {
				strcpy(scenpath, ":Scenarios:");
				strcat(scenpath, (char *)tempstr);
				strcat(scenpath, ":");
				strcat(scenpath, (char *)tempstr);
				if ((fp = fopen(scenpath, "rb")) != 0L) {
					fclose(fp);
					EnableItem(gGame, i);
				}
			}
		}
	}
	/* *** END CHANGES *** */
	GetItem(gGame, 10, tempstr);
	PtoCstr(tempstr);
	selectscenario((char *)tempstr, FALSE);
}
