/* Realmz 2.0.4 -- partyloss.c */

/****************************** partyloss (CODE 8 + 0x14B6, 560B) ****************************/
/* Reset game state, close windows, disable adventure menus, and optionally return to MainLoop. */
void partyloss(short mode)
{
	WindowPtr tempwindow;
	long grow;

	templong = MaxMem(&grow);
	if (!mode) {
		background = GetNewDialog(129, 0L, (WindowPtr)-1L);
		MoveWindow(background, GlobalLeft + 1, GlobalTop + 1, FALSE);
		ShowWindow(background);
		DrawDialog(background);
		for (t = 0; t < 20; t++) {
			tempwindow = 0L;
			tempwindow = FrontWindow();
			if (tempwindow != background) DisposeWindow(tempwindow);
		}
		look = 0L;
		gshop = 0L;
	}
	for (t = 0; t < 20; t++) {
		spellfield[t].active2 = 0;
		spellfield[t].active = 0;
	}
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
	DisableItem(gFile, 6);
	DisableItem(gFile, 7);
	DrawMenuBar();
	SetCCursor(sword);
	if (!demo && !mode) sound(26260);
	charselectnew = incombat = initems = intemple = inbooty = inscroll = inswap = indung = editon = incamp = inspell = killparty = killmon = logloaded = campavail = canshop = 0;
	charnum = -1;
	fat = 4;
	cleartarget();
	for (t = 1; t < 20; t++) DisableItem(gSpellMenu, t + 3);
	if (!mode) MainLoop();
}
