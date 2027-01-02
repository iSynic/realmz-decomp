/* Realmz 6.1.2 -- textbox-time.c */

/****************************** textbox (CODE 10 + 0x4C28, 646B) ****************************/
/* Displays a string resource or Data SD2 entry in a TextEdit box with optional click wait */
void textbox(short cls, short index, short click, short different, Rect newrect)
{
	FILE *fp = NULL;
	GrafPtr oldport;
	TEHandle messagetext;
	Rect userect;
	short noteidx;

	if (index == 0) return;

	if (cls == -1) {
		if (index < 0)
			click = 0;
		else
			click = 1;
	}

	GetPort(&oldport);

	if (different) {
		userect = newrect;
	} else {
		userect = textrect;
		SetPort(mainwin);
	}

	ForeColor(yellowColor);
	SetCCursor(sword);

	if (cls == -1) {
		GetIndString(tempstr, 3, 1);
		getfilename("Data SD2");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(200);
		fseek(fp, abs(index) * sizeof(tempstr), SEEK_SET);
		fread(tempstr, sizeof(tempstr), 1, fp);
		fclose(fp);
		stringindex = abs(index);
	} else {
		GetIndString(tempstr, 3, 1);
		GetIndString(tempstr, cls, index);
	}

	TextFont(defaultfont);
	TextSize(12);
	TextFace(0);
	/* Added in 3.3: TextMode(1) and BackPixPat(grey_ppat) */
	TextMode(1);
	BackPixPat(grey_ppat);
	messagetext = TENew(&userect, &userect);
	TESetText(tempstr, 255, messagetext);
	TESetSelect(0, 1, messagetext);
	EraseRect(&userect);
	if (!different) userect.bottom = 333 + gVOffset;
	TEDelete(messagetext);
	if (!different) userect.bottom = 448 + gVOffset;
	TEUpdate(&userect, messagetext);
	TEDispose(messagetext);

	if ((!inspell) && (!inbooty)) sound(5000);

	if (click) {
		if (autonote)
			SetCCursor(mouse);
		else
			SetCCursor(notecursor);
		delay(10);
		gTheEvent.what = gTheEvent.modifiers = gTheEvent.message = 0;
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown))
				break;
		}
		if ((cls == -1) && (((gTheEvent.message & charCodeMask) == 'n') ||
		    ((gTheEvent.message & charCodeMask) == 'N') || (autonote))) {
			noteidx = abs(index);
			if (noteidx > 0 && noteidx < 3000) {
				journal_seen[noteidx] = TRUE;
				journal_idx = noteidx;
				if (!autonote)
					flashmessage("\pNote Taken.", 30, 355 + gVOffset, 20, 145);
			}
		}
		EraseRect(&userect);
		SetCCursor(sword);
	}

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Realmz Castle PR #304: Only flush queued input on the interactive
	 * click-to-dismiss path so passive messages do not drop fast clicks
	 * during treasure screen animations.
	 */
	if (click)
		FlushEvents(everyEvent, 0);
	/* *** END CHANGES *** */
	different = 0;
	TextFace(bold);
	TextFont(font);
	SetPort(oldport);
}

