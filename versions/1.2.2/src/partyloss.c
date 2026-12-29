/* Realmz 1.2.2 -- partyloss.c */

/****************************** partyloss (CODE 8 + 0x123E, 426B) ****************************/
/* Reset game state, close windows, disable adventure menus, and return to MainLoop. */
#ifdef REALMZ_UNIFIED_BUILD
short partyloss(void)
#else
void partyloss(void)
#endif
{
	WindowPtr tempwindow;

	background = GetNewDialog(129, 0L, (WindowPtr)-1L);
	DrawDialog(background);
	for (t = 0; t < 20; t++) {
		tempwindow = 0L;
		tempwindow = FrontWindow();
		if (tempwindow != background) DisposeWindow(tempwindow);
		spellfield[t].active = 0;
	}
	EnableItem(gSpellMenu, 1);
	DisableItem(gSpellMenu, 0);
	DisableItem(gParty, 1);
	DisableItem(gParty, 2);
	DisableItem(gParty, 3);
	DisableItem(gParty, 7);
	EnableItem(gParty, 5);
	EnableItem(gGame, 1);
	DisableItem(gBeast, 0);
	DisableItem(gGame, 3);
	EnableItem(gFile, 3);
	DisableItem(gFile, 5);
	DrawMenuBar();
	look = 0L;
	SetCCursor(sword);
	sound(26260);
	charselectnew = incombat = initems = intemple = inbooty = inscroll = inswap = indung = editon = incamp = inspell = killparty = killmon = logloaded = campavail = canshop = 0;
	charnum = -1;
	fat = 4;
	cleartarget();
	for (t = 1; t < 20; t++) DisableItem(gSpellMenu, t + 2);
	MainLoop();
}
