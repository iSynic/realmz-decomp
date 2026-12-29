/* Realmz 1.2.2 -- makepath.c */

/****************************** makepath (CODE 15 + 0x1F02, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
#ifdef REALMZ_UNIFIED_BUILD
void makepath(sub)
char *sub;
#else
void makepath(char *sub)
#endif
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}

/****************************** openscenario (CODE 15 + 0x3616, 384B) ************************/
/* Checks demo/registration lock, sets scenarioname path, and opens :Scenarios:<name>:Scenario */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp;
	char path[80];
	char respath[80];

	if (!checkdemo() && !flag_e700) {
		if (FrontWindow() == background) {
			gCurrent = background;
			SetPort(background);
			BackColor(blackColor);
			DialogStr(2, "");
			DialogStr(3, "");
		}
		shareware();
		flag_e700 = 1;
	}
	fp = fopen(":Data Files:Data D", "rb");
	fread(&templong, 4, 1, fp);
	fclose(fp);
	if (mode && BitTst(&templong, 8)) {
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
	if ((fp = fopen(path, "rb")) != NULL) {
		CloseResFile(gScenRes);
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);
		return 1;
	} else {
		if (mode) warn(61);
		return 0;
	}
	return 1;
}
