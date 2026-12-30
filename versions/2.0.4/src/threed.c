/* Realmz 2.0.4 -- threed.c */

/****************************** updatewalls (CODE 10 + 0x5628, 512B) ****************************/
/* Renders the 20x20 2D dungeon wall grid or 3D raycast view into look window */
#ifdef REALMZ_UNIFIED_BUILD
void updatewalls(x, y)
long x;
long y;
#else
void updatewalls(long x, long y)
#endif
{
	long t, tt;
	Rect srcr, dstr;

	if (use3d == 1) {
		if (dung3d_mode == 0) {
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			seg17_221();
			seg17_222();
			SetRect(&srcr, 0, 0, 256, 192);
			SetRect(&dstr, 32, 30, 288, 222);
			CopyBits(*gbuff3d, &thePort->portBits, &srcr, &dstr, 0, 0L);
			seg17_219();
		} else {
			seg17_220(0);
		}
	} else {
		SetPort(look);
		if (FrontWindow() != look)
			SelectWindow(look);
		CopyBits(*gthePixels, *gbuff2, &tiny[15], &backrect, 0, 0L);

		box.top = -16;
		box.bottom = 0;

		for (t = y; t < y + 20; t++) {
			box.top += 16;
			box.bottom += 16;
			box.left = -16;
			box.right = 0;
			for (tt = x; tt < x + 20; tt++) {
				box.left += 16;
				box.right += 16;
				if ((t > -1) && (t < 90) && (tt > -1) && (tt < 90))
					plotwall(field[t][tt]);
			}
		}

		if (!editon) {
			box.top = box.left = 160;
			box.right = box.bottom = 176;
			CopyBits(*gthePixels, *gbuff2, &tiny[head + 15], &box, 36, 0L);
		}

		CopyBits(*gbuff2, &thePort->portBits, &backrect, &backrect, 0, 0L);
	}
	xy(0);
}

/****************************** plotwall (CODE 10 + 0x5828, 120B) ****************************/
/* Composites bit-flagged wall/door tiles from gthePixels onto gbuff2 at box */
void plotwall(short id)
{
	register char t;
	char stop = 7;

	if (!editon) {
		if (BitTst(&id, 8)) return;
	} else {
		stop += 5;
	}

	for (t = 0; t < stop; t++) {
		if (BitTst(&id, 15 - t))
			CopyBits(*gthePixels, *gbuff2, &tiny[t], &box, 36, 0L);
	}
}