/****************************** timeclick (CODE 10 + 0x4E6A, 2610B) ****************************/
/* Advances game clock, ages party, regenerates SP/HP, checks timed events and random encounters */
short timeclick(number, checkforrandom)
unsigned char number;
char checkforrandom;
{
	FILE *fp = NULL;
	Boolean doday = FALSE;
	GrafPtr oldport;
	short t, timeloop, timeindex;
	char chunk;
	short suprise;
	char scale = 5;
	Point test;
	char s[20];
	Boolean tag = FALSE;
	Boolean resuming_day = FALSE;
#ifdef REALMZ_SDL_BUILD
	TimeEnc204 dt_tmp;
typedef struct MacTm18 {
	short tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst;
} MacTm18;
#define tmptr ((MacTm18 *)tyme)
#else
#define tmptr ((struct tm *)tyme)
#endif
#define rl ((RandLevelFull *)&randlevel)

	/* Changed in 5.1.5: scale = 1 when tile_alt_515[land_type_515] != 0 */
	if (tile_alt_515[land_type_515] != 0)
		scale = 1;
	GetPort(&oldport);

	if (!number) {
		tmptr->tm_min -= scale;
		tag = TRUE;
		number++;
	}

	for (timeloop = number; timeloop > 0; timeloop--) {
		tickcheck();
		tmptr->tm_min += scale;

		if (tag) goto jump1;

		if (tmptr->tm_min >= 60) {
			if (!tag) reduce();
			tmptr->tm_min -= 60;
			tmptr->tm_hour++;
			if (timeclick) updatefat(FALSE, 1, FALSE);

			for (t = 0; t <= charnum; t++) {
				if ((c[t].spellpoints < c[t].spellpointsmax) && (c[t].stamina > 0) &&
				    (!c[t].condition[25])) {
					chunk = c[t].level / 2;
					if (chunk < 1) chunk = 1;
					c[t].spellpoints += chunk;
					if (c[t].spellpoints > c[t].spellpointsmax)
						c[t].spellpoints = c[t].spellpointsmax;
					updatecharshort(t, FALSE);
				}
			}
			/* Added in 3.3: regenerate heldover ally spell points */
			for (t = 0; t < heldover; t++) {
				if (holdover[t].spellpoints < holdover[t].maxspellpoints) {
					chunk = holdover[t].hd / 2;
					if (chunk < 1) chunk = 1;
					holdover[t].spellpoints += chunk;
					if (holdover[t].spellpoints > holdover[t].maxspellpoints)
						holdover[t].spellpoints = holdover[t].maxspellpoints;
				}
			}

		jump1:
			if ((tmptr->tm_hour == 12) || (tmptr->tm_hour == 24)) {
				if (tmptr->tm_hour == 24) {
					tmptr->tm_yday++;
					tmptr->tm_hour = 0;
					timeindex = -1;
					resuming_day = FALSE;

					/* Added in 5.1.5: daily character aging & age-group transition */
					for (t = 0; t <= charnum; t++) {
						c[t].age++;
						characterl = c[t];
						temp = check_age_group(c[t].age, c[t].race, c[t].agegroup);
						c[t] = characterl;
						if (temp) {
							in_func();
							show_age_group_dialog(t, c[t].agegroup, (temp < 0) ? 1 : 0);
							updatemain(1, -1);
							centerpict();
							updatecontrols();
						}
					}

				continueday:
					if ((fp = fopen(":Data Files:CTD3", "r+b")) == NULL) scratch(201);
					fseek(fp, (timeindex + 1) * sizeof(dotime204), SEEK_SET);
					doday = FALSE;
					do {
						fread(&dotime204, sizeof(dotime204), 1, fp);
#ifdef REALMZ_SDL_BUILD
						BE_SwapDoTimeRec(&dotime204);
#endif
						timeindex++;
						if (timeindex > 150) goto ctd3_done;
						if (dotime204.day == tmptr->tm_yday) {
							dotime204.day += dotime204.increment;
							if (Rand(100) > dotime204.percent) break;
							if ((dotime204.recitem > 0) && (!checkforitem(dotime204.recitem, 0, -1))) break;
							if ((dotime204.recquest > -1) && (!quest[dotime204.recquest])) break;
							if (dotime204.stuff[0] > 0) {
								if (((dotime204.stuff[0] == 1) && (landlevel == dotime204.reclevel) && (!indung)) ||
								    ((dotime204.stuff[0] == 2) && (dunglevel == dotime204.reclevel) && (indung))) {
									doday = TRUE;
									if (dotime204.stuff[0] == 1) {
										test.h = lookx + partyx + deltax;
										test.v = looky + partyy + deltay;
									} else {
										test.h = floorx;
										test.v = floory;
									}
									if (dotime204.recrect > -1) {
										if (!PtInRect(test, &rl->randrect[dotime204.recrect])) doday = FALSE;
									}
									if (dotime204.recx > -1) {
										if (test.h != dotime204.recx) doday = FALSE;
									}
									if (dotime204.recy > -1) {
										if (test.v != dotime204.recy) doday = FALSE;
									}
									if (doday) break;
								}
							} else {
								doday = TRUE;
								break;
							}
						}
					} while (dotime204.day);
					fseek(fp, timeindex * sizeof(dotime204), SEEK_SET);
#ifdef REALMZ_SDL_BUILD
					dt_tmp = dotime204;
					BE_SwapDoTimeRec(&dt_tmp);
					fwrite(&dt_tmp, sizeof(dt_tmp), 1, fp);
#else
					fwrite(&dotime204, sizeof(dotime204), 1, fp);
#endif
ctd3_done:
					fclose(fp);
				}

				if (!tag && !resuming_day) {
					for (t = 0; t <= charnum; t++) {
						if (c[t].stamina < c[t].staminamax) {
							chunk = c[t].level / 3;
							if (c[t].stamina > -10) {
								if (!checkforitem(877, TRUE, -1)) chunk /= 2;
								if (chunk < 1) chunk = 1;
								heal(t, chunk + c[t].condition[9], 0);
							}
						}
					}
					/* Added in 3.3: heal heldover allies every 12 hours */
					for (t = 0; t < heldover; t++) {
						if (holdover[t].stamina < holdover[t].staminamax) {
							holdover[t].stamina += holdover[t].hd / 4 + 1;
							if (holdover[t].stamina > holdover[t].staminamax)
								holdover[t].stamina = holdover[t].staminamax;
						}
					}
				}
			}
		}
	}

	SetPort(mainwin);
	/* Changed in 3.3: BackPixPat and EraseRect before drawing clock/day */
	BackPixPat(grey_ppat);
	itemRect.top = 375 + gVOffset;
	itemRect.bottom = itemRect.top + 14;
	itemRect.left = 560 + gHOffset;
	itemRect.right = itemRect.left + 70;
	EraseRect(&itemRect);
	TextMode(1);
	TextFont(defaultfont);
	TextSize(12);
	TextFace(bold);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	MoveTo(561 + gHOffset, 386 + gVOffset);
#ifdef REALMZ_SDL_BUILD
	{
		struct tm host_tm;
		memset(&host_tm, 0, sizeof(host_tm));
		host_tm.tm_sec = (tmptr->tm_sec >= 0 && tmptr->tm_sec <= 59) ? tmptr->tm_sec : 0;
		host_tm.tm_min = (tmptr->tm_min >= 0 && tmptr->tm_min <= 59) ? tmptr->tm_min : 0;
		host_tm.tm_hour = (tmptr->tm_hour >= 0 && tmptr->tm_hour <= 23) ? tmptr->tm_hour : 0;
		host_tm.tm_mday = (tmptr->tm_mday >= 1 && tmptr->tm_mday <= 31) ? tmptr->tm_mday : 1;
		host_tm.tm_mon = (tmptr->tm_mon >= 0 && tmptr->tm_mon <= 11) ? tmptr->tm_mon : 0;
		host_tm.tm_year = tmptr->tm_year;
		host_tm.tm_wday = (tmptr->tm_wday >= 0 && tmptr->tm_wday <= 6) ? tmptr->tm_wday : 0;
		host_tm.tm_yday = (tmptr->tm_yday >= 0 && tmptr->tm_yday <= 365) ? tmptr->tm_yday : 0;
		host_tm.tm_isdst = tmptr->tm_isdst;
		strftime(s, 20, "%I:%M %p", &host_tm);
	}
#else
	strftime(s, 20, "%I:%M %p", tmptr);
#endif
	CtoPstr(s);
	DrawString((StringPtr)s);

	itemRect.top = 390 + gVOffset;
	itemRect.bottom = itemRect.top + 14;
	itemRect.left = 585 + gHOffset;
	itemRect.right = itemRect.left + 38;
	EraseRect(&itemRect);
	MoveTo(585 + gHOffset, 401 + gVOffset);
	string(tmptr->tm_yday + 1);

	SetPort(oldport);
	TextFont(font);

	if (!indung) {
		test.h = lookx + partyx + deltax;
		test.v = looky + partyy + deltay;
	} else {
		test.h = floorx;
		test.v = floory;
	}

	if (doday) {
		newland(0L, 0L, 1, dotime204.door, 0);
		if (revertgame) return (0);
		resuming_day = TRUE;
		timeloop = 0;
		goto continueday;
	}

	if ((!tag) && (checkforrandom)) {
		for (t = 19; t > -1; t--) {
			if (PtInRect(test, &rl->randrect[t])) {
				if (Rand(10000) <= rl->percent[t]) {
					for (tt = 0; tt < 3; tt++) {
						if (Rand(100) <= abs(rl->randdoorpercent[t][tt])) {
							if (rl->randdoorpercent[t][tt] > 0) {
								rl->randdoorpercent[t][tt] = 0;
								if (indung)
									saveland(dunglevel);
								else
									saveland(landlevel);
							}
							incamp = intemple = inshop = logloaded = currentlog = templeavail = 0;
							moveparty(0);
							updatecontrols();
							reply = newland(0L, 0L, 1, rl->randdoor[t][tt], 0);
							deltax = deltay = 0;
							return (reply);
						}
					}
					if ((!partycondition[7]) && (rand_enabled) && (rl->battlerange[t][0])) {
						suprise = 0;
						if (Rand(100) < rl->option[t]) {
							sound(rl->sound[t]);
							textbox(-1, -(abs(rl->text[t])), FALSE, FALSE, textrect);
							reply = question2(0, 0);
							EraseRect(&textrect);
							if (!reply) goto optnot;
							suprise = TRUE;
						} else if (Rand(100) < 10) {
							suprise = -1;
						}
						battlenum = randrange(rl->battlerange[t][0], rl->battlerange[t][1]);
						combat(suprise, 0);
						if (revertgame) return (0);
						booty(0);
						lastpix = -1;
						if (indung)
							loadland(dunglevel, TRUE);
						else
							loadland(landlevel, TRUE);
						updatemain(FALSE, 0);
					}
				}
			optnot:
				if (rl->only[t]) return (0);
			}
		}
	}
	return (0);
}
