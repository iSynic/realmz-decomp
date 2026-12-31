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

/****************************** DoFreeBeforeQuit (8r1: 0xA0038AF6, 456B) ********************/
void DoFreeBeforeQuit(void)
{
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Release cached cicn handles (centerpict.c) and tear down PlayerPRO 5 cleanly.
	 */
	FlushCicnCache();
	if (!nodispose && MADDriver != 0L) {
		if (musicplaying) {
			MADStopMusic(MADDriver);
			MADStopDriver(MADDriver);
			musicplaying = FALSE;
		}
		if (musicloaded && musicfile != 0L) {
			MADDisposeMusic(&musicfile);
			musicfile = 0L;
			musicloaded = FALSE;
		}
		MADDisposeDriver(MADDriver);
		MADDriver = 0L;
		MADDisposeLibrary();
		nodispose = TRUE;
	}
	remove(":Data Files:Data I1");
	remove(":Data Files:Data I2");
	remove(":Data Files:CTD3");
	remove(":Data Files:CE");
	remove(":Data Files:CLD");
	remove(":Data Files:CE2");
	remove(":Data Files:CL");
	remove(":Data Files:DN");
	remove(":Data Files:WN");
	remove(":Data Files:CD");
	remove(":Data Files:CT");
	remove(":Data Files:CS");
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
