/* Realmz 3.3 -- flashmessage.c */

/************ flashmessage (CODE 05 + 0x0B22, 484B) **************************/
/* Display timed, toggleable (-duration), or click-to-dismiss (0) message banner. */
short flashmessage(Str255 strc, short x, short y, short duration, short toplay)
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
	locRect.right = x + 261;
	locRect.bottom = y + 61;

	OffsetRect(&locRect, GlobalLeft, GlobalTop);

	if (look) SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (toplay) sound(toplay);

	if (!putup) {
		if (!StringWidth(strc)) return 0;
		CopyBits(&screenBits, *gbuff2, &locRect, &blit, 0, 0L);
		ParamText("\p", strc, "\p", "\p");
		flashwindow = GetNewDialog(156, 0L, (WindowPtr)-1L);
		SetPort(flashwindow);
		BackPixPat(greyPat);
		TextFont(defaultfont);
		ForeColor(yellowColor);
		MoveWindow(flashwindow, x + GlobalLeft, y + GlobalTop, FALSE);
		ShowWindow(flashwindow);
		EraseRect(&thePort->portRect);
		DrawDialog(flashwindow);
	}

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Use signed elapsed-tick comparison (<) instead of (!=) so a skipped tick
	 * across a double-buffer audio interrupt can never hang a timed banner.
	 */
	if (duration > 0) {
		oldtick = TickCount();
		while ((long)(TickCount() - oldtick) < (long)duration) ;
	/* *** END CHANGES *** */
	} else if (duration < 0) {
		if (putup) {
			putup = FALSE;
			goto out;
		} else {
			putup = TRUE;
			return (0);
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
	if (flashwindow) {
		DisposDialog(flashwindow);
		flashwindow = 0L;
	}
	if (look) {
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);
	}
	CopyBits(*gbuff2, &screenBits, &blit, &locRect, 0, 0L);
}