/****************************** threed (CODE 10 + 0x58A0, 3036B) ****************************/
/* Main 2D/3D dungeon exploration event loop handling movement, walls, and controls */
void threed(id, gox, goy, dir)
long id;
short gox, goy;
char dir;
{
	long checktime;
	short wall;
	Boolean forward = FALSE, skiptime = TRUE;
	Boolean bringbacktag, goodkey;
	char rep = FALSE;
	WindowPtr whichWindow;

	editon = bringbacktag = needdungeonupdate = 0;
	indung = TRUE;
	seg17_220(FALSE);

	if (id >= 0) {
		loadland(id, TRUE);
		curdir = 0;
		lastdir = -1;
		floorx = gox;
		floory = goy;
		head = dir;
	}

update:
	for (t = -1; t < 2; t++) {
		for (tt = -1; tt < 2; tt++) {
			BitClr(&field[t + floory][tt + floorx], 8);
		}
	}

move:
	checktime = TickCount();
	updatewalls(floorx - 10, floory - 10);

	if (!skiptime) {
		if (checkforsecret(FALSE))
			updatewalls(floorx - 10, floory - 10);
	}

	if (bringbacktag) goto bringback;

	if (!skiptime) sound(10118);

	for (;;) {
	startover:
		key = goodkey = skiptime = forward = 0;

		if (BitAnd(gTheEvent.modifiers, alphaLock))
			warn(21);

		SystemTask();
		GetNextEvent(everyEvent, &gTheEvent);

		if (IsDialogEvent(&gTheEvent)) {
			DialogSelect(&gTheEvent, &dummy, &itemHit);
			continue;
		}

		point = gTheEvent.where;
		GlobalToLocal(&point);

		if (!suspended) {
			if (!PtInRect(point, &backrect)) {
				SetCCursor(sword);
				lastdir = 20;
			} else {
				SetCCursor(nokeys);
			}
		}

		tickcheck();

		switch (gTheEvent.what) {
		case updateEvt:
			BeginUpdate(mainwin);
			EndUpdate(mainwin);
			BeginUpdate(look);
			EndUpdate(look);
			BeginUpdate(gWindow);
			EndUpdate(gWindow);
			break;

		case 15:
			if ((gTheEvent.message >> 24) == 1) {
				if (suspended) {
#ifdef REALMZ_UNIFIED_BUILD
					CompactMem(0);
#else
					compactheap();
#endif
					needdungeonupdate = TRUE;
					suspended = FALSE;
					updatemain(FALSE, 0);
					FlushEvents(everyEvent, 0);
				} else {
					suspended = TRUE;
				}
			}
			break;

		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
			case inMenuBar:
#ifdef REALMZ_UNIFIED_BUILD
				CompactMem(0);
#else
				compactheap();
#endif
				menuChoice = MenuSelect(gTheEvent.where);
			gomenu:
				HandleMenuChoice(0);
				skiptime = TRUE;
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				SetPort(mainwin);
				if (revertgame) return;
				if (!indung) return;
				goto update;

			case inSysWindow:
				SystemClick(&gTheEvent, whichWindow);
				break;

			case inContent:
				point = gTheEvent.where;
				GlobalToLocal(&point);
				if (PtInRect(point, &backrect)) {
					warn(94);
				} else {
					thePart = FindControl(point, mainwin, &gCurCtrl);
					rep = FALSE;
				goback:
					rep = buttonchoice204(rep);
					if (revertgame) return;
					if ((gCurCtrl == tradebut) && (charnum)) seg17_220(FALSE);
					if (gCurCtrl == shopbut) seg17_220(FALSE);
					if (gCurCtrl == itemsbut) seg17_220(FALSE);
					if (gCurCtrl == swapbut) seg17_220(FALSE);
					if (!indung) return;
					switch (rep) {
					case -2:
						if (shopavail) gCurCtrl = shopbut;
						else gCurCtrl = tradebut;
						goto goback;
					case -1:
						gCurCtrl = itemsbut;
						goto goback;
					case -3:
						updatemain(FALSE, -1);
						break;
					}
					FlushEvents(everyEvent, 0);
					skiptime = TRUE;
					SetPort(look);
					ForeColor(blackColor);
					BackColor(whiteColor);
					SetPort(mainwin);
					goto update;
				}
				break;
			}
			break;

		case autoKey:
		case keyDown:
			ObscureCursor();
			key = gTheEvent.message;
			FlushEvents(everyEvent, 0);
			if (BitAnd(gTheEvent.modifiers, cmdKey)) {
				commandkey = BitAnd(gTheEvent.message, charCodeMask);
				menuChoice = MenuKey(commandkey);
				goto gomenu;
			}
			stepdx = stepdy = 0;
			gCurCtrl = 0L;

			switch (key) {
			case 0x3120:
				if ((multiview) || (partycondition[4])) {
					use3d *= -1;
					if (use3d == 1) {
						seg17_220(FALSE);
						goto startover;
					} else {
						SelectWindow(look);
					}
				} else {
					warn(95);
					updatewalls(floorx - 10, floory - 10);
				}
				goto update;

			case 0x2370:
				if ((!inspell) && (checkfortype(charselectnew, 13, TRUE)))
					gCurCtrl = viewspellsbut;
				break;
			case 0x286b:
				if ((!inspell) && (checkfortype(charselectnew, 13, TRUE))) {
					if ((incamp) && (c[charselectnew].stamina > 0))
						gCurCtrl = overviewbut;
				}
				break;
			case 0x0863:
				gCurCtrl = campbut;
				break;
			case 0x2269:
				gCurCtrl = itemsbut;
				break;
			case 0x2e6d:
				gCurCtrl = swapbut;
				break;
			case 0x0173:
				gCurCtrl = castspellsbut;
				break;
			case 0x1174:
				if (charnum) gCurCtrl = tradebut;
				break;
			case 0x0468:
				gCurCtrl = barbut;
				break;
			case 0x0f72:
				if (incamp == TRUE) gCurCtrl = rest;
				break;
			case 0x0e65:
				if ((!incamp) && (!shopavail) && (!templeavail))
					gCurCtrl = shopbut;
				break;
			case 0x0061:
				if (!incamp) gCurCtrl = overviewbut;
				break;
			case 0x0567:
				if ((!incamp) && ((shopavail) || (templeavail)))
					gCurCtrl = shopbut;
				break;

			case 0x5b38:
			case 0x7e1e:
				reRender = forward = TRUE;
				switch (head) {
				case 1: stepdy = -1; break;
				case 2: stepdx = 1; break;
				case 3: stepdy = 1; break;
				case 4: stepdx = -1; break;
				}
				break;

			case 0x5432:
			case 0x7d1f:
				reRender = TRUE;
				switch (head) {
				case 1: stepdy = 1; break;
				case 2: stepdx = -1; break;
				case 3: stepdy = -1; break;
				case 4: stepdx = 1; break;
				}
				break;

			case 0x5836:
			case 0x7c1d:
				head++;
				reRender = TRUE;
				break;

			case 0x5634:
			case 0x7b1c:
				head--;
				reRender = TRUE;
				break;
			}

			if (head > 4) head = 1;
			if (head < 1) head = 4;
			if (gCurCtrl != 0L) goto goback;

		makemove:
			if ((!stepdx) && (!stepdy)) goto update;
			if (fat > 134) {
				warn(54);
				goto startover;
			}
			check_067_seg03();
			goodkey = TRUE;
			if ((incamp) || (templeavail) || (shopavail)) {
				incamp = templeavail = shopavail = inshop = currentlog = 0;
				updatecontrols();
				if (!skiptime) timeclick(2, 1);
				if (revertgame) return;
				if (!indung) return;
			}
			wall = field[floory + stepdy][floorx + stepdx];
			if ((wall) && (!BitTst(&wall, 14)) && (!BitTst(&wall, 13))) {
				if ((BitTst(&wall, 8 - head)) && (forward)) {
					sound(85);
					BitSet(&field[floory + stepdy][floorx + stepdx], 9);
					goto check1;
				}
				if (BitAnd(wall, 3840)) {
					flashmessage("\pSomething prevents you from passing through in that direction.", 30, 375, 0, 5000);
				}
				if ((BitTst(&wall, 10)) || (BitTst(&wall, 3))) goto check1;
				if (!BitTst(&wall, 15)) goto check1;
				sound(10121);
			} else {
			check1:
				if (!skiptime) timeclick(1, 1);
				if (revertgame) return;
				if (!indung) return;
				if (BitAnd(wall, 6)) {
					if ((!BitTst(&wall, 2)) && (Rand(10) < 4))
						sound(134);
				}
				floorx += stepdx;
				floory += stepdy;
			}

			while (TickCount() < checktime + 15) ;
			key = 0;
			if (BitTst(&wall, 3)) {
				bringbacktag = TRUE;
				goto move;
			bringback:
				bringbacktag = FALSE;
				if (newland(floorx, floory, 0, 0)) {
					if (revertgame) return;
					if (!indung) return;
					stepdx = -stepdx;
					stepdy = -stepdy;
					if (needdungeonupdate) seg17_220(FALSE);
					goto makemove;
				}
				if (revertgame) return;
				if (needdungeonupdate) seg17_220(FALSE);
				if (!indung) return;
			}
			if (goodkey) goto update;
			break;
		}
	}
}
