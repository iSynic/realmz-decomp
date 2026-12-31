/* Realmz 3.3 -- scrolltext.c */

/****************************** scrolltext (0xA0071B24, 658B) **************************/
/* Added in 3.3: offscreen GWorld styled-TEXT scrolling viewer with double-click exit. */
void scrolltext(short textid, short patid, short align)
{
	Rect r;
	CGrafPtr oldport;
	GDHandle olddev;
	GrafPtr saveport;
	GWorldPtr gw;
	short gotEvent;
	register TEHandle te;
	register WindowPtr win;
	register Handle textH;
	register long doubletime = 0;
	register long t0;
	register StScrpHandle stylH;
	register PixPatHandle ppat;
	register PixMapHandle pm;

	r = backrect;
	GetPort(&saveport);
	SetRect(&backrect, 0, 0, 320, 320);
	GetGWorld(&oldport, &olddev);
	NewGWorld(&gw, 8, &backrect, 0L, 0L, 0L);
	SetGWorld(gw, 0L);
	pm = gw->portPixMap;
	SetPort((GrafPtr)gw);
	ForeColor(blackColor);
	BackColor(whiteColor);
	TextSize(10);
	TextFont(geneva);
	TextMode(srcOr);
	ppat = GetPixPat(patid);
	BackPixPat(ppat);
	EraseRect(&backrect);
	SetGWorld(oldport, olddev);

	win = GetNewCWindow(131, 0L, (WindowPtr)-1L);
	SetPort(win);
	ForeColor(blackColor);
	BackColor(whiteColor);
	TextSize(10);
	TextFont(geneva);
	TextMode(srcOr);
	MoveWindow(win, GlobalLeft, GlobalTop, TRUE);

	SetPort((GrafPtr)gw);
	te = TEStylNew(&r, &r);
	textH = GetResource('TEXT', textid);
	HLock(textH);
	stylH = (StScrpHandle)GetResource('styl', textid);
	TEStylInsert(*textH, SizeResource(textH), stylH, te);
	TESetJust(align, te);
	HUnlock(textH);
	TEUpdate(&r, te);
	InsetRect(&r, -5, -1);
	ShowWindow(win);

	for (;;) {
		while (Button());
		t0 = TickCount();
		TEScroll(0, -1, te);
		EraseRect(&backrect);
		TEUpdate(&r, te);
		CopyBits((BitMap *)*pm, &win->portBits, &backrect, &backrect, srcCopy, 0L);
		while (TickCount() < t0 + 3);
		SystemTask();
		gotEvent = GetNextEvent(everyEvent, &gTheEvent);
		switch (gTheEvent.what) {
			case mouseDown:
				if (doubletime >= gTheEvent.when) goto done;
				break;
			case mouseUp:
				doubletime = gTheEvent.when + GetDblTime();
				break;
		}
		while (StillDown()) {
			GetMouse(&point);
			if (point.v < gTheEvent.where.v) TEScroll(0, -25, te);
			else if (point.v > gTheEvent.where.v) TEScroll(0, 25, te);
			gTheEvent.where.v = point.v;
			EraseRect(&box);
			TEUpdate(&r, te);
			CopyBits((BitMap *)*pm, &win->portBits, &box, &box, srcCopy, 0L);
		}
	}
done:
	DisposeGWorld(gw);
	DisposPixPat(ppat);
	TEDispose(te);
	DisposeWindow(win);
	SetPort(saveport);
}
