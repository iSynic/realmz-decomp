/* Realmz 1.2.2 -- textbox-time.c */
/****************************** textbox (CODE 10 + 0x369A, 510B) ****************************/
/* Displays a string resource or Data SD2 entry in a TextEdit box with optional click wait */
#ifdef REALMZ_UNIFIED_BUILD
void textbox(cls, index, click, different, newrect)
short cls, index, click, different;
Rect newrect;
#else
void textbox(short cls, short index, short click, short different, Rect newrect)
#endif
{
	FILE *fp;
	GrafPtr oldport;
	TEHandle messagetext;
	Rect userect;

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
		if ((fp = fopen(filename, "r")) == NULL) scratch();
		fseek(fp, abs(index) * sizeof(tempstr), SEEK_SET);
		fread(tempstr, sizeof(tempstr), 1, fp);
		fclose(fp);
		stringindex = abs(index);
	} else {
		GetIndString(tempstr, 3, 1);
		GetIndString(tempstr, cls, index);
	}

	TextFont(0);
	TextSize(12);
	TextFace(0);
	messagetext = TENew(&userect, &userect);
	TESetText(tempstr, 255, messagetext);
	TESetSelect(0, 1, messagetext);
	EraseRect(&userect);
	if (!different) userect.bottom = 333;
	TEDelete(messagetext);
	if (!different) userect.bottom = 448;
	TEUpdate(&userect, messagetext);
	TEDispose(messagetext);

	if ((!inspell) && (!inbooty)) sound(5000);

	if (click) {
		SetCCursor(mouse);
		delay(15);
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown))
				break;
		}
		EraseRect(&userect);
		SetCCursor(sword);
	}

	FlushEvents(everyEvent, 0);
	different = 0;
	TextFace(bold);
	TextFont(font);
	SetPort(oldport);
}

/****************************** timeclick (CODE 10 + 0x3898, 1448B) ****************************/
/* Advances game clock, regenerates SP/HP, checks timed events and random encounters */
void timeclick(number, checkforrandom)
unsigned char number;
char checkforrandom;
{
	FILE *fp;
	Boolean doday = FALSE;
	GrafPtr oldport;
	short t, timeloop;
	char chunk;
	short suprise;
	char scale = 5;
	Point test;
	char s[20];
	Boolean tag = FALSE;
#define tmptr ((struct tm *)tyme)
#define rl ((RandLevelFull *)&randlevel)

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
			if (timeclick) updatefat(FALSE, 2, FALSE);

			for (t = 0; t <= charnum; t++) {
				if ((c[t].spellpoints < c[t].spellpointsmax) && (c[t].stamina > 0)) {
					chunk = c[t].level / 2;
					if (chunk < 1) chunk = 1;
					c[t].spellpoints += chunk;
					if (c[t].spellpoints > c[t].spellpointsmax)
						c[t].spellpoints = c[t].spellpointsmax;
					updatecharshort(t, FALSE);
				}
			}

		jump1:
			if ((tmptr->tm_hour == 12) || (tmptr->tm_hour == 24)) {
				if (tmptr->tm_hour == 24) {
					tmptr->tm_yday++;
					for (t = 0; t <= charnum; t++)
						c[t].age++;
					tmptr->tm_hour -= 24;

					getfilename("Data TD3");
					if ((fp = fopen(filename, "r")) == NULL) scratch();
					do {
						fread(&dotime, sizeof(dotime), 1, fp);
						if (dotime.day == tmptr->tm_yday) {
							doday = TRUE;
							break;
						}
					} while (dotime.day);
					fclose(fp);
				}

				if (!tag) {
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
				}
			}
		}
	}

	SetPort(mainwin);
	TextMode(0);
	TextFont(0);
	TextSize(12);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	MoveTo(561, 386);
	strftime(s, 20, "%I:%M %p", tmptr);
	CtoPstr(s);
	DrawString((StringPtr)s);

	MoveTo(585, 401);
	string(tmptr->tm_yday);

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
		newland(0L, 0L, 1, dotime.door);
		return;
	}

	if ((!tag) && (checkforrandom)) {
		for (t = 19; t > -1; t--) {
			if (PtInRect(test, &rl->randrect[t])) {
				if (Rand(10000) <= rl->percent[t]) {
					for (tt = 0; tt < 3; tt++) {
						if (Rand(100) <= abs(rl->randdoorpercent[t][tt])) {
							if (rl->randdoorpercent[t][tt] > 0) {
								rl->randdoorpercent[t][tt] = 0;
								saveland(landlevel);
							}
							incamp = intemple = inshop = logloaded = currentlog = templeavail = 0;
							deltax = deltay = 0;
							moveparty(0);
							updatecontrols();
							newland(0L, 0L, 1, rl->randdoor[t][tt]);
							return;
						}
					}
					if ((!partycondition[7]) && (rl->battlerange[t][0])) {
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
				if (rl->only[t]) return;
			}
		}
	}
}
