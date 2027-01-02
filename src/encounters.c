/* Realmz 3.3 -- encounters.c */
/**************** encounter2 (CODE 16 + 0x0C06, 5114 B) **********************/
short encounter2(void)
{
	FILE *fp = NULL;
	DialogPtr win;
	rmz_s32 val1, val2, val3;
	short spell, loc_t, knockchance;
	short loc_y, loc_id;
	char loc_reply, encsuccess, tag, goodword = TRUE;
	unsigned char oldindung;
	char word[256];

	encsuccess = tag = FALSE;
	SetCCursor(sword);
	in_func();

	win = GetNewDialog(153, 0L, (WindowPtr)-1L);
	if (!enc2.canbackout) SizeWindow(win, 300, 50, 0);
	else SizeWindow(win, 350, 50, 0);
	MoveWindow(win, GlobalLeft - 1, GlobalTop + 270 + gVOffset, FALSE);
	ShowWindow(win);
	SetPort(win);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
	FlushEvents(everyEvent, 0);

backup:
	SelectWindow(win);
	SetPort(win);
	TextFont(defaultfont);
	DrawDialog(win);
	SetCCursor(sword);

	GetDItem(win, 3, &itemType, &itemHandle, &itemRect);
	pict(151, itemRect);
	if (!checkfortype(-1, 13, FALSE) || !enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 6, &itemType, &itemHandle, &itemRect);
	pict(201, itemRect);
	if (!enc2.hasthief) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	pict(143, itemRect);
	if (!enc2.wordresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 5, &itemType, &itemHandle, &itemRect);
	pict(171, itemRect);
	if (!enc2.choiceresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(162, itemRect);
	if (!enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 4, &itemType, &itemHandle, &itemRect);
	pict(172, itemRect);
	if (!enc2.itemid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	textbox(-1, -(abs(enc2.prompt)), 0, 0, textrect);
	sound(20005);
	delay(15);
	SetPort(win);
	ForeColor(yellowColor);
	encountflag = 2;

tryagain:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);

	if (itemHit == 7) {
		if (!enc2.wordresult) goto nochoice;
		getword();
		sound(1101);
		if (!(short)strlen(gotword)) {
			centerpict();
			goto backup;
		}
		PtoCstr((unsigned char *)gotword);
		PtoCstr((unsigned char *)str_buf[8]);
		strcpy(word, str_buf[8]);
		CtoPstr(str_buf[8]);
		for (loc_t = 0; loc_t < 40; loc_t++) {
			if (word[loc_t] != 32 && word[loc_t] != 0) {
				gotword[loc_t] = tolower(gotword[loc_t]);
				if (word[loc_t] != gotword[loc_t]) {
					goodword = FALSE;
					goto done;
				}
			} else goto done;
		}
	done:
		if (!strcmp(gotword, "home")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			landlevel = 0;
			indung = partyx = partyy = 0;
			save_flag_88ec = 0;
			nomagic_party_515 = 0;
			nomagic_mon_515 = 0;
			no_regen_515 = 0;
			GetItem(gScenMenu, currentscenario, tempstr);
			PtoCstr(tempstr);
			makepath((char *)tempstr);
			if ((fp = fopen(filename, "rb")) == NULL) scratch(300);
			fread(startinfo, 4, 5, fp);
			fclose(fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapLongs(startinfo, 5);
#endif
			reclevel[0] = startinfo[0];
			maxlevel = startinfo[1];
			landlevel = startinfo[2];
			partyx = startinfo[3];
			partyy = startinfo[4];
			lookx = 0;
			looky = 0;
			loadland(landlevel, 1);
			turnundead_avail = save_flag_c1 = 1;
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "boat")) {
			drawstr("\p0 = Leave Boat", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			inboat = (freemem == 666);
			centerpict();
			in_func();
			goto out;
		} else {
			if (!strcmp(gotword, "turn")) {
				drawstr("\pTurning Enabled.", 20, 40, -1, 6000);
				turnundead_avail = save_flag_c1 = 1;
			}
			if (!strcmp(gotword, "give item")) {
				drawstr("\pItem ID Number:", 20, 40, -1, 6000);
				getword();
				for (loc_t = 0; loc_t < 20; loc_t++) treasure_data[loc_t] = 0;
				StringToNum((unsigned char *)gotword, &freemem);
				treasure_data[0] = (short)freemem;
				drawstr("\p", 20, 40, -1, 0);
				booty(1);
				updatemain(FALSE, -1);
				SetMenuBar(gMenuBar);
				InsertMenu(gMenu1, -1);
				InsertMenu(gMenu2, -1);
				DrawMenuBar();
				goto out;
			} else if (!strcmp(gotword, "camp")) {
				save_flag_88ec = 0;
				nomagic_party_515 = 0;
				nomagic_mon_515 = 0;
				no_regen_515 = 0;
				updatemain(FALSE, -1);
				SetMenuBar(gMenuBar);
				InsertMenu(gMenu1, -1);
				InsertMenu(gMenu2, -1);
				DrawMenuBar();
				goto out;
			} else if (!strcmp(gotword, "change land")) {
			if (indung) goto out;
			saveland(landlevel);
			drawstr("\pLand level: X: Y: ID/Bit:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			getword();
			StringToNum((unsigned char *)gotword, &val3);
			drawstr("\p", 20, 40, -1, 0);
			loadland(freemem, 1);
			temp = (short)val1;
			loc_y = (short)val2;
			loc_id = (short)val3;
			if (field[temp][loc_y] < 999 && field[temp][loc_y] > 0) {
				field[temp][loc_y] = loc_id;
			}
			saveland(freemem);
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "reset door")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			oldindung = indung;
			drawstr("\pLand Level:   Door Number:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			drawstr("\p", 20, 40, -1, 0);
			if (freemem < 1) indung = 1;
			else indung = 0;
			loadland(abs((short)freemem) - 1, 1);
			temp = (short)val1;
			if (freemem < 0) makepath("Data DDD");
			else makepath("Data DD");
			fp = fopen(filename, "rb");
			fseek(fp, (freemem - 1) * 0x516cL + temp * 0x28L, SEEK_SET);
			fread(&door_buf, 0x28, 1, fp);
			fclose(fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapDoorRec(&door_buf);
#endif
			for (tt = 0; tt < 8; tt++) {
				doors[temp].codes1[tt] = door_buf.codes1[tt];
				doors[temp].codes2[tt] = door_buf.codes2[tt];
			}
			if (temp > 0) saveland(freemem - 1);
			else saveland(freemem - 1);
			indung = oldindung;
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "activate door")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			drawstr("\pLand Level:   Door Number:    New Percent:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			drawstr("\p", 20, 40, -1, 0);
			if (freemem > 0) loadland(freemem - 1, 1);
			else loadland(freemem - 1, 1);
			doors[val1].percent = (char)val2;
			if (temp > 0) saveland(freemem - 1);
			else saveland(freemem - 1);
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger time")) {
			drawstr("\pTime Encounter:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 20, 40, -1, 0);
			fp = fopen(":Data Files:CTD3", "r+b");
			fseek(fp, freemem * 0x28L, SEEK_SET);
			fread(&timeenc, 0x28, 1, fp);
			fclose(fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapDoTimeRec(&timeenc);
#endif
			timeenc.day = tyme_day + 1;
			timeenc.f08 = timeenc.f0a = timeenc.f0c = timeenc.f0e = timeenc.f10 = timeenc.f12 = -1;
			timeenc.chance = 100;
			fp = fopen(":Data Files:CTD3", "r+b");
			fseek(fp, freemem * 0x28L, SEEK_SET);
#ifdef REALMZ_SDL_BUILD
			BE_SwapDoTimeRec(&timeenc);
			fwrite(&timeenc, 0x28, 1, fp);
			BE_SwapDoTimeRec(&timeenc);
#else
			fwrite(&timeenc, 0x28, 1, fp);
#endif
			fclose(fp);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger simple")) {
			drawstr("\pSimple Encounter:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 20, 40, -1, 0);
			temp = (short)freemem;
			runencounter(0L, 0L, 2, temp, 0);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger complex")) {
			drawstr("\pComplex Encounter:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 20, 40, -1, 0);
			temp = (short)freemem;
			runencounter(0L, 0L, 3, temp, 0);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "set quest")) {
			drawstr("\pQuest ID:   1 = Set, 0 = Clear", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			drawstr("\p", 20, 40, -1, 0);
			if (val1 == 127) val2 = 0;
			quest[val1] = (char)val2;
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "cast spell")) {
			nomagic_party_515 = 0;
			nomagic_mon_515 = 0;
			no_regen_515 = 0;
		} else if (!strcmp(gotword, "give creature")) {
			drawstr("\pCreature ID:", 20, 40, -1, 6000);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			drawstr("\p", 20, 40, -1, 0);
			temp = (short)val1;
			makepath("Data MD");
			fp = fopen(filename, "rb");
			fseek(fp, temp * sizeof(MonsterRecord33), SEEK_SET);
			if (fread(&temp_mon, sizeof(MonsterRecord33), 1, fp) == 1) {
#ifdef REALMZ_SDL_BUILD
				BE_SwapMonsterRec(&temp_mon);
#endif
			}
			fclose(fp);
			if (heldover < 20) {
				heldover++;
				temp_mon.stamina = temp_mon.staminamax = temp_mon.hd * 6 + temp_mon.bonus;
				temp_mon.maxspellpoints = temp_mon.spellpoints;
				temp_mon.traiter = 0;
				holdover[heldover - 1] = temp_mon;
			}
			updatenpcmenu();
			centerpict();
			in_func();
			goto out;
		} else if (goodword) {
			encsuccess = enc2.wordresult;
		} else {
			encsuccess = 4;
		}
		}
		goto out;
	}

	if (itemHit == 2) {
		if (!enc2.spellid[0]) goto nochoice;
		scribing33 = 1;
		spell = castspell();
		centerpict();
	tryspell:
		updatemain(TRUE, -1);
	tryspell2:
		inspell33 = FALSE;
		if (spell < 1101) goto backup;

		updatecontrols();
		updatecharshort(charselectnew, 0);
		cleartarget();
		sound(spellinfo2.sound2 + 600);

		if ((spellinfo2.special == 65 || spellinfo2.special == 70) && enc2.hasthief) {
			if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(54);
			fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
			fread(&thief, sizeof(ThiefRecord), 1, fp);
			fclose(fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapThiefRec(&thief);
#endif

			if (thief.sound[2] && spellinfo2.special == 65) {
				if (Rand(100) < thief.sound[2] * powerlevel) {
					thief.type[9] = FALSE;
					sound(thief.sounds[2]);
					textbox(-1, thief.texts[2], 0, 0, textrect);
					loc_reply = thief.codes[2];
					encsuccess = loc_reply;
					goto out;
				} else {
					loc_reply = thief.codef[2];
					sound(thief.soundf[2]);
					textbox(-1, thief.textf[2], 0, 0, textrect);
					spellinfo2.special = 70;
				}
			}

			if (thief.sound[1] && spellinfo2.special == 70) {
				knockchance = (powerlevel < 1) ? 0 : (short)(thief.sound[1] * powerlevel);
				if (thief.type[9]) {
					textbox(3, 55, TRUE, 0, textrect);
					thief.type[9] = thief.type[1] = 0;
					if (thief.lowdamage) {
						if (thief.type[8]) {
							sound(thief.prompt[1]);
							temp = randrange(thief.lowdamage, thief.highdamage);
							heal(charselectnew, -temp, TRUE);
						} else {
							for (loc_t = 0; loc_t <= charnum; loc_t++) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(loc_t, -temp, TRUE);
							}
						}
					}
					if (thief.spell) {
						if (thief.type[8]) track[charselectnew] = 1;
						else for (loc_t = 0; loc_t <= charnum; loc_t++) track[loc_t] = 1;
						loadspell2(thief.spell);
						powerlevel = thief.prompt[2];
						resolvespell();
					}
					thief.type[6] = TRUE;
				}
				if (Rand(100) < knockchance) {
					thief.type[9] = FALSE;
					sound(thief.sounds[6]);
					textbox(-1, thief.texts[6], 0, 0, textrect);
					loc_reply = thief.codes[6];
					encsuccess = loc_reply;
				} else {
					loc_reply = thief.codef[6];
					sound(thief.soundf[6]);
					textbox(-1, thief.textf[6], 0, 0, textrect);
				}
				goto out;
			}
		}

		if (spellinfo2.targettype == 7) {
			resolvespell();
			tickcheck();
		}

		for (loc_t = 0; loc_t < 10; loc_t++) {
			if (spell == enc2.spellid[loc_t]) {
				encsuccess = enc2.spellresult[loc_t];
				goto out;
			}
			if (enc2.spellid[loc_t] != 0 && enc2.spellid[loc_t] < 7) {
				loadspell3(spell);
				if (spellinfo2.caste == enc2.spellid[loc_t]) {
					encsuccess = enc2.spellresult[loc_t];
					goto out;
				}
			}
		}
		encsuccess = 4;
		goto out;
	}

	if (itemHit == 3) {
		if (checkfortype(-1, 13, FALSE) && enc2.spellid[0]) {
			if (getscroll()) {
				spell = 1000 * castcaste + 100 * castlevel + castnum + 1101;
				loadspell2(spell);
				inspell33 = FALSE;
				goto tryspell;
			} else goto backup;
		} else {
		nochoice:
			sound(6000);
			goto backup;
		}
	}

	if (itemHit == 4) {
		if (!enc2.itemid[0]) goto nochoice;
		in_func();
		itemused = items_func();
		updatemain(FALSE, -1);
		if (!itemused) goto backup;

		if (item.type == 20) {
			spell = item.sp2;
			loadspell2(item.sp2);
			goto tryspell2;
		}
		if (item.type == 23) {
			itemused = -(item.sp5 + 100);
			encsuccess = -1;
			goto out;
		}
		for (loc_t = 0; loc_t < 5; loc_t++) {
			if (itemused == enc2.itemid[loc_t]) {
				encsuccess = enc2.itemresult[loc_t];
				goto out;
			}
		}
		encsuccess = 4;
		goto out;
	}

	if (itemHit == 6) {
		if (!enc2.hasthief) goto nochoice;
		loc_reply = thiefenc();
		if (!loc_reply) goto backup;
		else encsuccess = loc_reply;
		goto out;
	}

	if (itemHit == 5) {
		if (!enc2.choiceresult) goto nochoice;
		loc_reply = actionpicker();
		centerpict();
		updatemain(TRUE, -1);
		if (!loc_reply) goto backup;
		temp = 0;
		encsuccess = TRUE;
		for (loc_t = 0; loc_t < 8; loc_t++) if (enc2.group[loc_t]) temp++;
		if (!temp) {
			encsuccess = 4;
			goto out;
		}
		for (loc_t = 0; loc_t < 8; loc_t++) {
			if (actiontaken[loc_t] && !enc2.group[loc_t]) encsuccess = 0;
			if (!actiontaken[loc_t] && enc2.group[loc_t]) encsuccess = 0;
		}
		if (encsuccess) encsuccess = enc2.choiceresult;
		else encsuccess = 4;
		goto out;
	}

out:
	SetCCursor(sword);
	DisposDialog(win);
	updatefat(1, 0, 0);
	centerpict();
	return (encsuccess);
}
