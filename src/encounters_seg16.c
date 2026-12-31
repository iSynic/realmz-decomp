/* Realmz 4.1.2 -- encounters_seg16.c */
/******************* thiefenc (CODE 16 + 0x0D3E, 2450 B) *********************/
short thiefenc(void)
{
	FILE *fp = NULL;
	DialogPtr win;
	char type, try = 0;
	Boolean first = 0, drawn = 0;

	SetCCursor(sword);
	needdungeonupdate = TRUE;
	SetRect(&buttonrect, 0, 0, 0, 0);

	if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(51);
	fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
	fread(&thief, sizeof(ThiefRecord), 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapThiefRec(&thief);
#endif

	win = GetNewDialog(162, 0L, (WindowPtr)-1L);
	MoveWindow(win, GlobalLeft + 7 + gHOffset / 2, GlobalTop + 7 + gVOffset / 2, FALSE);
	ShowWindow(win);
	SetPort(win);
	gCurrent = win;
	BackPixPat(backpat);
	sound(6001);
	in_func();

bigupdate:
	if (thief.sound[0]) sound(thief.sound[0]);
	textbox(-1, -(abs(thief.prompt[0])), 0, 0, textrect);
	charselectnew--;
	goto tryover;

update:
	drawn = TRUE;
	SelectWindow(win);
	SetPort(win);
	gCurrent = win;
#ifdef REALMZ_UNIFIED_BUILD
	TextFont(font);
#else
	TextFont(defaultfont);
#endif
	ForeColor(yellowColor);
	TextFont(font);
	TextSize(14);
	TextFace(bold);
	EraseRect(&thePort->portRect);
	DialogStr(2, "\p");
	DrawDialog(win);
update_char:
	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(0, itemRect);
	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(41, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	for (t = 24; t < 32; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &itemRect);
		GetDItem(win, t - 16, &itemType, &itemHandle, &buttonrect);
		GetIndString(tempstr, 1201, t - 18);
		if ((c[charselectnew].spec[t - 19] + thief.modifer[t - 24] > 0) &&
		    thief.type[t - 24] && c[charselectnew].spec[t - 19]) {
			upbutton(FALSE);
			if (!first) ForeColor(yellowColor);
		} else {
			downbutton(FALSE);
		}
		DialogStr(t, tempstr);
		if (c[charselectnew].spec[t - 19])
			DialogNum(t + 8, c[charselectnew].spec[t - 19] + thief.modifer[t - 24]);
		else
			DialogNum(t + 8, 0);
		GetDItem(win, t - 8, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	}

	first = TRUE;
	ForeColor(yellowColor);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit > 7 && itemHit < 16 &&
		    c[charselectnew].spec[itemHit - 3] > 0 && thief.type[itemHit - 8]) {
			downbutton(FALSE);
			sound(10129);
			type = itemHit - 8;
			thief.type[type] = FALSE;
			if (type == 4 && thief.type[9]) thief.type[4] = TRUE;

			if (type != 2 && type != 6 && type != 7 && type != 4) {
				if (Rand(100) <= (c[charselectnew].spec[itemHit - 3] + thief.modifer[itemHit - 8])) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, textrect);
					if (type == 1 && thief.type[9]) {
						thief.type[2] = TRUE;
						first = FALSE;
					}
					if (thief.codes[type]) {
						reply33 = thief.codes[type];
						goto out;
					} else goto update;
				} else if (type == 1) {
					textbox(-1, thief.textf[1], 0, 0, textrect);
					if (thief.codef[1]) {
						reply33 = thief.codef[1];
						goto out;
					} else goto update;
				} else {
					goto dotrap;
				}
				if (thief.codef[type]) {
					reply33 = thief.codef[type];
					goto out;
				} else goto update;
			} else {
				if (thief.type[9] && type != 2) goto sprungtrap;
				if (picklock(charselectnew, type)) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, textrect);
					if (type == 2) thief.type[9] = 0;
					if (thief.codes[type]) {
						reply33 = thief.codes[type];
						if (reply33 != 4)
							c[charselectnew].exp += (300 * thief.tumblers);
						goto out;
					}
				} else {
				dotrap:
					sound(thief.soundf[type]);
					textbox(-1, thief.textf[type], 0, 0, textrect);
					if (thief.type[9]) {
					sprungtrap:
						textbox(3, 55, TRUE, 0, textrect);
						thief.type[9] = thief.type[1] = 0;
						if (thief.lowdamage) {
							if (thief.type[8]) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(charselectnew, -temp, TRUE);
								SetPort(win);
								gCurrent = win;
							} else {
								for (t = 0; t <= charnum; t++) {
									sound(thief.prompt[1]);
									temp = randrange(thief.lowdamage, thief.highdamage);
									heal(t, -temp, TRUE);
									SetPort(win);
									gCurrent = win;
								}
							}
						}
						if (thief.spell) {
							if (thief.type[8]) track[charselectnew] = 1;
							else for (t = 0; t <= charnum; t++) track[t] = 1;
							loadspell2(thief.spell);
							powerlevel = thief.prompt[2];
							resolvespell();
						}
						thief.type[6] = TRUE;
						if (c[charselectnew].stamina < 1) {
							itemHit = 4;
							goto tryover;
						}
						goto update;
					}
				}
				if (thief.codef[type]) {
					reply33 = thief.codef[type];
					goto out;
				} else goto update;
			}
		}

		if (itemHit == 5 || itemHit == 1) {
			GetDItem(win, 5, &itemType, &itemHandle, &buttonrect);
			sound(141);
			ploticon3(129, buttonrect);
			reply33 = 0;
		out:
			if (enc2.thiefsuccess) {
				if ((fp = fopen(":Data Files:CT", "r+b")) == NULL) scratch(52);
				fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
#ifdef REALMZ_SDL_BUILD
				BE_SwapThiefRec(&thief);
				fwrite(&thief, sizeof(ThiefRecord), 1, fp);
				BE_SwapThiefRec(&thief);
#else
				fwrite(&thief, sizeof(ThiefRecord), 1, fp);
#endif
				fclose(fp);
			}
			DisposDialog(win);
			centerpict();
			return (reply33);
		}

		if (itemHit == 3 || itemHit == 4) {
			ploticon3(135, buttonrect);
			sound(141);
		tryover:
			charselectnew++;
			if (itemHit == 3) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (c[charselectnew].stamina < 1 || c[charselectnew].condition[25]) goto tryover;
			ploticon3(136, buttonrect);
			if (drawn) goto update_char;
			goto update;
		}

		if (itemHit == 2) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, -1);
			DrawDialog(win);
			in_func();
			goto update;
		}
	}
}

