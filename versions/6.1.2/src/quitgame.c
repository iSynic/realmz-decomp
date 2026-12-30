/* Realmz 6.1.2 -- quitgame.c */

/****************************** quitgame (0xA0058CCC, 522B) ****************************/
/* Updated in 6.1.2: stops PlayerPRO, removes 12 temp Data Files, saves party, restores depth/vol. */
void quitgame(void)
{
	if (music_active == 1 && !music_disabled)
	{
		MADStopDriver();
		CleanDriver();
		MADDisposeMusic();
		MADDisposeDriver();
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
	sound(26260);
	show_splash(90);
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
	ExitToShell();
}
