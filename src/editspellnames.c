/* Realmz 6.1.2 -- editspellnames.c */

/****************************** editracecaste (0xA0040926, 682B) ****************************/
/* Modal dialog (DLOG 172) to edit custom Race and Caste STR# names (STR# 129 and 131). */
void editracecaste(void)
{
	short mode = 0;
	DialogPtr dlg;

	if (customnames_ref == -1) {
		warn(126);
		return;
	}

	sound(3000);
	dlg = GetNewDialog(172, 0L, (WindowPtr)-1L);
	gStop = FALSE;
	gCurrent = dlg;
	SetPort(dlg);
	BackPixPat(base);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	EraseRect(&dlg->portRect);
	DrawDialog(dlg);

update:
	if (!mode)
		DialogStr(63, (StringPtr)"\pCurrent Race Names.");
	else
		DialogStr(63, (StringPtr)"\pCurrent Caste Names.");

	GetDItem(dlg, 63, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);
	GetDItem(dlg, 64, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);
	GetDItem(dlg, 65, &itemType, &itemHandle, &buttonrect);
	upbutton(FALSE);

	for (t = 3; t < 33; t++) {
		GetDItem(dlg, t, &itemType, &itemHandle, &itemRect);
		GetIndString(tempstr, 129 + (2 * mode), t - 2);
		SetIText(itemHandle, tempstr);
	}

	BeginUpdate(dlg);
	EndUpdate(dlg);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit == 65) {
			for (t = 3; t < 33; t++) {
				GetDItem(dlg, t, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				SetIndString(tempstr, 129 + (2 * mode), t - 2);
			}
			sound(141);
			if (mode) mode = 0;
			else mode = 1;
			goto update;
		}

		if ((itemHit == 1) || (itemHit == 2)) {
			for (t = 3; t < 33; t++) {
				GetDItem(dlg, t, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				SetIndString(tempstr, 129 + (2 * mode), t - 2);
			}
			DisposDialog(dlg);
			return;
		}
	}
}
