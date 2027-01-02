/* Realmz 5.1.5 -- booty.c */
/************************* updatebootymoney (CODE 13 + 0x0D1A, 254B) *************************/
/* Redraws gold/gems/jewelry totals and swap button in the booty window */
void updatebootymoney(r1, r2)
Rect r1, r2;
{
	register short moneytop, goldleft, gemleft, jewleft;

	SetPort(bootywindow);
	TextFont(1602);
	TextSize(10);
	TextFace(bold);
	pict(163, r1);
	RGBForeColor(&cyancolor);
	moneytop = r1.top + 14;
	goldleft = r1.left + 29;
	gemleft = r1.left + 34;
	jewleft = r1.left + 42;

	MoveTo(goldleft, moneytop);
	NumToString(moneypool[0], tempstr);
	DrawString(tempstr);

	MoveTo(gemleft, moneytop + 15);
	NumToString(moneypool[1], tempstr);
	DrawString(tempstr);

	MoveTo(jewleft, moneytop + 30);
	NumToString(moneypool[2], tempstr);
	DrawString(tempstr);

	if ((!moneypool[0]) && (!moneypool[1]) && (!moneypool[2]))
		ploticon3(2019, r2);
	else
		pict(167, r2);
}

/****************************** booty (CODE 13 + 0x0E18, 13620B) *****************************/
/* Post-combat / treasure distribution window: XP, money, item list, hover info, detect magic */
/* Changed in 5.1.5: mode 10 vault recovery, 60 spellfields, auto-identify, age XP penalty. */
/* Shared booty state exposed to showiteminfo() in showiteminfo.c (matches 6.1.2+ binary globals) */
short g_booty_list[1000];
short g_booty_itemindex = 0;
short g_booty_ident_flag = 0;
#define list g_booty_list
#define bootyitemindex g_booty_itemindex
#define ident_flag g_booty_ident_flag

