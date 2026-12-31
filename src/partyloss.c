/* Realmz 3.3 -- partyloss.c */

/****************************** partyloss (CODE 8 + 0x2DD8, 600B) ****************************/
/* Reset game state, close windows, disable adventure menus, and optionally return to MainLoop. */
#ifdef REALMZ_UNIFIED_BUILD
short partyloss(short mode)
#else
void partyloss(short mode)
#endif
{
	WindowPtr tempwindow;
	long grow;
	FILE *fp;
	char reviveparty = 0;

	templong = MaxMem(&grow);

	/* Added in 6.1.2: run Global death macro and support party revival */
	if (revivepartyflag) goto revive;
	getfilename("Global");
	if ((fp = fopen(filename, "rb")) != NULL) {
		fread(globalmacro, sizeof(globalmacro), 1, fp);
		fclose(fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapShorts(globalmacro, sizeof(globalmacro) / 2);
#endif
		incombat = 0;
		if (globalmacro[1]) {
			updatemain(TRUE, -1);
			reviveparty = (char)newland(0L, 0L, 1, globalmacro[1], 0);
		}
		if ((reviveparty == -1) || (revivepartyflag == 1)) {
			revivepartyflag = 0;
revive:
			coward = 1;
			killmon = numenemy;
			incombat = 0;
#ifdef REALMZ_UNIFIED_BUILD
			return 0;
#else
			return;
#endif
		}
	}

	if (!mode) {
		for (t = 0; t < 20; t++) {
			/* Added in 3.3: clear partycondition[] */
			partycondition[t] = 0;
			tempwindow = 0L;
			tempwindow = FrontWindow();
			if (tempwindow != background) DisposeWindow(tempwindow);
		}
		background = GetNewDialog(129, 0L, (WindowPtr)-1L);
		MoveWindow(background, GlobalLeft + 1 + gHOffset / 2, GlobalTop + 1 + gVOffset / 2, FALSE);
		ShowWindow(background);
		DrawDialog(background);
		look = 0L;
		gshop = 0L;
		mainwin = 0L;
		gWindow = 0L;
	}
	/* Changed in 3.3: spellfield expanded from 20 to 60 */
	for (t = 0; t < 60; t++) {
		spellfield[t].active2 = 0;
		spellfield[t].active = 0;
	}
	DisableItem(gSpellMenu, 0);
	/* Added in 3.3: disable map menu and enable party menu header */
	DisableItem(gMapMenu, 0);
	EnableItem(gParty, 0);
	DisableItem(gParty, 1);
	DisableItem(gParty, 2);
	DisableItem(gParty, 3);
	DisableItem(gParty, 7);
	EnableItem(gParty, 5);
	EnableItem(gGame, 1);
	DisableItem(gBeast, 0);
	DisableItem(gGame, 3);
	EnableItem(gFile, 1);
	DisableItem(gFile, 3);
	DisableItem(gFile, 4);
	DisableItem(gFile, 2);
	DrawMenuBar();
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(sword);
#else
	SetCCursor(mouse);
#endif
	if (!demo && !mode) sound(26260);
	charselectnew = incombat = initems = intemple = inbooty = inscroll = inswap = indung = editon = incamp = inspell = killparty = extra_loss_flag = killmon = logloaded = campavail = canshop = 0;
	charnum = -1;
	fat = 4;
	cleartarget();
	for (t = 1; t < 20; t++) DisableItem(gSpellMenu, t + 3);
	if (!mode) MainLoop();
}
