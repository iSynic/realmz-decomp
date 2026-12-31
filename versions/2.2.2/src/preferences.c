/* Realmz 2.0.4 -- preferences.c */

/****************************** preferences (0xA0070946, 2118B) ************************/
/* Modal Preferences dialog (DLOG 167): toggles flags, saves Realmz Preferences, updates mat. */
void preferences(void)
{
	DialogPtr preferwindow;
	FILE *fp;
	short itemHit;
	short itemType;
	Rect buttonrect;
	Rect itemRect;
	Handle itemHandle;

	if (background) {
		if ((FrontWindow() == look || FrontWindow() == shopwindow) && look)
			saveback();
	}

	preferwindow = GetNewDialog(167, 0L, (WindowPtr)-1L);
	SetPort(preferwindow);
	TextFont(defaultfont);
	TextFace(1);
	pref_active = 1;
	MoveWindow(preferwindow, 70 + leftshift, 94 + downshift, FALSE);
	ShowWindow(preferwindow);
	ForeColor(yellowColor);
	gCurrent = preferwindow;

	GetDItem(preferwindow, 5, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_defaultspell);
	GetDItem(preferwindow, 6, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showcast);
	GetDItem(preferwindow, 7, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_usehashmarks);
	GetDItem(preferwindow, 8, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_a49d);
	GetDItem(preferwindow, 9, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_dropitemprotection);
	GetDItem(preferwindow, 10, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_forgettreasure);
	GetDItem(preferwindow, 11, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_fasttrade);
	GetDItem(preferwindow, 12, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autocash);
	GetDItem(preferwindow, 13, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autojoin);
	GetDItem(preferwindow, 14, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autoid);
	GetDItem(preferwindow, 15, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_usedefaultfont);
	GetDItem(preferwindow, 16, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_colormenus);
	GetDItem(preferwindow, 17, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showcaste);
	GetDItem(preferwindow, 18, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_reducesound);
	GetDItem(preferwindow, 19, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showdescript);
	GetDItem(preferwindow, 20, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_quickshow);
	GetDItem(preferwindow, 21, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_hidedesktop);
	GetDItem(preferwindow, 22, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_manualbandage);
	GetDItem(preferwindow, 23, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showbleedmessage);
	GetDItem(preferwindow, 24, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_shownextroundmessage);
	GetDItem(preferwindow, 25, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_auto256);
	GetDItem(preferwindow, 27, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autoweapswitch);
	GetDItem(preferwindow, 28, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_disablemusic);
	GetDItem(preferwindow, 29, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_disablenpcs);

backup:
	TextFont(defaultfont);
	GetDItem(preferwindow, 5, &itemType, &itemHandle, &itemRect);
	pref_defaultspell = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 6, &itemType, &itemHandle, &itemRect);
	pref_showcast = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 7, &itemType, &itemHandle, &itemRect);
	pref_usehashmarks = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 8, &itemType, &itemHandle, &itemRect);
	pref_a49d = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 9, &itemType, &itemHandle, &itemRect);
	pref_dropitemprotection = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 10, &itemType, &itemHandle, &itemRect);
	pref_forgettreasure = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 11, &itemType, &itemHandle, &itemRect);
	pref_fasttrade = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 12, &itemType, &itemHandle, &itemRect);
	pref_autocash = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 13, &itemType, &itemHandle, &itemRect);
	pref_autojoin = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 14, &itemType, &itemHandle, &itemRect);
	pref_autoid = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 15, &itemType, &itemHandle, &itemRect);
	pref_usedefaultfont = GetCtlValue((ControlHandle)itemHandle);
	if (pref_usedefaultfont) defaultfont = 1601;
	else defaultfont = 3;
	GetDItem(preferwindow, 16, &itemType, &itemHandle, &itemRect);
	pref_colormenus = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 17, &itemType, &itemHandle, &itemRect);
	pref_showcaste = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 18, &itemType, &itemHandle, &itemRect);
	pref_reducesound = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 19, &itemType, &itemHandle, &itemRect);
	pref_showdescript = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 20, &itemType, &itemHandle, &itemRect);
	pref_quickshow = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 21, &itemType, &itemHandle, &itemRect);
	pref_hidedesktop = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 22, &itemType, &itemHandle, &itemRect);
	pref_manualbandage = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 23, &itemType, &itemHandle, &itemRect);
	pref_showbleedmessage = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 24, &itemType, &itemHandle, &itemRect);
	pref_shownextroundmessage = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 25, &itemType, &itemHandle, &itemRect);
	pref_auto256 = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 27, &itemType, &itemHandle, &itemRect);
	pref_autoweapswitch = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 28, &itemType, &itemHandle, &itemRect);
	pref_disablemusic = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 29, &itemType, &itemHandle, &itemRect);
	pref_disablenpcs = GetCtlValue((ControlHandle)itemHandle);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(preferwindow, itemHit, &itemType, &itemHandle, &itemRect);
		if (itemHit < 3) {
			GetDItem(preferwindow, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(129, buttonrect);
			sound(141);
			if ((fp = fopen(":Data Files:Realmz Preferences", "w+b")) == NULL)
				scratch(3);
			fwrite(prefdata, 40, 1, fp);
			fclose(fp);
			DisposDialog(preferwindow);
			if (FrontWindow() == background) DrawDialog(background);
			else updatemain(0, -1);
			goto out;
		}
		if (GetCtlValue((ControlHandle)itemHandle))
			SetCtlValue((ControlHandle)itemHandle, FALSE);
		else
			SetCtlValue((ControlHandle)itemHandle, TRUE);
		GetIndString(tempstr, 6001, itemHit - 4);
		DialogStr(3, (char *)tempstr);
		goto backup;
	}

out:
	if (pref_hidedesktop) {
		if (mat == 0L) {
			mat = GetNewCWindow(132, 0L, mainwin);
			SizeWindow(mat, width, depth, FALSE);
		}
	} else {
		if (mat) DisposeWindow(mat);
		mat = 0L;
	}
}
