/* Realmz 1.2.2 -- question.c */

/****************************** yesno (CODE 8 + 0x19A2, 372B) ********************************/
/* Modal Yes/No dialog (DLOG 137, STR# 135) with 'y'/'n' keyboard shortcuts. Returns 0=No, 1=Yes. */
#ifdef REALMZ_UNIFIED_BUILD
short yesno(id)
short id;
#else
short yesno(short id)
#endif
{
	GrafPtr oldport;
	DialogPtr dlg;
	DialogPtr unused;

	GetPort(&oldport);
#ifdef REALMZ_UNIFIED_BUILD
	SetCCursor(ask);
#else
	SetCCursor(mouse);
#endif
	sound(20005);
	if (FrontWindow() == look) saveback();
	dlg = GetNewDialog(137, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	ForeColor(yellowColor);
	GetIndString(tempstr, 135, id);
	ParamText(tempstr, "\p", "\p", "\p");
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &dlg, &itemHit)) break;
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
	if (FrontWindow() == look) restoreback();
	return itemHit - 2;
}

/****************************** choice2 (CODE 8 + 0x1B16, 368B) ******************************/
/* Two-option encounter choice dialog (DLOG 136/200) loading 25-byte labels from Data OD. */
short choice2(short id1, short id2)
{
	GrafPtr oldport;
	Str255 s1, s2;
	short dlog = 200;
	FILE *fp;
	DialogPtr dlg;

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
		if ((fp = fopen(filename, "rb")) == NULL) scratch();
		fseek(fp, abs(id1) * 25, SEEK_SET);
		fread(s1, 25, 1, fp);
		fseek(fp, abs(id2) * 25, SEEK_SET);
		fread(s2, 25, 1, fp);
		fclose(fp);
		ParamText(s1, s2, "\p", "\p");
		dlog = 136;
	}
	dlg = GetNewDialog(dlog, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	ForeColor(yellowColor);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	DisposDialog(dlg);
	SetPort(oldport);
	if (!incombat) updatechar3(1, 0, 0);
	return itemHit - 1;
}
