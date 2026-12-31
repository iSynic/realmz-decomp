/* Realmz 7.0.9 (Divine Right 7.0.9) -- quitgame.c */

/****************************** RedrawAllRealmz (0xA004A602, 68B) **************************/
void RedrawAllRealmz(void)
{
	if (FrontWindow() == mainwin) {
		updatemain(FALSE, 0);
	}
	if (indung && viewtype == 1) {
		updatemain(FALSE, 0);
		UpdateWindow(FALSE);
	}
}

/****************************** DoFreeBeforeQuit (0xA004A658, 522B) ************************/
/* Updated in 7.0.9: extracted from quitgame(); stops PlayerPRO, removes 12 temp Data Files,
 * saves party, restores depth/vol, fades gamma, flushes events. */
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
		fade_gamma(1, 25);
	}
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

/****************************** DoQuitRealmz (0xA004A876, 94B) *****************************/
short DoQuitRealmz(void)
{
	if (background == 0L)
	{
		if (!incombat)
		{
			if (question(2)) savegame(0);
		}
		else
		{
			if (!question(3)) return 0;
		}
	}
	setfiletype(":Character Files:Data CD", "CDat");
	DoFreeBeforeQuit();
	return 1;
}

/****************************** quitgame (0xA005C060, 16B) *********************************/
void quitgame(void)
{
	DoFreeBeforeQuit();
	ExitToShell();
}
