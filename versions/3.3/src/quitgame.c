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
	stub_264_seg14();
	if (music_active == 1 && !music_disabled)
	{
		stub_310_seg16();
		stub_316_seg16();
		stub_314_seg16();
		stub_311_seg16();
	}
	sound(26260);
	if (!fastquit) delay(90);
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t);
	}
	remove(":Current:CTD2");
	remove(":Current:CTD3");
	remove(":Current:CE");
	remove(":Current:CLD");
	remove(":Current:CE2");
	remove(":Current:CL");
	remove(":Current:DN");
	remove(":Current:WN");
	remove(":Current:CD");
	remove(":Current:CT");
	remove(":Current:CS");
	temp = origvol;
	SetSoundVol(temp);
	FlushEvents(everyEvent, 0);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	for (t = 0; t < 60; t++)
	{
		if (FrontWindow()) DisposeWindow(FrontWindow());
	}
	if (!no_gamma) stub_304_seg16(2, 1);
	if (ansi_gama_setup()) ansi_gama_dispose();
	ExitToShell();
}
