/* Realmz 1.2.2 -- openmain.c */

/**************************** openmain (CODE 15 + 0x0D6C, 656B) ******************************/
/* Opens the main gameplay screen, loads all 23 action/combat controls, and starts mainloop2 */
void openmain(void)
{
	EnableItem(gBeast, 0);
	mainwin = GetNewCWindow(128, 0L, 0L);
	SetPort(mainwin);
	TextMode(1);
	TextFace(bold);
	TextSize(18);
	TextFont(font);
	gMainPic1 = GetPicture(160);
	gMainPic2 = GetPicture(176);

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

	look = GetNewCWindow(131, 0L, 0L);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	PenMode(2);
	PenSize(2, 2);
	TextFace(bold);
	TextSize(12);
	BringToFront(mainwin);
	BringToFront(look);
	DisposDialog(background);
	background = 0L;
	DrawMenuBar();
	mainloop2(FALSE);
}

/**************************** mainloop2 (CODE 15 + 0x0FFC, 616B) *****************************/
/* Active gameplay event loop: cursor tracking, menu commands, control clicks, and key input */
void mainloop2(mode)
char mode;
{
	WindowPtr whichWindow;
	long ch;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	if (indung)
	{
		updatemain(TRUE, FALSE);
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
	}

	updatemain(FALSE, mode);
	FlushEvents(everyEvent, 0);

	for (;;)
	{
		if (!suspended)
		{
			GetMouse(&point);
			if (!PtInRect(point, &backrect))
			{
				SetCCursor(sword);
				lastdir = 20;
			}
			else
				checkcursor(1);
		}

		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		tickcheck();
		if (BitAnd(gTheEvent.modifiers, alphaLock))
			checkcaps(21);

		lastkey = 0;
		switch (gTheEvent.what)
		{
		case osEvt:
			if ((gTheEvent.message >> 24) == 1)
			{
				if (suspended)
				{
					sound(20003);
					suspended = FALSE;
					updatemain(FALSE, FALSE);
					FlushEvents(everyEvent, 0);
				}
				else
					suspended = TRUE;
			}
			break;

		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart)
			{
			case inMenuBar:
				menuChoice = MenuSelect(gTheEvent.where);
				DoMenu(0);
				break;
			case inContent:
				point = gTheEvent.where;
				GlobalToLocal(&point);
				thePart = FindControl(point, mainwin, &gCurCtrl);
				FlushEvents(everyEvent, 0);
				buttonchoice();
				break;
			}
			break;

		case keyDown:
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				ch = BitAnd(gTheEvent.message, charCodeMask);
				menuChoice = MenuKey((char)ch);
				DoMenu(0);
			}
		case autoKey:
			lastkey = (short)gTheEvent.message;
			gCurCtrl = 0L;
			checkkeypad();
			buttonchoice();
			break;
		}
	}
}
