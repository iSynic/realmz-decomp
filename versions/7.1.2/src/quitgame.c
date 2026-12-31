/* Realmz 7.1.2 -- quitgame.c
 * Split in 7.1.2 into RedrawAllRealmz, DoFreeBeforeQuit, DoQuitRealmz, and quitgame().
 * Reconstructed to 100% binary parity from Realmz 7.1.2 CODE 1.
 */

/****************************** RedrawAllRealmz (0xA004B378, 68B) **************************/
void RedrawAllRealmz(void)
{
	if (FrontWindow() == mainwin)
	{
		updatemain(FALSE, 0);
	}
	if ((indung) && (viewtype == 1))
	{
		updatemain(FALSE, 0);
		UpdateWindow(FALSE);
	}
}

/****************************** DoFreeBeforeQuit (0xA004B3CE, 522B) ************************/
void DoFreeBeforeQuit(void)
{
	if (music_active == 1 && !music_disabled)
	{
		MADStopDriver();
		CleanDriver();
		MADDisposeMusic();
		MADDisposeDriver();
	}
	MyrRemove(":Data Files:Data I1");
	MyrRemove(":Data Files:Data I2");
	MyrRemove(":Data Files:CTD3");
	MyrRemove(":Data Files:CE");
	MyrRemove(":Data Files:CLD");
	MyrRemove(":Data Files:CE2");
	MyrRemove(":Data Files:CL");
	MyrRemove(":Data Files:DN");
	MyrRemove(":Data Files:WN");
	MyrRemove(":Data Files:CD");
	MyrRemove(":Data Files:CT");
	MyrRemove(":Data Files:CS");
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t);
	}
	if (!no_gamma)
	{
		sound(26260);
		show_splash(90);
	}
	if (!no_gamma) fade_gamma(1, 25);
	for (t = 0; t < 60; t++)
	{
		if (FrontWindow()) DisposeWindow(FrontWindow());
	}
	gMainDevice = GetMainDevice();
	if (currentDepth != (**(**gMainDevice).gdPMap).pixelSize)
	{
		SetDepth(gMainDevice, currentDepth, 4, 8);
	}
	temp = origvol;
	SetSoundVol(temp);
	if (!no_gamma) fade_gamma(0, 25);
	FlushEvents(everyEvent, 0);
}

/****************************** DoQuitRealmz (0xA004B5EC, 94B) *****************************/
short DoQuitRealmz(void)
{
	if (!background)
	{
		if (incombat204 == 0)
		{
			if (question(1)) savegame(0);
		}
		else
		{
			if (question(10)) return 0;
		}
	}
	setfiletype(":Character Files:Data CD", "CDat");
	DoFreeBeforeQuit();
	return 1;
}

/****************************** quitgame (0xA005A128, 16B) *********************************/
void quitgame(void)
{
	DoFreeBeforeQuit();
	ExitToShell();
}
