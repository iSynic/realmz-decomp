/* Realmz 6.1.2 -- misc.c */

/****************************** usercheck2 (0xA005D324, 238B) ******************************/
/* Updated in 7.0.9: verifies Divine Right scenario author / user registration. */
short usercheck2(void)
{
	FILE *fp;
	char scen_user[256];

	getdivineuser();
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	fp = MyrFopen(filename, "rb");
	if (fp == NULL) {
		strcpy(scen_user, "");
	} else {
		fseek(fp, 0x3CL, SEEK_SET);
		fread(scen_user, 256, 1, fp);
		fclose(fp);
	}
	PtoCstr((StringPtr)scen_user);
	if (strlen(scen_user) == 0) return 1;
	if (strcmp((char *)regname, scen_user) == 0) return 1;
	return 0;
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
