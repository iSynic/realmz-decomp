/* Realmz 6.1.2 -- question.c */

/****************************** yesno / question (0xA006B918, 502B) ********************************/
/* Modal Yes/No dialog (DLOG 137, STR# 135) with 'y'/'n' keyboard shortcuts. Returns 0=No, 1=Yes. */
short yesno(short id)
{
	GrafPtr oldport;
	Boolean doin = TRUE;
	DialogPtr dlg, unused;

	GetPort(&oldport);
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(ask);
#else
	SetCCursor(mouse);
#endif
	for (t = 0; t <= maxsnd; t++) stopsound(t);
	compactheap();
	sound(20005);
	if (id < 0) doin = FALSE;
	if (doin) saveback();
	id = abs(id);
	dlg = GetNewDialog(137, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextFont(font2);
	ForeColor(yellowColor);
	GetIndString(tempstr, 135, id);
	ParamText(tempstr, "\p", "\p", "\p");
	MoveWindow(dlg, GlobalLeft + 384 + gHOffset, GlobalTop + 182 + gVOffset, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(dlg);
#endif
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &unused, &itemHit)) goto done;
		if (gTheEvent.what == keyDown) {
			switch (gTheEvent.message) {
				case 0x00021079:
					itemHit = 3;
					goto done;
				case 0x00022D6E:
					itemHit = 2;
					goto done;
			}
		}
	}
done:
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	ploticon3(133, buttonrect);
	delay(2);
	ploticon3(134, buttonrect);
	DisposDialog(dlg);
	SetPort(oldport);
	if (doin) restoreback();
	return itemHit - 2;
}

/****************************** choice2 / question2 (0xA006BB1A, 842B) ******************************/
/* Two-option encounter choice dialog (DLOG 136/200) loading 25-byte Data OD or 256-byte Data SD2. */
short choice2(short id1, short id2)
{
	FILE *fp = NULL;
	short dlog = 200;
	GrafPtr oldport;
	char keyhit = 0;
	Str255 s1, s2;
	char key1 = 'y', key2 = 'n';
	DialogPtr dlg, unused;

	compactheap();
	sound(20005);
	GetPort(&oldport);
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(ask);
#else
	SetCCursor(mouse);
#endif
	if (id1) {
		GetIndString(s1, 3, 1);
		GetIndString(s2, 3, 1);
		getfilename("Data OD");
		if ((fp = fopen(filename, "rb")) == NULL) {
			/* Added in 5.1.5: fallback to 256-byte records in Data SD2 */
			getfilename("Data SD2");
			if ((fp = fopen(filename, "rb")) == NULL) scratch(134);
			fseek(fp, abs(id1) * 256L, SEEK_SET);
			fread(s1, 256, 1, fp);
			fseek(fp, abs(id2) * 256L, SEEK_SET);
			fread(s2, 256, 1, fp);
			fclose(fp);
		} else {
			fseek(fp, abs(id1) * 25, SEEK_SET);
			fread(s1, 25, 1, fp);
			fseek(fp, abs(id2) * 25, SEEK_SET);
			fread(s2, 25, 1, fp);
			fclose(fp);
		}
		ParamText(s1, s2, "\p", "\p");
		dlog = 136;
	}
	dlg = GetNewDialog(dlog, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextFont(font2);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft + 322 + gHOffset, GlobalTop + 301 + gVOffset, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(dlg);
#endif
	if (id1) {
		key1 = tolower(s1[1]);
		key2 = tolower(s2[1]);
	}
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &unused, &itemHit)) goto done;
		if (gTheEvent.what == keyDown) {
			keyhit = BitAnd(gTheEvent.message, charCodeMask);
			if (keyhit == key2) {
				itemHit = 1;
				goto done;
			}
			if (keyhit == key1) {
				itemHit = 2;
				goto done;
			}
		}
	}
done:
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	/* Added in 3.3: save dialog portRect and handle combat update */
	itemRect = thePort->portRect;
	DisposDialog(dlg);
	SetPort(oldport);
	if (!incombat) updatechar3(1, 0, 0);
	else updatechar3(0, 0, 1);
	return itemHit - 1;
}

/****************************** question3 (0xA006BE70, 522B) ********************************/
/* Two-option choice dialog taking two Pascal strings directly (DLOG 136/200). */
short question3(StringPtr p1, StringPtr p2)
{
	short dlog = 200;
	GrafPtr oldport;
	unsigned char keyhit = 0;
	unsigned char key1, key2;
	DialogPtr dlg, unused;

	compactheap();
	sound(20005);
	GetPort(&oldport);
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(ask);
#else
	SetCCursor(mouse);
#endif
	if (p1) {
		ParamText(p1, p2, "\p", "\p");
		dlog = 136;
	}
	dlg = GetNewDialog(dlog, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	BackPixPat(gBackPat);
	TextFont(font2);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft + 322 + gHOffset, GlobalTop + 301 + gVOffset, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(dlg);
#endif
	key1 = (unsigned char)tolower(p1[1]);
	key2 = (unsigned char)tolower(p2[1]);
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &unused, &itemHit)) {
			keyhit = 0;
			goto done;
		}
		if (gTheEvent.what == keyDown) {
			keyhit = (unsigned char)BitAnd(gTheEvent.message, charCodeMask);
			if (keyhit == 27) {
				itemHit = 1;
				goto done;
			}
			if (keyhit == key2) {
				itemHit = 2;
				goto done;
			}
			if (keyhit == key1) {
				itemHit = 3;
				goto done;
			}
		}
	}
done:
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	itemRect = thePort->portRect;
	DisposDialog(dlg);
	SetPort(oldport);
	if (!incombat) updatechar3(1, 0, 0);
	else updatechar3(0, 0, 1);
	if (keyhit) return itemHit - 1;
	if (itemHit == 1) {
		itemHit = 2;
		return 1;
	}
	itemHit = 3;
	return 2;
}