void booty(mode)
short mode;
{
	FILE *fp = NULL;
	WindowPtr whichWindow;
	RGBColor tempcolor;
	char flag[6];
	float tempshare, charxp;
	short element, itemid, listindex, numtreasure, a;
	long shareamount;
	char make = 1;
	char dropped_flag = 0;
	char stacked = 0;
	Rect selrect, scroll_r, ic, temprect, moneyicon;
	Rect hoverrect, itemsarea, msgrect, msgbox;
	ControlHandle charb, downarrow, uparrow, done, detect, swapb, shareb, poolb;
	ControlHandle one = 0L, two = 0L, three = 0L, four = 0L, five = 0L, six = 0L;
	ControlHandle identhan[6];
	short leftindex, downindex;
	short hoverelem = 0;
	char dividers;
	Rect magicrect;
	unsigned char detectavial;
	short t, tt, baseexp, inc;
	short bcols, bpage, srow, r0, r1, c0, c1, rr, cc, sidx;
	Rect clearrect, cellrect;
	Boolean identflag = 0;

	bcols = screensize ? 9 : 6;
	bpage = bcols * 7;
	ident_flag = 0;
	incombat = 0;
	compactheap();
	updatecanlist();
	if (blankround > 8) mode = 2;
	killparty = 0;
	blankround = 0;
	leftindex = downindex = bootyitemindex = listindex = detectavial = numtreasure =
		tempshare = shareamount = dividers = 0;

	if (mode == 10) {
		moneypool[0] = save_block_487a[0];
		moneypool[1] = save_block_487a[1];
		moneypool[2] = save_block_487a[2];
		save_block_487a[0] = save_block_487a[1] = save_block_487a[2] = 0;
		for (t = 0; t < 1000; t++) list[t] = 0;
		for (t = 0; t < 180; t++) list[t] = ((short *)save_block_4442)[t];
		totalexp = 0;
		goto skip_combat_booty;
	}

	for (t = 0; t <= charnum; t++) {
		c[t].traiter = 0;
		c[t].bleeding = 0;
		c[t].condition[1] = 0;
		for (tt = 0; tt < 4; tt++) {
			if (c[t].condition[tt] > 0) c[t].condition[tt] = 0;
		}
		if ((c[t].stamina < 1) || (c[t].condition[25] < 0)) killparty++;
		if (c[t].condition[25] > 0) c[t].condition[25] = 0;
	}

	EnableItem(gFile, 3);
	EnableItem(gFile, 4);
	for (t = 0; t < 60; t++) {
		que[t].duration = 0;
		que[t].phase = 0;
	}
	for (t = 0; t < 20; t++) {
		spellfield33[t].active = 0;
		spellfield33[t].phase = 0;
	}
	for (t = 0; t < 1000; t++) list[t] = 0;

	EnableItem(gSpellMenu, 0);
	EnableItem(gParty, 0);
	inbooty = 1;
	SetCCursor(sword);

	if (partycondition[0]) loaddark((partycondition[0] / 30) + 1);
	else loaddark(0);

	if (((mode == 2) || (fled_flag)) && (!numdropped_33)) {
		inbooty = 0;
		for (t = 0; t < 100; t++) {
			if (MON[t].attacks[5][3] != -1) MON[t].stamina = 0;
		}
		if (!no_npc_combat_8r1) bodycount();
		for (t = 0; t < heldover; t++) {
			if (holdover[t].items[0] < 200) holdover[t].weapon = holdover[t].items[0];
		}
		PenSize(1, 1);
		return;
	}

	if (!no_npc_combat_8r1) bodycount();
	for (t = 0; t < heldover; t++) {
		if (holdover[t].items[0] < 200) holdover[t].weapon = holdover[t].items[0];
	}

	if (make) sound(20);

	SetMenuBar(copywright);
	DrawMenuBar();
	music(-2, 7);

	leftindex = downindex = bootyitemindex = listindex = detectavial = numtreasure =
		tempshare = shareamount = dividers = 0;

	/* Added in 3.3: recover weapons fumbled/dropped during combat */
	for (t = 0; t < numdropped_33; t++) {
		list[listindex++] = -dropped_items_33[t];
		dropped_items_33[t] = 0;
	}
	if (numdropped_33) dropped_flag = 1;
	numdropped_33 = 0;

	if ((mode) && (mode != 5)) {
		for (t = 0; t < 20; t++) {
			if (treasure_items[t] > 0) list[listindex++] = treasure_items[t];
			treasure_items[t] = 0;
		}
		if (treasure_exp < 0) totalexp += Rand(abs(treasure_exp));
		else totalexp += treasure_exp;
		if (treasure_gold < 0) moneypool[0] += Rand(abs(treasure_gold));
		else moneypool[0] += treasure_gold;
		if (treasure_gems < 0) moneypool[1] += Rand(abs(treasure_gems));
		else moneypool[1] += treasure_gems;
		if (treasure_jew < 0) moneypool[2] += Rand(abs(treasure_jew));
		else moneypool[2] += treasure_jew;
	}
	if (moneypool[0] < 0) moneypool[0] = 0;
	if (moneypool[1] < 0) moneypool[1] = 0;
	if (moneypool[2] < 0) moneypool[2] = 0;

	if (nummon) {
		for (t = 0; t < nummon; t++) {
			if ((MON[t].traiter) && (MON[t].stamina < 1)) {
				moneypool[0] += randrange(0, *(short *)&MON[t].pad2b[0]);
				moneypool[1] += randrange(0, *(short *)&MON[t].pad2b[2]);
				moneypool[2] += randrange(0, *(short *)&MON[t].pad2b[4]);

				/* Updated in 4.1.2: simplified XP table (bonus terms removed) */
				switch (MON[t].pad0_0) {
				case 0:  baseexp = 15;   inc = 3;  break;
				case 1:  baseexp = 30;   inc = 6;  break;
				case 2:  baseexp = 45;   inc = 9;  break;
				case 3:  baseexp = 65;   inc = 12; break;
				case 4:  baseexp = 80;   inc = 15; break;
				case 5:  baseexp = 100;  inc = 18; break;
				case 6:  baseexp = 140;  inc = 21; break;
				case 7:  baseexp = 200;  inc = 24; break;
				case 8:  baseexp = 300;  inc = 27; break;
				case 9:  baseexp = 450;  inc = 30; break;
				case 10: baseexp = 700;  inc = 33; break;
				case 11: baseexp = 1100; inc = 36; break;
				case 12: baseexp = 1800; inc = 39; break;
				case 13: baseexp = 2300; inc = 42; break;
				case 14: baseexp = 2800; inc = 45; break;
				case 15: baseexp = 3200; inc = 50; break;
				case 16: baseexp = 3700; inc = 55; break;
				case 17: baseexp = 4200; inc = 60; break;
				case 18: baseexp = 4700; inc = 65; break;
				case 19: baseexp = 5200; inc = 70; break;
				case 20: baseexp = 5700; inc = 75; break;
				default: baseexp = 6200; inc = 80; break;
				}

				if (mode == 5) {
					moneypool[0] = moneypool[1] = moneypool[2] = 0;
				} else {
					for (tt = 0; tt < 6; tt++)
						if (MON[t].items[tt]) list[listindex++] = MON[t].items[tt];
				}

				totalexp += MON[t].staminamax * inc + baseexp + MON[t].pad64[1];
			}
			for (tt = 0; tt < 40; tt++) MON[t].condition[tt] = 0;
			MON[t].traiter = 0;
			MON[t].stamina = 0;
		}
	}

	if (nummon) {
		for (t = 0; t < nummon; t++) {
			if ((MON[t].pad1) && (!MON[t].pad2a_0[5]) && (Rand(100) < 10) && (MON[t].attacks[5][3] != -1) && (listindex < 998))
				list[listindex++] = 806;
			if ((!MON[t].pad2a_0[5]) && (!MON[t].type1) && (Rand(100) < 10) && (MON[t].attacks[5][3] != -1) && (listindex < 998))
				list[listindex++] = 877;
		}
	}

	moneypool[0] *= hardpercent;
	moneypool[1] *= hardpercent;
	moneypool[2] *= hardpercent;

	nummon = 0;
	numfoes = 0;

	for (t = 0; t <= charnum; t++) {
		if ((c[t].stamina > 0) && (c[t].condition[25] >= 0) && (c[t].inbattle))
			dividers++;
	}
	dividers += onlynpcs;
	onlynpcs = 0;

	if (dividers) {
		tempshare = totalexp;
		tempshare *= percent;
		if (!allowfumble) tempshare *= 0.95f;
		if (!allowunique) tempshare *= 0.90f;
		shareamount = (long)tempshare / dividers;
		if (shareamount < 0) shareamount = -shareamount;
	}

skip_combat_booty:
	for (t = 0; t < 1000; t++)
		if (list[t]) numtreasure++;

	listindex = 0;
	for (t = 0; t <= charnum; t++) {
		if ((c[t].stamina > 0) && (c[t].condition[25] >= 0) && (c[t].inbattle)) {
			charxp = (float)shareamount;
			load_race_caste(c[t].race, 0);
			if ((c[t].age / 365L) >= *(short *)(&race_rec_515[0xC0])) {
				charxp *= 0.6666666f;
			}
			c[t].exp += (long)charxp;
		}
	}

	bootywindow = GetNewCWindow(130, 0L, (WindowPtr)-1L);
	if (!screensize) SizeWindow(bootywindow, 640, 460, FALSE);
	SetPort(bootywindow);
	BackPixPat(whitepat);
	TextFont(font);
	MoveWindow(bootywindow, GlobalLeft, GlobalTop, 0);
	ShowWindow(bootywindow);
	EraseRect(&bootywindow->portRect);

	one = GetNewControl(178, bootywindow);
	MoveControl(one, (**one).contrlRect.left + gHOffset, (**one).contrlRect.top);
	if (charnum > 0) {
		two = GetNewControl(179, bootywindow);
		MoveControl(two, (**two).contrlRect.left + gHOffset, (**two).contrlRect.top);
	}
	if (charnum > 1) {
		three = GetNewControl(180, bootywindow);
		MoveControl(three, (**three).contrlRect.left + gHOffset, (**three).contrlRect.top);
	}
	if (charnum > 2) {
		four = GetNewControl(181, bootywindow);
		MoveControl(four, (**four).contrlRect.left + gHOffset, (**four).contrlRect.top);
	}
	if (charnum > 3) {
		five = GetNewControl(182, bootywindow);
		MoveControl(five, (**five).contrlRect.left + gHOffset, (**five).contrlRect.top);
	}
	if (charnum > 4) {
		six = GetNewControl(183, bootywindow);
		MoveControl(six, (**six).contrlRect.left + gHOffset, (**six).contrlRect.top);
	}
	for (t = 0; t <= charnum; t++) {
		identhan[t] = GetNewControl(184 + t, bootywindow);
		MoveControl(identhan[t], (**identhan[t]).contrlRect.left + gHOffset, (**identhan[t]).contrlRect.top);
	}

	if ((autoid) && (list[0])) {
		for (t = 0; t <= charnum; t++) {
			if (cancast(t, 1) && c[t].canidentify && (c[t].spellpoints > 24)) {
				ident_flag = 1;
				c[t].spellpoints -= 25;
				select[t] = 1;
				for (tt = 0; tt < 1000; tt++) {
					if (list[tt]) {
						loaditem(abs(list[tt]));
						if (item.race[0]) list[tt] = -abs(list[tt]);
					}
				}
				break;
			}
		}
	}

	SetRect(&itemsarea, 7, 10, (screensize ? 300 : 310) + gHOffset, 425);

update2:
	SetPort(bootywindow);
	BackPixPat(whitepat);
	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < bcols; tt++) {
			temp = list[bootyitemindex * bcols + t * bcols + tt];
			if (temp) {
				loaditem(abs(temp));
				iconhand = GetCIcon(lookupicon(item.icon, (temp < 0) ? 1 : ident_flag));
				ic.top = t * 60 + 25;
				ic.left = tt * 50 + 16;
				ic.right = ic.left + 32;
				ic.bottom = ic.top + 32;
				if (list[bootyitemindex * bcols + t * bcols + tt] < 0) {
					magicrect.top = t * 60 + 17;
					magicrect.left = tt * 50 + 8;
					magicrect.right = magicrect.left + 48;
					magicrect.bottom = magicrect.top + 48;
					if (showmagic) PlotCIcon(&magicrect, showmagic);
				}
				if (iconhand) {
					PlotCIcon(&ic, iconhand);
					DisposCIcon(iconhand);
				}
			}
		}
	}

	TextFace(bold);
	RGBBackColor(&greycolor);
	listindex = 0;

	ic.left = 320 + gHOffset;
	ic.right = 640 + gHOffset;
	ic.top = 0;
	ic.bottom = 50 * (charnum + 1);

	if (make) {
		SetPort(bootywindow);
		BackPixPat(whitepat);
		charb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
		updatechar(0, 4);
		ic.top = 0;
		ic.bottom = 50;
		ic.left = 380 + gHOffset;
		ic.right = 640 + gHOffset;
		temprect = ic;
		TextSize(15);

		for (t = 0; t <= charnum; t++) {
			updatepictbox(t, 0, 1);
			temprect.top += 50;
			temprect.bottom += 50;
			ForeColor(blackColor);
			BackColor(whiteColor);
			SetPort(bootywindow);
			BackPixPat(whitepat);
			if (t < charnum)
				CopyBits(&bootywindow->portBits, &bootywindow->portBits, &ic, &temprect, 0, 0L);
			ic.top += 50;
			ic.bottom += 50;
			ForeColor(yellowColor);
			MoveTo(420 + gHOffset, temprect.top - 31);
			CtoPstr(c[t].name);
			DrawString((StringPtr)c[t].name);
			PtoCstr((unsigned char *)c[t].name);
		}
	}

	TextSize(14);
	RGBBackColor(&greycolor);
	RGBForeColor(&cyancolor);
	for (t = 0; t <= charnum; t++) updatebooty(t);

	ic.left = 320 + gHOffset;
	ic.right = 640 + gHOffset;
	ic.top = 50 * (charnum + 1);
	ic.bottom = ic.top + 84;
	msgbox = ic;
	pict(182, ic);
	ForeColor(yellowColor);

	ic.top += 9;
	ic.left += 10;
	ic.right -= 10;
	ic.bottom -= 8;
	msgrect = ic;

	if (!messageafter) {
		temp = 71;
		if ((numtreasure) || (moneypool[0]) || (moneypool[1]) || (moneypool[2])) temp = 35;
		if ((totalexp) && (temp == 35)) temp = 36;
		else if (totalexp) temp = 34;
		textbox(3, temp, 0, 1, ic);
	} else {
		textbox(-1, -messageafter, 0, 1, ic);
	}

	ic.bottom += 8;
	ic.right += 10;

	if (shareamount) {
		TextSize(12);
		TextFont(font);
		ic.top = ic.bottom;
		ic.bottom = ic.top + 26;
		ic.left -= 10;
		pict(169, ic);
		totalexp = 0;
		MoveTo(584 + gHOffset, ic.top + 17);
		NumToString(shareamount, tempstr);
		DrawString(tempstr);
	}

	scroll_r.left = 8;
	scroll_r.right = 312 + gHOffset;

	ic.top = ic.bottom;
	ic.bottom = ic.top + 50;
	ic.left = 320 + gHOffset;
	ic.right = 640 + gHOffset;
	BackPixPat(base);
	EraseRect(&ic);
	{
		Rect below;
		below = ic;
		below.top = ic.bottom;
		below.bottom = 460 + gVOffset;
		if (below.top < below.bottom) EraseRect(&below);
	}
	BackPixPat(whitepat);
	ic.right = 370 + gHOffset;
	if (make) done = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	pict(168, ic);

	if (numtreasure > bpage) {
		ic.right += 50;
		ic.left += 50;
		ic.bottom = ic.top + 25;
		if (make) uparrow = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
		ic.top += 25;
		ic.bottom += 25;
		if (make) downarrow = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
		ic.top -= 25;
		pict(132, ic);
	}

	ic.left += 50;
	ic.right += 50;
	if (make) swapb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	pict(167, ic);
	if ((!moneypool[0]) && (!moneypool[1]) && (!moneypool[2])) ploticon3(2019, ic);

	ic.left += 50;
	ic.right += 50;
	ic.bottom -= 25;
	if (make) poolb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	ic.top += 25;
	ic.bottom += 25;
	if (make) shareb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	ic.top -= 25;
	pict(196, ic);

	ic.left += 50;
	ic.right += 70;
	moneyicon = ic;
	updatebootymoney(moneyicon, (**swapb).contrlRect);

	for (t = 0; t <= charnum; t++) {
		if ((c[t].spellpoints > 4) && cancast(t, 1) && c[t].candetect) {
			ic.left += 70;
			ic.right += 50;
			if (make) detect = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
			pict(139, ic);
			detectavial = t + 1;
			break;
		}
	}

	selrect.top = 50 * charselectnew;
	selrect.left = 320 + gHOffset;
	selrect.right = 330 + gHOffset;
	selrect.bottom = selrect.top + 50;
	DrawPicture(marker, &selrect);

	/* Added in 3.3: notify player of dropped weapons recovered in booty */
	if (dropped_flag) {
		warn(115);
		dropped_flag = 0;
	}
	quickinfo(-1, 0, list[0], 2);
	PenSize(2, 2);

	for (;;) {
		if (BitAnd((long)gTheEvent.modifiers, (long)alphaLock)) warn(21);
		SystemTask();
		a = GetNextEvent(everyEvent, &gTheEvent);

		/* Added in 3.3: mouseover item hover preview */
		GetMouse(&point);
		if (!PtInRect(point, &itemsarea)) {
			if (hoverelem) {
				PenMode(patXor);
				FrameOval(&hoverrect);
				PenMode(patCopy);
				hoverelem = 0;
				pict(182, msgbox);
				if (!messageafter) {
					temp = 71;
					if ((numtreasure) || (moneypool[0]) || (moneypool[1]) || (moneypool[2])) temp = 35;
					if ((totalexp) && (temp == 35)) temp = 36;
					else if (totalexp) temp = 34;
					textbox(3, temp, 0, 1, msgrect);
				} else {
					textbox(-1, -messageafter, 0, 1, msgrect);
				}
			}
		} else {
			RGBForeColor(&yellowcolor_33);
			leftindex = point.h / 50;
			downindex = (point.v / 62) + bootyitemindex;
			if (leftindex < bcols) {
				element = leftindex + downindex * bcols;
				if ((list[element]) && (hoverelem != element + 1)) {
					if (hoverelem) {
						PenMode(patXor);
						FrameOval(&hoverrect);
					}
					hoverelem = element + 1;
					hoverrect.top = (downindex - bootyitemindex) * 60 + 17;
					hoverrect.left = leftindex * 50 + 8;
					hoverrect.right = hoverrect.left + 48;
					hoverrect.bottom = hoverrect.top + 48;
					PenMode(patXor);
					FrameOval(&hoverrect);
					PenMode(patCopy);
					quickinfo(-1, element, list[element], 2);
				}
			}
		}

		switch (gTheEvent.what) {
		case updateEvt:
			BeginUpdate(bootywindow);
			EndUpdate(bootywindow);
			if (mat) {
				BeginUpdate(mat);
				EndUpdate(mat);
			}
			break;

		case osEvt:
			if ((gTheEvent.message >> 24) == 1) {
				if (hide) {
					hide = 0;
					updatechar(0, 4);
					ic.top = 0;
					ic.bottom = 50;
					ic.left = 380 + gHOffset;
					ic.right = 640 + gHOffset;
					temprect = ic;
					TextSize(15);
					for (t = 0; t <= charnum; t++) {
						updatepictbox(t, 0, 1);
						temprect.top += 50;
						temprect.bottom += 50;
						ForeColor(blackColor);
						BackColor(whiteColor);
						SetPort(bootywindow);
						BackPixPat(whitepat);
						if (t < charnum)
							CopyBits(&bootywindow->portBits, &bootywindow->portBits, &ic, &temprect, 0, 0L);
						ic.top += 50;
						ic.bottom += 50;
						ForeColor(yellowColor);
						MoveTo(420 + gHOffset, temprect.top - 31);
						CtoPstr(c[t].name);
						DrawString((StringPtr)c[t].name);
						PtoCstr((unsigned char *)c[t].name);
					}
					goto iteminfoupdate;
				} else {
					hide = 1;
				}
			}
			break;

		case mouseDown:
			point = gTheEvent.where;
			gCurCtrl = 0L;
			GlobalToLocal(&point);
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
			case inMenuBar:
				compactheap();
				menuChoice = MenuSelect(gTheEvent.where);
				HiliteMenu(0);
				break;

			case inContent:
				SetPort(bootywindow);
				point = gTheEvent.where;
				GlobalToLocal(&point);
				thePart = FindControl(point, bootywindow, &gCurCtrl);

		if (gCurCtrl == done) {
			ploticon3(129, (**done).contrlRect);
			sound(141);
			for (t = 0; t < 1000; t++) {
				if (list[t]) {
					loaditem(abs(list[t]));
					if ((item.type == 25) && (item.itemid > 800)) {
						magicrect.top = 0;
						magicrect.left = 320 + gHOffset;
						magicrect.right = 640 + gHOffset;
						magicrect.bottom = 320;
						SetPort(bootywindow);
						ForeColor(blackColor);
						BackColor(whiteColor);
						CopyBits(&bootywindow->portBits, *gbuff2, &magicrect, &backrect, 0, 0L);
						if (question(16)) {
							SetPort(bootywindow);
							BackPixPat(whitepat);
							ForeColor(blackColor);
							BackColor(whiteColor);
							CopyBits(*gbuff2, &bootywindow->portBits, &backrect, &magicrect, 0, 0L);
							RGBBackColor(&greycolor);
							make = 0;
							ploticon3(130, (**done).contrlRect);
							goto update2;
						}
						break;
					}
				}
			}
			if (((moneypool[0]) || (moneypool[1]) || (moneypool[2])) && (forgettreasure)) {
				if (question(6)) do_equip();
			}
			messageafter = 0;

			for (t = 0; t <= charnum; t++) {
				flag[t] = 0;
				if ((c[t].exp > 0) && (c[t].stamina > 0)) {
					set_caste_exp(c[t].level, c[t].caste, t);
					if (levelup(t, 0) && c[t].spellpointsmax) {
						if (c[t].spellcaste) {
							if (*(short *)(caste_rec_515 + 0x56 + (c[t].spellcaste - 1) * 6) <= c[t].level)
								flag[t] = 1;
						}
					}
				}
			}

			for (t = 0; t <= charnum; t++) {
				if (flag[t] && c[t].spellcaste) {
					characterl = c[t];
					Spellselect();
					c[t] = characterl;
				}
			}

			DisposeWindow(bootywindow);
			inbooty = 0;
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			needupdate = 1;
			totalexp = 0;
			for (t = 0; t <= charnum; t++) c[t].inbattle = 1;
			PenSize(1, 1);
			return;
		}

		for (t = 0; t <= charnum; t++) {
			if (gCurCtrl == identhan[t]) {
				if ((!c[t].condition[5]) && (!c[t].condition[39]) && (!c[t].condition[25]) && (c[t].stamina > 0)) {
					buttonrect = (**identhan[t]).contrlRect;
					PenMode(0);
					if (c[t].canidentify && (c[t].spellpoints > 24) && cancast(t, 0) && (!ident_flag)) {
						ident_flag = 1;
						c[t].spellpoints -= 25;
						sound(647);
						identflag = 1;
						goto forceident;
					} else if (!ident_flag) {
						warn(112);
						make = 0;
						goto update2;
					}
				} else {
					warn(112);
					make = 0;
					goto update2;
				}
			}
		}

		if (gCurCtrl == one) {
			buttonrect = (**one).contrlRect;
			PenMode(0);
			temp = showcondition(0, 0, 1, 1, 0);
			if (temp > -1) dropitem(0, c[0].items[temp].id, temp, 1, 0);
			updatebooty(0);
		}
		if (gCurCtrl == two) {
			buttonrect = (**two).contrlRect;
			PenMode(0);
			temp = showcondition(1, 1, 1, 1, 1);
			if (temp > -1) dropitem(1, c[1].items[temp].id, temp, 1, 0);
			updatebooty(1);
		}
		if (gCurCtrl == three) {
			buttonrect = (**three).contrlRect;
			PenMode(0);
			temp = showcondition(2, 2, 1, 1, 2);
			if (temp > -1) dropitem(2, c[2].items[temp].id, temp, 1, 0);
			updatebooty(2);
		}
		if (gCurCtrl == four) {
			buttonrect = (**four).contrlRect;
			PenMode(0);
			temp = showcondition(3, 3, 1, 1, 3);
			if (temp > -1) dropitem(3, c[3].items[temp].id, temp, 1, 0);
			updatebooty(3);
		}
		if (gCurCtrl == five) {
			buttonrect = (**five).contrlRect;
			PenMode(0);
			temp = showcondition(4, 4, 1, 1, 4);
			if (temp > -1) dropitem(4, c[4].items[temp].id, temp, 1, 0);
			updatebooty(4);
		}
		if (gCurCtrl == six) {
			buttonrect = (**six).contrlRect;
			PenMode(0);
			temp = showcondition(5, 5, 1, 1, 5);
			if (temp > -1) dropitem(5, c[5].items[temp].id, temp, 1, 0);
			updatebooty(5);
		}

		if (gCurCtrl == swapb) {
			magicrect.top = 0;
			magicrect.left = 320 + gHOffset;
			magicrect.right = 640 + gHOffset;
			magicrect.bottom = 320;
			SetPort(bootywindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			CopyBits(&bootywindow->portBits, *gbuff2, &magicrect, &backrect, 0, 0L);
			ploticon3(129, (**swapb).contrlRect);
			do_equip();
iteminfoupdate:
			SetPort(bootywindow);
			BackPixPat(whitepat);
			ForeColor(blackColor);
			BackColor(whiteColor);
			CopyBits(*gbuff2, &bootywindow->portBits, &backrect, &magicrect, 0, 0L);
			RGBBackColor(&greycolor);
			make = 0;
			goto update2;
		}

		if (gCurCtrl == poolb) {
			ploticon3(133, (**poolb).contrlRect);
			pool();
			SetPort(bootywindow);
			TextSize(14);
			RGBBackColor(&greycolor);
			RGBForeColor(&cyancolor);
			for (t = 0; t <= charnum; t++) updatebooty(t);
			updatebootymoney(moneyicon, (**swapb).contrlRect);
			ploticon3(134, (**poolb).contrlRect);
		}

		if (gCurCtrl == shareb) {
			ploticon3(133, (**shareb).contrlRect);
			share();
			SetPort(bootywindow);
			TextSize(14);
			RGBBackColor(&greycolor);
			RGBForeColor(&cyancolor);
			for (t = 0; t <= charnum; t++) updatebooty(t);
			updatebootymoney(moneyicon, (**swapb).contrlRect);
			ploticon3(134, (**shareb).contrlRect);
		}

		if (gCurCtrl == uparrow) {
			if (hoverelem) {
				PenMode(patXor);
				FrameOval(&hoverrect);
				PenMode(patCopy);
				hoverelem = 0;
			}
			ploticon3(133, (**uparrow).contrlRect);
			BackColor(whiteColor);
			BackPixPat(whitepat);
			scroll_r.top = 0;
			scroll_r.bottom = 425;
			sound(141);
			while ((bootyitemindex > 0) && (StillDown())) {
				bootyitemindex--;
				for (t = 0; t < 4; t++) ScrollRect(&scroll_r, 0, 15, 0L);
				for (t = 0; t < bcols; t++) {
					temp = list[bootyitemindex * bcols + t];
					if (temp) {
						loaditem(abs(temp));
						ic.top = 25;
						ic.bottom = 57;
						ic.left = 50 * t + 16;
						ic.right = ic.left + 32;
						iconhand = GetCIcon(lookupicon(item.icon, (temp < 0) ? 1 : ident_flag));
						if (temp < 0) {
							magicrect.top = 17;
							magicrect.left = 50 * t + 8;
							magicrect.right = magicrect.left + 48;
							magicrect.bottom = 65;
							if (showmagic) PlotCIcon(&magicrect, showmagic);
						}
						if (iconhand) {
							PlotCIcon(&ic, iconhand);
							DisposCIcon(iconhand);
						}
					}
				}
			}
			ploticon3(134, (**uparrow).contrlRect);
		}

		if ((gCurCtrl == detect) && (detectavial)) {
forceident:
			if (!identflag)
				flashmessage((char *)"\pDiscovering magical items.", 350, 312, 60, 6001);
			else
				flashmessage((char *)"\pIdentifying items.", 350, 312, 60, 6001);
			SetPort(bootywindow);
			if (!identflag) ploticon3(129, (**detect).contrlRect);
			for (t = 0; t < 1000; t++) {
				if (list[t]) {
					loaditem(abs(list[t]));
					if (item.race[0]) list[t] = -abs(list[t]);
				}
			}
			if ((!identflag) && (detectavial)) {
				c[detectavial - 1].spellpoints -= 5;
				select[detectavial - 1] = 1;
			}
			listindex = 0;
			for (t = 0; t < 7; t++) {
				for (tt = 0; tt < bcols; tt++) {
					temp = list[bootyitemindex * bcols + t * bcols + tt];
					if (temp) {
						loaditem(abs(temp));
						iconhand = GetCIcon(lookupicon(item.icon, ident_flag));
						ic.top = t * 60 + 25;
						ic.left = tt * 50 + 16;
						ic.right = ic.left + 32;
						ic.bottom = ic.top + 32;
						if (temp < 0) {
							magicrect.top = t * 60 + 17;
							magicrect.left = tt * 50 + 8;
							magicrect.right = magicrect.left + 48;
							magicrect.bottom = magicrect.top + 48;
							if (showmagic) PlotCIcon(&magicrect, showmagic);
						}
						if (iconhand) {
							PlotCIcon(&ic, iconhand);
							DisposCIcon(iconhand);
						}
					}
				}
			}
			SetPort(bootywindow);
			if (!identflag) ploticon3(130, (**detect).contrlRect);
			identflag = 0;
		}

		if ((gCurCtrl == downarrow) && (numtreasure > bpage)) {
			if (hoverelem) {
				PenMode(patXor);
				FrameOval(&hoverrect);
				PenMode(patCopy);
				hoverelem = 0;
			}
			scroll_r.top = 15;
			scroll_r.bottom = 445;
			sound(141);
			ploticon3(133, (**downarrow).contrlRect);
			BackColor(whiteColor);
			BackPixPat(whitepat);
			while ((bootyitemindex * bcols < numtreasure - bpage) && (StillDown())) {
				bootyitemindex++;
				for (t = 0; t < 4; t++) ScrollRect(&scroll_r, 0, -15, 0L);
				for (t = 0; t < bcols; t++) {
					temp = list[bootyitemindex * bcols + t + bcols * 6];
					if (temp) {
						loaditem(abs(temp));
						iconhand = GetCIcon(lookupicon(item.icon, (temp < 0) ? 1 : ident_flag));
						ic.top = 385;
						ic.bottom = 417;
						ic.left = 50 * t + 16;
						ic.right = ic.left + 32;
						if (temp < 0) {
							magicrect.top = 377;
							magicrect.left = 50 * t + 8;
							magicrect.right = magicrect.left + 48;
							magicrect.bottom = 425;
							if (showmagic) PlotCIcon(&magicrect, showmagic);
						}
						if (iconhand) {
							PlotCIcon(&ic, iconhand);
							DisposCIcon(iconhand);
						}
					}
				}
			}
			ploticon3(134, (**downarrow).contrlRect);
		}

		if (gCurCtrl == charb) {
			charselectnew = point.v / 50;
			if (charselectnew <= charnum) {
				sound(83);
				buttonrect.top = 50 * charselectnew;
				buttonrect.left = 330 + gHOffset;
				buttonrect.right = 380 + gHOffset;
				buttonrect.bottom = buttonrect.top + 50;
				ploticon3(129, buttonrect);
				DrawPicture(grey, &selrect);
				selrect.top = buttonrect.top;
				selrect.bottom = buttonrect.bottom;
				DrawPicture(marker, &selrect);
				ploticon3(130, buttonrect);
			}
			continue;
		}

		if (charselectnew > -1) {
			leftindex = point.h / 50;
			downindex = (point.v / 62) + bootyitemindex;
			if (leftindex < bcols) {
				element = leftindex + downindex * bcols;
				if (list[element]) {
					itemid = abs(list[element]);
					if (itemid) {
						loaditem(itemid);
						if (BitAnd((long)gTheEvent.modifiers, (long)optionKey)) {
							reply = (list[element] < 0);
							magicrect.top = 0;
							magicrect.left = 320 + gHOffset;
							magicrect.right = 640 + gHOffset;
							magicrect.bottom = 320;
							SetPort(bootywindow);
							ForeColor(blackColor);
							BackColor(whiteColor);
							CopyBits(&bootywindow->portBits, *gbuff2, &magicrect, &backrect, 0, 0L);
							sound(30005);
							showiteminfo(itemid, (ident_flag || (list[element] < 0)) ? 1 : 0, item.pad1a[2], 0);
							goto iteminfoupdate;
						}
						if (twixt(itemid, 800, 802)) {
							for (t = 0; t < c[charselectnew].numitems; t++) {
								if (twixt(c[charselectnew].items[t].id, 800, 802)) {
									warn(32);
									make = 0;
									goto update2;
								}
							}
						}
						if ((c[charselectnew].numitems < 30) &&
							((unsigned short)(c[charselectnew].load + item.pad1a[0]) < c[charselectnew].loadmax)) {
							if ((item.pad1a[1] < 0) && (allowunique) && (checkforitem(abs(list[element]), 0, -1))) {
								warn(116);
								make = 0;
							} else {
								stacked = 0;
								if (autojoin && item.pad60[0]) {
									for (t = 0; t < c[charselectnew].numitems; t++) {
										if (c[charselectnew].items[t].id == item.itemid) {
											c[charselectnew].items[t].charge += item.pad1a[2];
											stacked = 1;
											break;
										}
									}
								}
								c[charselectnew].load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
								if (!stacked) {
									c[charselectnew].items[c[charselectnew].numitems].id = itemid;
									c[charselectnew].items[c[charselectnew].numitems].charge = item.pad1a[2];
									c[charselectnew].items[c[charselectnew].numitems].equip = 0;
									c[charselectnew].items[c[charselectnew].numitems].ident = 0;
									if ((abs(item.type) == 24) || (ident_flag) || (list[element] < 0))
										c[charselectnew].items[c[charselectnew].numitems].ident = 1;
									c[charselectnew].numitems++;
								}
								stacked = 0;
								movecalc(charselectnew);
								updatebooty(charselectnew);
							}
							if (hoverelem) {
								PenMode(patXor);
								FrameOval(&hoverrect);
								PenMode(patCopy);
								hoverelem = 0;
							}
							list[element] = 0;
							PenSize(4, 4);
							ic.top = (downindex - bootyitemindex) * 60 + 17;
							ic.left = leftindex * 50 + 8;
							ic.right = ic.left + 48;
							ic.bottom = ic.top + 48;
							temprect = ic;
							InsetRect(&temprect, 10, 10);
							tempcolor.red = Rand(32760) * 2;
							tempcolor.blue = Rand(32760) * 2;
							tempcolor.green = Rand(32760) * 2;
							for (t = 0; t < 24; t++) {
								RGBForeColor(&tempcolor);
								InsetRect(&ic, 1, 1);
								InsetRect(&temprect, -1, -1);
								PenMode(2);
								FrameOval(&temprect);
								PenMode(0);
								FrameOval(&ic);
#ifdef REALMZ_SDL_BUILD
								if ((t & 1) == 0) delay(1);
#endif
								PenMode(2);
								tempcolor.red = Rand(32760) * 2;
								tempcolor.blue = Rand(32760) * 2;
								tempcolor.green = Rand(32760) * 2;
								FrameOval(&temprect);
								PenMode(0);
								ForeColor(whiteColor);
								FrameOval(&ic);
							}
							PenSize(2, 2);
							/* Realmz Castle Tier 1: erase full sparkle footprint and redraw 3x3 neighborhood */
							srow = downindex - bootyitemindex;
							clearrect.left = leftindex * 50 - 6;
							if (clearrect.left < 0) clearrect.left = 0;
							clearrect.right = leftindex * 50 + 70;
							if (clearrect.right > 320 + gHOffset) clearrect.right = 320 + gHOffset;
							clearrect.top = srow * 60 + 3;
							if (clearrect.top < 0) clearrect.top = 0;
							clearrect.bottom = srow * 60 + 79;
							if (clearrect.bottom > 420) clearrect.bottom = 420;
							SetPort(bootywindow);
							BackPixPat(whitepat);
							EraseRect(&clearrect);
							r0 = (srow > 0) ? (srow - 1) : 0;
							r1 = (srow < 6) ? (srow + 1) : 6;
							c0 = (leftindex > 0) ? (leftindex - 1) : 0;
							c1 = (leftindex < bcols - 1) ? (leftindex + 1) : (bcols - 1);
							for (rr = r0; rr <= r1; rr++) {
								for (cc = c0; cc <= c1; cc++) {
									sidx = cc + (rr + bootyitemindex) * bcols;
									if (list[sidx]) {
										cellrect.top = rr * 60 + 25;
										cellrect.left = cc * 50 + 16;
										cellrect.right = cellrect.left + 32;
										cellrect.bottom = cellrect.top + 32;
										loaditem(abs(list[sidx]));
										iconhand = GetCIcon(lookupicon(item.icon, (list[sidx] < 0) ? 1 : ident_flag));
										if (list[sidx] < 0 && showmagic) {
											magicrect.top = rr * 60 + 17;
											magicrect.left = cc * 50 + 8;
											magicrect.right = magicrect.left + 48;
											magicrect.bottom = magicrect.top + 48;
											PlotCIcon(&magicrect, showmagic);
										}
										if (iconhand) {
											PlotCIcon(&cellrect, iconhand);
											DisposCIcon(iconhand);
										}
									}
								}
							}
							hoverelem = 0;
							sound(6002);
						} else {
							warn(43);
						}
					}
				}
			}
		}
				break;
			}
			break;
		}
	}
}
