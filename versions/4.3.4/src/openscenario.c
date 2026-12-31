/* Realmz 4.3.4 -- openscenario.c */

/****************************** openscenario (CODE 02 + 0x74D2, 534B) ************************/
/* Updated in 4.3.4: loads or initializes Data Solids (1024 B) */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp = 0L;
	char path[80];
	char respath[80];
	short t;

	if (!checkdemo() && !flag_e700)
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
	if (!checkdemo() && currentscenario > 5)
	{
		if (mode) warn(65);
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
		if (gScenRes > 0)
		{
			CloseResFile(gScenRes);
			gScenRes = -1;
		}
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);

		/* Added in 4.3.4: load or initialize Data Solids (1024 B) */
		strcpy(path, scenarioname);
		strcat(path, "Data Solids");
		if ((fp = fopen(path, "rb")) == 0L)
		{
			fp = fopen(path, "w+b");
			for (t = 0; t < 1024; t++) scen_solids_434[t] = 0;
			if (fp) fwrite(scen_solids_434, 1024L, 1, fp);
		}
		else
		{
			fread(scen_solids_434, 1024L, 1, fp);
		}
		if (fp) fclose(fp);

		return 1;
	}
	else
	{
		if (mode) warn(61);
		return 0;
	}
}
