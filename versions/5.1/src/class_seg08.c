/* Realmz 4.1.2 -- class_seg08.c */

/****************************** pickclass (CODE 8 + 0x4726, 460B) ****************************/
/* Changed in 4.1.2: 3.3 pickclass() was removed from CharacterGen; this CODE 8 / jt_099_seg08
 * slot is repurposed as a 2-option Pascal-string choice dialog (DLOG 136/200) with keyboard
 * shortcuts (ESC -> 0, s2[1] -> 1, s1[1] -> 2). Returns itemHit (0, 1, or 2). */
short pickclass(StringPtr s1, StringPtr s2)
{
	long grow;
	short dlog = 200;
	GrafPtr oldport;
	char keyhit = 0;
	char key1 = 0, key2 = 0;
	DialogPtr dlg, unused;

	templong = MaxMem(&grow);
	sound(20005);
	GetPort(&oldport);
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(ask);
#else
	SetCCursor(mouse);
#endif
	if (s1) {
		ParamText(s1, s2, "\p", "\p");
		dlog = 136;
	}
	dlg = GetNewDialog(dlog, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	BackPixPat(gBackPat);
	TextFont(font);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft + 322, GlobalTop + 301, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(dlg);
#endif
	if (s1) key1 = tolower(s1[1]);
	if (s2) key2 = tolower(s2[1]);
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &unused, &itemHit)) goto done;
		if (gTheEvent.what == keyDown) {
			keyhit = BitAnd(gTheEvent.message, charCodeMask);
			if (keyhit == 0x1b) {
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
	if (keyhit == 0) {
		if (itemHit == 1) {
			itemHit = 2;
			return 1;
		} else {
			itemHit = 3;
			return 2;
		}
	}
	return itemHit - 1;
}
