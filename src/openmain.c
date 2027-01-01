/* Realmz 3.3 -- openmain.c */

/**************************** openmain (CODE 12 + 0x17CC, 888B) ******************************/
/* Changed in 3.3: BackPixPat(base), autoone[0..5] controls (190..195), EraseRect on windows */
void openmain(short mode, short dostart)
{
	EnableItem(gBeast, 0);
	if (!mode)
	{
		if (mainwin != 0L) { DisposeWindow(mainwin); mainwin = 0L; }
		if (gWindow != 0L) { DisposeWindow(gWindow); gWindow = 0L; }
		if (look != 0L) { DisposeWindow(look); look = 0L; }
		mainwin = GetNewCWindow(128, 0L, 0L);
		if (!screensize) SizeWindow(mainwin, 640, 460, FALSE);
		MoveWindow(mainwin, GlobalLeft, GlobalTop, FALSE);
		SetPort(mainwin);
		BackPixPat(base);
		EraseRect(&thePort->portRect);
		TextMode(1);
		TextFace(bold);
		TextSize(18);
		TextFont(font);

		rest = GetNewControl(160, mainwin);
		MoveControl(rest, (**rest).contrlRect.left + gHOffset, (**rest).contrlRect.top + gVOffset);
		search = GetNewControl(142, mainwin);
		MoveControl(search, (**search).contrlRect.left + gHOffset, (**search).contrlRect.top + gVOffset);
		movelook = GetNewControl(screensize ? 1001 : 1000, mainwin);
		swapbut = GetNewControl(157, mainwin);
		MoveControl(swapbut, (**swapbut).contrlRect.left + gHOffset, (**swapbut).contrlRect.top + gVOffset);
		campbut = GetNewControl(154, mainwin);
		MoveControl(campbut, (**campbut).contrlRect.left + gHOffset, (**campbut).contrlRect.top + gVOffset);
		itemsbut = GetNewControl(155, mainwin);
		MoveControl(itemsbut, (**itemsbut).contrlRect.left + gHOffset, (**itemsbut).contrlRect.top + gVOffset);
		tradebut = GetNewControl(156, mainwin);
		MoveControl(tradebut, (**tradebut).contrlRect.left + gHOffset, (**tradebut).contrlRect.top + gVOffset);
		barbut = GetNewControl(172, mainwin);
		MoveControl(barbut, (**barbut).contrlRect.left + gHOffset, (**barbut).contrlRect.top + gVOffset);
		shopbut = GetNewControl(158, mainwin);
		MoveControl(shopbut, (**shopbut).contrlRect.left + gHOffset, (**shopbut).contrlRect.top + gVOffset);
		viewspellsbut = GetNewControl(451, mainwin);
		MoveControl(viewspellsbut, (**viewspellsbut).contrlRect.left + gHOffset, (**viewspellsbut).contrlRect.top + gVOffset);
		castspellsbut = GetNewControl(450, mainwin);
		MoveControl(castspellsbut, (**castspellsbut).contrlRect.left + gHOffset, (**castspellsbut).contrlRect.top + gVOffset);
		overviewbut = GetNewControl(159, mainwin);
		MoveControl(overviewbut, (**overviewbut).contrlRect.left + gHOffset, (**overviewbut).contrlRect.top + gVOffset);
		charmainbut = GetNewControl(500, mainwin);
		MoveControl(charmainbut, (**charmainbut).contrlRect.left + gHOffset, (**charmainbut).contrlRect.top);
		attacks = GetNewControl(166, mainwin);
		MoveControl(attacks, (**attacks).contrlRect.left, (**attacks).contrlRect.top + gVOffset);
		monsterbut = GetNewControl(167, mainwin);
		MoveControl(monsterbut, (**monsterbut).contrlRect.left, (**monsterbut).contrlRect.top + gVOffset);
		combatitem = GetNewControl(149, mainwin);
		MoveControl(combatitem, (**combatitem).contrlRect.left, (**combatitem).contrlRect.top + gVOffset);
		showitems = GetNewControl(164, mainwin);
		MoveControl(showitems, (**showitems).contrlRect.left, (**showitems).contrlRect.top + gVOffset);
		condition = GetNewControl(165, mainwin);
		MoveControl(condition, (**condition).contrlRect.left, (**condition).contrlRect.top + gVOffset);
		showitembut = GetNewControl(168, mainwin);
		MoveControl(showitembut, (**showitembut).contrlRect.left + gHOffset, (**showitembut).contrlRect.top + gVOffset);
		torch = GetNewControl(175, mainwin);
		MoveControl(torch, (**torch).contrlRect.left + gHOffset, (**torch).contrlRect.top + gVOffset);
		turn = GetNewControl(147, mainwin);
		MoveControl(turn, (**turn).contrlRect.left + gHOffset, (**turn).contrlRect.top + gVOffset);
		showconditionbut = GetNewControl(169, mainwin);
		MoveControl(showconditionbut, (**showconditionbut).contrlRect.left + gHOffset, (**showconditionbut).contrlRect.top + gVOffset);
		melee = GetNewControl(177, mainwin);
		MoveControl(melee, (**melee).contrlRect.left, (**melee).contrlRect.top + gVOffset);
		for (t = 0; t < 6; t++) {
			autoone[t] = GetNewControl(190 + t, mainwin);
			MoveControl(autoone[t], (**autoone[t]).contrlRect.left + gHOffset, (**autoone[t]).contrlRect.top);
		}

		gWindow = GetNewCWindow(131, 0L, 0L);
		if (!screensize) SizeWindow(gWindow, 320, 320, FALSE);
		MoveWindow(gWindow, GlobalLeft, GlobalTop, FALSE);
		look = GetNewCWindow(131, 0L, 0L);
		if (!screensize) SizeWindow(look, 320, 320, FALSE);
		MoveWindow(look, GlobalLeft, GlobalTop, FALSE);
		ShowWindow(mainwin);
		ShowWindow(gWindow);
		ShowWindow(look);
		BringToFront(mainwin);
		BringToFront(look);
		BringToFront(gWindow);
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
	if (dostart && globalmacro[0])
	{
		updatemain(0, -1);
		newland(0L, 0L, 1, globalmacro[0], 0);
	}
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
			threed(-1L, 0, 0, 0);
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
