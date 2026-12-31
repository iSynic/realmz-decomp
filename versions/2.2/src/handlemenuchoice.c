/* Realmz 2.0.4 -- handlemenuchoice.c */

/***************************** HandleMenuChoice (CODE 05 + 0x35F8, 5622B) ****/
/* Dispatch Apple, File, Game, Beast, Speed, Volume, Prefs, Party, Map/Notes menus. */
short HandleMenuChoice(void)
{
	CCrsrHandle edit;
	FILE *fp = NULL;
	long noteid;
	short notenum, orignoteid, accNumber, tempdx, tempdy;
	short temppartyx, temppartyy, templevel, tempdunglevel, tempdung, tempx, tempy;
	Rect mainrect;
	char dir;

	theMenu = HiWord(menuChoice);
	theItem = LoWord(menuChoice);
	HiliteMenu(0);

	switch (theMenu) {
	case 136: /* Character / Party menu */
		switch (theItem) {
		case 1:
			order();
			break;
		case 2:
			modify(1);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		case 3:
			modify(2);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		case 5:
			characterl.race = characterl.caste = characterl.gender = characterl.pad3c_b = 0;
			CharacterGen();
			break;
		case 7:
			partyselect(1);
			updatemain(FALSE, 0);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			warn(20);
			break;
		}
		break;

	case 132: /* Beastiary menu */
		beast(theItem, 1);
		if (indung && viewtype == 1) UpdateWindow(FALSE);
		if (charnum > -1) updatemain(FALSE, -1);
		else DrawDialog(background);
		if (incombat204) {
			centerstage(0);
			combatupdate2(lastshown);
			updatecontrols();
		}
		break;

	case 128: /* Apple menu */
		switch (theItem) {
		case 1:
			aboutrealmz();
			if (incombat204) {
				updatemain(TRUE, 0);
				combatupdate2(charup);
				centerfield(pos[charup][0], pos[charup][1]);
				updatecontrols();
				if (inspell204) drawline();
				FlushEvents(everyEvent, 0);
			}
			break;
		default:
			GetItem(gApple, theItem, tempstr);
			accNumber = OpenDeskAcc(tempstr);
			break;
		}
		break;

	case 134: /* Speed menu */
		SetItemMark(gSpeed, oldspeed, 0);
		SetItemMark(gSpeed, theItem, 19);
		oldspeed = theItem;
		delayspeed = theItem * 5 - 5;
	saveprefs:
		if ((fp = fopen(":Data Files:Realmz Preferences", "r+b")) == NULL) scratch(60);
		fwrite(pref, 40, 1, fp);
		fclose(fp);
		break;

	case 135: /* Volume menu */
		SetItemMark(gSound, volume + 1, 0);
		SetItemMark(gSound, theItem, 19);
		volume = theItem - 1;
		if (volume) SetSoundVol(volume);
		else SetSoundVol(resetvolume);
		sound(642);
		goto saveprefs;

	case 137: /* Preferences menu */
		switch (theItem) {
		case 3:
			in_func();
			preference();
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			if (incombat204) {
				out_func();
				centerstage(0);
				combatupdate2(lastshown);
				updatecontrols();
			}
			break;
		case 4:
			if (FrontWindow() == look) updatemain(FALSE, 0);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		}
		goto saveprefs;

	case 129: /* File menu */
		switch (theItem) {
		case 6: /* Quit Realmz */
			if (!background) {
				if (incombat204) {
					if (question(10)) return;
				} else if (question(1)) {
					savegame(0);
				}
			}
			quitrealmz();
			break;
		case 3: /* Save Current Game */
			savegame(0);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		case 4: /* Fast Save */
			savegame(-1);
			break;
		case 2: /* Revert */
			if (!loadsavedgame()) {
				if (incombat204) centerstage(0);
				else centerpict();
				return;
			}
			revertgame = TRUE;
			goto playsaved;
		case 1: /* Play Saved Game */
			if (!loadsavedgame()) {
				DialogStr(2, "\p");
				DialogStr(3, "\p");
				return;
			}
		playsaved:
			EnableItem(gScenario, 0);
			EnableItem(gParty, 0);
			EnableItem(gParty, 1);
			EnableItem(gParty, 2);
			EnableItem(gParty, 3);
			EnableItem(gParty, 7);
			DisableItem(gParty, 5);
			EnableItem(gGame, 3);
			DisableItem(gGame, 1);
			EnableItem(gBeast, 0);
			EnableItem(gFile, 3);
			EnableItem(gFile, 4);
			EnableItem(gFile, 2);
			DisableItem(gFile, 1);
			TextFont(defaultfont);
			DrawMenuBar();
			if (partycondition[0]) loaddark((partycondition[0] / 30) + 1);
			else loaddark(0);
			if (!revertgame) mainscreeninit(0);
			break;
		}
		break;

	case 200: /* Scenario Maps, Notes & Journal menu */
		if (theItem > 2) {
			showmap(theItem - 4);
		} else if (theItem == 1) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);

			edit = GetCCursor(155);
			SetCCursor(edit);
			DisposCCursor(edit);
			if (!reducesound) sound(647);
			innotes = TRUE;
			info2 = GetNewDialog(164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			gCurrent = info2;
			TextFont(defaultfont);
			ForeColor(yellowColor);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			MoveWindow(info2, GlobalLeft - 1, GlobalTop + 321, FALSE);
			ShowWindow(info2);

			temppartyx = partyx;
			temppartyy = partyy;
			tempdung = indung;
			templevel = landlevel;
			tempdunglevel = dunglevel;
			tempx = lookx;
			tempy = looky;
			tempdx = floorx204;
			tempdy = floory204;

			if (indung) {
				if ((fp = fopen(":Data Files:DN", "r+b")) == NULL) scratch(61);
				noteid = 10000L * dunglevel + floorx204 * 90 + floory204;
			} else {
				if ((fp = fopen(":Data Files:WN", "r+b")) == NULL) scratch(62);
				noteid = 10000L * landlevel + ((lookx + partyx) * 90) + looky + partyy;
			}

			notenum = -1;
			orignoteid = -1;
			do {
				notenum++;
				orignoteid++;
				if (notenum > 500) goto newnote;
				if (!fread(&note204, sizeof(NoteRecord204), 1, fp)) goto newnote;
				if (!StringWidth(note204.string)) {
					if (!BitTst(&field[partyx + lookx][partyy + looky], 1)) {
						note204.id = noteid;
						if (indung) {
							note204.isdung = TRUE;
							note204.level = dunglevel;
							note204.wasdark = FALSE;
							note204.x = floorx204;
							note204.y = floory204;
						} else {
							note204.isdung = FALSE;
							note204.level = landlevel;
							if (randlevel.tail_odd) note204.wasdark = partycondition[0] / 30 + 1;
							else note204.wasdark = 0;
							note204.x = lookx + partyx;
							note204.y = looky + partyy;
						}
						goto gotnote;
					}
				}
			} while (note204.id != noteid);
			goto gotnote;

		newnote:
			fclose(fp);
			note204.id = noteid;
			if (indung) {
				note204.isdung = TRUE;
				note204.level = dunglevel;
				note204.wasdark = FALSE;
				note204.x = floorx204;
				note204.y = floory204;
			} else {
				note204.isdung = FALSE;
				note204.level = landlevel;
				if (randlevel.tail_odd) note204.wasdark = partycondition[0] / 30 + 1;
				else note204.wasdark = 0;
				note204.x = lookx + partyx;
				note204.y = looky + partyy;
			}
			if (indung) {
				if ((fp = fopen(":Data Files:DN", "a+b")) == NULL) scratch(63);
			} else {
				if ((fp = fopen(":Data Files:WN", "a+b")) == NULL) scratch(64);
			}
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, note204.string);

		gotnote:
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			SetIText(itemHandle, note204.string);
			itemHit = 0;
			indung = note204.isdung;
			dunglevel = landlevel = note204.level;
			templong = note204.level;
			loadland(templong, TRUE);
			DialogNum(11, notenum + 1);
			if (note204.wasdark) loaddark(note204.wasdark);
			else loaddark(0);

			lookx = looky = 0;
			floorx204 = partyx = note204.x;
			floory204 = partyy = note204.y;
			SetPort(look);
			centerpict();
			SelectWindow(info2);
			SetPort(info2);

			while (itemHit != 1 && itemHit != 3) {
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				if (itemHit == 2 && orignoteid != notenum) {
					DialogStr(2, "\pSorry....You can only edit a note you are standing on.");
					sound(6000);
					delay(60);
					DialogStr(2, note204.string);
				}
				if (itemHit == 4 || itemHit == 5) {
					SetPort(info2);
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(135, itemRect);
					sound(141);
					if (notenum == orignoteid) {
						GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
						GetIText(itemHandle, note204.string);
						fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
						if (!fwrite(&note204, sizeof(NoteRecord204), 1, fp)) scratch(65);
					}
					notenum--;
					if (itemHit == 5) notenum += 2;
					if (notenum < 0) notenum = 0;
				backupabit:
					fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
					if (!fread(&note204, sizeof(NoteRecord204), 1, fp)) {
						notenum--;
						goto backupabit;
					}
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(136, itemRect);
					goto gotnote;
				}
			}

			innotes = FALSE;
			indung = tempdung;
			landlevel = templevel;
			dunglevel = tempdunglevel;
			lookx = tempx;
			looky = tempy;
			floorx204 = tempdx;
			floory204 = tempdy;
			partyx = temppartyx;
			partyy = temppartyy;

			if (indung) loadland(dunglevel, TRUE);
			else loadland(landlevel, TRUE);
			if (randlevel.tail_odd) loaddark(partycondition[0] / 30 + 1);

			SetPort(info2);
			GetDItem(info2, 3, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			sound(141);

			if (notenum == orignoteid) {
				GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, note204.string);
				if (indung) {
					if (StringWidth(note204.string)) BitSet(&field[floory204][floorx204], 10);
					else BitClr(&field[floory204][floorx204], 10);
				} else {
					if (StringWidth(note204.string)) BitSet(&field[partyx + lookx][partyy + looky], 1);
					else BitClr(&field[partyx + lookx][partyy + looky], 1);
				}
				fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
				if (indung) {
					note204.isdung = TRUE;
					note204.level = dunglevel;
					note204.wasdark = FALSE;
					note204.x = floorx204;
					note204.y = floory204;
				} else {
					note204.isdung = FALSE;
					note204.level = landlevel;
					if (randlevel.tail_odd) note204.wasdark = partycondition[0] / 30 + 1;
					else note204.wasdark = 0;
					note204.x = lookx + partyx;
					note204.y = looky + partyy;
				}
				if (!StringWidth(note204.string)) note204.id = 0;
				if (!fwrite(&note204, sizeof(NoteRecord204), 1, fp)) scratch(65);
				if (indung) {
					saveland(dunglevel);
					loadland(dunglevel, 0);
				} else {
					saveland(landlevel);
				}
			}

		blownotes:
			fclose(fp);
			DisposDialog(info2);
			SetCCursor(sword);
			SetPort(screen);
			mainrect.top = 321;
			mainrect.left = 0;
			mainrect.bottom = 460;
			mainrect.right = 640;
			DrawPicture(pic203, &mainrect);
			updatetorch();
			updatecontrols();
			centerpict();
			timeclick(0, FALSE);
			if (revertgame) return;
		} else { /* Journal */
#ifdef REALMZ_UNIFIED_BUILD
			if ((fp = fopen(":Data Files:Journal", "r+b")) != NULL) {
#else
			if ((fp = fopen(":Data Files:Journal", "r+b")) != NULL) {
#endif
				edit = GetCCursor(155);
				SetCCursor(edit);
				DisposCCursor(edit);
				if (!reducesound) sound(647);
				fseek(fp, journalindex2 * 256L, SEEK_SET);
				fread(tempstr, 256, 1, fp);
				info2 = GetNewDialog(164, 0L, (WindowPtr)-1L);
				SetPort(info2);
				gCurrent = info2;
				TextFont(defaultfont);
				ForeColor(yellowColor);
				GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
				MoveWindow(info2, GlobalLeft - 1, GlobalTop + 321, FALSE);
				ShowWindow(info2);
				DialogStr(2, tempstr);
				itemHit = 0;
				if (journalindex2 < 0) journalindex2 = 0;
				while (itemHit != 1 && itemHit != 3) {
					DialogNum(11, journalindex2 + 1);
					FlushEvents(everyEvent, 0);
					ModalDialog(0L, &itemHit);
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					if (itemHit == 4 || itemHit == 5) {
						ploticon3(135, itemRect);
						GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
						GetIText(itemHandle, tempstr);
						fseek(fp, journalindex2 * 256L, SEEK_SET);
						fwrite(tempstr, 256, 1, fp);
						dir = 1;
						if (itemHit == 4) dir = -1;
						journalindex2 += dir;
						if (journalindex2 < 0) journalindex2 = 0;
						GetIndString(tempstr, 3, 1);
						fseek(fp, journalindex2 * 256L, SEEK_SET);
						if (!fread(tempstr, 256, 1, fp)) {
							journalindex2 -= dir;
							fseek(fp, journalindex2 * 256L, SEEK_SET);
							fread(tempstr, 256, 1, fp);
						}
						GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
						ploticon3(136, itemRect);
						DialogStr(2, tempstr);
						sound(141);
					}
				}
				goto blownotes;
			} else {
				warn(101);
			}
		}
		break;

	case 130: /* Game / Scenario menu */
		switch (theItem) {
		case 1: /* Start New Game */
			charnum = -1;
			fat = 4;
			if (currentscenario < 5) currentscenario = 5;
			reply204 = (currentscenario != 5);
			GetItem(gGame, currentscenario, tempstr);
			PtoCstr(tempstr);
			strcpy(filename, (char *)tempstr);
			if (selectscenario(filename, reply204)) {
				partyselect(0);
				SetPort(background);
				BackColor(blackColor);
				DrawDialog(background);
				if (charnum < 0) return;
				EnableItem(gBeast, 0);
				EnableItem(gScenario, 0);
				EnableItem(gParty, 0);
				EnableItem(gParty, 1);
				EnableItem(gParty, 2);
				EnableItem(gParty, 3);
				EnableItem(gParty, 7);
				DisableItem(gParty, 5);
				EnableItem(gFile, 3);
				EnableItem(gFile, 4);
				EnableItem(gFile, 2);
				DisableItem(gFile, 1);
				DisableItem(gGame, 1);
				EnableItem(gGame, 3);
				tyme204.sec = 0;
				tyme204.min = 0;
				tyme204.hour = 0;
				tyme204.mday = 1;
				tyme204.mon = 0;
				tyme204.year = 100;
				tyme204.yday = 1;
				tyme204.isdst = -1;
				setupnewgame();
				for (t = 0; t <= charnum; t++) {
					if (c[t].stamina < 1) killparty++;
					for (tt = 0; tt < 12; tt++) {
						lastspell[t][0] = 0;
						if (c[t].spellbook[0][tt]) lastspell[t][1] = tt;
					}
				}
				mainscreeninit(0);
				return (1);
			}
			break;

		case 3: /* End Current Game */
			if (!incombat204) {
				if (question(1)) savegame(0);
			} else if (question(10)) {
				return;
			}
			for (t = 0; t <= charnum; t++) savecharacter(t, 0);
			partyloss(0);
			break;

		default: /* Select Scenario */
			if (FrontWindow() != background) {
				SetPort(look);
				warn(63);
				return;
			}
			if (theItem > 4) {
				GetItem(gGame, theItem, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, (char *)tempstr);
			}
			if (doreg()) {
				CheckItem(gGame, currentscenario, FALSE);
				CheckItem(gGame, theItem, TRUE);
				currentscenario = theItem;
				selectscenario(filename, FALSE);
			}
			break;
		}
		break;
	}
	return;
}
