/* Realmz 5.1.5 -- centercursor.c */
/*************************** centercursor (CODE 12 + 0x0004, 48B) ****************************/
/* Added in 3.3: warps the mouse cursor to (176, 176) in local coordinates via low-mem globals */
void centercursor(void)
{
	Point newMousePosition;

	newMousePosition.v = newMousePosition.h = 176;
	LocalToGlobal(&newMousePosition);
#ifdef REALMZ_SDL_BUILD
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Native SDL build warps mouse via SDL instead of 68k low-memory globals.
	 */
	Platform_WarpMouse(newMousePosition.h, newMousePosition.v);
	/* *** END CHANGES *** */
#else
	*(Point *)0x82c = newMousePosition;
	*(Point *)0x828 = newMousePosition;
	*(short *)0x8ce = 0xffff;
#endif
}

/*************************** ToolBoxInit (CODE 17 + 0x0034, 4044B) ***************************/
/* Updated in 5.1.5: 3 PixMaps, Data NI bank 5, 10 OpenResFile, Data Races, Combat Data BD */
void ToolBoxInit(void)
{
	register GDHandle dev;
	register short hasGamma;

	hasGamma = 0;
	MoreMasters();
	MoreMasters();
	MoreMasters();
	InitGraf(&thePort);
#ifdef REALMZ_SDL_BUILD
	randSeed = (long)time(0L);
#else
	randSeed = *(long *)0x20C;
#endif
	InitFonts();
	InitWindows();
	InitMenus();
	TEInit();
	InitDialogs(0L);
	MaxApplZone();
	InitCursor();

	/* Realmz 8r1 (8.0.7): topfantasoftsceanrio = 23 */
	topfantasoftsceanrio = 23;
	if (!IsColorGammaAvailable()) {
		nofade = TRUE;
	}

	applResRef = CurResFile();
	jewelsrefnum = OpenResFile("\p:Data Files:The Family Jewels");
	/* Realmz 8r1: open Realmz Update Gem 4..8 resource forks if present */
	OpenResFile("\p:Data Files:Realmz Update Gem 4");
	OpenResFile("\p:Data Files:Realmz Update Gem 5");
	OpenResFile("\p:Data Files:Realmz Update Gem 6");
	OpenResFile("\p:Data Files:Realmz Update Gem 7");
	OpenResFile("\p:Data Files:Realmz Update Gem 8");
	base = GetPixPat(131);
	light = GetPixPat(132);
	dark = GetPixPat(133);
	whitepat = GetPixPat(134);

	dev = GetMainDevice();
	width = (**dev).gdRect.right - (**dev).gdRect.left;
	depth = (**dev).gdRect.bottom - (**dev).gdRect.top;
	GlobalTop = (depth - 480) / 2 + 20;
	GlobalLeft = (width - 640) / 2;

	hasGamma = gama_setup();
	if (hasGamma)
		ansi_gama_setup();

	GetPort(&savedPortGlobal);
	font = 1602;
	monsterset = 1;
	updatedir = 1;
	viewtype = 1;
	flag_07cc = 1;
	charnum = -1;

	getpref();
	checkserial();

	FlushEvents(everyEvent, 0);
	SystemTask();
	t = GetNextEvent(everyEvent, &gTheEvent);

	gColorTable = (**(**dev).gdPMap).pmTable;
	if ((**(**dev).gdPMap).pixelSize < 8 && !BitAnd(gTheEvent.modifiers, shiftKey))
	{
		if (!auto256)
		{
			background = GetNewDialog(165, 0L, (WindowPtr)-1L);
			SysBeep(20);
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(background);
		}
		if (itemHit == 4)
		{
			fullcolor = FALSE;
		}
		else if ((itemHit == 1) || (auto256))
		{
			currentDepth = (**(**dev).gdPMap).pixelSize;
			if (currentDepth < 8 && SetDepth(dev, 8, 4, (**(**dev).gdPMap).pixelSize))
				exit(0);
		}
		else
		{
			exit(0);
		}
	}

	if (((**(**dev).gdPMap).bounds.bottom - (**(**dev).gdPMap).bounds.top) < 460 &&
		!BitAnd(gTheEvent.modifiers, shiftKey))
	{
		ParamText("\pSorry, this monitor is not displaying 640 X 480 pixels or greater.  This will not do.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		SetDepth(dev, currentDepth, 4, 8);
		exit(0);
	}

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Dual 640x480 / 800x600 viewport: auto-fallback to 640x480 on monitors
	 * smaller than 800x580 even if preferences requested 800x600.
	 */
#ifdef REALMZ_SDL_BUILD
	Platform_ApplyViewportMode(screensize);
	width = (**dev).gdRect.right - (**dev).gdRect.left;
	depth = (**dev).gdRect.bottom - (**dev).gdRect.top;
	screensize = (width >= 800 && depth >= 580) ? 1 : 0;
#else
	if (width < 800 || ((**(**dev).gdPMap).bounds.bottom - (**(**dev).gdPMap).bounds.top) < 580)
		screensize = 0;
#endif
	gHOffset = screensize * 160;
	gVOffset = screensize * 96;
	GlobalTop = (depth - (screensize ? 600 : 480)) / 2 + 20;
	GlobalLeft = (width - (screensize ? 800 : 640)) / 2;
	/* *** END CHANGES *** */

	gColorTable = (**(**dev).gdPMap).pmTable;

	if ((fp = fopen(":Realmz Manual", "rb")) == 0L)
	{
		ParamText("\pSorry, The file 'Realmz Manual' is a required file for Realmz to run.  Please make sure the file 'Realmz Manual' is in the same folder as Realmz.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		SetDepth(dev, currentDepth, 4, 8);
		exit(0);
	}
	fclose(fp);

	maxchan = -1;
	if ((numchannel < 0) || (numchannel > 1))
		numchannel = 1;

	for (t = 0; t < numchannel + 3; t++)
	{
		if (!SndNewChannel(&sndchan[t], sampledSynth, initMono + initNoDrop, 0L))
		{
			maxchan++;
			sndchan[t]->qLength = 128;
		}
	}

	if (maxchan < numchannel + 2)
	{
		ParamText("\pCould not allocate all the requested sound channels.  Sounds may backlog or play out of sequence.  This is not fatal however.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	}

	GetSoundVol(&origvol);
	SetSoundVol(soundvol);
	sound(20);

	if (!BitAnd(gTheEvent.modifiers, shiftKey))
		showlogo(180);
	else
		nofade = TRUE;

	sword = GetCCursor(128);
	HLock((Handle)sword);
	ask = GetCCursor(131);
	HLock((Handle)ask);
	mouse = GetCCursor(129);
	HLock((Handle)mouse);
	stop = GetCCursor(130);
	HLock((Handle)stop);
	notecursor = GetCCursor(133);
	HLock((Handle)notecursor);

	initbuffers();

	if (hidedesktop)
	{
		mat = GetNewCWindow(132, 0L, (WindowPtr)-1L);
		SizeWindow(mat, width, depth, FALSE);
	}

	background = GetNewDialog(129, 0L, (WindowPtr)-1L);
	MoveWindow(background, GlobalLeft + 1 + gHOffset / 2, GlobalTop + 1 + gVOffset / 2, FALSE);
	ShowWindow(background);
	SetPort(background);
	TextFont(defaultfont);
	gCurrent = background;
	DrawDialog(background);
	ForeColor(yellowColor);
	BackColor(blackColor);
	{
		short savedRes = CurResFile();
		if (applResRef) UseResFile(applResRef);
		GetVersStr(1);
		UseResFile(savedRes);
	}
	DialogStr(3, (char *)verstr33);
	TextSize(32);
	TextFont(font);
	DialogStr(2, (char *)"\pLoading......Please wait.");

	if ((fp = fopen(":Data Files:Data ID", "rb")) == 0L)
		scratch2(1);
	fread(allweapons33, 20000, 1, fp);
	fread(allarmor33, 20000, 1, fp);
	fread(allhelms33, 20000, 1, fp);
	fread(allmagic33, 20000, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapItemTable(allweapons33);
	BE_SwapItemTable(allarmor33);
	BE_SwapItemTable(allhelms33);
	BE_SwapItemTable(allmagic33);
#endif

	if ((fp = fopen(":Scenarios:City of Bywater:Data NI", "rb")) == 0L)
		scratch2(14);
	fread((char *)allsupply, 20000, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapItemTable(allsupply);
#endif

	OpenResFile("\p:Data Files:Custom Names");
	customnames_ref = OpenResFile("\p:Data Files:Scenario Names");
	res_file_4052 = OpenResFile("\p:Data Files:Portraits");
	res_file_4054 = OpenResFile("\p:Data Files:Tacticals");
	gScenRes = OpenResFile("\p:Scenarios:City of Bywater:Scenario");

	if (!reducesound) sound(20003);
	if (!reducesound) delay(60);

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Registration gating disabled (matches modern Realmz Castle build).
	 */
	showreg = TRUE;
	/* *** END CHANGES *** */

	if (hasGamma && !nofade)
		fadeinout(1, 1);

	SetCCursor(sword);
	if (!reducesound) delay(200);

	FlushEvents(everyEvent, 0);
	SystemTask();
	t = GetNextEvent(everyEvent, &gTheEvent);
	if (BitAnd(gTheEvent.modifiers, alphaLock))
		warn(21);

	gMainPic1 = GetPicture(160);
	HLock((Handle)gMainPic1);
	gMainPic2 = GetPicture(176);
	HLock((Handle)gMainPic2);
	grey = GetPicture(402);
	HLock((Handle)grey);
	marker = GetPicture(403);
	HLock((Handle)marker);
	picLightGreen = GetPicture(147);
	HLock((Handle)picLightGreen);
	picLightRed = GetPicture(150);
	HLock((Handle)picLightRed);
	picLightYellow = GetPicture(146);
	HLock((Handle)picLightYellow);
	picGen = GetPicture(21);
	HLock((Handle)picGen);

	gMainDevice = GetGDevice();
#ifndef REALMZ_SDL_BUILD
	if ((**(**gMainDevice).gdPMap).pixelSize != 8 ||
	    (**(**(**gMainDevice).gdPMap).pmTable).ctSize < 255)
	{
		gColorTable = GetCTable(8);
	}
	else
#endif
	{
		gColorTable = (**(**gMainDevice).gdPMap).pmTable;
		HandToHand((Handle *)&gColorTable);
	}
	if (gColorTable != 0L) {
		(**gColorTable).ctFlags = 0;
		for (t = 0; t <= (**gColorTable).ctSize; t++)
			(**gColorTable).ctTable[t].value = t;
		(**gthePixels).pmTable = gColorTable;
		(**gbuff2pm).pmTable = gColorTable;
		(**gbuff3pm).pmTable = gColorTable;
	}

	OpenResFile("\p:Data Files:Data ID");

	MenuInit();
	if (nomusic)
	{
		SetItem(musicmenu, 5, "\pMusic Disabled In Preferences");
		nodispose = TRUE;
		for (t = 1; t <= 24; t++)
			DisableItem(musicmenu, t);
		EnableItem(musicmenu, 2);
		EnableItem(musicmenu, 5);
	}
	else
	{
		music(0, 0);
	}

	for (tt = 0; tt < 6; tt++)
	{
		for (t = 0; t < 4; t++)
		{
			tiny[t + tt * 4].top = tt * 16 + 320;
			tiny[t + tt * 4].left = 576 + t * 16;
			tiny[t + tt * 4].right = tiny[t + tt * 4].left + 16;
			tiny[t + tt * 4].bottom = tiny[t + tt * 4].top + 16;
		}
	}

	newmcinfo = (MCEntryPtr)GetMCInfo();
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	gCurrent = background;
	blank = TRUE;

	bm288.bounds.top = 0;
	bm288.bounds.left = 0;
	bm288.bounds.bottom = 288;
	bm288.bounds.right = 288;
	bm288.rowBytes = 36;
	currentlog = -1;

	showmagic = GetCIcon(2001);
	HLock((Handle)showmagic);
	bm288.baseAddr = NewPtrClear(288 * bm288.rowBytes);
	oldCopyBits = (Ptr)GetTrapAddress(0xA85D);

	BlockMove("RLMZ", &gFInfo.fdCreator, 4L);

	greencolor.green = 65535;
	lightgrey.green = lightgrey.red = lightgrey.blue = 0xAAAA;
	goldcolor.red = 65535;
	goldcolor.blue = 8992;
	goldcolor.green = 50514;
	greycolor.green = greycolor.red = greycolor.blue = 30583;
	cyancolor.green = cyancolor.blue = 65535;

	greybox.top = 405;
	greybox.bottom = 406;
	greybox.left = 607;
	greybox.right = 608;

	bigspellrect.top = 0;
	bigspellrect.bottom = 224;
	bigspellrect.left = 0;
	bigspellrect.right = 224;

	buttons.top = 321 + gVOffset;
	buttons.left = 308 + gHOffset;
	buttons.bottom = 410 + gVOffset;
	buttons.right = 640 + gHOffset;

	info.top = 321 + gVOffset;
	info.left = 0;
	info.right = 308;
	info.bottom = 460 + gVOffset;

	sizestore.top = 32;
	sizestore.bottom = 96;
	sizestore.left = 576;
	sizestore.right = 640;

	backrect.top = 0;
	backrect.bottom = 320 + gVOffset;
	backrect.left = 0;
	backrect.right = 320 + gHOffset;

	spellrect.top = 328 + gVOffset;
	spellrect.left = 570 + gHOffset;
	spellrect.bottom = spellrect.top + 64;
	spellrect.right = spellrect.left + 64;

	infosmall.top = 410 + gVOffset;
	infosmall.left = 408 + gHOffset;
	infosmall.right = 640 + gHOffset;
	infosmall.bottom = 460 + gVOffset;

	SetRect(&threed_up_8r1, 80 + gHOffset / 2, gVOffset / 2, 240 + gHOffset / 2, 160 + gVOffset / 2);
	SetRect(&threed_down_8r1, 80 + gHOffset / 2, 160 + gVOffset / 2, 240 + gHOffset / 2, 320 + gVOffset / 2);
	SetRect(&threed_left_8r1, gHOffset / 2, gVOffset / 2, 80 + gHOffset / 2, 320 + gVOffset / 2);
	SetRect(&threed_right_8r1, 240 + gHOffset / 2, gVOffset / 2, 320 + gHOffset / 2, 320 + gVOffset / 2);

	textrect.top = 333 + gVOffset;
	textrect.left = 15;
	textrect.right = 293 + gHOffset;
	textrect.bottom = 451 + gVOffset;

	spell.top = 335 + gVOffset;
	spell.left = 527 + gHOffset;
	spell.right = spell.left + 32;
	spell.bottom = spell.top + 32;

	campavail = TRUE;
	canshop = FALSE;
	up = FALSE;

	if ((fp = fopen(":Data Files:Data AD", "rb")) == 0L)
		scratch(197);
	fread(spellarea33, 882, 1, fp);
	fclose(fp);

	if ((fp = fopen(":Data Files:Data S", "rb")) == 0L)
		scratch2(4);
	fread(spelldata33, 15750, 1, fp);
	fclose(fp);

	open_data_races_515();
	for (t = 0; t < 30; t++)
	{
		fread(race_rec_515, 0x198, 1, race_caste_fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapRaceRec(race_rec_515);
#endif
		race_maxage_515[t] = (char)(*(short *)(race_rec_515 + 0xC4));
	}
	fclose(race_caste_fp);

	/* Loaded in 6.1.2+: PICT 302 (640x640 sheet; tiles 201..400 incl. fog tile 252 in y=320..639) from The Family Jewels into gthePixels */
	{
		PicHandle pic302 = GetPicture(302);
		if (pic302 != 0L) {
			Rect fullR;
			GWorldPtr gw302;
			CGrafPtr oldP;
			GDHandle oldD;
			SetRect(&fullR, 0, 0, 640, 640);
			GetGWorld(&oldP, &oldD);
			if (NewGWorld(&gw302, 8, &fullR, 0L, 0L, 0L) == noErr && gw302 != 0L) {
				PixMapHandle pm302 = gw302->portPixMap;
				SetGWorld(gw302, 0L);
				ForeColor(blackColor);
				BackColor(whiteColor);
				LockPixels(pm302);
				DrawPicture(pic302, &(**pic302).picFrame);
				ForeColor(blackColor);
				BackColor(whiteColor);
				CopyBits((BitMap *)*pm302, (BitMap *)*gthePixels, &fullR, &fullR, 0, 0L);
				UnlockPixels(pm302);
				SetGWorld(oldP, oldD);
				DisposeGWorld(gw302);
			} else {
				SetGWorld(oldP, oldD);
			}
			ReleaseResource((Handle)pic302);
		}
	}
	if ((fp = fopen(":Data Files:Combat Data BD", "rb")) == 0L)
		scratch(412);
	fread(tiledef2_515, 0x1F68, 1, fp);
	fread(&base_tile_515[2], 2, 1, fp);
	fread(&tile_alt_515[2], 2, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapTileDefTable(tiledef2_515);
	BE_Swap16(&base_tile_515[2]);
	BE_Swap16(&tile_alt_515[2]);
#endif

	GWorldInit();
}

/****************************** realmz_main (8r1: 144B) ************************************/
/* Updated in 8r1 (8.0.7): removed SetMCInfo calls */
void realmz_main(void)
{
	ToolBoxInit();
	gHasWaitNextEvent = (NGetTrapAddress(0x60, 1) != NGetTrapAddress(0x9F, 1));
	SetPort(background);
	SetSoundVol(soundvol);
	BackColor(blackColor);
	if (showreg)
	{
		flashmessage("", 15, 60, -1, 0);
		showreg = FALSE;
	}
	SetPort(background);
	ForeColor(blackColor);
	BackColor(blackColor);
	DialogStr(2, "");
	DialogStr(3, "");
	DrawDialog(background);
	MainLoop();
}

/****************************** MainLoop (CODE 12 + 0x118A, 284B) ****************************/
/* Changed in 3.3: animates title flame icon every 20 ticks and plays random ambient sounds */
void MainLoop(void)
{
	register long oldtick;
	register short flamestage2 = 0;
	Rect flamerect;

	flamerect.top = 122;
	flamerect.left = 474;
	flamerect.bottom = 154;
	flamerect.right = 506;

	oldtick = TickCount();
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	FlushEvents(everyEvent, 0);
	for (;;)
	{
		if (TickCount() > oldtick + 20)
		{
			SetPort(background);
			oldtick = TickCount();
			ploticon3(26178 + flamestage2, flamerect);
			flamestage2++;
			if (flamestage2 > 7) flamestage2 = 0;
			if (!reducesound)
			{
				t = Rand(100);
				if (t < 5) sound(615);
				if (t > 95) sound(645);
				if (twixt(t, 10, 15)) sound(642);
				if (twixt(t, 30, 45)) sound(10090);
			}
		}
		HandleEvent();
	}
}

/****************************** HandleEvent (CODE 12 + 0x12A6, 502B) *************************/
/* Changed in 3.3: single-iteration event dispatch (loop moved into MainLoop) */
void HandleEvent(void)
{
	WindowPtr whichWindow;
	long unused;
	register Boolean gotEvent;

	if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
	SystemTask();
	gotEvent = GetNextEvent(everyEvent, &gTheEvent);
	if (IsDialogEvent(&gTheEvent))
	{
		DialogSelect(&gTheEvent, &dummyDialog, &itemHit);
		if (gTheEvent.what == keyDown) goto dokey;
		if (gTheEvent.what == mouseDown) goto domouse;
	}
	else
	{
		switch (gTheEvent.what)
		{
			case updateEvt:
				if (mat)
				{
					BeginUpdate(mat);
					EndUpdate(mat);
				}
				break;
			case diskEvt:
				if (HiWord(gTheEvent.message) != noErr)
				{
					SysBeep(0);
					SetPt(&point, 30, 40);
					DIBadMount(point, gTheEvent.message);
				}
				break;
			case 15:
				if ((gTheEvent.message >> 24) == 1)
				{
					if (suspended)
					{
						compactResult = CompactMem(0);
						SetPort(background);
						BackColor(blackColor);
						suspended = 0;
						DrawDialog(background);
						TextFont(font);
						FlushEvents(everyEvent, 0);
					}
					else
					{
						suspended = 1;
					}
				}
				break;
			case mouseDown:
			domouse:
				thePart = FindWindow(gTheEvent.where, &whichWindow);
				switch (thePart)
				{
					case inMenuBar:
						menuChoice = MenuSelect(gTheEvent.where);
						DoMenu();
						if (revertgame) return;
						break;
				}
				break;
			case keyDown:
			dokey:
				if (BitAnd(gTheEvent.modifiers, cmdKey))
				{
					commandkey = BitAnd(gTheEvent.message, charCodeMask);
					menuChoice = MenuKey(commandkey);
					DoMenu();
				}
				break;
		}
	}
}
