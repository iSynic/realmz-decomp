/* Realmz 2.0.4 -- openscenario.c */

/****************************** openscenario (CODE 12 + 0x2486, 496B) ************************/
/* Checks demo/registration lock, sets scenarioname path, and opens :Scenarios:<name>:Scenario */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp = 0L;
	char path[80];
	char respath[80];

#ifdef REALMZ_UNIFIED_BUILD
	if (mode && !checkdemo())
#else
	if (!checkdemo() && !flag_e700)
#endif
	{
		if (FrontWindow() == background)
		{
			gCurrent = background;
			SetPort(background);
			BackColor(blackColor);
			DialogStr(2, "");
			DialogStr(3, "");
		}
		shareware();
		return 0;
	}
	if ((fp = fopen(":Data Files:Data D", "rb")) == 0L)
		scratch(1);
	fread(&templong, 4, 1, fp);
	fclose(fp);
	if (mode && BitTst(&templong, 8))
	{
		warn(65);
		return 0;
	}
	strcpy(path, ":Scenarios:");
	strcat(path, name);
	strcpy(scenarioname, path);
	strcpy(respath, path);
	strcat(scenarioname, ":");
	strcat(path, ":");
	strcat(respath, ":Scenario");
	strcat(path, name);
	if ((fp = fopen(path, "rb")) != 0L)
	{
		fclose(fp);
		CloseResFile(gScenRes);
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);
		strcpy(path, scenarioname);
		strcat(path, "Data D");
		if ((fp = fopen(path, "rb")) != 0L)
		{
			fclose(fp);
			if (currentscenario == 5)
				scratch(1);
		}
		return 1;
	}
	else
	{
		if (mode) warn(61);
		return 0;
	}
}
