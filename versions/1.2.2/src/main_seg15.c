/* Realmz 1.2.2 -- main_seg15.c */
/****************************** main (CODE 15 + 0x0836, 106B) ********************************/
/* Program entry point: initializes Toolbox, volume, registration flash, and enters MainLoop */
void realmz_main(void)
{
	ToolBoxInit();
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
	MainLoop();
}

/****************************** MainLoop (CODE 15 + 0x08A0, 50B) *****************************/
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

/****************************** HandleEvent (CODE 15 + 0x08D4, 318B) *************************/
/* Processes one WaitNextEvent: Caps Lock warning, suspend/resume, menu bar, and Cmd-keys */
void HandleEvent(void)
{
	WindowPtr whichWindow;

	WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
	tickcheck();
	if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
	switch (gTheEvent.what) {
		case 15: /* osEvt: MultiFinder suspend/resume notification */
			if ((gTheEvent.message >> 24) == 1) {
				if (suspended) {
					sound(20003);
					SetPort(background);
					BackColor(blackColor);
					suspended = 0;
					DrawDialog(background);
					TextFont(font);
					FlushEvents(everyEvent, 0);
				} else {
					suspended = 1;
				}
			}
			break;
		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
				case inMenuBar:
					menuChoice = MenuSelect(gTheEvent.where);
					DoMenu(0);
					break;
			}
			break;
		case keyDown:
			if (BitAnd(gTheEvent.modifiers, cmdKey)) {
				commandkey = BitAnd(gTheEvent.message, charCodeMask);
				menuChoice = MenuKey(commandkey);
				DoMenu(0);
			}
			break;
	}
}

/****************************** showgold (CODE 15 + 0x0A12, 122B) ****************************/
/* Redraws active character's gold and the party gold pool in the shop window */
void showgold(void)
{
	SetPort(gshop);
	TextSize(16);
	RGBForeColor(&shopcolor);
	RGBBackColor(&greycolor);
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
