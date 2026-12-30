/* Realmz 1.2.2 -- portrait-picklock_seg08.c */

/****************************** pickportrait (CODE 8 + 0x17CC, 470B) *************************/
/* Character portrait browser dialog (DLOG 146, cicn IDs 257..291). */
void pickportrait(void)
{
	GrafPtr oldport;
	DialogPtr dlg;
	short id;

	id = characterl.portrait;
	GetPort(&oldport);
	ParamText("\pSelect a character portrait.", "\p", "\p", "\p");
	dlg = GetNewDialog(146, 0L, (WindowPtr)-1L);
	SetPort(dlg);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(dlg);
#endif
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	GetDItem(dlg, 8, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	ploticon3(characterl.portrait, itemRect);
	gStop = 0;
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit < 3) {
			ploticon3(133, buttonrect);
			gStop = 1;
		}
		if (itemHit > 3) {
			ploticon3(135, buttonrect);
			sound(130);
			if (itemHit == 4) id--;
			if (itemHit == 5) id++;
			if (id > 291) id = 257;
			if (id < 257) id = 291;
			characterl.portrait = id;
			GetDItem(dlg, 8, &itemType, &itemHandle, &itemRect);
			EraseRect(&itemRect);
#ifdef REALMZ_UNIFIED_BUILD
			DrawDialog(dlg);
#endif
			ploticon3(characterl.portrait, itemRect);
			ploticon3(136, buttonrect);
		}
	}
	sound(6001);
	DisposDialog(dlg);
	SetPort(oldport);
}
