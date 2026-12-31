/* Realmz 3.3 -- quitgame.c */

/****************************** quitgame (CODE 11 + 0x2B4A, 442B) ****************************/
/* Changed in 3.3: disposes 5 GWorlds, stops music, gamma cleanup, ExitToShell */
void quitgame(void)
{
	WindowPtr w;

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
	if (!fastquit) delay(90);
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t);
	}
#ifndef REALMZ_UNIFIED_BUILD
	remove(":Data Files:CTD2");
#endif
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
	remove(":Data Files:Journal");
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
