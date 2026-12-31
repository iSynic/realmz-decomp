/* Realmz 5.1.5 -- bodycount.c */
/************************** bodycount (CODE 15 + 0x0004, 2114B) **************************/
void bodycount(void)
{
	DialogPtr bodyc;
	short count = 0;
	short maxtochose = 4;
	CCrsrHandle compassnew;
	short sel[110];
	short chosen = 0;

	for (t = 0; t < 110; t++) sel[t] = 0;

	for (t = 0; t < nummon33; t++) {
		monster33[t].beenattacked = monster33[t].condition[0] = monster33[t].condition[1] =
			monster33[t].condition[2] = monster33[t].condition[5] = monster33[t].condition[29] =
			monster33[t].condition[38] = 0;
		if (monster33[t].cansum < 0) monster33[t].traiter = 0;
		if ((monster33[t].stamina > 0) && (!monster33[t].traiter) && (monster33[t].cansum)) {
			sel[count++] = t + 1;
		}
	}

	if (!count) {
		updatenpcmenu();
		return;
	}

	compactheap();

	bodyc = GetNewDialog(173, 0L, (WindowPtr)-1L);
	gCurrent = bodyc;
	SetPort(bodyc);
	BackPixPat(base);
	ForeColor(yellowColor);
	MoveWindow(bodyc, leftshift + gHOffset / 2, downshift + gVOffset / 2, 0);
	ShowWindow(bodyc);
	EraseRect(&bodyc->portRect);
	DrawDialog(bodyc);
	ForeColor(blackColor);
	BackColor(whiteColor);
	TextFont(3);
	TextSize(10);

	sound(29999 + Rand(4));

	for (t = 0; t < count - 1; t++) {
		for (tt = 0; tt < count - 1; tt++) {
			if ((monster33[sel[tt] - 1].stamina < monster33[sel[tt + 1] - 1].stamina) ||
				(monster33[sel[tt + 1] - 1].cansum == -1)) {
				temp = sel[tt];
				sel[tt] = sel[tt + 1];
				sel[tt + 1] = temp;
			}
		}
	}

	for (t = 0; t < 32; t++) {
		if (sel[t]) {
			GetDItem(bodyc, t + 3, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			monsterupdate(sel[t] - 1, buttonrect);

			if ((monster33[abs(sel[t]) - 1].cansum == -1) && (chosen < 18)) {
				downbutton(0);
				sel[t] = -abs(sel[t]);
				chosen++;
			}
		}
	}

	for (t = 0; t < 32; t++)
		if (sel[t] < 0) maxtochose++;
	if (maxtochose > 18) maxtochose = 18;

	for (t = 0; t < 10; t++) {
		if (sel[t] > 0) {
			GetDItem(bodyc, t + 3, &itemType, &itemHandle, &buttonrect);
			if (chosen < maxtochose) {
				downbutton(0);
				sel[t] = -abs(sel[t]);
				chosen++;
			}
		}
	}

over:
	gCurrent = bodyc;
	SetPort(bodyc);
	sound(29999 + Rand(4));
	ForeColor(blackColor);
	BackColor(whiteColor);
	BeginUpdate(bodyc);
	EndUpdate(bodyc);

	if (((147 - chosen + maxtochose) < 147) || ((147 - chosen + maxtochose) > 154))
		compassnew = GetCCursor(147);
	else
		compassnew = GetCCursor(147 - chosen + maxtochose);
	if (compassnew) {
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(bodyc, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 2) goto out;

		if ((itemHit > 2) && (itemHit < 35)) {
			if (((chosen > (maxtochose - 1)) && (sel[itemHit - 3] > 0)) || (!sel[itemHit - 3])) {
toomany:
				TextMode(1);
				TextSize(12);
				ForeColor(yellowColor);
				DialogStr(41, (StringPtr)"\pYou have already bagged your limit -OR- there is no monster here.");
				sound(6000);
				delay(80);
				DialogStr(41, (StringPtr)"\p");
				goto over;
			} else if (sel[itemHit - 3] < 0) {
				if (monster33[abs(sel[itemHit - 3]) - 1].cansum == -1) {
					upbutton(0);
					sound(141);
					sel[itemHit - 3] = abs(sel[itemHit - 3]);
					chosen--;

					TextMode(1);
					TextSize(12);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					DialogStr(41, (StringPtr)"\pThis creature may be important to the scenario.  Leave behind at your own risk.");
					sound(6000);
					delay(80);
					DialogStr(41, (StringPtr)"\p");
					goto over;
				}
				upbutton(0);
				sound(141);
				sel[itemHit - 3] = abs(sel[itemHit - 3]);
				chosen--;
			} else if (chosen < maxtochose) {
				downbutton(0);
				sound(141);
				sel[itemHit - 3] = -abs(sel[itemHit - 3]);
				chosen++;
			} else {
				goto toomany;
			}
		}

		if (((147 - chosen + maxtochose) < 147) || ((147 - chosen + maxtochose) > 154))
			compassnew = GetCCursor(147);
		else
			compassnew = GetCCursor(147 - chosen + maxtochose);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
	}

out:
	if (chosen > 18) chosen = 18;
	heldover = chosen;
	for (t = 0; t < 32; t++) {
		if ((sel[t] < 0) && (--chosen >= 0)) {
			holdover[chosen] = monster33[abs(sel[t]) - 1];
			for (tt = 0; tt < 4; tt++)
				if (holdover[chosen].condition[tt] > 0) holdover[chosen].condition[tt] = 0;
			holdover[chosen].condition[35] = 0;
			monster33[abs(sel[t]) - 1].stamina = monster33[abs(sel[t]) - 1].hd = 0;
			for (tt = 0; tt < 6; tt++) monster33[abs(sel[t]) - 1].items[tt] = 0;
			for (tt = 0; tt < 3; tt++) monster33[abs(sel[t]) - 1].money[tt] = 0;
		}
	}
	for (t = 0; t < 100; t++) monster33[t].stamina = 0;
	DisposDialog(bodyc);
	updatenpcmenu();
}

/************************** monsterupdate (CODE 15 + 0x0824, 340B) ***********************/
short monsterupdate(short who, Rect where)
{
	ForeColor(yellowColor);
	MoveTo(where.left + 5, where.bottom + 14);
	string(monster33[who].stamina);
	MoveTo(where.left + 40, where.bottom + 14);
	string(monster33[who].staminamax);

	ForeColor(whiteColor);
	MoveTo(where.left + 5, where.bottom + 29);
	string(monster33[who].spellpoints);
	MoveTo(where.left + 40, where.bottom + 29);
	string(monster33[who].maxspellpoints);

	if (monster33[who].cansum == -1) {
		icon.top = where.top;
		icon.left = where.left;
		icon.right = where.left + 64;
		icon.bottom = where.top + 64;
		ploticon2(2003);
	}

	iconhand = 0L;
	iconhand = GetCIcon(monster33[who].iconid);

	if (!monster33[who].size) InsetRect(&where, 19, 19);
	if (monster33[who].size == 2) InsetRect(&where, 3, 19);
	if (monster33[who].size == 1) InsetRect(&where, 19, 3);
	if (monster33[who].size == 3) InsetRect(&where, 3, 3);

	if (iconhand) {
		PlotCIcon(&where, iconhand);
		DisposCIcon(iconhand);
	}
	return 0;
}

/************************** updatenpcmenu (CODE 15 + 0x099A, 198B) ***********************/
void updatenpcmenu(void)
{
	short t;

	DisableItem(gNPC, 0);

	for (t = 1; t <= 20; t++) {
		SetItem(gNPC, t, (StringPtr)"\p ");
		DisableItem(gNPC, t);
		SetItemIcon(gNPC, t, 0);
	}

	for (t = 1; t <= heldover; t++) {
		EnableItem(gNPC, 0);
		EnableItem(gNPC, t);
		strcpy((char *)tempstr, holdover[t - 1].monname);
		CtoPstr((char *)tempstr);
		SetItem(gNPC, t, tempstr);
		if (holdover[t - 1].iconid < 512)
			SetItemIcon(gNPC, t, holdover[t - 1].iconid);
		holdover[t - 1].target = 0;
		holdover[t - 1].beenattacked = 0;
	}
	SetMenuBar(myMenuBar);
	InsertMenu(gSound, -1);
	InsertMenu(gSpeed, -1);
	DrawMenuBar();
}
