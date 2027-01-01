/* Realmz 5.1.5 -- openscenario.c */

/****************************** openscenario (CODE 2 + 0x4ABA, 608B) ************************/
/* Updated in 5.1.5: uses checkreg_515(), loads Data Solids (1024B) and Data Spell (3150B). */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp = 0L;
	char path[512];
	char respath[256];
	short t;

	if (!checkreg_515() && !flag_e700)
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
	if (!checkreg_515() && currentscenario > 10)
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
			/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
			 * Evict cached cicn handles before closing scenario resource fork.
			 */
			FlushCicnCache();
			/* *** END CHANGES *** */
			CloseResFile(gScenRes);
			gScenRes = -1;
		}
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);
		CountResources('RLMZ');

		/* Added in 5.1.5: load or initialize Data Solids (1024 B) */
		strcpy(path, scenarioname);
		strcat(path, "Data Solids");
		if ((fp = fopen(path, "rb")) == 0L)
		{
			fp = fopen(path, "w+b");
			for (t = 0; t < 1024; t++) scen_global_515[t] = 0;
			if (fp) fwrite(scen_global_515, 1024L, 1, fp);
		}
		else
		{
			fread(scen_global_515, 1024L, 1, fp);
		}
		if (fp) fclose(fp);

		/* Added in 5.1.5: load Data Spell (3150 B) into caste 5 if present */
		if (customspellresnum > 0)
		{
			CloseResFile(customspellresnum);
			customspellresnum = -1;
		}
		strcpy(path, scenarioname);
		strcat(path, "Data Spell");
		if ((fp = fopen(path, "rb")) != 0L)
		{
			fread(allspells[4], 3150L, 1, fp);
			fclose(fp);
			BlockMove(allspells[4], scen_extra_515, 3150L);
			CtoPstr(path);
			customspellresnum = OpenResFile((StringPtr)path);
		}

		/* Keep scenario globalmacro[30] synced for shop/temple/etc. macros */
		for (t = 0; t < 30; t++) globalmacro[t] = 0;
		strcpy(path, scenarioname);
		strcat(path, "Global");
		if ((fp = fopen(path, "rb")) != 0L)
		{
			fread(globalmacro, sizeof(globalmacro), 1, fp);
			fclose(fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapShorts(globalmacro, 30);
#endif
		}
		return 1;
	}
	else
	{
		if (mode) warn(61);
		return 0;
	}
}
