/* Realmz 4.1.2 -- main.c */
/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * Realmz Castle fix: live scrollbar thumb action proc so shop & character item
 * lists update continuously while dragging the scrollbar thumb.
 */
static pascal void shoplivescroll(ControlHandle ctl, short part)
{
	(void)ctl;
	(void)part;
	skip_s = TRUE;
	Display(0);
	skip_s = FALSE;
}
/* *** END CHANGES *** */

/**************************** shopchoice (CODE 3 + 0x4B48, 4266B) ****************************/
/* Handles all shop/inventory window button clicks, scrollbar tracking, and item actions     */
short shopchoice(short key)
{
	Rect pickrect;
	long t_start, t_end;
	register short update = FALSE;
	register short idx;

	didattack_s = FALSE;
	SetPort(gshop);

	if (!key)
	{
		point = gTheEvent.where;
		GlobalToLocal(&point);
		thePart = FindControl(point, gshop, &gCurCtrl);
	}

	c[cl] = characterl;
	if (cr != -1)
		c[cr] = characterr;

	if ((gCurCtrl != shopitemsvert) && (gCurCtrl != charitemsvert))
	{
		temp = shopselection;
		if ((gCurCtrl == goitems) || (key == 0x2269))
		{
			ploticon3(132, (**goitems).contrlRect);
			if (canshop)
				saveshop(1, "");
			if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
			{
				c[cl] = characterl;
				if (cr != -1) c[cr] = characterr;
				shop_flag_a9f0 = 1;
				if (question(-6))
					swap_money();
			}
			/* Added in 3.3: deposit pooled money into bank if inbank */
			if (inbank)
			{
				bankmoney[0] += moneypool[0];
				bankmoney[1] += moneypool[1];
				bankmoney[2] += moneypool[2];
			}
			DisposeWindow(gshop);
			gshop = 0L;
			charselectnew = cl;
			inshop = FALSE;
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			return -1;
		}

		if ((gCurCtrl == moneybut) || (key == 0x2e6d))
		{
			sound(141);
			ploticon3(132, (**moneybut).contrlRect);
			c[cl] = characterl;
			if (cr != -1) c[cr] = characterr;
			swap_money();
			characterl = c[cl];
			if (cr != -1) characterr = c[cr];
			Showitems(1);
		}

		if (canshop)
		{
			if ((gCurCtrl == shopctl_f17e) && (cr != -1))
				gCurCtrl = weapons;
			if (gCurCtrl == weapons)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**weapons).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 0;
				update = TRUE;
			}
			if (gCurCtrl == helms)
			{
				sound(141);
				didattack_s = 4;
				buttonrect = (**helms).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 400;
				update = TRUE;
			}
			if (gCurCtrl == armor)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**armor).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 200;
				update = TRUE;
			}
			if (gCurCtrl == magic)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**magic).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 600;
				update = TRUE;
			}
			if (gCurCtrl == supplies)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**supplies).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 800;
				update = TRUE;
			}
		}

		if (shop_s)
			SetCtlMax(shopitemsvert, 191);

		if ((gCurCtrl == poolshop) || (key == 0x2370))
		{
			ploticon3(133, (**poolshop).contrlRect);
			pool();
			showgold();
			ploticon3(134, (**poolshop).contrlRect);
		}

		if ((gCurCtrl == shareshop) || (key == 0x0173))
		{
			ploticon3(133, (**shareshop).contrlRect);
			share();
			showgold();
			ploticon3(134, (**shareshop).contrlRect);
		}

		if (gCurCtrl == rightarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 314 + gHOffset / 2, 388, 336 + gHOffset / 2, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(143);
					}
					else
					{
						if (cr != -1) {
							c[cr] = characterr;
							movecalc(cr);
							compactitems(cr);
						}
						cr = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 262 + gHOffset / 2, 388, 284 + gHOffset / 2, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(143);
					}
					else
					{
						c[cl] = characterl;
						movecalc(cl);
						compactitems(cl);
						cl = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftcharacter)
		{
			ploticon3(129, (**leftcharacter).contrlRect);
			sound(141);
			charselectnew = cl;
			movecalc(cl);
			viewcharacter(cl, 0);
			Showitems(1);
		}

		if ((gCurCtrl == rightcharacter) && (shop_s == FALSE))
		{
			ploticon3(129, (**rightcharacter).contrlRect);
			sound(141);
			charselectnew = cr;
			movecalc(cr);
			viewcharacter(cr, 0);
			charselectnew = cl;
			Showitems(1);
		}

		if ((update) && (cr > -1) && (canshop))
		{
			/* Changed in 3.3: redraw bottom bar, left portrait & name here */
			SetRect(&itemRect, gHOffset / 2, 387, gHOffset / 2 + 640, 460);
			pict(148, itemRect);
			if (screensize)
			{
				itemRect.left = 0;
				itemRect.right = 80;
				pict(217, itemRect);
				itemRect.left += 720;
				itemRect.right += 720;
				pict(217, itemRect);
			}
			itemRect.top = 402;
			itemRect.left = 17 + gHOffset / 2;
			itemRect.bottom = 434;
			TextSize(16);
			ForeColor(yellowColor);
			show_shop_name_pos(0);
			TextMode(1);
			CtoPstr_s(c[cl].name);
			DrawString((ConstStr255Param)c[cl].name);
			PtoCstr_s(c[cl].name);
			plotportrait(characterl.portrait, itemRect, characterl.caste, cl);
			gCurCtrl = rightarrow;
			SetCtlValue(rightarrow, 0);
			cr = -1;
			change(1, 0);
		}

		if (((temp != shopselection) && (cr == -1)) || (update))
		{
			gCurCtrl = shopitemsvert;
			SetCtlValue(shopitemsvert, 0);
			Display(0);
		}
	}

	if ((gCurCtrl == departshop) || (key == 0x240D) || (key == 0x0264))
	{
		sound(141);
		ploticon3(132, (**departshop).contrlRect);
		if (canshop)
			saveshop(1, "");
		if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
		{
			c[cl] = characterl;
			if (cr != -1) c[cr] = characterr;
			shop_flag_a9f0 = 1;
			if (question(-6))
				swap_money();
		}
		if (inbank)
		{
			bankmoney[0] += moneypool[0];
			bankmoney[1] += moneypool[1];
			bankmoney[2] += moneypool[2];
		}
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		DisposeWindow(gshop);
		gshop = 0L;
		inshop = FALSE;
		if (indung)
		{
			updatemain(TRUE, -1);
#ifdef REALMZ_UNIFIED_BUILD
			threed(-1L, 0, 0, 0);
#else
			threed(-1L, 0L, 0L);
#endif
		}
		return -3;
	}

	if (gCurCtrl == shopitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(shopitemsvert, point, (ProcPtr)shoplivescroll);
			skip_s = TRUE;
			Display(0);
			skip_s = FALSE;
		}
		else
		{
			thePart = TrackControl(shopitemsvert, point, 0L);
			scrollitems(gCurCtrl, thePart);
		}
	}
	else if (gCurCtrl == charitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(charitemsvert, point, (ProcPtr)shoplivescroll);
			skip_s = TRUE;
			Display(0);
			skip_s = FALSE;
		}
		else
		{
			thePart = TrackControl(charitemsvert, point, 0L);
			scrollitems(gCurCtrl, thePart);
		}
	}
	else if (((point.h > 389 + gHOffset / 2) && (point.h < 423 + gHOffset / 2)) || ((point.h > 9) && (point.h < 43)))
	{
		gshopitem = 0;
		gCurCtrl = shopitemsvert;
		curControlValue = GetCtlValue(shopitemsvert);
		ischar_s = FALSE;
		if (point.h < 320)
		{
			gCurCtrl = charitemsvert;
			curControlValue = GetCtlValue(charitemsvert);
			ischar_s = TRUE;
		}

		if ((point.v > 15) && (point.v < 48)) gshopitem = 1;
		if ((point.v > 55) && (point.v < 88)) gshopitem = 2;
		if ((point.v > 95) && (point.v < 128)) gshopitem = 3;
		if ((point.v > 135) && (point.v < 168)) gshopitem = 4;
		if ((point.v > 175) && (point.v < 208)) gshopitem = 5;
		if ((point.v > 215) && (point.v < 248)) gshopitem = 6;
		if ((point.v > 255) && (point.v < 288)) gshopitem = 7;
		if ((point.v > 295) && (point.v < 328)) gshopitem = 8;
		if ((point.v > 335) && (point.v < 368)) gshopitem = 9;

		itemidx = gshopitem + curControlValue;
		if ((gshopitem > characterl.numitems) && (ischar_s))
			gshopitem = 0;
		if ((gshopitem > characterr.numitems) && (!ischar_s) && (shop_s == FALSE))
			gshopitem = 0;
		if ((!theshop_num[shopselection + gshopitem + curControlValue - 1]) && (!ischar_s) && (cr == -1))
			gshopitem = 0;

		if (point.h < 300)
			quickinfo(cl, itemidx - 1, c[cl].items[itemidx - 1].id, 1);
		else if (cr > -1)
			quickinfo(cr, itemidx - 1, c[cr].items[itemidx - 1].id, 1);
		else
			quickinfo(-1, -1, theshop_id[shopselection + gshopitem + curControlValue - 1], 1);

		if ((gshopitem) && (!ischar_s))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (cr != -1)
				{
					if (c[cr].items[itemidx - 1].equip)
						removeitem(cr, itemidx - 1, TRUE, FALSE);
					else
						wear(cr, itemidx - 1, TRUE);
					characterr = c[cr];
					gCurCtrl = rightarrow;
					change(FALSE, TRUE);
					select[cr] = TRUE;
				}
			}
			else if ((cr != -1) && (!c[cr].items[itemidx - 1].equip))
			{
				moveicon();
				ischar_s = FALSE;
			}
			else if ((cr != -1) && (c[cr].items[itemidx - 1].equip))
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else if (!BitAnd(gTheEvent.modifiers, controlKey))
				{
					t_start = TickCount();
					while (StillDown())
					{
						t_end = GetDblTime() + t_start;
						if (TickCount() > t_end)
						{
							warn(60);
							delay(20);
						}
					}
				}
			}
			else
				moveicon();
		}

		if ((gshopitem) && (ischar_s))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (c[cl].items[itemidx - 1].equip)
				{
					removeitem(cl, itemidx - 1, TRUE, FALSE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
				else
				{
					wear(cl, itemidx - 1, TRUE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
			}
			else if (c[cl].items[itemidx - 1].equip)
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else if (!BitAnd(gTheEvent.modifiers, controlKey))
				{
					t_start = TickCount();
					while (StillDown())
					{
						t_end = GetDblTime() + t_start;
						if (TickCount() > t_end)
						{
							warn(60);
							delay(20);
						}
					}
				}
			}
			else
				moveicon();
		}
	}
	return 0;
}

