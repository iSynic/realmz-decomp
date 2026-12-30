/* Realmz 1.2.2 -- handlemenuchoice.c */
/***************************** HandleMenuChoice (CODE 05 + 0x31A8, 3206B) ****/
/* Dispatch Apple, File, Game, Beast, Speed, Volume, Party, and Map/Notes menus. */
void HandleMenuChoice(void)
{
	CCrsrHandle edit;
	FILE *fp;
	long noteid;
	short notenum, orignoteid, accNumber, tempdx, tempdy;
	short temppartyx, temppartyy, templevel, tempdunglevel, tempdung, tempx, tempy;
	Rect mainrect;

	theMenu = HiWord(menuChoice);
	theItem = LoWord(menuChoice);
	HiliteMenu(0);

	switch (theMenu) {
	case 128: /* Apple menu */
#ifndef REALMZ_UNIFIED_BUILD
		in_func();
#endif
		if (theItem == 1) {
			aboutrealmz();
		} else {
			GetItem(gApple, theItem, tempstr);
			accNumber = OpenDeskAcc(tempstr);
		}
		if (incombat) {
			updatemain(TRUE, 0);
			combatupdate2(charup);
			centerfield(pos[charup][0], pos[charup][1]);
			updatecontrols();
			FlushEvents(everyEvent, 0);
		} else if (FrontWindow() == look) {
			updatemain(FALSE, 0);
		} else if (FrontWindow() == background) {
			DrawDialog(background);
		}
		break;

	case 129: /* File menu */
		switch (theItem) {
		case 1: /* Play Saved Game */
			if (!loadsavedgame()) {
				DialogStr(2, "\p");
				DialogStr(3, "\p");
				return;
			}
			EnableItem(gScenario, 0);
			EnableItem(gParty, 0);
			EnableItem(gParty, 1);
			EnableItem(gParty, 2);
			EnableItem(gParty, 3);
			DisableItem(gParty, 5);
			EnableItem(gGame, 3);
			DisableItem(gGame, 1);
			EnableItem(gBeast, 0);
			EnableItem(gFile, 3);
			DisableItem(gFile, 1);
			DrawMenuBar();
			if (partycondition[0]) loaddark((partycondition[0] / 30) + 1);
			else loaddark(0);
			mainscreeninit(0, 0);
			break;
		case 3: /* Save Current Game */
			savegame();
			break;
		case 6: /* Quit Realmz */
			if (!background) {
				if (incombat) {
					if (!question(10)) return;
				} else if (question(1)) {
					savegame();
				}
			}
			if (charnum > -1) {
				for (t = 0; t <= charnum; t++) savecharacter(t);
			}
			for (t = 0; t < 60; t++) {
				if (FrontWindow() != 0L) DisposeWindow(FrontWindow());
			}
			SetSoundVol(resetvolume);
			FlushEvents(everyEvent, 0);
			ExitToShell();
			break;
		}
		break;

	case 130: /* Game / Scenario menu */
		switch (theItem) {
		case 1: /* Start New Game */
			charnum = -1;
			fat = 4;
			reply = TRUE;
			if (currentscenario < 5) currentscenario = 5;
			if (currentscenario == 5) reply = FALSE;
			GetItem(gGame, currentscenario, tempstr);
			PtoCstr(tempstr);
			strcpy(filename, (char *)tempstr);
			if (selectscenario(filename, reply)) {
				monsterset = 0;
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
				DisableItem(gParty, 5);
				EnableItem(gFile, 3);
				DisableItem(gFile, 1);
				DisableItem(gGame, 1);
				EnableItem(gGame, 3);
				DrawMenuBar();
				for (t = 0; t < 18; t++) tyme[t] = 0;
				setupnewgame();
				for (t = 0; t <= charnum; t++) {
					if (c[t].stamina < 1) killparty++;
					for (tt = 0; tt < 12; tt++) {
						lastspell[t][0] = 0;
						if (c[t].spellbook[0][tt]) lastspell[t][1] = tt;
					}
				}
				mainscreeninit(0, 0);
			}
			break;

		case 3: /* End Current Game */
			if (!incombat) {
				if (question(1)) savegame();
			} else if (!question(10)) {
				return;
			}
			for (t = 0; t <= charnum; t++) savecharacter(t);
			partyloss();
			break;

		default: /* Select Scenario */
			if (FrontWindow() != background) {
				SetPort(look);
				warn(63);
				return;
			}
			if (theItem > 5) {
				GetItem(gGame, theItem, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, (char *)tempstr);
			}
			if (doreg()) {
				if (selectscenario(filename, TRUE)) {
					CheckItem(gGame, currentscenario, FALSE);
					CheckItem(gGame, theItem, TRUE);
					currentscenario = theItem;
				}
			} else {
				warn(138);
			}
			break;
		}
		break;

	case 132: /* Beastiary menu */
		in_func();
		beast(theItem, 1);
		if (charnum > -1) updatemain(FALSE, -1);
		else DrawDialog(background);
		if (incombat) {
			centerstage(0);
			combatupdate2(charup);
			updatecontrols();
		}
		break;

	case 134: /* Speed menu */
		SetItemMark(gSpeed, oldspeed, 0);
		SetItemMark(gSpeed, theItem, 19);
		oldspeed = theItem;
		delayspeed = theItem * 5 - 5;
		break;

	case 135: /* Volume menu */
		SetItemMark(gSound, volume + 2, 0);
		SetItemMark(gSound, theItem, 19);
		volume = theItem - 2;
		SetSoundVol(volume);
		sound(642);
		break;

	case 136: /* Character / Party menu */
		switch (theItem) {
		case 1:
			order();
			break;
		case 2:
			modify(1);
			break;
		case 3:
			modify(2);
			break;
		case 5:
			characterl.race = characterl.caste = characterl.gender = 0;
			CharacterGen();
			break;
		case 7:
			partyselect(1);
			updatemain(FALSE, 0);
			warn(20);
			break;
		}
		break;

	case 200: /* Scenario Maps & Notes menu */
		if (theItem > 2) {
			CheckItem(gScenario, theItem, 0);
			showmap(theItem - 4);
		} else if (theItem == 1) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);

			edit = GetCCursor(155);
			SetCCursor(edit);
			DisposCCursor(edit);
			sound(647);
			innotes = TRUE;
			info2 = GetNewDialog(164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			gCurrent = info2;
			ForeColor(yellowColor);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);

			temppartyx = partyx;
			temppartyy = partyy;
			tempdung = indung;
			templevel = landlevel;
			tempdunglevel = dunglevel;
			tempx = lookx;
			tempy = looky;
			tempdx = floorx;
			tempdy = floory;

			if (indung) {
				if ((fp = fopen(":Current:DN", "r+b")) == NULL) scratch();
				noteid = 10000L * dunglevel + floorx * 90 + floory;
			} else {
				if ((fp = fopen(":Current:WN", "r+b")) == NULL) scratch();
				noteid = 10000L * landlevel + ((lookx + partyx) * 90) + looky + partyy;
			}

			notenum = -1;
			orignoteid = -1;
			do {
				notenum++;
				orignoteid++;
				if (notenum > 500) goto newnote;
				if (!fread(&note, sizeof(NoteRecord), 1, fp)) goto newnote;
			} while (note.id != noteid);
			goto gotnote;

		newnote:
			fclose(fp);
			note.id = noteid;
			note.isdung = indung;
			note.level = indung ? dunglevel : landlevel;
			note.wasdark = (!indung && randlevel.tail_odd) ? (partycondition[0] / 30 + 1) : 0;
			note.x = indung ? floorx : (lookx + partyx);
			note.y = indung ? floory : (looky + partyy);
			if (indung) {
				if ((fp = fopen(":Current:DN", "a+b")) == NULL) scratch();
			} else {
				if ((fp = fopen(":Current:WN", "a+b")) == NULL) scratch();
			}

		gotnote:
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			SetIText(itemHandle, note.string);
			itemHit = 0;
			indung = note.isdung;
			dunglevel = landlevel = note.level;
			loadland(note.level, TRUE);
			DialogNum(6, notenum + 1);
			loaddark(note.wasdark);

			lookx = looky = 0;
			floorx = partyx = note.x;
			floory = partyy = note.y;
			SetPort(look);
			centerpict();
			SelectWindow(info2);
			SetPort(info2);

			while (itemHit != 1 && itemHit != 3) {
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				if (itemHit == 4 || itemHit == 5) {
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(135, itemRect);
					sound(141);
					notenum += (itemHit == 5) ? 1 : -1;
					if (notenum < 0) notenum = 0;
					fseek(fp, notenum * sizeof(NoteRecord), SEEK_SET);
					if (!fread(&note, sizeof(NoteRecord), 1, fp)) {
						notenum--;
						fseek(fp, notenum * sizeof(NoteRecord), SEEK_SET);
						fread(&note, sizeof(NoteRecord), 1, fp);
					}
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
			floorx = tempdx;
			floory = tempdy;
			partyx = temppartyx;
			partyy = temppartyy;

			loadland(indung ? dunglevel : landlevel, TRUE);
			if (randlevel.tail_odd) loaddark(partycondition[0] / 30 + 1);

			SetPort(info2);
			GetDItem(info2, 3, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			sound(141);

			if (notenum == orignoteid) {
				GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, note.string);
				if (indung) {
					if (StringWidth(note.string)) BitSet(&field[floory][floorx], 10);
					else BitClr(&field[floory][floorx], 10);
				} else {
					if (StringWidth(note.string)) BitSet(&field[partyx + lookx][partyy + looky], 1);
					else BitClr(&field[partyx + lookx][partyy + looky], 1);
				}
				fseek(fp, notenum * sizeof(NoteRecord), SEEK_SET);
				if (!StringWidth(note.string)) note.id = 0;
				if (!fwrite(&note, sizeof(NoteRecord), 1, fp)) scratch();
				saveland(indung ? dunglevel : landlevel);
			}

			fclose(fp);
			DisposDialog(info2);
			SetCCursor(sword);
			SetPort(look);
			mainrect.top = 321;
			mainrect.left = 0;
			mainrect.bottom = 556;
			mainrect.right = 308;
			pict(203, mainrect);
			updatetorch();
			updatecontrols();
			centerpict();
			timeclick(0, FALSE);
		}
		break;
	}
}
