/* Realmz 6.1.2 -- new_515_seg11.c */

/********************** viewcharacter (0xA0080CC8, 4718B) ************************/
/* Updated in 6.1.2: compactheap(), inline character name editing (item 67).       */
void viewcharacter(char who, char mode)
{
	DialogPtr statsdlg, agedlg;
	Boolean nameedit = FALSE;
	long score;
	short age_yr;
	short *race_ages;
	char *race_mods;

	if (!reducesound) sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);

redraw_main:
	for (;;) {
		SetPort(gGeneration);
		TextFont(font);
		BackPixPat(base);
		MoveWindow(gGeneration, leftshift + gHOffset / 2, downshift + gVOffset / 2, FALSE);
		ShowWindow(gGeneration);
		EraseRect(&thePort->portRect);
		DrawDialog(gGeneration);
		BeginUpdate(gGeneration);
		EndUpdate(gGeneration);
		gCurrent = gGeneration;
		SetCCursor(sword);

		calcw(who);
		characterl = c[who];
		compactheap();
		charselectnew = who;
		ShowStats(1);

		GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
		plotportrait(c[who].portrait, itemRect, c[who].caste, who);

		GetDItem(gGeneration, 80, &itemType, &itemHandle, &itemRect);
		ploticon3(c[who].iconid, itemRect);

		for (t = 0; t <= charnum; t++) {
			GetDItem(gGeneration, t + 73, &itemType, &itemHandle, &itemRect);
			if (who == t) ploticon3(129, itemRect);
			InsetRect(&itemRect, 9, 9);
			plotportrait(c[t].portrait, itemRect, c[t].caste, -1);

			GetDItem(gGeneration, t + 90, &itemType, &itemHandle, &buttonrect);
			downbutton(0);

			GetDItem(gGeneration, t + 84, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
		}

		for (;;) {
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);

			if (nameedit && (itemHit != 67)) {
				nameedit = FALSE;
				if (!question(-7)) {
					minus(c[who].name, 0);
					GetDItem(gGeneration, 67, &itemType, &itemHandle, &buttonrect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					characterl = c[who];
					strcpy(characterl.name, (char *)tempstr);
					savecharacter(-1);
					c[who] = characterl;
					ShowStats(1);
					needupdate = 1;
					flashmessage("\pYou should save your game now to make changes permient.", 50, 50, 0, 6000);
					goto redraw_main;
				}
			}

			if (itemHit == 67) {
				nameedit = TRUE;
				ForeColor(whiteColor);
				GetDItem(gGeneration, 67, &itemType, &itemHandle, &buttonrect);
				GetIText(itemHandle, tempstr);
				DialogStr(67, tempstr);
			}

			if ((itemHit == 3) && (look)) {
				downbutton(0);
				if (showpartyinfo(who, who, 0, 1, who) >= 0) {
					characterl = c[who];
					ShowStats(1);
				}
				upbutton(0);
			}
			if ((itemHit == 2) && (look)) {
				downbutton(0);
				showpartyinfo(who, who, 0, 0, who);
				upbutton(0);
			}
			if ((itemHit == 4) && (look)) {
				downbutton(0);
				characterl = c[who];
				showspecial();
				gCurrent = gGeneration;
				ShowStats(1);
			}
			if ((itemHit == 5) && (look)) {
				downbutton(0);
				showpartyinfo(who, who, 0, 2, who);
				upbutton(0);
			}

			if ((itemHit > 83) && (itemHit < 90) && (mode != 1) && (itemHit - 84 <= charnum))
				itemHit -= 11;

			if (itemHit == 97) {
				characterl = c[who];
				pickrace_515(1);
				break;
			}
			if (itemHit == 96) {
				characterl = c[who];
				NEW_515_seg03_4598(1);
				break;
			}
			if (itemHit == 100) {
				/* Career Statistics dialog (DLOG 177) */
				if (!reducesound) sound(3000);
				statsdlg = GetNewDialog(177, 0L, (WindowPtr)-1L);
				SetPort(statsdlg);
				BackPixPat(base);
				MoveWindow(statsdlg, leftshift + gHOffset / 2, downshift + gVOffset / 2, FALSE);
				ShowWindow(statsdlg);
				EraseRect(&thePort->portRect);
				ForeColor(yellowColor);
				DrawDialog(statsdlg);
				BeginUpdate(statsdlg);
				EndUpdate(statsdlg);
				gCurrent = statsdlg;

				for (t = 0; t <= charnum; t++) {
					GetDItem(statsdlg, t + 78, &itemType, &itemHandle, &itemRect);
					plotportrait(c[t].portrait, itemRect, c[t].caste, -1);
					if (who == t) {
						GetDItem(statsdlg, t + 72, &itemType, &itemHandle, &itemRect);
						ploticon3(129, itemRect);
					}
				}

				for (;;) {
					GetDItem(statsdlg, 86, &itemType, &itemHandle, &itemRect);
					EraseRect(&itemRect);
					plotportrait(c[who].portrait, itemRect, c[who].caste, who);

					GetDItem(statsdlg, 87, &itemType, &itemHandle, &itemRect);
					EraseRect(&itemRect);
					ploticon3(c[who].iconid, itemRect);

					ForeColor(yellowColor);
					TextSize(20);
					TextFace(bold);
					TextFont(font);
					CtoPstr(c[who].name);
					DialogStr(37, (StringPtr)c[who].name);
					PtoCstr(c[who].name);

					TextFont(defaultfont);
					TextSize(12);
					TextFace(0);

					score = ((c[who].stat_damdealt - c[who].stat_damtaken) / 20)
						- (c[who].stat_unconscious * 35)
						- (c[who].stat_deaths * 75)
						+ (c[who].stat_kills * 3)
						+ (c[who].stat_s10 * 2)
						+ (c[who].stat_s11 * 3)
						- (c[who].stat_spellscast * 3)
						+ c[who].stat_dodges
						- (c[who].stat_misses * 2)
						+ c[who].stat_hits
						- (c[who].stat_timeshit * 2)
						- c[who].stat_s12;
					DialogNumLong(6, score);

					RGBForeColor(&goldcolor);
					DialogNumLong(26, c[who].stat_damdealt);
					DialogNumLong(27, c[who].stat_hits);
					DialogNumLong(42, c[who].stat_dodges);
					DialogNumLong(28, c[who].stat_kills);
					DialogNumLong(30, c[who].stat_s10);
					DialogNumLong(35, c[who].stat_s11);

					ForeColor(whiteColor);
					DialogNumLong(71, -c[who].stat_s12);
					DialogNumLong(33, c[who].stat_spellscast);
					DialogNumLong(31, c[who].stat_damtaken);
					DialogNumLong(32, c[who].stat_timeshit);
					DialogNumLong(43, c[who].stat_misses);
					DialogNumLong(29, c[who].stat_unconscious);
					DialogNumLong(34, c[who].stat_deaths);

					FlushEvents(everyEvent, 0);
					for (;;) {
						ModalDialog(0L, &itemHit);
						if ((itemHit > 71) && (itemHit < 78) && (itemHit - 72 <= charnum))
							break;
						if (itemHit == 58) {
							DisposDialog(statsdlg);
							goto redraw_main;
						}
					}
					GetDItem(statsdlg, itemHit, &itemType, &itemHandle, &buttonrect);
					GetDItem(statsdlg, who + 72, &itemType, &itemHandle, &itemRect);
					ploticon3(130, itemRect);
					ploticon3(129, buttonrect);
					sound(141);
					who = (char)(itemHit - 72);
				}
			}
			if (itemHit == 98) {
				/* Age Chart dialog (DLOG 191) */
				if (!reducesound) sound(3000);
				load_race_caste_515(c[who].race, 0);
				agedlg = GetNewDialog(191, 0L, (WindowPtr)-1L);
				SetPort(agedlg);
				MoveWindow(agedlg, leftshift + gHOffset / 2, downshift + gVOffset / 2, FALSE);
				ShowWindow(agedlg);
				EraseRect(&thePort->portRect);
				TextFace(bold);
				TextFont(font);
				ForeColor(yellowColor);
				BackPixPat(base);
				TextSize(18);
				DrawDialog(agedlg);
				BeginUpdate(agedlg);
				EndUpdate(agedlg);
				gCurrent = agedlg;

				DialogStr(7, (StringPtr)"\pYouth");
				DialogStr(8, (StringPtr)"\pYoung");
				DialogStr(9, (StringPtr)"\pPrime");
				DialogStr(10, (StringPtr)"\pAdult");
				DialogStr(11, (StringPtr)"\pSenior");

				race_ages = (short *)(race_rec_515 + 0xEE);
				race_mods = (char *)(race_rec_515 + 0x102);
				for (t = 0; t < 5; t++) {
					age_yr = (short)(c[who].age / 365L);
					if (twixt(age_yr, race_ages[t * 2], race_ages[t * 2 + 1])) {
						ForeColor(whiteColor);
						c[who].agegroup = t + 1;
					} else {
						ForeColor(yellowColor);
					}
					DialogNum(t * 17 + 12, race_ages[t * 2]);
					DialogNum(t * 17 + 13, race_ages[t * 2 + 1]);
					for (tt = 0; tt < 15; tt++) {
						DialogSignedNum(t * 17 + tt + 14, (short)race_mods[t * 15 + tt]);
					}
				}
				FlushEvents(everyEvent, 0);
				for (;;) {
					ModalDialog(0L, &itemHit);
					if ((itemHit < 73) || (itemHit > 78) || (mode == 1) || (itemHit - 73 > charnum))
						break;
					GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
					GetDItem(gGeneration, who + 73, &itemType, &itemHandle, &itemRect);
					ploticon3(130, itemRect);
					ploticon3(129, buttonrect);
					sound(141);
					who = (char)(itemHit - 73);
					GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
					pict(154, itemRect);
					calcw(who);
					characterl = c[who];
					ShowStats(1);
					GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
					plotportrait(c[who].portrait, itemRect, c[who].caste, who);
					GetDItem(gGeneration, 79, &itemType, &itemHandle, &itemRect);
					pict(154, itemRect);
					GetDItem(gGeneration, 80, &itemType, &itemHandle, &itemRect);
					ploticon3(c[who].iconid, itemRect);
				}
				DisposDialog(agedlg);
				break;
			}

			if ((itemHit > 72) && (itemHit < 79) && (mode != 1) && (itemHit - 73 <= charnum)) {
				GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
				GetDItem(gGeneration, who + 73, &itemType, &itemHandle, &itemRect);
				ploticon3(130, itemRect);
				ploticon3(129, buttonrect);
				sound(141);
				who = (char)(itemHit - 73);
				GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				calcw(who);
				characterl = c[who];
				ShowStats(1);
				GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
				plotportrait(c[who].portrait, itemRect, c[who].caste, who);
				GetDItem(gGeneration, 79, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(gGeneration, 80, &itemType, &itemHandle, &itemRect);
				ploticon3(c[who].iconid, itemRect);
			}

			if ((itemHit == 72) || (itemHit == 1)) {
				GetDItem(gGeneration, 72, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
				sound(141);
				DisposDialog(gGeneration);
				charselectnew = who;
				return;
			}
		}
	}
}