/****************************** checkforerrors (0xA0052DB8, 152B) ****************************/
/* Repairs legacy character records whose name byte shifted by 1. */
short checkforerrors(void)
{
	short s, u;

	if (characterl.name[0] < 'A') {
		characterl.age = -4L;
		for (u = 0; u < 7; u++) {
			for (s = 0; s < 12; s++) {
				characterl.spellbook[u][s] = characterl.spellbook[u][s + 1];
			}
		}
		for (s = 0; s < 30; s++) {
			characterl.name[s] = characterl.name[s + 1];
		}
		savechar(-1);
		return 1;
	}
	return 0;
}

/****************************** compactheap (0xA0052E62, 580B) *******************************/
/* Compacts Mac heap (in unified build delegates to MaxMem without touching GWorld handles). */
long compactheap(void)
{
	long grow;

	return MaxMem(&grow);
}

/****************************** fadeinout (0xA00530B4, 156B) *********************************/
/* Screen gamma fade-in (0) / fade-out (1) wrapper. */
void fadeinout(short mode, short speed)
{
#ifdef REALMZ_UNIFIED_BUILD
	fade_gamma(mode, speed);
#else
	if (!mode) fade_gamma(0, speed);
	else fade_gamma(1, speed);
#endif
}

/****************************** regscen_pc_custom (0xA0023BDE, 1316B) **********************/
/* Custom scenario PC/cross-platform registration dialog added in Realmz 7.1.2. */
short regscen_pc_custom(void)
{
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Registration gating disabled (matches modern Realmz Castle build).
	 */
	reg_status_33 = 0x42;
	return 1;
	/* *** END CHANGES *** */
#if 0
	long regtotal, testval;
	short i;
	char regname[30];
	char scendata1[24], scendata2[24];
	char scenmenu[64];

	flashmessage("Enter your registration name for this scenario.", 40, 30, 0, -1);
	getword();
	flashmessage("", 40, 30, 0, -1);
	PtoCstr((StringPtr)tempstr);
	for (i = 0; i < 26; i++)
	{
		tempstr[i] = (char)toupper((unsigned char)tempstr[i]);
	}
	tempstr[26] = 0;
	regtotal = serial;
	for (i = 1; i < (short)strlen((char *)tempstr); i++)
	{
		if (tempstr[i] != 0)
		{
			regtotal += (short)((char)tempstr[i] * i)
				- (short)((short)(char)tempstr[i] * (short)(char)tempstr[i - 1]);
		}
	}
	regtotal = (regtotal + 999) % ((serial / 333) * 456) + 999
		+ ((serial / 333 + 450) % (regtotal * 96)) * 512;

	getfilename("Data RI");
	fp = fopen(filename, "rb");
	if (fp == NULL) scratch(700);
	fseek(fp, 20L, 0);
	fread(scendata1, 20, 1, fp);
	fread(scendata2, 20, 1, fp);
	fclose(fp);

	for (i = 0; i < 20; i++)
	{
		scendata2[i] = (char)(scendata2[i] - scendata1[i]);
		regname[i] = (char)(regname[i] - scendata2[i]);
	}
	for (i = 0; i < 20; i++)
	{
		regname[i] = (char)toupper((unsigned char)regname[i]);
		scendata2[i] = (char)toupper((unsigned char)scendata2[i]);
	}
	for (i = 0; i < (short)strlen(regname); i++)
	{
		regtotal += (short)((unsigned char)regname[i] * 1689);
	}
	for (i = 0; i < (short)strlen(scendata2); i++)
	{
		regtotal -= (short)((unsigned char)scendata2[i] * 423);
	}

	GetItem(gScenMenu_33, scen_num_33, (StringPtr)scenmenu);
	PtoCstr((StringPtr)scenmenu);
	for (i = 0; i < 60; i++)
	{
		scenmenu[i] = (char)toupper((unsigned char)scenmenu[i]);
	}
	for (i = 0; i < (short)strlen(scenmenu); i++)
	{
		regtotal += (long)(unsigned char)scenmenu[i] * 112233L;
	}

	flashmessage("Now enter your registration number for this scenario.", 40, 30, 0, -1);
	getword();
	StringToNum((StringPtr)tempstr, &testval);
	if ((testval < 999) && (testval != 0))
	{
		sound(0);
	}
	flashmessage("", 40, 30, 0, -1);

	if (FrontWindow() == look)
	{
		SetPort(splash_win_33);
		RGBBackColor(&greycolor);
		EraseRect(&maprect);
	}
	if (regtotal == testval)
	{
		FlushEvents(everyEvent, 0);
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		flashmessage("Please keep your registration name and number in a safe place.  We cannot stress this enough.", 150, 50, 1101, 0);
		flashmessage("If you begin a NEW ADVENTURE, you will need to re-enter these codes at this point in the future.", 150, 50, 1100, 0);
		flashmessage("Do not distribute any saved game files beyond this point for any reason.  Thanks and have fun.", 150, 50, 1102, 0);
		centerpict();
		setfree2(0);
		reg_status_33 = 0x42;
		return 1;
	}
	warn(78);
	if (FrontWindow() == look)
	{
		SetPort(splash_win_33);
		RGBBackColor(&greycolor);
	}
	return 0;
#endif
}

