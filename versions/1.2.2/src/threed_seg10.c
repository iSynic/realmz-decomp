/* Realmz 1.2.2 -- threed_seg10.c */

/****************************** threed (CODE 10 + 0x3E40, 1946B) ****************************/
/* Main 2D dungeon exploration event loop handling movement, walls, and controls */
#ifdef REALMZ_UNIFIED_BUILD
short threed(id, gox, goy, dir)
#else
void threed(id, gox, goy, dir)
#endif
long id;
short gox, goy;
char dir;
{
	long checktime;
	short wall;
	Boolean skiptime = TRUE;
	Boolean holddown = FALSE;
	Boolean bringbacktag;
	char moved;
	WindowPtr whichWindow;
	CCrsrHandle curs;

	editon = bringbacktag = 0;
	indung = TRUE;

	if (id >= 0) {
		loadland(id, TRUE);
		curdir = 0;
		lastdir = -1;
		floorx = gox;
		floory = goy;
		head = dir;
	}

update:
	SetPort(mainwin);

	for (;;) {
		for (t = -1; t < 2; t++) {
			for (tt = -1; tt < 2; tt++) {
				BitClr(&field[t + floory][tt + floorx], 8);
			}
		}

		checktime = TickCount();
		updatewalls(floorx - 10, floory - 10);

		if (!skiptime) {
			if (checkforsecret(FALSE))
				updatewalls(floorx - 10, floory - 10);
		}

		if (bringbacktag) goto bringback;

		if (!skiptime) sound(10118);

	startover:
		for (;;) {
			key = moved = skiptime = 0;
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			point = gTheEvent.where;
			GlobalToLocal(&point);

			if (!suspended) {
				if (!PtInRect(point, &backrect)) {
					SetCCursor(sword);
					lastdir = 20;
				} else {
					curdir = 0;
					if (point.v > 152) curdir = 3;
					if (point.v > 168) curdir += 3;
					if (point.h > 158) curdir += 1;
					if (point.h > 168) curdir += 1;
					if (curdir == 0) {
						if (point.v < point.h)
							curdir = 1;
						else
							curdir = 3;
					}
					if (curdir == 2) {
						if (point.h < abs(point.v - 320))
							curdir = 1;
						else
							curdir = 5;
					}
					if (curdir == 6) {
						if (point.h < abs(point.v - 320))
							curdir = 3;
						else
							curdir = 7;
					}
					if (curdir == 8) {
						if (point.v < point.h)
							curdir = 5;
						else
							curdir = 7;
					}
					if (curdir != lastdir) {
						curs = GetCCursor(curdir + 138);
						SetCCursor(curs);
						DisposCCursor(curs);
						lastdir = curdir;
					}
				}
			}

			tickcheck();

			if (BitAnd(gTheEvent.modifiers, alphaLock))
				warn(21);

			if (Button() && holddown)
				goto mousecontent;

			holddown = FALSE;

			switch (gTheEvent.what) {
			case mouseDown:
				thePart = FindWindow(gTheEvent.where, &whichWindow);
				if (thePart == inMenuBar) {
					menuChoice = MenuSelect(gTheEvent.where);
				gomenu:
					HandleMenuChoice(0);
					skiptime = TRUE;
					SetPort(look);
					ForeColor(blackColor);
					BackColor(whiteColor);
					SetPort(mainwin);
					if (!indung) return;
					goto update;
				}
				if (thePart == inContent)
					goto mousecontent;
				break;

			case keyDown:
			case autoKey:
				key = gTheEvent.message;
				FlushEvents(everyEvent, 0);
				if (BitAnd(gTheEvent.modifiers, cmdKey)) {
					commandkey = BitAnd(gTheEvent.message, charCodeMask);
					menuChoice = MenuKey(commandkey);
					goto gomenu;
				}
				switch (key) {
				case 0x5b38:
				case 0x7e1e:
					goto dir_up;
				case 0x5634:
				case 0x7b1c:
					goto dir_left;
				case 0x5836:
				case 0x7c1d:
					goto dir_right;
				case 0x5432:
				case 0x7d1f:
					goto dir_down;
				}
				goto domove;

			case 15:
				if ((gTheEvent.message >> 24) == 1) {
					if (suspended) {
						sound(20003);
						suspended = FALSE;
						updatemain(FALSE, 0);
						FlushEvents(everyEvent, 0);
					} else {
						suspended = TRUE;
					}
				}
				break;
			}
		}

	mousecontent:
		holddown = TRUE;
		point = gTheEvent.where;
		GlobalToLocal(&point);
		if (!PtInRect(point, &backrect)) {
			thePart = FindControl(point, mainwin, &gCurCtrl);
			buttonchoice();
			FlushEvents(everyEvent, 0);
			skiptime = TRUE;
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			SetPort(mainwin);
			goto update;
		}

		switch (curdir) {
		case 1:
		dir_up:
			head = 1;
			stepdx = 0;
			stepdy = -1;
			break;
		case 3:
		dir_left:
			head = 4;
			stepdx = -1;
			stepdy = 0;
			break;
		case 5:
		dir_right:
			head = 2;
			stepdx = 1;
			stepdy = 0;
			break;
		case 7:
		dir_down:
			head = 3;
			stepdx = 0;
			stepdy = 1;
			break;
		default:
			goto startover;
		}

	domove:
		if (fat > 134) {
			warn(54);
			goto startover;
		}
		check_067_seg03();
		moved = 1;

		if ((incamp) || (templeavail) || (logloaded)) {
			incamp = templeavail = logloaded = inshop = currentlog = 0;
			updatecontrols();
			if (!skiptime) timeclick(2, 1);
		}

		wall = field[floory + stepdy][floorx + stepdx];
		if ((wall == 0) || BitTst(&wall, 14) || BitTst(&wall, 13)) {
		canstep:
			if (!skiptime) timeclick(1, 1);
			if (BitTst(&wall, 14) || BitTst(&wall, 13)) {
				if (Rand(10) < 4) sound(134);
			}
			floorx += stepdx;
			floory += stepdy;
		} else if (BitTst(&wall, 8 - head)) {
			sound(85);
			BitSet(&field[floory + stepdy][floorx + stepdx], 9);
			goto canstep;
		} else if (BitTst(&wall, 10) || BitTst(&wall, 3)) {
			goto canstep;
		} else {
			sound(10121);
		}

		while (TickCount() < checktime + 15) ;
		key = 0;
		if (BitTst(&wall, 3)) {
			bringbacktag = TRUE;
			continue;
		}
		goto checkmoved;

	bringback:
		bringbacktag = FALSE;
		if (newland(floorx, floory, 0, 0)) {
			stepdx = -stepdx;
			stepdy = -stepdy;
			goto domove;
		}
		if (!indung) return;

	checkmoved:
		if (!moved) goto startover;
		goto update;
	}
}
