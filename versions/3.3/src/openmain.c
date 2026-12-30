/* Realmz 3.3 -- openmain.c */

/**************************** openmain (CODE 12 + 0x17CC, 888B) ******************************/
/* Changed in 3.3: BackPixPat(base), autoone[0..5] controls (190..195), EraseRect on windows */
void openmain(short mode)
{
	EnableItem(gBeast, 0);
	if (!mode)
	{
		mainwin = GetNewCWindow(128, 0L, 0L);
		MoveWindow(mainwin, GlobalLeft, GlobalTop, FALSE);
		SetPort(mainwin);
		BackPixPat(base);
		EraseRect(&thePort->portRect);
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
		for (t = 0; t < 6; t++)
			autoone[t] = GetNewControl(190 + t, mainwin);

		gWindow = GetNewCWindow(131, 0L, 0L);
		MoveWindow(gWindow, GlobalLeft, GlobalTop, FALSE);
		look = GetNewCWindow(131, 0L, 0L);
		MoveWindow(look, GlobalLeft, GlobalTop, FALSE);
		ShowWindow(mainwin);
		EraseRect(&mainwin->portRect);
		ShowWindow(gWindow);
		EraseRect(&gWindow->portRect);
		ShowWindow(look);
		EraseRect(&look->portRect);
		BringToFront(mainwin);
		BringToFront(gWindow);
		BringToFront(look);
	}

	SetPort(look);
	BackPixPat(base);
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

/**************************** mainloop2 (CODE 12 + 0x1B44, 1146B) ****************************/
/* Changed in 3.3: BackPixPat(base) before threed, checkkeypad(0/1) with cmdKey guard */
void mainloop2(mode)
char mode;
{
	WindowPtr whichWindow;
	long unused;
	register char reply = 0;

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
			BackPixPat(base);
			ForeColor(blackColor);
			BackColor(whiteColor);
#ifdef REALMZ_UNIFIED_BUILD
			threed(-1L, 0, 0, 0);
#else
			threed(-1L, 0, 0L);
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
							compactResult = CompactMem(0);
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
							compactResult = CompactMem(0);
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
							SetPort(mainwin);
							point = gTheEvent.where;
							GlobalToLocal(&point);
							thePart = FindControl(point, mainwin, &gCurCtrl);
							FlushEvents(everyEvent, 0);
							if (!gCurCtrl) break;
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
						lastkey = (short)gTheEvent.message;
						checkkeypad(1);
						if (!macro)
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
					}
					else
					{
						lastkey = (short)gTheEvent.message;
						gCurCtrl = 0L;
						checkkeypad(0);
						checkkeypad(1);
					}
					if (!gCurCtrl) break;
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