/****************************** regscen (0xA0022E36, 3486B) **********************************/
/* Scenario registration dialog wrapper (delegates to registergame in unified build). */
short regscen(short quietmode)
{
	return registergame(quietmode);
}

/****************************** aboutrealmz (0xA0072032, 1844B) ******************************/
/* About Realmz / registration dialog (DLOG 166). */
void aboutrealmz(void)
{
	GrafPtr oldport;
	DialogPtr aboutdlg;
	DialogPtr dummydlg;
	long noteid = 0;
	short randomcon[9] = { 738, 752, 724, 741, 755, 790, 718, 713, 731 };
	char fname[256];
	FILE *fp;

changed:
	sound(10107);
	GetPort(&oldport);
	if (look) in();

	savepref();
	getpref();

	reg_check_33 = reg_serial_33;
	BitClr(&reg_check_33, 6L);
	NumToString(reg_serial_33, tempstr);
	GetVersStr(1);

	if (BitTst(&reg_serial_33, 6L))
		ParamText(tempstr, (StringPtr)"\pUnregistered", versionstr, (StringPtr)"\p");
	else
		ParamText(tempstr, Name_String, versionstr, (StringPtr)"\p");

	aboutdlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
	SetPort(aboutdlg);
	BackPixPat(base);
	TextFont(defaultfont);
	gCurrent = aboutdlg;
	ForeColor(yellowColor);
	MoveWindow(aboutdlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(aboutdlg);
	EraseRect(&aboutdlg->portRect);
	DrawDialog(aboutdlg);

	GetDItem(aboutdlg, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, (StringPtr)"\p");

	temp = Rand(9) - 1;
	iconhand = GetCIcon(randomcon[temp]);
	if (iconhand) {
		itemRect.bottom = itemRect.top + (**iconhand).iconBMap.bounds.bottom;
		itemRect.right = itemRect.left + (**iconhand).iconBMap.bounds.bottom;
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	sound(30000);
	delay(20);
	sound(10141);

	BeginUpdate(aboutdlg);
	EndUpdate(aboutdlg);
	FlushEvents(everyEvent, 0);

	for (;;) {
donothing:
		SystemTask();
		GetNextEvent(everyEvent, &gTheEvent);

		if (IsDialogEvent(&gTheEvent)) {
			if (BitAnd(gTheEvent.message, charCodeMask) == 13) {
				FlushEvents(everyEvent, 0);
				gTheEvent.what = itemHit = 0;
				gTheEvent.message = 0L;
				gTheEvent.when = 0L;
			}

			DialogSelect(&gTheEvent, &dummydlg, &itemHit);

			if (itemHit == 13) {
				orderform();
				itemHit = 0;
				DisposDialog(aboutdlg);
				goto changed;
			}

			if (itemHit == 11) {
				GetDItem(aboutdlg, 16, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				StringToNum(tempstr, &noteid);
				if (!StringWidth(tempstr)) goto donothing;

				if (noteid == 911) {
showmoviestuff:
					BitSet(&reg_serial_33, 8L);
					BitSet(&reg_serial_33, 6L);
					savepref();
					flashmessage((char *)"\pIf you have registered your copy with Fantasoft, contact us to get your new codes for this version.", 50, 150, 0, 1101);
					flashmessage((char *)"\pRead the document 'Re-Registration Request' that is in your Realmz folder for details.", 50, 150, 0, 1100);
					goto goon;
				}

				if ((noteid > 0) && (noteid < 700)) {
					flashmessage((char *)"\pEnter the SERIAL NUMBER, (Not registration code) of your old copy.", 30, 40, -1, 5000);
					getword();
					flashmessage((char *)"\p", 30, 40, -1, 0);
					StringToNum((StringPtr)gotword, &templong);

					if (noteid != templong % 666) {
						flashmessage((char *)"\pWrong...", 50, 150, 0, 5000);
						goto showmoviestuff;
					}

					setfree(templong);

					if (!BitTst(&templong, 8L)) {
						warn(77);
						DisposDialog(aboutdlg);
						goto changed;
					}

					FlushEvents(everyEvent, 0);
					GetNextEvent(everyEvent, &gTheEvent);

					reg_serial_33 = templong;
					BitSet(&reg_serial_33, 8L);
					BitSet(&reg_serial_33, 6L);
					reg_check_33 = reg_serial_33;

					strcpy(fname, (char *)tempstr);
					if ((fp = fopen(fname, "r+b")) != NULL) {
						fwrite(&reg_check_33, sizeof(reg_check_33), 1, fp);
						fclose(fp);
					}
					savepref();
					getpref();
					flashmessage((char *)"\pResetting this copy to the old serial number.  You may now register with your old registration codes.", 30, 40, 0, 5000);
					flashmessage((char *)"\pRealmz will now quit.  Run again to register.", 30, 40, 0, 5000);
					exit(0);
				}

				Name(1);
				templong = ((reg_check_33 / 24) + 24) * 15 - 256;
				if (noteid == templong) {
					flashmessage((char *)"\pWrong...", 50, 150, 0, 5000);
					goto showmoviestuff;
				}
				templong += 100;
				if (noteid == templong) {
					FlushEvents(everyEvent, 0);
					GetNextEvent(everyEvent, &gTheEvent);
					BitClr(&reg_serial_33, 6L);
					savepref();
					flashmessage((char *)"\pCopy down your Serial Number and Registration Codes.  You will need them to re-register future versions.", 50, 150, 0, 1101);
					flashmessage((char *)"\pWe are really serious. You will NEED those codes. Copy them down and put them under your pillow.", 50, 150, 0, 1100);
					goto goon;
				} else {
					GetIndString(tempstr, 3, 1);
					GetIndString(tempstr, 6002, 2);
					flashmessage((char *)tempstr, 50, 150, 400, 6000);
					DisposDialog(aboutdlg);
					goto changed;
				}
			}

			if (itemHit == 12) goto goon;
		}
	}

goon:
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		gCurrent = background;
		DialogStr(2, (StringPtr)"\p");
		DialogStr(3, (StringPtr)"\p");
		DisposDialog(aboutdlg);
		DrawDialog(background);
	} else {
		DisposDialog(aboutdlg);
		if (!incombat) updatemain(FALSE, -1);
	}
	FlushEvents(everyEvent, 0);
}
