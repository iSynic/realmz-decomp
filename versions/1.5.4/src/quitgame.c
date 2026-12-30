/* Realmz 2.0.4 -- quitgame.c */

/****************************** quitgame (CODE 12 + 0x2248, 324B) ****************************/
/* Saves party characters, deletes Current temp files, restores sound/depth, closes windows */
void quitgame(void)
{
	WindowPtr w;

#ifdef REALMZ_UNIFIED_BUILD
	flashmessage("\pThank you for playing Realmz", 190, 200, -1, 26260);
#else
	flashmessage("Thank you for playing Realmz", 190, 200, -1, 26260);
#endif
	delay(120);
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t, 0);
	}
#ifndef REALMZ_UNIFIED_BUILD
	remove(":Current:CTD2");
#endif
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
	remove(":Current:Journal");
	temp = origvol;
	SetSoundVol(temp);
	delay(60);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	for (t = 0; t < 20; t++)
	{
		w = 0L;
		w = FrontWindow();
		if (w) DisposeWindow(w);
	}
	exit(0);
}
