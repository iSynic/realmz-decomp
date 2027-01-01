/* Realmz 6.1.2 -- handlemenuchoice.c */

/***************************** HandleMenuChoice (0xA00484A0, 7776B) **********/
/* Dispatch Apple, File, Game, Beast, Speed, Volume, Prefs, Party, Map/Notes menus. */
/* Updated in 6.1.2: orderform/showcontactinfo/movie in Apple/Prefs/Music, editracecaste,
 * Global scenario open/end scripts, cases 5/6 install/uninstall, warn(138) reg check. */
short HandleMenuChoice(void)
{
	CCrsrHandle edit;
	FILE *fp = NULL;
	long noteid;
	short notenum, orignoteid, accNumber, tempdx, tempdy;
	short temppartyx, temppartyy, templevel, tempdunglevel, tempdung, tempx, tempy;
	short old_journal, req_journal;
	Rect mainrect;
#ifdef REALMZ_SDL_BUILD
	NoteRecord204 note_tmp;
#endif

	theMenu = HiWord(menuChoice);
	theItem = LoWord(menuChoice);
	HiliteMenu(0);
	if (menuChoice < 0) return (0);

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
			characterl.race = characterl.caste = characterl.gender = 0;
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

	case 146: /* Added in 3.3: Custom Beastiary menu */
		in_func();
		beast(0, 1, custom_mon[theItem - 1].pict);
		goto beast_done;

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Restored Music menu (MENU 145) for PlayerPRO 5 playback in 8.0.7 68k.
	 */
	case 145:
		switch (theItem) {
		case 1:
			if (nomusic) return (0);
			if (!Stopmusic) {
				Stopmusic = TRUE;
				music(-1, 0);
			} else {
				Stopmusic = FALSE;
				if (currentplay >= 1 && currentplay <= 17)
					music(-2, currentplay);
				else
					updatemusic();
			}
			CheckItem(musicmenu, 1, !Stopmusic);
			return (0);
		case 2:
			movie(1152, 129, 0);
			goto update_after_movie;
		}
		if (theItem >= 8 && theItem < 25) {
			short tidx = theItem - 8;
			musictoggle[tidx]++;
			if (musictoggle[tidx] > 2) musictoggle[tidx] = 0;
			switch (musictoggle[tidx]) {
			case 0: SetItemMark(musicmenu, theItem, 0); break;
			case 1: SetItemMark(musicmenu, theItem, 19); break;
			case 2: SetItemMark(musicmenu, theItem, 0xD7); break;
			}
			if (currentplay == tidx + 1) {
				if (musictoggle[tidx] == 0) {
					music(-1, 0);
					SetItem(musicmenu, 5, "\pNo Music Selected");
				} else if (!Stopmusic) {
					music(-2, currentplay);
				}
			} else {
				updatemusic();
			}
		}
		break;

	case 132: /* Beastiary menu */
		in_func();
		beast(theItem, 1, 0);
	beast_done:
		if (indung && viewtype == 1) UpdateWindow(FALSE);
		if (charnum > -1) updatemain(FALSE, -1);
		else DrawDialog(background);
		if (incombat204) {
			centerstage(0);
			combatupdate2(lastshown);
			updatecontrols();
		}
		break;

	case 128: /* Apple / Info menu (updated to match 8r1 MENU 128 & TEXT 1128..1151) */
		in_func();
		switch (theItem) {
		case 1:
			shareware();
			break;
		case 2:
			orderform();
			break;
		case 3:
			showcontactinfo();
			break;
		case 4:  /* About Fantasoft */
			movie(1128, 129, 1);
			break;
		case 5:  /* Prelude to Pestilence */
			movie(1130, 129, 0);
			break;
		case 6:  /* Assault on Giant Mountain */
			movie(1129, 129, 0);
			break;
		case 7:  /* Destroy the Necronomicon */
			movie(1132, 129, 0);
			break;
		case 8:  /* Castle in the Clouds */
			movie(1131, 129, 0);
			break;
		case 9:  /* Grilochs Revenge */
			movie(1134, 129, 0);
			break;
		case 10: /* White Dragon */
			movie(1133, 129, 0);
			break;
		case 11: /* Mithril Vault */
			movie(1136, 129, 0);
			break;
		case 12: /* Twin Sands of Time */
			movie(1138, 129, 0);
			break;
		case 13: /* Trouble in the Sword Lands */
			movie(1135, 129, 0);
			break;
		case 14: /* War in the Sword Lands */
			movie(1137, 129, 0);
			break;
		case 15: /* Wrath of the Mind Lords */
			movie(1139, 129, 0);
			break;
		case 16: /* Half Truth */
			movie(1140, 128, 0);
			break;
		case 19: /* Realmz Character Editor */
			movie(1150, 128, 0);
			break;
		case 20: /* About Divinity */
			movie(1151, 128, 0);
			break;
		default:
			GetItem(gApple, theItem, tempstr);
			accNumber = OpenDeskAcc(tempstr);
			break;
		}
	update_after_movie:
		if (incombat204) {
			updatemain(TRUE, 0);
			combatupdate2(charup);
			centerfield(pos[charup][0], pos[charup][1]);
			updatecontrols();
			if (inspell204) drawline();
			FlushEvents(everyEvent, 0);
		} else if (FrontWindow() == look) {
			updatemain(FALSE, 0);
		} else if (indung && viewtype == 1) {
			updatemain(FALSE, 0);
			UpdateWindow(FALSE);
		} else if (FrontWindow() == background) {
			DrawDialog(background);
		}
		break;

	case 134: /* Speed menu */
		SetItemMark(gSpeed, oldspeed, 0);
		SetItemMark(gSpeed, theItem, 19);
		oldspeed = theItem;
		delayspeed = theItem * 5 - 5;
		saveprefs();
		break;

	case 135: /* Volume menu */
		if (inrange(theItem, 2, 9)) {
			SetItemMark(gSound, volume + 2, 0);
			SetItemMark(gSound, theItem, 19);
			volume = theItem - 2;
			set_sound_vol(volume);
			sound(642);
		} else if (inrange(theItem, 12, 19)) {
			SetItemMark(gSound, musicvol + 12, 0);
			SetItemMark(gSound, theItem, 19);
			musicvol = theItem - 12;
			if (MADDriver != 0L) MADDriver->VolGlobal = musicvol * 9;
			for (t = 0; t < 32; t++) midi_vol[t] = musicvol * 9;
		}
		saveprefs();
		break;

	case 137: /* Preferences menu */
		switch (theItem) {
		case 3:
			in_func();
			preference();
			if (indung && viewtype == 1) {
				updatemain(FALSE, 0);
				UpdateWindow(FALSE);
			}
			if (incombat204) {
				out_func();
				centerstage(0);
				combatupdate2(lastshown);
				updatecontrols();
			}
			break;
		case 4:
			if (FrontWindow() == look) updatemain(FALSE, 0);
			if (indung && viewtype == 1) {
				updatemain(FALSE, 0);
				UpdateWindow(FALSE);
			}
			break;
		case 5:
			in_func();
			editspellnames();
			if (indung && viewtype == 1) {
				updatemain(FALSE, 0);
				UpdateWindow(FALSE);
			}
			if (incombat204) {
				out_func();
				centerstage(0);
				combatupdate2(lastshown);
				updatecontrols();
			} else if (FrontWindow() != background) {
				updatemain(FALSE, -1);
			}
			break;
		case 6:
			in_func();
			editracecaste();
			if (indung && viewtype == 1) {
				updatemain(FALSE, 0);
				UpdateWindow(FALSE);
			}
			if (incombat204) {
				out_func();
				centerstage(0);
				combatupdate2(lastshown);
				updatecontrols();
			} else if (FrontWindow() != background) {
				updatemain(FALSE, -1);
			}
			break;
		case 7:
			quickshow = !quickshow;
			CheckItem(prefer, 7, quickshow);
			break;
		case 15:
			movie(1136, 128, 0);
			break;
		case 17:
			movie(1128, 128, 0);
			break;
		case 18:
			movie(1130, 129, 0);
			break;
		case 19:
			movie(1129, 129, 0);
			break;
		case 20:
			movie(1132, 129, 0);
			break;
		case 21:
			movie(1131, 129, 0);
			break;
		case 22:
			movie(1134, 129, 0);
			break;
		case 23:
			movie(1133, 129, 0);
			break;
		default:
			/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
			 * Dual-viewport (800x600 / 640x480) and music sample-rate (44.1 / 22.05 kHz)
			 * preference menu toggles.
			 */
			if (gScreenSizeMenuItem > 0 && theItem == gScreenSizeMenuItem) {
				pref_screensize = !pref_screensize;
				CheckItem(prefer, gScreenSizeMenuItem, pref_screensize);
				saveprefs();
				if (pref_screensize)
					flashmessage("\pScreen size set to 800x600. Relaunch Realmz to apply.", 50, 50, 0, 5000);
				else
					flashmessage("\pScreen size set to 640x480. Relaunch Realmz to apply.", 50, 50, 0, 5000);
			} else if (gAudioRateMenuItem > 0 && theItem == gAudioRateMenuItem) {
				pref_hq_audio = !pref_hq_audio;
				CheckItem(prefer, gAudioRateMenuItem, pref_hq_audio);
				saveprefs();
				if (pref_hq_audio)
					flashmessage("\pMusic set to 44.1 kHz. Relaunch Realmz to apply.", 50, 50, 0, 5000);
				else
					flashmessage("\pMusic set to 22.05 kHz. Relaunch Realmz to apply.", 50, 50, 0, 5000);
			} else if (gMonoAudioMenuItem > 0 && theItem == gMonoAudioMenuItem) {
				pref_mono_audio = !pref_mono_audio;
				CheckItem(prefer, gMonoAudioMenuItem, pref_mono_audio);
				saveprefs();
#ifdef REALMZ_SDL_BUILD
				if (MADDriver != 0L)
					MADDriver->DriverSettings.outPutMode = pref_mono_audio ? P5_OUT_MONO : P5_OUT_DELUXE;
				if (pref_mono_audio)
					flashmessage("\pMusic set to Mono.", 50, 50, 0, 5000);
				else
					flashmessage("\pMusic set to Stereo.", 50, 50, 0, 5000);
#else
				if (pref_mono_audio)
					flashmessage("\pMusic set to Mono. Relaunch Realmz to apply.", 50, 50, 0, 5000);
				else
					flashmessage("\pMusic set to Stereo. Relaunch Realmz to apply.", 50, 50, 0, 5000);
#endif
			}
			/* *** END CHANGES *** */
			break;
		}
		break;

	case 129: /* File menu */
		switch (theItem) {
		case 6: /* Quit Realmz (7.1.2: delegates to DoQuitRealmz) */
			if (DoQuitRealmz()) ExitToShell();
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
				in_func();
				return (0);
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
			if (!revertgame) mainscreeninit(0, 0);
			break;
		}
		break;

	case 200: /* Scenario Maps, Notes & Journal menu */
		if (theItem > 2) {
			showmap(theItem - 4);
			CheckItem(gScenario, theItem, FALSE);
		} else if (theItem == 1) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);

			edit = GetCCursor(155);
			SetCCursor(edit);
			DisposCCursor(edit);
			if (!reducesound) sound(647);
			innotes = TRUE;
			info2 = GetNewDialog(screensize ? 1164 : 164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			BackPixPat(greyPat);
			gCurrent = info2;
			TextFont(defaultfont);
			ForeColor(yellowColor);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			MoveWindow(info2, GlobalLeft - (screensize ? 0 : 1), GlobalTop + 321 + gVOffset, FALSE);
			ShowWindow(info2);
			EraseRect(&thePort->portRect);
			DrawDialog(info2);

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
#ifdef REALMZ_SDL_BUILD
				BE_SwapNoteRec(&note204);
#endif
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
			DialogNum(6, notenum + 1);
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
						fclose(fp);
						if (indung) {
							if ((fp = fopen(":Data Files:DN", "r+b")) == NULL) scratch(63);
						} else {
							if ((fp = fopen(":Data Files:WN", "r+b")) == NULL) scratch(64);
						}
						GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
						GetIText(itemHandle, note204.string);
						fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
#ifdef REALMZ_SDL_BUILD
						note_tmp = note204;
						BE_SwapNoteRec(&note_tmp);
						if (!fwrite(&note_tmp, sizeof(NoteRecord204), 1, fp)) scratch(65);
#else
						if (!fwrite(&note204, sizeof(NoteRecord204), 1, fp)) scratch(65);
#endif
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
#ifdef REALMZ_SDL_BUILD
					BE_SwapNoteRec(&note204);
#endif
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
#ifdef REALMZ_SDL_BUILD
				note_tmp = note204;
				BE_SwapNoteRec(&note_tmp);
				if (!fwrite(&note_tmp, sizeof(NoteRecord204), 1, fp)) scratch(65);
#else
				if (!fwrite(&note204, sizeof(NoteRecord204), 1, fp)) scratch(65);
#endif
				if (indung) {
					saveland(dunglevel);
					loadland(dunglevel, 0);
				} else {
					saveland(landlevel);
				}
			}

		blownotes:
			if (fp) fclose(fp);
		blownotes2:
			DisposDialog(info2);
			SetCCursor(sword);
			SetPort(screen);
			mainrect.top = 321 + gVOffset;
			mainrect.left = 0;
			mainrect.bottom = 459 + gVOffset;
			mainrect.right = 308 + gHOffset;
			pict(203, mainrect);
			updatetorch();
			updatecontrols();
			centerpict();
			timeclick(0, FALSE);
			if (revertgame) return;
		} else { /* Changed in 3.3: Scenario Journal reader (Data MD) */
			SetCCursor(sword);
			if (!reducesound) sound(647);
			info2 = GetNewDialog(screensize ? 1164 : 164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			gCurrent = info2;
			ForeColor(yellowColor);
			BackPixPat(greyPat);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			MoveWindow(info2, GlobalLeft - 1, GlobalTop + 321 + gVOffset, FALSE);
			ShowWindow(info2);
			EraseRect(&thePort->portRect);
			DrawDialog(info2);
			GetIndString(tempstr, 3, 1);
			makepath("Data SD2");
			if ((fp = fopen(filename, "rb")) == NULL) {
				flashmessage((StringPtr)"\pCould not open the Journal File.  Sorry.", 50, 50, 0, 5000);
				goto blownotes2;
			}
			fseek(fp, abs(journal_idx) * 256L, SEEK_SET);
			fread(tempstr, 256, 1, fp);
			DialogStr(2, tempstr);
			DialogNum(6, journal_idx + 1);
		journal_loop:
			itemHit = 0;
			old_journal = journal_idx;
			while (itemHit != 1 && itemHit != 3) {
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
				if (itemHit == 6) {
					req_journal = GetDialogNum(6) - 1;
					if (req_journal < 0 || req_journal >= 3000 || !journal_seen[req_journal]) goto journal_loop;
					journal_idx = req_journal;
				} else if (itemHit == 4 || itemHit == 5) {
					ploticon3(135, itemRect);
					old_journal = journal_idx;
					do {
						if (itemHit == 4) journal_idx--;
						else journal_idx++;
					} while (journal_idx > 0 && journal_idx < 3000 && !journal_seen[journal_idx]);
				}
				if (journal_idx < 0) journal_idx = 0;
				if (journal_idx > 2999) journal_idx = 2999;
				if (journal_idx == 0 || journal_idx == 2999 || !journal_seen[journal_idx]) {
					journal_idx = old_journal;
					sound(147);
				} else if (itemHit == 4 || itemHit == 5) {
					sound(141);
				}
				GetIndString(tempstr, 3, 1);
				fseek(fp, abs(journal_idx) * 256L, SEEK_SET);
				fread(tempstr, 256, 1, fp);
				DialogStr(2, tempstr);
				DialogNum(6, journal_idx + 1);
				if (itemHit == 4 || itemHit == 5) {
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(136, itemRect);
				}
			}
			goto blownotes;
		}
		break;

	case 130: /* Game / Scenario menu (updated in 6.1.2) */
		switch (theItem) {
		case 1: /* Start New Game */
			charnum = -1;
			fat = 4;
			if (currentscenario < 7) currentscenario = 10;
			reply204 = (currentscenario != 10);
			GetItem(gGame, currentscenario, tempstr);
			PtoCstr(tempstr);
			strcpy(filename, (char *)tempstr);
			if (selectscenario(filename, reply204)) {
				monsterset = 0;
				partyselect(0);
				SetPort(background);
				BackColor(blackColor);
				DrawDialog(background);
				if (charnum < 0) return (0);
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
				{
					short *tp = (short *)tyme;
					tp[0] = 0;   /* tm_sec */
					tp[1] = 0;   /* tm_min */
					tp[2] = 0;   /* tm_hour */
					tp[3] = 1;   /* tm_mday */
					tp[4] = 0;   /* tm_mon */
					tp[5] = 100; /* tm_year */
					tp[6] = 0;   /* tm_wday */
					tp[7] = 1;   /* tm_yday */
					tp[8] = -1;  /* tm_isdst */
				}
				setupnewgame();
				for (t = 0; t <= charnum; t++) {
					if (c[t].stamina < 1) killparty++;
					for (tt = 0; tt < 12; tt++) {
						lastspell[t][0] = 0;
						if (c[t].spellbook[0][tt]) lastspell[t][1] = tt;
					}
				}
				/* Added in 6.1.2: load scenario Global script header */
				for (t = 0; t < 30; t++) globalmacro[t] = 0;
				getfilename("Global");
				if ((fp = fopen(filename, "rb")) != NULL) {
					fread(globalmacro, sizeof(globalmacro), 1, fp);
					fclose(fp);
#ifdef REALMZ_SDL_BUILD
					BE_SwapShorts(globalmacro, 30);
#endif
				}
				mainscreeninit(0, globalmacro[0]);
				return (1);
			}
			break;

		case 3: /* End Current Game */
			if (!incombat204) {
				if (question(1)) savegame(0);
			} else if (!question(10)) {
				return (0);
			}
			for (t = 0; t <= charnum; t++) savecharacter(t, 0);
			/* Added in 6.1.2: run scenario Global end-game script if present */
			for (t = 0; t < 30; t++) globalmacro[t] = 0;
			getfilename("Global");
			if ((fp = fopen(filename, "rb")) != NULL) {
				fread(globalmacro, sizeof(globalmacro), 1, fp);
				fclose(fp);
#ifdef REALMZ_SDL_BUILD
				BE_SwapShorts(globalmacro, 30);
#endif
				if (globalmacro[2]) {
					updatemain(TRUE, -1);
					newland(0L, 0L, 1, globalmacro[2], 0);
				}
			}
			partyloss(0);
			break;

		case 5: /* Install Scenario (6.1.2) */
			install_scenario(1);
			break;

		case 6: /* Uninstall Scenario (6.1.2) */
			install_scenario(0);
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
			if (!checkreg_515()) {
				warn(138);
				return;
			}
			if (selectscenario(filename, TRUE)) {
				CheckItem(gGame, currentscenario, FALSE);
				CheckItem(gGame, theItem, TRUE);
				currentscenario = theItem;
			}
			break;
		}
		break;
	}
	return;
}
