/* Realmz 2.0.4 -- flashmessage.c */

/************ flashmessage (CODE 05 + 0x0B22, 484B) **************************/
/* Display timed, toggleable (-duration), or click-to-dismiss (0) message banner. */
#ifdef REALMZ_UNIFIED_BUILD
void flashmessage(strc, x, y, duration, toplay)
Str255 strc;
short x;
short y;
short duration;
short toplay;
#else
void flashmessage(Str255 strc, short x, short y, short duration, short toplay)
#endif
{
	long oldtick;
	char pad[20];
	Rect blit, locRect;

	(void)pad;
	blit.top = 0;
	blit.bottom = 62;
	blit.left = 0;
	blit.right = 260;

	locRect.top = y - 1;
	locRect.left = x - 1;
	locRect.right = x + 260;
	locRect.bottom = y + 61;

	OffsetRect(&locRect, GlobalLeft, GlobalTop);

	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (toplay) sound(toplay);

	if (!putup) {
		CopyBits(&screenBits, *gbuff2, &locRect, &blit, 0, 0L);
		ParamText("\p", strc, "\p", "\p");
		flashwindow = GetNewDialog(156, 0L, (WindowPtr)-1L);
		SetPort(flashwindow);
		TextFont(defaultfont);
		ForeColor(yellowColor);
		MoveWindow(flashwindow, x + GlobalLeft, y + GlobalTop, FALSE);
		ShowWindow(flashwindow);
		DrawDialog(flashwindow);
	}

	if (duration > 0) {
		oldtick = TickCount();
		while (oldtick + duration != TickCount()) ;
	} else if (duration < 0) {
		if (putup) {
			putup = FALSE;
			goto out;
		} else {
			putup = TRUE;
			return;
		}
	} else {
		SetCCursor(mouse);
		delay(15);
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if (gTheEvent.what == mouseDown || gTheEvent.what == keyDown) break;
		}
		FlushEvents(everyEvent, 0);
		SetCCursor(sword);
	}

out:
	DisposDialog(flashwindow);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff2, &screenBits, &blit, &locRect, 0, 0L);
}
