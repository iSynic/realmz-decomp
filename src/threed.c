/* Realmz 3.3 -- threed.c */

/****************************** updatewalls (CODE 10 + 0x5628, 512B) ****************************/
/* Renders the 20x20 2D dungeon wall grid or 3D raycast view into look window */
void updatewalls(long x, long y)
{
	long t, tt;
	Rect srcr, dstr;

	if (Rand(100) < 10) {
		if (!NEW_515_seg14_28A6() && currentscenario > 10) {
			scratch(452);
		}
	}

	if (use3d == 1) {
		if (FrontWindow() != gWindow) {
			UpdateWindow(0);
		} else {
			SetPort(gWindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			SetViewVariables();
			Render();
			SetRect(&srcr, 0, 0, 256, 192);
			SetRect(&dstr, 32 + gHOffset / 2, 30 + gVOffset / 2, 288 + gHOffset / 2, 222 + gVOffset / 2);
			CopyBits((BitMap *)*gBackPix, &thePort->portBits, &srcr, &dstr, srcCopy, 0L);
			updatecompass();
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

/****************************** plotwall (CODE 10 + 0x6006, 124B) ****************************/
/* Composites bit-flagged wall/door tiles from gthePixels onto gbuff2 at box */
short plotwall(short id)
{
	register char t;
	char stop = 7;

	if (!editon) {
		if (BitTst(&id, 8)) return (0);
	} else {
		stop += 5;
	}

	for (t = 0; t < stop; t++) {
		if (BitTst(&id, 15 - t))
			CopyBits(*gthePixels, *gbuff2, &tiny[t], &box, 36, 0L);
	}
	return (0);
}

/****************************** threed (CODE 10 + 0x6082, 3766B) ****************************/
/* Main 2D/3D dungeon exploration event loop handling movement, walls, and controls */
short threed(id, gox, goy, dir)
long id;
short gox, goy;
char dir;
{
	long checktime;
	short wall, curs_id = 0, old_curs = 20;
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

		if (StillDown()) {
			delay(10);
			GetMouse(&point);
			if (StillDown())
				goto doitagainsam;
		}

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

	doitagainsam:
		if (!suspended) {
			if (!PtInRect(point, &backrect)) {
				SetCCursor(sword);
				lastdir = old_curs = 20;
				curs_id = 0;
			} else if (use3d == 1) {
				curs_id = 128;
				itemRect = threed_up_8r1;
				if (PtInRect(point, &itemRect)) curs_id = 165;
				itemRect = threed_down_8r1;
				if (PtInRect(point, &itemRect)) curs_id = 166;
				itemRect = threed_left_8r1;
				if (PtInRect(point, &itemRect)) curs_id = 167;
				itemRect = threed_right_8r1;
				if (PtInRect(point, &itemRect)) curs_id = 168;
				if (curs_id != old_curs) {
					old_curs = curs_id;
					dir_cursor = GetCCursor(curs_id);
					if (dir_cursor) {
						SetCCursor(dir_cursor);
						DisposCCursor(dir_cursor);
					}
				}
			} else {
				curs_id = 142;
				if ((point.v <= point.h) && (point.h <= 320 + gHOffset / 2 - point.v)) curs_id = 139;
				if ((point.h <= point.v) && (point.v <= 320 + gHOffset / 2 - point.h)) curs_id = 141;
				if ((320 + gVOffset / 2 - point.h <= point.v) && (point.h <= point.v)) curs_id = 145;
				if ((320 + gVOffset / 2 - point.v <= point.h) && (point.v <= point.h)) curs_id = 143;
				if (curs_id != old_curs) {
					old_curs = curs_id;
					dir_cursor = GetCCursor(curs_id);
					if (dir_cursor) {
						SetCCursor(dir_cursor);
						DisposCCursor(dir_cursor);
					}
				}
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
					compactheap();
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
			if ((curs_id > 20) && (curs_id != 128) && (curs_id != 142)) {
				stepdx = stepdy = 0;
				gCurCtrl = 0L;
				switch (curs_id) {
				case 165:
					reRender = forward = TRUE;
					switch (head) {
					case 1: stepdy = -1; break;
					case 2: stepdx = 1; break;
					case 3: stepdy = 1; break;
					case 4: stepdx = -1; break;
					}
					break;
				case 166:
					reRender = TRUE;
					switch (head) {
					case 1: stepdy = 1; break;
					case 2: stepdx = -1; break;
					case 3: stepdy = -1; break;
					case 4: stepdx = 1; break;
					}
					break;
				case 167:
					head--;
					reRender = TRUE;
					break;
				case 168:
					head++;
					reRender = TRUE;
					break;
				case 139:
					head = 1;
					stepdy = -1;
					reRender = forward = TRUE;
					break;
				case 145:
					head = 3;
					stepdy = 1;
					reRender = forward = TRUE;
					break;
				case 141:
					head = 4;
					stepdx = -1;
					reRender = forward = TRUE;
					break;
				case 143:
					head = 2;
					stepdx = 1;
					reRender = forward = TRUE;
					break;
				}
				if (head > 4) head = 1;
				if (head < 1) head = 4;
				goto makemove;
			}
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
			case inMenuBar:
				compactheap();
				menuChoice = MenuSelect(gTheEvent.where);
			gomenu:
				HandleMenuChoice(0);
				skiptime = TRUE;
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				SetPort(mainwin);
				if (revertgame) return (0);
				if (!indung) return (0);
				goto update;

			case inSysWindow:
				SystemClick(&gTheEvent, whichWindow);
				break;

			case inContent:
				point = gTheEvent.where;
				GlobalToLocal(&point);
				if (PtInRect(point, &backrect)) {
					break;
				} else {
					thePart = FindControl(point, mainwin, &gCurCtrl);
					rep = FALSE;
				goback:
					rep = buttonchoice204(rep);
					if (revertgame) return (0);
					if ((gCurCtrl == tradebut) && (charnum)) seg17_220(FALSE);
					if (gCurCtrl == shopbut) seg17_220(FALSE);
					if (gCurCtrl == itemsbut) seg17_220(FALSE);
					if (gCurCtrl == swapbut) seg17_220(FALSE);
					if (!indung) return (0);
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
				if (revertgame) return (0);
				if (!indung) return (0);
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
				if (Rand(100) < 50) sound(10121);
				else sound(10123);
			} else {
			check1:
				if (!skiptime) timeclick(1, 1);
				if (revertgame) return (0);
				if (!indung) return (0);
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
				if (newland(floorx, floory, 0, 0, 0)) {
					if (revertgame) return (0);
					if (!indung) return (0);
					stepdx = -stepdx;
					stepdy = -stepdy;
					if (needdungeonupdate) seg17_220(FALSE);
					goto makemove;
				}
				if (revertgame) return (0);
				if (needdungeonupdate) seg17_220(FALSE);
				if (!indung) return (0);
			}
			if (goodkey) goto update;
			break;
		}
	}
	return (0);
}
