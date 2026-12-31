/* Realmz 6.1.2 -- movie.c */

/****************************** movie (0xA005CDE0, 774B) ***********************************/
/* Offscreen GWorld styled-TEXT scrolling viewer (CWindow 133) with drag-scroll & double-click exit. */
void movie(short textid, short patid, short align)
{
	Rect r;
	GWorldPtr gw;
	TEHandle te;
	WindowPtr win;
	Handle textH;
	StScrpHandle stylH;
	PixPatHandle ppat;
	PixMapHandle pm;
	long doubletime = 0;
	long t0;
	short gotEvent;

	r = box;
	GetGWorld(&savedPort33, &savedDevice33);
	SetRect(&box, 0, 0, 320, 320);

	win = GetNewCWindow(133, 0L, (WindowPtr)-1L);
	SetPort(win);
	ForeColor(blackColor);
	BackColor(whiteColor);
	ppat = GetPixPat(patid);
	BackPixPat(ppat);
	TextSize(10);
	TextFont(10);
	TextMode(srcOr);
	if (FrontWindow() != (WindowPtr)background)
		MoveWindow(win, GlobalLeft, GlobalTop, TRUE);
	ShowWindow(win);
#ifdef REALMZ_UNIFIED_BUILD
	EraseRect(&backrect);
#else
	EraseRect(&box);
#endif

	GetGWorld(&savedPort33, &savedDevice33);
	NewGWorld(&gw, 8, &box, 0L, 0L, 0L);
	SetGWorld(gw, 0L);
	pm = gw->portPixMap;
	LockPixels(pm);
	BackPixPat(ppat);
	ForeColor(blackColor);
	BackColor(whiteColor);
	TextMode(srcOr);
#ifdef REALMZ_UNIFIED_BUILD
	EraseRect(&backrect);
#else
	EraseRect(&box);
#endif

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
		while (Button()) ;
		t0 = TickCount();
		TEScroll(0, -1, te);
		EraseRect(&box);
		TEUpdate(&r, te);
		CopyBits((BitMap *)*pm, &win->portBits, &box, &box, srcCopy, 0L);
		while (TickCount() < t0 + 3) ;
		SystemTask();
		gotEvent = GetNextEvent(everyEvent, &gTheEvent);
		if (gTheEvent.what == mouseDown) {
			if (doubletime >= gTheEvent.when) goto done;
		} else if (gTheEvent.what == mouseUp) {
			doubletime = gTheEvent.when + GetDblTime();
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
	UnlockPixels(pm);
	DisposeGWorld(gw);
	DisposPixPat(ppat);
	TEDispose(te);
	DisposeWindow(win);
	SetGWorld(savedPort33, savedDevice33);
}
