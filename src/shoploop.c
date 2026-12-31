/* Realmz 3.3 -- shoploop.c */

/****************************** shoploop (CODE 9 + 0x1018, 736B) *****************************/
/* Main event loop for the shop/camp exchange window (WIND 129) */
/* Changed in 3.3: folds pending pool_add[] into moneypool[] when flag_5198 is set. */
short shoploop(short mode)
{
	WindowPtr whichWindow;
	short a;

	if (flag_5198) {
		moneypool[0] += pool_add[0];
		moneypool[1] += pool_add[1];
		moneypool[2] += pool_add[2];
		pool_add[0] = pool_add[1] = pool_add[2] = 0;
	}
	if (!mode) openshop(0);
	SetPort(gshop);
	for (;;) {
		switch (didattack) {
			case 1:
				ploticon3(130, buttonrect);
				break;
			case 4:
				itemRect.top = 0;
				itemRect.bottom = 387;
				itemRect.left = 263 + gHOffset / 2;
				itemRect.right = itemRect.left + 114;
				pict(170, itemRect);
				HideControl(ctrl_2146);
				HideControl(ctrl_2142);
				ShowControl(ctrl_2146);
				ShowControl(ctrl_2142);
				break;
		}
		didattack = 0;
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
		SystemTask();
		a = GetNextEvent(everyEvent, &gTheEvent);
		if (IsDialogEvent(&gTheEvent)) {
			a = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
		} else {
			switch (gTheEvent.what) {
				case updateEvt:
					BeginUpdate(gshop);
					EndUpdate(gshop);
					if (mat) {
						BeginUpdate(mat);
						EndUpdate(mat);
					}
					break;
				case mouseDown:
					thePart = FindWindow(gTheEvent.where, &whichWindow);
					switch (thePart) {
						case inMenuBar:
							templong = MaxMem(&templong);
							menuChoice = MenuSelect(gTheEvent.where);
							HiliteMenu(0);
							break;
						case inContent:
							reply = shop_choice(0);
							if (reply) return reply;
							break;
					}
					break;
				case diskEvt:
					if (HiWord(gTheEvent.message) != noErr) {
						SysBeep(0);
						SetPt(&point, 30, 40);
						DIBadMount(point, gTheEvent.message);
					}
					break;
				case keyDown:
					t = gTheEvent.message;
					gCurCtrl = 0L;
					reply = shop_choice(t);
					if (reply) return reply;
					break;
				case osEvt:
					if ((gTheEvent.message >> 24) == 1) {
						if (hide) {
							templong = MaxMem(&templong);
							hide = 0;
							openshop(1);
							FlushEvents(everyEvent, 0);
						} else {
							hide = 1;
						}
					}
					break;
			}
		}
	}
}
