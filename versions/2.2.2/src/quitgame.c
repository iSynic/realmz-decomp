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
