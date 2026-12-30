/* Realmz 2.0.4 -- scratch.c */
/****************************** scratch (0xA0071BB4, 200B) *****************************/
/* Displays fatal error dialog with error code, offers emergency save, and exits. */
#ifdef REALMZ_UNIFIED_BUILD
void scratch(location)
short location;
#else
void scratch(short location)
#endif
{
	DialogPtr dlg;
	char loc[256];

	NumToString(abs(location), (StringPtr)loc);
	CtoPstr(filename);
	sound(10141);
	ParamText((StringPtr)loc, "\p", "\p", "\p");
	dlg = GetNewDialog(168, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	ForeColor(yellowColor);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	if (!in_scratch && location > 0) {
		in_scratch = 1;
		if (!scratch_flag) {
			flashmessage((char *)"\pWe can try and save the game. CAUTION: DO NOT! save over a saved game you wish to keep.", 100, 100, 0, 6000);
			if (question(1))
				savegame(0);
		}
	}
	myexit();
}
