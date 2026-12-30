/* Realmz 5.1.5 -- quitgame.c */

/****************************** quitgame (CODE 02 + 0x2E84, 452B) ****************************/
/* Moved to CODE 02 in 5.1.5: calls show_splash(90) and removes 13 temp Data Files. */
void quitgame(void)
{
	DisposeGWorld(gw1);
	DisposeGWorld(gw2);
	DisposeGWorld(gw3);
	DisposeGWorld(gw4);
	DisposeGWorld(gw5);
	savepref();
	if (music_active == 1 && !music_disabled)
	{
		MADStopDriver();
		CleanDriver();
		MADDisposeMusic();
		MADDisposeDriver();
	}
	sound(26260);
	show_splash(90);
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t);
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
	remove(":Data Files:CU");
	temp = origvol;
	SetSoundVol(temp);
	FlushEvents(everyEvent, 0);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	for (t = 0; t < 60; t++)
	{
		if (FrontWindow()) DisposeWindow(FrontWindow());
	}
	if (!no_gamma) fade_gamma(2, 1);
	if (ansi_gama_setup()) ansi_gama_dispose();
	ExitToShell();
}
