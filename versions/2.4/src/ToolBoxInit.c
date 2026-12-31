/* Realmz 2.4 -- ToolBoxInit.c */
/*************************** ToolBoxInit (CODE 12 + 0x0004, 2908B) ***************************/
/* Initializes Mac Toolbox, prefs, 8-bit display mode, sound channels, UI resources & 3D */
void ToolBoxInit(void)
{
	register GDHandle dev;
	GrafPtr savedPort;

	MoreMasters();
	MoreMasters();
	MoreMasters();
	InitGraf(&thePort);
	GetDateTime((unsigned long *)&randSeed);
	InitFonts();
	InitWindows();
	InitMenus();
	TEInit();
	InitDialogs(0L);
	MaxApplZone();
	InitCursor();

	if ((fp = fopen(":Data Files:Data D", "rb")) != 0L)
	{
		fread(&templong, 4, 1, fp);
		BitSet(&templong, 8);
		fclose(fp);
		setfree(templong);
	}

	GetPort(&savedPort);
#ifdef REALMZ_UNIFIED_BUILD
	oldmcinfo = GetMCInfo();
#else
	oldmcinfo = (MCEntryPtr)GetMCInfo();
#endif
	HLock((Handle)oldmcinfo);
	charnum = -1;

	if ((fp = fopen(":Data Files:Realmz Preferences", "rb")) != 0L)
	{
		fread(pref_buf, 40, 1, fp);
		fclose(fp);
	}
	else
	{
		fp = fopen(":Data Files:Realmz Preferences", "wb");
		fwrite(pref_buf, 40, 1, fp);
		GetIndString(tempstr, 90, 3);
		for (t = 0; t < 10; t++)
			fwrite(tempstr, 256, 1, fp);
		fclose(fp);
		setfiletype(":Data Files:Realmz Preferences", "data");
	}

	dev = GetMainDevice();
	width = (**dev).gdRect.right - (**dev).gdRect.left;
	depth = (**dev).gdRect.bottom - (**dev).gdRect.top;
	GlobalTop = (depth - 480) / 2 + 20;
	GlobalLeft = (width - 640) / 2;
	gColorTable = (**(**dev).gdPMap).pmTable;

	if ((**(**dev).gdPMap).pixelSize != 8)
	{
		if (!auto256)
		{
			background = GetNewDialog(165, 0L, (WindowPtr)-1L);
			SysBeep(20);
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(background);
		}
		if ((itemHit == 1) || (auto256))
		{
			currentDepth = (**(**dev).gdPMap).pixelSize;
			if (SetDepth(dev, 8, 4, (**(**dev).gdPMap).pixelSize))
				exit(0);
		}
		else
		{
			exit(0);
		}
	}

	if (((**(**dev).gdPMap).bounds.bottom - (**(**dev).gdPMap).bounds.top) < 460)
	{
		ParamText("\pSorry, this monitor is not displaying 640 X 480 pixels or greater.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		SetDepth(dev, currentDepth, 4, 8);
		exit(0);
	}

	gColorTable = (**(**dev).gdPMap).pmTable;

	if ((fp = fopen(":Realmz Manual", "rb")) == 0L)
	{
		ParamText("\pSorry, The file 'Realmz Manual' is a required file for Realmz to run.", "\p", "\p", "\p");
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
		ParamText("\pCould not allocate all the requested sound channels.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	}

	GetSoundVol(&origvol);
	SetSoundVol(soundvol);

	initbuffers();
	FadeScreen(1, 0);

	if (hidedesktop)
	{
		mat = GetNewCWindow(132, 0L, (WindowPtr)-1L);
		SizeWindow(mat, width, depth, FALSE);
	}

	background = GetNewDialog(129, 0L, (WindowPtr)-1L);
	MoveWindow(background, GlobalLeft + 1, GlobalTop + 1, FALSE);
	ShowWindow(background);
	SetPort(background);
	TextFont(defaultfont);
	gCurrent = background;
	DrawDialog(background);
	ForeColor(yellowColor);
	BackColor(blackColor);
	GetVersStr((char *)tempstr, 1);
	DialogStr(3, (char *)tempstr);
	PtoCstr(tempstr);
	strcpy((char *)regname, (char *)tempstr);
	CtoPstr((char *)regname);
	TextSize(32);
	TextFont(font);
#ifdef REALMZ_UNIFIED_BUILD
	DialogStr(2, "\pLoading......Please wait.");
#else
	DialogStr(2, "Loading......Please wait.");
#endif

	notecursor = GetCCursor(133);
	HLock((Handle)notecursor);
	sword = GetCCursor(128);
	HLock((Handle)sword);
	ask = GetCCursor(131);
	HLock((Handle)ask);
	mouse = GetCCursor(129);
	HLock((Handle)mouse);
	stop = GetCCursor(130);
	HLock((Handle)stop);
	SetCCursor(sword);

	OpenResFile("\p:Data Files:Data 1");
	OpenResFile("\pDevelopment");
	gScenRes = OpenResFile("\p:Scenarios:City of Bywater:Scenario");
	OpenResFile("\p:Realmz Portraits");
	OpenResFile("\p:Realmz Sounds");
	OpenResFile("\p:Realmz Aux A");
	OpenResFile("\p:Realmz Aux B");

	if (!reducesound) sound(20003);
	if (!reducesound) delay(60);

	if (checkdemo())
	{
		showreg = TRUE;
		ParamText("\pFantasoft, LLC", "\p", "\p", "\p");
#ifdef REALMZ_UNIFIED_BUILD
		flashmessage("\pThis is a registered copy.", 15, 60, -1, 0);
#else
		flashmessage("This is a registered copy.", 15, 60, -1, 0);
#endif
	}

	FadeScreen(128, 1);
	if (!reducesound) delay(200);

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
	gColorTable = (**(**gMainDevice).gdPMap).pmTable;
	HandToHand((Handle *)&gColorTable);
	(**gColorTable).ctFlags = 0;
	for (t = 0; t <= (**gColorTable).ctSize; t++)
		(**gColorTable).ctTable[t].value = t;
	(**gthePixels).pmTable = gColorTable;
	(**gbuff2pm).pmTable = gColorTable;
	(**gbuff3pm).pmTable = gColorTable;

	MenuInit();
#ifdef REALMZ_UNIFIED_BUILD
	newmcinfo = GetMCInfo();
#else
	newmcinfo = (MCEntryPtr)GetMCInfo();
#endif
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

	for (tt = 0; tt < 6; tt++)
	{
		for (t = 0; t < 4; t++)
		{
			tiny[t + tt * 4].top = tt * 16;
			tiny[t + tt * 4].left = 576 + t * 16;
			tiny[t + tt * 4].right = tiny[t + tt * 4].left + 16;
			tiny[t + tt * 4].bottom = tiny[t + tt * 4].top + 16;
		}
	}

	strcpy((char *)&gFInfo.fdCreator, "RLMZ");

	darkgrey.green = darkgrey.red = darkgrey.blue = 0x4444;
	lightgrey.green = lightgrey.red = lightgrey.blue = 0xAAAA;
	greencolor.green = 65535;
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

	buttons.top = 321;
	buttons.left = 308;
	buttons.bottom = 410;
	buttons.right = 640;

	info.top = 321;
	info.left = 0;
	info.right = 308;
	info.bottom = 460;

	sizestore.top = 32;
	sizestore.bottom = 96;
	sizestore.left = 576;
	sizestore.right = 640;

	backrect.top = 0;
	backrect.bottom = 320;
	backrect.left = 0;
	backrect.right = 320;

	spellrect.top = 328;
	spellrect.left = 570;
	spellrect.bottom = spellrect.top + 64;
	spellrect.right = spellrect.left + 64;

	infosmall.top = 410;
	infosmall.left = 408;
	infosmall.right = 640;
	infosmall.bottom = 460;

	textrect.top = 333;
	textrect.left = 12;
	textrect.right = 296;
	textrect.bottom = 451;

	spell.top = 335;
	spell.left = 527;
	spell.right = spell.left + 32;
	spell.bottom = spell.top + 32;

	campavail = TRUE;
	canshop = FALSE;
	up = FALSE;
	GWorldInit();
}

/****************************** realmz_main (CODE 12 + 0x0B60, 190B) *************************/
/* Entry point: initializes Toolbox, WaitNextEvent check, color menus, volume, and MainLoop */
void realmz_main(void)
{
	ToolBoxInit();
	gHasWaitNextEvent = (NGetTrapAddress(0x60, 1) != NGetTrapAddress(0x9F, 1));
	if (!colormenus) SetMCInfo((MCTableHandle)newmcinfo);
	else SetMCInfo((MCTableHandle)oldmcinfo);
	SetSoundVol(soundvol);
	BackColor(blackColor);
	if (showreg)
	{
		flashmessage("", 15, 60, -1, 0);
		showreg = FALSE;
	}
	DialogStr(2, "");
	DialogStr(3, "");
	ForeColor(blackColor);
	BackColor(whiteColor);
	DrawDialog(background);
	MainLoop();
}

/****************************** MainLoop (CODE 12 + 0x0C1E, 52B) *****************************/
/* Installs the main menu bar and runs the top-level event dispatch loop forever */
void MainLoop(void)
{
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	FlushEvents(everyEvent, 0);
	for (;;) HandleEvent();
}

/****************************** HandleEvent (CODE 12 + 0x0C52, 506B) *************************/
/* Top-level title screen event loop: Caps Lock, dialog events, disk mount, menus & Cmd-keys */
void HandleEvent(void)
{
	WindowPtr whichWindow;

	for (;;)
	{
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
		SystemTask();
		GetNextEvent(everyEvent, &gTheEvent);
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
							CompactMem(0);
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
}

/****************************** showgold (CODE 12 + 0x0E4C, 170B) ****************************/
/* Redraws active character's gold and the clamped party gold pool in the shop window */
void showgold(void)
{
	SetPort(gshop);
	TextSize(16);
	RGBForeColor(&shopcolor);
	RGBBackColor(&greycolor);
	if (moneypool[0] < 1) moneypool[0] = 0;
	if (moneypool[1] < 1) moneypool[1] = 0;
	if (moneypool[2] < 1) moneypool[2] = 0;
	MoveTo(462, 405);
	DrawString("\p          ");
	MoveTo(462, 426);
	DrawString("\p          ");
	MoveTo(462, 405);
	string(characterl.money[0]);
	MoveTo(462, 426);
	NumToString(moneypool[0], tempstr);
	DrawString(tempstr);
	BackColor(whiteColor);
}
