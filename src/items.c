/* Realmz 5.1.5 -- items.c */
/****************** items (CODE 06 + 0x1CAC, 10412B) *************************/
/* Full-screen character inventory, equipment, and item-use window (WIND 129). */
/* Changed in 4.1.2: removed STR# 130 DialogStr(26), removed Rogue/Crusader scroll-use check, drop updates DialogNum(26) movementmax+movebonus. */
short items(void)
{
	Boolean updatelist;
	Boolean doit;
	Boolean usecharge;
	long mouseuptime;
	Size grow;
	Point dclick;
	short loc_temp, ts, ti, a, count, charge;
	char itemselectold, loop;
	WindowPtr whichWindow;
	ControlHandle castident, describe, join, split, identify, done, pick;
	ControlHandle trade, checkcontrol, uparrow, down, drop, charinfo, use, itemctrl_c4;
	Rect checkrect, shadebox, box2, box4, charbox;
	char first, backvalue;
	Boolean equip, play, ident;

	updatelist = FALSE;
	doit = FALSE;
	mouseuptime = 0;
	first = -1;
	backvalue = 0;

	SetMenuBar(copywright);
	DrawMenuBar();
	/* Added in 3.3: initialize item list horizontal bounds */
	box.left = 10;
	box.right = 284 + gHOffset;
	SetCCursor(sword);
	for (t = 0; t <= numchannel; t++) quiet(t);
	templong = MaxMem(&grow);
	initems = TRUE;

	if (!incombat_w) music(-2, 6);
	for (loop = 1; loop < 8; loop++) track[loop] = 0;

	itemswindow = GetNewCWindow(129, 0L, (WindowPtr)-1L);
	if (!screensize) SizeWindow(itemswindow, 640, 460, FALSE);
	SetCCursor(sword);
	SetPort(itemswindow);
	TextFont(font);
	TextFace(0);
	TextSize(15);
	TextMode(0);
	EraseRect(&thePort->portRect);

	itemselectnew = itemselectold = 0;
	itemctrl_c4 = GetNewControl(196, itemswindow);
	MoveControl(itemctrl_c4, (**itemctrl_c4).contrlRect.left + gHOffset, (**itemctrl_c4).contrlRect.top);
	use = GetNewControl(152, itemswindow);
	MoveControl(use, (**use).contrlRect.left + gHOffset, (**use).contrlRect.top);
	identify = GetNewControl(143, itemswindow);
	MoveControl(identify, (**identify).contrlRect.left + gHOffset, (**identify).contrlRect.top);
	drop = GetNewControl(148, itemswindow);
	MoveControl(drop, (**drop).contrlRect.left + gHOffset, (**drop).contrlRect.top);
	describe = GetNewControl(140, itemswindow);
	MoveControl(describe, (**describe).contrlRect.left + gHOffset, (**describe).contrlRect.top);
	uparrow = GetNewControl(150, itemswindow);
	MoveControl(uparrow, (**uparrow).contrlRect.left + gHOffset, (**uparrow).contrlRect.top);
	down = GetNewControl(151, itemswindow);
	MoveControl(down, (**down).contrlRect.left + gHOffset, (**down).contrlRect.top);
	checkcontrol = GetNewControl(145, itemswindow);
	MoveControl(checkcontrol, (**checkcontrol).contrlRect.left + gHOffset, (**checkcontrol).contrlRect.top);
	charinfo = GetNewControl(146, itemswindow);
	MoveControl(charinfo, (**charinfo).contrlRect.left + gHOffset, (**charinfo).contrlRect.top);
	pick = GetNewControl(162, itemswindow);
	SizeControl(pick, (**pick).contrlRect.right - (**pick).contrlRect.left + gHOffset,
	            (**pick).contrlRect.bottom - (**pick).contrlRect.top);
	done = GetNewControl(161, itemswindow);
	MoveControl(done, (**done).contrlRect.left + gHOffset, (**done).contrlRect.top);
	trade = GetNewControl(163, itemswindow);
	MoveControl(trade, (**trade).contrlRect.left + gHOffset, (**trade).contrlRect.top);
	castident = GetNewControl(176, itemswindow);
	MoveControl(castident, (**castident).contrlRect.left + gHOffset, (**castident).contrlRect.top);

	box2.right = 640 + gHOffset;
	box2.bottom = 460;
	box2.left = box2.right - 356;
	box2.top = box2.bottom - 119;

	box3.left = 0;
	box3.top = 11;
	box3.bottom = 51;
	box3.right = 8;

	charbox.left = 417 + gHOffset;
	charbox.top = 395;
	charbox.right = 449 + gHOffset;
	charbox.bottom = 427;

	shadebox = charbox;
	InsetRect(&shadebox, -9, -9);

	incr_w = itemused = 0;
	MoveWindow(itemswindow, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(itemswindow);
	charstat = GetNewDialog(143, 0L, (WindowPtr)-1L);
	if (!reducesound) sound(20001);
	MoveWindow(charstat, GlobalLeft + 285 + gHOffset, GlobalTop, FALSE);
	ShowWindow(charstat);
	SetPort(charstat);
	BackPixPat(gBackPat);
	EraseRect(&thePort->portRect);
	DrawDialog(charstat);
	SetPort(itemswindow);

	SetPort(itemswindow);
	DrawPicture(marker, &box3);
	compactitems(charselectnew);
	theControl = itemctrl_c4;
	updateitems(0, 10);
	join = GetNewControl(170, itemswindow);
	MoveControl(join, (**join).contrlRect.left + gHOffset, (**join).contrlRect.top);
	split = GetNewControl(171, itemswindow);
	MoveControl(split, (**split).contrlRect.left + gHOffset, (**split).contrlRect.top);

backup:
	SetPort(itemswindow);
	TextMode(0);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	pict(6, box2);
	quickinfo(charselectnew, itemselectnew + incr_w, c[charselectnew].items[itemselectnew + incr_w].id, 0);
	plotportrait(c[charselectnew].portrait, charbox, c[charselectnew].caste, charselectnew);
	ForeColor(yellowColor);
	if (c[charselectnew].stamina < 1) {
		ploticon3(2019, shadebox);
		if (c[charselectnew].stamina < -9) ploticon3(2015, charbox);
	}
	if (incombat_w) {
		itemRect = (**trade).contrlRect;
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	buttonrect.top = 386;
	buttonrect.left = 353 + gHOffset;
	buttonrect.right = buttonrect.left + 22;
	buttonrect.bottom = buttonrect.top + 22;

	for (t = 0; t <= charnum; t++) {
		c[t].condition[1] = 0;
		if (t == 3) OffsetRect(&buttonrect, 24, -72);
		iconhand = 0L;
		iconhand = GetCIcon(c[t].portrait);
		if (iconhand) {
			PlotCIcon(&buttonrect, iconhand);
			DisposeCIcon(iconhand);
		}
		if (t == charselectnew) ploticon3(145, buttonrect);
		OffsetRect(&buttonrect, 0, 24);
	}

	TextMode(1);
	MoveTo(475 + gHOffset, 450);
	CtoPstr(c[charselectnew].name);
	DrawString((unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);
	BackColor(whiteColor);

	gCurrent = charstat;
	SetPort(charstat);
	TextFont(font);
	TextSize(17);
	ForeColor(yellowColor);
	TextMode(1);
	GetIndString(tempstr, 131, c[charselectnew].caste);
	DialogStr(23, tempstr);
	GetIndString(tempstr, 129, c[charselectnew].race);
	DialogStr(24, tempstr);
	DialogNumLong(21, c[charselectnew].exp);
	if (c[charselectnew].gender == 1) DialogStr(27, "\pMale");
	else DialogStr(27, "\pFemale");
	calcw(charselectnew);
	updatecharinfo();

	for (;;) {
	tryagain:
		itemused = doit = FALSE;
		SetPort(itemswindow);
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);

		SystemTask();
		a = GetNextEvent(everyEvent, &gTheEvent);

		if (IsDialogEvent(&gTheEvent)) {
			if (DialogSelect(&gTheEvent, &dummy, &itemHit)) {
				GetDItem(charstat, itemHit, &itemType, &itemHandle, &buttonrect);
				SetPort(charstat);
				switch (itemHit) {
				case 34:
					downbutton(FALSE);
					SetPort(itemswindow);
					loc_temp = showcondition(charselectnew, charselectnew, 1, 0, charselectnew);
					SetPort(charstat);
					upbutton(FALSE);
					updateitems(loc_temp, loc_temp);
					if (loc_temp > -1) updatecharinfo();
					break;
				case 22:
					downbutton(FALSE);
					SetPort(itemswindow);
					showcondition(charselectnew, charselectnew, 0, 0, charselectnew);
					SetPort(charstat);
					upbutton(FALSE);
					break;
				}
				SetPort(itemswindow);
			}
		}

		switch (gTheEvent.what) {
		case osEvt:
			if ((gTheEvent.message >> 24) == 1) {
				if (hide) {
					templong = MaxMem(&grow);
					hide = FALSE;
					updateitems(0, 10);
					FlushEvents(everyEvent, 0);
					goto backup;
				} else {
					hide = TRUE;
				}
			}
			break;

		case updateEvt:
			BeginUpdate(itemswindow);
			EndUpdate(itemswindow);
			BeginUpdate(charstat);
			EndUpdate(charstat);
			break;

		case mouseUp:
			mouseuptime = gTheEvent.when + GetDblTime();
			dclick = gTheEvent.where;
			GlobalToLocal(&dclick);
			break;

		case diskEvt:
			if ((short)(gTheEvent.message >> 16) != noErr) {
				SysBeep(0);
				SetPt(&point, 30, 40);
				DIBadMount(point, gTheEvent.message);
			}
			goto tryagain;

		case keyDown:
		case autoKey:
			switch (gTheEvent.message & charCodeMask) {
			case 'j': case 'J': theControl = join; goto checkcontrols;
			case 0x1e: case '8':
				itemselectold = itemselectnew;
				itemselectnew--;
				goto forcepick;
			case 0x1f: case '2':
				itemselectold = itemselectnew;
				itemselectnew++;
				goto forcepick;
			case 13: case 3: case ' ':
			pick_item:
				theControl = pick;
				doit = TRUE;
				itemselectold = itemselectnew;
				goto forcepick;
			case 's': case 'S': theControl = describe; goto checkcontrols;
			case 'd': case 'D': theControl = drop; goto checkcontrols;
			case 'c': case 'C': theControl = castident; goto checkcontrols;
			case 'p': case 'P': theControl = identify; goto checkcontrols;
			case 'u': case 'U': theControl = use; goto checkcontrols;
			case 't': case 'T': theControl = trade; goto checkcontrols;
			default: goto tryagain;
			}

		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
			case inMenuBar:
				menuChoice = MenuSelect(gTheEvent.where);
				HiliteMenu(0);
				templong = MaxMem(&grow);
				goto tryagain;
			case inContent:
				point = gTheEvent.where;
				GlobalToLocal(&point);
				if (BitAnd(gTheEvent.modifiers, optionKey)) {
					itemselectnew = (point.v - 11) / 40;
					itemselectold = itemselectnew;
					theControl = describe;
					EraseRect(&box3);
					box3.top = 11 + itemselectnew * 40;
					box3.bottom = box3.top + 40;
					DrawPicture(marker, &box3);
					goto getinfo;
				}
				if (BitAnd(gTheEvent.modifiers, cmdKey) && gTheEvent.where.h < 240 + gHOffset) {
					itemselectnew = (point.v - 11) / 40;
					itemselectold = itemselectnew;
					goto dopick;
				}
				if (gTheEvent.when <= mouseuptime && gTheEvent.where.h < 240 + gHOffset) {
					templong = DeltaPoint(dclick, point);
					if (abs((short)(templong >> 16)) + abs((short)templong) < 5) {
					dopick:
						theControl = pick;
						itemselectold = itemselectnew;
						doit = TRUE;
						goto forcepick;
					}
				}
				thePart = FindControl(point, itemswindow, &theControl);
				break;
			default:
				goto tryagain;
			}

		checkcontrols:
			icon.left = 10;
			icon.right = 42;
			box.left = 10;
			box.right = 284 + gHOffset;
			ti = c[charselectnew].items[itemselectnew + incr_w].id;
			ts = getselection(ti);
			ti -= ts;

			/* Split stacked/charged item */
			if (theControl == split) {
				ident = c[charselectnew].items[itemselectnew + incr_w].ident;
				charge = c[charselectnew].items[itemselectnew + incr_w].charge;
				loc_temp = c[charselectnew].numitems;
				loaditem(c[charselectnew].items[itemselectnew + incr_w].id);

				if (loc_temp < 30) {
					if (charge < 2 || !item.pad60[0]) {
						SetPort(itemswindow);
						warn(42);
						SetPort(itemswindow);
						goto backup;
					}
					ploticon3(133, (**split).contrlRect);
					sound(678);
					c[charselectnew].items[itemselectnew + incr_w].charge = charge / 2;
					c[charselectnew].items[loc_temp].id = c[charselectnew].items[itemselectnew + incr_w].id;
					c[charselectnew].items[loc_temp].equip = 0;
					c[charselectnew].items[loc_temp].ident = ident;
					c[charselectnew].items[loc_temp].charge = charge / 2;
					if (c[charselectnew].items[itemselectnew + incr_w].charge +
					    c[charselectnew].items[loc_temp].charge < charge)
						c[charselectnew].items[itemselectnew + incr_w].charge++;
					c[charselectnew].numitems++;
					updateitems(itemselectnew, 10);
				} else {
					SetPort(itemswindow);
					warn(43);
					SetPort(itemswindow);
					goto backup;
				}
				ploticon3(134, (**split).contrlRect);
			}

			/* Join matching stackable items */
			if (theControl == join) {
				loaditem(ti + ts);
				loc_temp = first = equip = ident = 0;
				if (item.pad60[0]) {
					ploticon3(133, (**join).contrlRect);
					for (count = first; count < 30; count++) {
						if (c[charselectnew].items[count].id == (ti + ts)) {
							sound(663);
							if (c[charselectnew].items[count].equip) equip = TRUE;
							if (c[charselectnew].items[count].ident) ident = TRUE;
							loc_temp += c[charselectnew].items[count].charge;
							if (first) {
								c[charselectnew].load += (item.pad1a[0] +
									(c[charselectnew].items[count].charge * item.pad60[0]));
								dropitem(charselectnew, c[charselectnew].items[count].id, count, 0);
								count--;
							} else {
								first = count + 1;
							}
						}
					}
					c[charselectnew].items[first - 1].equip = equip;
					c[charselectnew].items[first - 1].ident = ident;
					c[charselectnew].items[first - 1].charge = loc_temp;
					compactitems(charselectnew);
					updateitems(0, 10);
					ploticon3(134, (**join).contrlRect);
				} else {
					SetPort(itemswindow);
					warn(41);
					SetPort(itemswindow);
					goto backup;
				}
			}

			/* Use / Cast from item / Scrollcase */
			if (theControl == use && c[charselectnew].numitems) {
				memoryspell = FALSE;
				if (incombat_w && charselectnew != charup) {
					SetPort(itemswindow);
					warn(10);
					SetPort(itemswindow);
					goto backup;
				}
				ploticon3(129, (**theControl).contrlRect);
				itemused = ti + ts;
				loaditem(itemused);

				if (item.type == 25 && item.sp2 < 1100 && !encountflag) {
					warn(88);
					warn(89);
				}

				usecharge = FALSE;
				if (c[charselectnew].items[itemselectnew + incr_w].charge > 0) usecharge = TRUE;

				if (abs(item.type) == 23 || item.sp1 == -23) {
					if (incombat_w && item.sp1 != -23) {
						SetPort(itemswindow);
						warn(52);
						SetPort(itemswindow);
						goto backup;
					}
					if (c[charselectnew].items[itemselectnew + incr_w].charge > 0)
						c[charselectnew].items[itemselectnew + incr_w].charge--;
					itemused = -(item.sp5 + 100);
					c[charselectnew].load -= item.pad60[0];
					if (c[charselectnew].items[itemselectnew + incr_w].charge <= 0 && item.pad60[1]) {
						backvalue = 3;
						play = 1;
						goto dropitemsfast;
					}
					goto getout;
				}

				if (item.sp2 > 1100 && (usecharge || item.pad1a[2] < 0)) {
					if (!item.race[c[charselectnew].race] && !encountflag) {
						SetPort(itemswindow);
						warn(30);
						SetPort(itemswindow);
						itemused = 0;
						goto backup;
					}
					if (!canuse(-1, c[charselectnew].race, c[charselectnew].caste) && !encountflag) {
						SetPort(itemswindow);
						warn(29);
						SetPort(itemswindow);
						itemused = 0;
						goto backup;
					}
					loadspell2(item.sp2);
					if (spellinfo[27] == 9) {
						if (!incombat_w) goto tryagain;
						if (checkforenemy(1)) {
							SetPort(itemswindow);
							warn(39);
							SetPort(itemswindow);
							itemused = 0;
							goto backup;
						}
					}
					powerlevel = abs(item.sp1);
					if (powerlevel == 8) powerlevel = Rand(7);
					if (incombat_w && !spellinfo[28]) {
						SetPort(itemswindow);
						warn(23);
						SetPort(itemswindow);
						itemused = 0;
						goto backup;
					} else if (!spellinfo[29] && !incombat_w && !encountflag) {
						SetPort(itemswindow);
						warn(22);
						SetPort(itemswindow);
						itemused = 0;
						goto backup;
					}
				}

				ploticon3(134, (**use).contrlRect);

				if ((c[charselectnew].items[itemselectnew + incr_w].charge > 0 ||
				     c[charselectnew].items[itemselectnew + incr_w].charge == -1) && item.sp2 > 1100) {
					if (c[charselectnew].items[itemselectnew + incr_w].charge > 0) {
						c[charselectnew].items[itemselectnew + incr_w].charge--;
						c[charselectnew].load -= item.pad60[0];
					}
					if (!c[charselectnew].items[itemselectnew + incr_w].charge && item.pad60[1]) {
						backvalue = play = 1;
						goto dropitemsfast;
					} else {
						updateitems(itemselectnew, itemselectnew);
					}
				}

			bringback1:
				loaditem(itemused);
				if (item.sound) sound(item.sound + 600);
				cleartarget();
				loc_temp = 0;

				if (item.sp2 > 1100 && (usecharge || item.pad1a[2] < 0)) {
					loadspell2(item.sp2);
					if (incombat_w) {
						inspell_w = TRUE;
						goto getout;
					} else {
					campcast:
						if (spellinfo[23] > 2 || spellinfo[23] == 7) loc_temp = charnum;
						if (spellinfo[23] == 5) {
							track[charselectnew] = 1;
							goto pushon;
						}
						if (!spellinfo[23]) loc_temp = powerlevel - 1;
						if (loc_temp < charnum) {
							SelectWindow(itemswindow);
							flashmessage("\pSelect targets.", 30, 100, -1, 6001);
							SetPort(itemswindow);
							shortupdate(1);
							getchoice(loc_temp, 1, 1);
							flashmessage("\p", 40, 100, -1, 0);
							SetPort(itemswindow);
						} else {
							for (t = 0; t <= charnum; t++) track[t] = 1;
						}
					pushon:
						resolvespell();
						if ((unsigned char)spellinfo[25] == 48) {
							SetPort(itemswindow);
							BackColor(whiteColor);
							updateitems(0, 10);
						}
						if (encountflag) goto getout;
						if (FrontWindow() != charstat) {
							SelectWindow(charstat);
							SetPort(charstat);
							RGBForeColor(&greycolor);
							DrawDialog(charstat);
						}
						updatecharinfo();
						SetPort(itemswindow);
						BackColor(whiteColor);
						inspell_w = itemused = 0;
						if (cleanage) {
							cleanage = 0;
							updateitems(0, 10);
							goto backup;
						}
						if (select[charselectnew] < 0) goto backup;
						goto tryagain;
					}
				}

				if (encountflag) goto getout;

				if (abs(item.type) == 13) {
					if (!c[charselectnew].armor[13]) {
						SetPort(itemswindow);
						warn(72);
						SetPort(itemswindow);
						goto backup;
					}
					if (incombat_w) charselectnew = q[up];
					if (!getscroll()) {
						itemused = 0;
						goto backup;
					}
					if (incombat_w) goto getout;
					SetPort(itemswindow);
					TextMode(0);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					pict(6, box2);
					plotportrait(c[charselectnew].portrait, charbox, c[charselectnew].caste, charselectnew);
					MoveTo(475 + gHOffset, 450);
					ForeColor(yellowColor);
					CtoPstr(c[charselectnew].name);
					DrawString((unsigned char *)c[charselectnew].name);
					PtoCstr((unsigned char *)c[charselectnew].name);
					BackColor(whiteColor);
					goto campcast;
				}
				goto pick_item;
			}

			/* Scroll down */
			if (theControl == down && incr_w < 30) {
				sound(141);
			onedown:
				SetPort(itemswindow);
				ploticon3(133, (**down).contrlRect);
				box.top = 10;
				box.bottom = 458;
				box.left = 10;
				box.right = 284 + gHOffset;
				EraseRect(&box3);
				TextSize(15);
				do {
					if (incr_w + 11 < c[charselectnew].numitems) {
						incr_w++;
						for (t = 0; t < 4; t++) ScrollRect(&box, 0, -10, 0L);
						updateitems(10, 10);
						quickinfo(charselectnew, itemselectnew + incr_w, c[charselectnew].items[itemselectnew + incr_w].id, 0);
					} else {
						sound(6000);
						DrawPicture(marker, &box3);
						break;
					}
				} while (Button());
				if (gTheEvent.what == keyDown) {
					box3.top = 411;
					box3.bottom = 451;
				}
				DrawPicture(marker, &box3);
				ploticon3(134, (**down).contrlRect);
			}

			/* Scroll up */
			if (theControl == uparrow) {
				sound(141);
			oneup:
				SetPort(itemswindow);
				ploticon3(133, (**uparrow).contrlRect);
				box.top = 0;
				box.bottom = 450;
				box.left = 10;
				box.right = 284 + gHOffset;
				EraseRect(&box3);
				TextSize(15);
				do {
					if (incr_w) {
						incr_w--;
						for (t = 0; t < 4; t++) ScrollRect(&box, 0, 10, 0L);
						updateitems(0, 0);
						quickinfo(charselectnew, itemselectnew + incr_w, c[charselectnew].items[itemselectnew + incr_w].id, 0);
					} else {
						sound(6000);
						DrawPicture(marker, &box3);
						break;
					}
				} while (Button());
				if (gTheEvent.what == keyDown) {
					box3.top = 11;
					box3.bottom = 51;
				}
				DrawPicture(marker, &box3);
				ploticon3(134, (**uparrow).contrlRect);
			}

			/* View character info */
			if (theControl == charinfo) {
				ploticon3(129, (**charinfo).contrlRect);
				sound(141);
				cl = charselectnew;
				viewcharacter(charselectnew, 0);
				SetPort(itemswindow);
				compactitems(charselectnew);
				updateitems(0, 10);
				charselectnew = cl;
				goto backup;
			}

			/* Identify (pay / cast) & Describe */
			if ((theControl == identify || theControl == castident || theControl == describe) &&
			    c[charselectnew].numitems) {
				if (!updatelist) {
					updatelist = TRUE;
					updatecanlist();
				}
			getinfo:
				ploticon3(129, (**theControl).contrlRect);
				if (theControl != describe) {
					if (theControl == identify) {
						if (shopavail || templeavail) {
							if (takegold(20, 0)) {
								c[charselectnew].items[itemselectnew + incr_w].ident = TRUE;
								sound(683);
								goto moveon;
							} else goto backup;
						} else {
							SetPort(itemswindow);
							warn(57);
							SetPort(itemswindow);
							goto backup;
						}
					} else {
						for (t = 0; t <= charnum; t++) {
							if (c[t].spellpoints > 24 && cancast(t, 0) && c[t].canidentify) {
								c[t].spellpoints -= 25;
								for (tt = 0; tt < c[charselectnew].numitems; tt++)
									c[charselectnew].items[tt].ident = TRUE;
								updateitems(0, 10);
								select[t] = TRUE;
								sound(683);
								goto moveon;
							}
						}
						SetPort(itemswindow);
						warn(45);
						SetPort(itemswindow);
						goto backup;
					}
				}
				if (!reducesound) sound(30005);
			moveon:
				updateitems(itemselectnew, itemselectnew);
				if (theControl != describe) goto backup;
#ifdef REALMZ_UNIFIED_BUILD
				showiteminfo(c[charselectnew].items[itemselectnew + incr_w].id,
				             c[charselectnew].items[itemselectnew + incr_w].ident,
				             c[charselectnew].items[itemselectnew + incr_w].charge,
				             c[charselectnew].items[itemselectnew + incr_w].equip);
#else
				iteminfo(c[charselectnew].items[itemselectnew + incr_w].id,
				         c[charselectnew].items[itemselectnew + incr_w].ident,
				         c[charselectnew].items[itemselectnew + incr_w].charge,
				         c[charselectnew].items[itemselectnew + incr_w].equip);
#endif
				BackPixPat(gBackPat);
				DrawDialog(charstat);
				goto backup;
			}

			/* Trade items between party members */
			if (theControl == trade) {
				if (!charnum) {
					SetPort(itemswindow);
					warn(62);
					SetPort(itemswindow);
					goto backup;
				}
				initems = FALSE;
				if (!incombat_w && !encountflag) {
					ploticon3(129, (**trade).contrlRect);
					characterl = c[charselectnew];
					cl = charselectnew;
					cr = cl + 1;
					if (cr > charnum) cr = 0;
					if (cr != -1) characterr = c[cr];
					numitems_g = characterr.numitems;
					DisposeWindow(itemswindow);
					itemswindow = 0L;
					DisposDialog(charstat);
					return (-2);
				} else {
					SetPort(itemswindow);
					warn(6);
					SetPort(itemswindow);
					goto backup;
				}
			}

			/* Drop item */
			if (theControl == drop) {
				if (dropitemprotection && !BitAnd(gTheEvent.modifiers, cmdKey)) {
					SetPort(itemswindow);
					warn(75);
					SetPort(itemswindow);
					goto backup;
				}
				if (incombat_w && charselectnew != charup) {
					SetPort(itemswindow);
					warn(10);
					SetPort(itemswindow);
					goto backup;
				}
				if (c[charselectnew].items[itemselectnew + incr_w].equip) {
					SetPort(itemswindow);
					warn(5);
					SetPort(itemswindow);
					goto backup;
				}
			}

			if (theControl == drop && c[charselectnew].numitems) {
				if (!c[charselectnew].items[itemselectnew + incr_w].id) {
					incr_w = itemselectnew = 0;
					updateitems(0, 10);
					FlushEvents(everyEvent, 0);
					goto backup;
				}
				ploticon3(129, (**drop).contrlRect);
				play = TRUE;
			dropitemsfast:
				dropitem(charselectnew, c[charselectnew].items[itemselectnew + incr_w].id,
				         itemselectnew + incr_w, play);
				SetPort(charstat);
				ForeColor(yellowColor);
				TextSize(20);
				DialogNum(26, c[charselectnew].movementmax);
				DialogNum(25, c[charselectnew].load);

				SetPort(itemswindow);
				TextSize(15);
				TextMode(0);
				for (t = 0; t < 16; t++) {
					for (tt = 0; tt < 3; tt++) {
						ForeColor(whiteColor);
						box4.top = itemselectnew * 40 + 15 + t;
						box4.left = 10 + t;
						box4.right = box4.left + 32 - t * 2;
						box4.bottom = box4.top + 32 - t * 2;
						FrameRect(&box4);
					}
				}
				ForeColor(blackColor);
				updateitems(itemselectnew, 10);
				ploticon3(130, (**drop).contrlRect);

				if (itemselectnew + incr_w == c[charselectnew].numitems && itemselectnew) {
					itemselectnew--;
					EraseRect(&box3);
					box3.top = 11 + itemselectnew * 40;
					box3.bottom = box3.top + 40;
					DrawPicture(marker, &box3);
				}
				if (backvalue == 1) {
					theControl = 0L;
					backvalue = 0;
					goto bringback1;
				}
				if (backvalue == 3) goto getout;
			}

			/* Switch selected character via portrait grid */
			if (theControl == checkcontrol) {
				sound(141);
				incr_w = 0;
				if ((short)c[charselectnew].load < 0) c[charselectnew].load = 0;
				SetPort(itemswindow);
				TextSize(15);
				GetMouse(&point);
				compactitems(charselectnew);

				checkrect.top = 386;
				checkrect.left = 353 + gHOffset;
				checkrect.right = checkrect.left + 22;
				checkrect.bottom = checkrect.top + 22;

				for (t = 0; t <= charnum; t++) {
					if (t == 3) OffsetRect(&checkrect, 24, -71);
					if (PtInRect(point, &checkrect)) {
						if (t != charselectnew) {
							templong = MaxMem(&grow);
							charselectnew = t;
							compactitems(charselectnew);
							updateitems(0, 10);
							goto backup;
						}
					}
					OffsetRect(&checkrect, 0, 24);
				}
			}

			/* Done button */
			if (theControl == done) {
				initems = FALSE;
				ploticon3(129, (**done).contrlRect);
				sound(141);
				compactitems(charselectnew);
				DisposeWindow(itemswindow);
				DisposDialog(charstat);
				itemswindow = 0L;
				charstat = 0L;
				if (encountflag) return (0);
				charselectold = charselectnew;
				if (!incombat_w && indung) {
					updatemain(TRUE, -1);
#ifdef REALMZ_UNIFIED_BUILD
					threed(-1L, 0, 0, 0);
#else
					threed(-1L, 0, 0);
#endif
					mainloop2(-1);
				}
				return (-3);
			}

			/* Pick / Equip / Unequip item */
			if (theControl == pick) {
				itemselectold = itemselectnew;
				itemselectnew = (point.v - 11) / 40;
			forcepick:
				EraseRect(&box3);
				if (itemselectnew >= c[charselectnew].numitems)
					itemselectnew = c[charselectnew].numitems - 1;
				if (itemselectnew < 0) {
					itemselectnew = 0;
					if (incr_w) {
						theControl = uparrow;
						sound(83);
						goto oneup;
					}
				}
				if (itemselectnew > 10) {
					itemselectnew = 10;
					sound(83);
					theControl = down;
					goto onedown;
				}
				box3.top = 11 + itemselectnew * 40;
				box3.bottom = box3.top + 40;
				DrawPicture(marker, &box3);
				quickinfo(charselectnew, itemselectnew + incr_w, c[charselectnew].items[itemselectnew + incr_w].id, 0);

				if (doit) {
					if (c[charselectnew].items[itemselectnew + incr_w].equip) {
						if (removeitem(charselectnew, itemselectnew + incr_w, TRUE, FALSE)) {
							updateitems(itemselectnew, itemselectnew);
							goto backup;
						}
					} else if (wear(charselectnew, itemselectnew + incr_w, TRUE)) {
						c[charselectnew].items[itemselectnew + incr_w].equip = 1;
						updateitems(itemselectnew, itemselectnew);
						goto backup;
					}
					SetPort(itemswindow);
				} else {
					sound(83);
				}
			}
			break;
		}
	}

getout:
	if (encountflag) track[charselectnew] = 1;
	DisposDialog(charstat);
	DisposeWindow(itemswindow);
	itemswindow = 0L;
	out_func();
	initems = FALSE;
	return (itemused);
}
