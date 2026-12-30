/* Realmz 2.0.4 -- openmain.c */

/**************************** openmain (CODE 12 + 0x1206, 762B) ******************************/
/* Opens main gameplay windows (screen, 3D gWindow, 2D look) and controls, starts mainloop2 */
void openmain(short mode)
{
	EnableItem(gBeast, 0);
	if (!mode)
	{
		mainwin = GetNewCWindow(128, 0L, 0L);
		MoveWindow(mainwin, GlobalLeft, GlobalTop, FALSE);
		SetPort(mainwin);
		TextMode(1);
		TextFace(bold);
		TextSize(18);
		TextFont(font);

		rest = GetNewControl(160, mainwin);
		search = GetNewControl(142, mainwin);
		movelook = GetNewControl(1000, mainwin);
		swapbut = GetNewControl(157, mainwin);
		campbut = GetNewControl(154, mainwin);
		itemsbut = GetNewControl(155, mainwin);
		tradebut = GetNewControl(156, mainwin);
		barbut = GetNewControl(172, mainwin);
		shopbut = GetNewControl(158, mainwin);
		viewspellsbut = GetNewControl(451, mainwin);
		castspellsbut = GetNewControl(450, mainwin);
		overviewbut = GetNewControl(159, mainwin);
		charmainbut = GetNewControl(500, mainwin);
		attacks = GetNewControl(166, mainwin);
		monsterbut = GetNewControl(167, mainwin);
		combatitem = GetNewControl(149, mainwin);
		showitems = GetNewControl(164, mainwin);
		condition = GetNewControl(165, mainwin);
		showitembut = GetNewControl(168, mainwin);
		torch = GetNewControl(175, mainwin);
		turn = GetNewControl(147, mainwin);
		showconditionbut = GetNewControl(169, mainwin);
		melee = GetNewControl(177, mainwin);

		gWindow = GetNewCWindow(131, 0L, 0L);
		MoveWindow(gWindow, GlobalLeft, GlobalTop, FALSE);
		look = GetNewCWindow(131, 0L, 0L);
		MoveWindow(look, GlobalLeft, GlobalTop, FALSE);
		ShowWindow(mainwin);
		ShowWindow(gWindow);
		ShowWindow(look);
		BringToFront(mainwin);
		BringToFront(gWindow);
		BringToFront(look);
	}

	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	PenMode(2);
	PenSize(2, 2);
	TextFace(bold);
	TextSize(12);
	if (!mode)
	{
		DisposDialog(background);
		background = 0L;
	}
	DrawMenuBar();
	mainloop2(FALSE);
}

/**************************** mainloop2 (CODE 12 + 0x1500, 1098B) ****************************/
/* Active gameplay event loop: dungeon handoff, cursor tracking, menus, controls, and keys */
void mainloop2(mode)
char mode;
{
	WindowPtr whichWindow;
	char reply;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	for (;;)
	{
	restart:
		if (indung)
		{
			updatemain(1, 0);
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
#ifdef REALMZ_UNIFIED_BUILD
			threed(-1L, 0, 0, 0);
#else
			threed(-1L, 0L, 0L);
#endif
			saveback();
			mode = -1;
			if (revertgame)
			{
				revertgame = FALSE;
				goto restart;
			}
		}

		updatemain(0, mode);
		FlushEvents(everyEvent, 0);

		for (;;)
		{
		nextev:
			if (!suspended)
			{
				GetMouse(&point);
				if (!PtInRect(point, &backrect))
				{
					SetCCursor(sword);
					lastdir = 20;
				}
				else
				{
					updatearrow(1);
				}
			}

			lastkey = 0;
			if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
			tickcheck();
			SystemTask();
			GetNextEvent(everyEvent, &gTheEvent);

			if (IsDialogEvent(&gTheEvent))
			{
				DialogSelect(&gTheEvent, &dummyDialog, &itemHit);
				if (gTheEvent.what == keyDown) goto dokey2;
				goto nextev;
			}

			switch (gTheEvent.what)
			{
				case updateEvt:
					BeginUpdate(look);
					EndUpdate(look);
					BeginUpdate(gWindow);
					EndUpdate(gWindow);
					BeginUpdate(mainwin);
					EndUpdate(mainwin);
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
							suspended = 0;
							updatemain(0, 0);
							FlushEvents(everyEvent, 0);
						}
						else
						{
							suspended = 1;
						}
					}
					break;
				case mouseDown:
					thePart = FindWindow(gTheEvent.where, &whichWindow);
					switch (thePart)
					{
						case inMenuBar:
							CompactMem(0);
							menuChoice = MenuSelect(gTheEvent.where);
							DoMenu();
							gCurCtrl = 0L;
							if (revertgame)
							{
								revertgame = FALSE;
								goto restart;
							}
							break;
						case inContent:
							point = gTheEvent.where;
							GlobalToLocal(&point);
#ifdef REALMZ_UNIFIED_BUILD
							thePart = FindControl(point, mainwin, &gCurCtrl);
#else
							thePart = FindControl(gTheEvent.where, mainwin, &gCurCtrl);
#endif
							FlushEvents(everyEvent, 0);
							reply = 0;
							for (;;)
							{
								reply = buttonchoice(reply);
								if (revertgame)
								{
									revertgame = FALSE;
									goto restart;
								}
								if (reply >= 0) break;
								if (reply == -2)
								{
									if (canshop) gCurCtrl = shopbut;
									else gCurCtrl = tradebut;
								}
								else if (reply == -1)
								{
									gCurCtrl = itemsbut;
								}
								else if (reply == -3)
								{
									updatemain(0, -1);
									break;
								}
							}
							break;
					}
					break;
				case keyDown:
				case autoKey:
				dokey2:
					if (BitAnd(gTheEvent.modifiers, cmdKey))
					{
						commandkey = BitAnd(gTheEvent.message, charCodeMask);
						menuChoice = MenuKey(commandkey);
						DoMenu();
						gCurCtrl = 0L;
						if (revertgame)
						{
							revertgame = FALSE;
							goto restart;
						}
					}
					else
					{
						lastkey = (short)gTheEvent.message;
						gCurCtrl = 0L;
						checkkeypad();
					}
					reply = 0;
					for (;;)
					{
						reply = buttonchoice(reply);
						if (revertgame)
						{
							revertgame = FALSE;
							goto restart;
						}
						if (reply >= 0) break;
						if (reply == -2)
						{
							if (canshop) gCurCtrl = shopbut;
							else gCurCtrl = tradebut;
						}
						else if (reply == -1)
						{
							gCurCtrl = itemsbut;
						}
						else if (reply == -3)
						{
							updatemain(0, -1);
							break;
						}
					}
					break;
			}
		}
	}
}

/****************************** updatemain (CODE 12 + 0x194A, 202B) **************************/
/* Restores main menu bar, redraws party panel or cached backdrop, and bottom HUD */
void updatemain(a, b)
char a;
char b;
{
	Rect r;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	SetPort(mainwin);
	TextFont(font);
	if (!b || needupdate) drawparty(0);
	else
	{
		restoreback();
		updatepartyselect();
	}
	if (!incombat204)
	{
		if (!a) centerpict_2(0);
		updatefat(1, 0, 0);
		r.top = 321;
		r.left = 0;
		r.bottom = 460;
		r.right = 640;
		DrawPicture(gMainPic, &r);
		updatetorch();
		tickcheck();
		updatecontrols(charselectnew);
#ifdef REALMZ_UNIFIED_BUILD
		timeclick(0L, FALSE);
#else
		timeclick(0L);
#endif
		if (revertgame) return;
	}
	SetPort(mainwin);
}