/**************** encounter (CODE 16 + 0x0984, 642 B) ************************/
short encounter(short id, short mode)
{
	FILE *fp = NULL;
	DialogPtr win;

	compactheap();
	needdungeonupdate = TRUE;
	SetCCursor(sword);
	if (mode) {
		sound(20005);
#ifdef REALMZ_UNIFIED_BUILD
		if ((fp = fopen(":Data Files:CE", "rb")) == NULL) scratch(53);
#else
		if ((fp = fopen(":Data Files Data:CE", "rb")) == NULL) scratch(53);
#endif
		fseek(fp, id * (sizeof(EncRecord) + 320), SEEK_SET);
		fread(&enc, sizeof(EncRecord), 1, fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapEnc1Rec(&enc);
#endif
		for (t = 0; t < 4; t++) {
			GetIndString((unsigned char *)str_buf[t], 3, 1);
			fread(str_buf[t], 80, 1, fp);
		}
		fclose(fp);
	}

	for (t = 0; t < 4; t++)
		if (!enc.choiceresult[t]) GetIndString((unsigned char *)str_buf[t], 3, 1);

	ParamText((unsigned char *)str_buf[0], (unsigned char *)str_buf[1],
	          (unsigned char *)str_buf[2], (unsigned char *)str_buf[3]);
	textbox(-1, -(abs(enc.prompt)), 0, 0, textrect);

	in_func();
	SetCCursor(sword);
	win = GetNewDialog(147, 0L, (WindowPtr)-1L);
	SetPort(win);
#ifdef REALMZ_UNIFIED_BUILD
	TextFont(font);
#else
	TextFont(defaultfont);
#endif
	ForeColor(yellowColor);
	if (!enc.canbackout) SizeWindow(win, 259, 267, 0);
	else SizeWindow(win, 259, 320, 0);
	MoveWindow(win, GlobalLeft + 30, GlobalTop, FALSE);
	ShowWindow(win);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(win);
#endif

	FlushEvents(everyEvent, 0);
	delay(15);
over:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);

	if (itemHit == 9) reply33 = 0;
	else if (enc.choiceresult[itemHit - 1]) reply33 = itemHit;
	else {
		sound(6000);
		goto over;
	}

	DisposDialog(win);
	SetCCursor(sword);
	centerpict();
	EraseRect(&textrect);
	if (reply33) return (enc.choiceresult[reply33 - 1]);
	else return (0);
}
