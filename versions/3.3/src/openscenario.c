/* Realmz 3.3 -- openscenario.c */

/****************************** openscenario (CODE 11 + 0x2E30, 362B) ************************/
/* Changed in 3.3: checks currentscenario > 5 in demo mode instead of Data D bit 8 */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp = 0L;
	char path[80];
	char respath[80];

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
		stub_118_seg09();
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
		return 1;
	}
	else
	{
		if (mode) warn(61);
		return 0;
	}
}
