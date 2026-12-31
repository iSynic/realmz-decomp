/* Realmz 3.3 -- show_splash.c */

/******************* show_splash (CODE 16 + 0x204E, 286 B) *******************/
void show_splash(short ticks)
{
	WindowPtr win;
	DialogPtr dlg;
	Rect r;
	Rect unused;

	HideCursor();
	if (!nofade) fade_gamma(0, 2);
	hide_menubar();
	win = GetNewCWindow(132, 0L, (WindowPtr)-1L);
	SizeWindow(win, screenWidth, screenHeight, FALSE);
	dlg = GetNewDialog(175, 0L, (WindowPtr)-1L);
	MoveWindow(dlg, GlobalLeft + 1 + gHOffset / 2, GlobalTop + 1 + gVOffset / 2, FALSE);
	DrawDialog(dlg);
	r.left = 0;
	r.top = 0;
	r.right = 640;
	r.bottom = 460;
	if (!nofade) fade_gamma(1, 1);

	if (ticks < 0) {
		ShowCursor();
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(-1, &gSplashEvent, 0L, 0L);
			if (gSplashEvent.what == 1 || gSplashEvent.what == 3) break;
		}
		FlushEvents(everyEvent, 0);
	} else if (ticks) {
		delay_seg16(ticks);
	}

	if (!nofade) fade_gamma(0, 2);
	show_menubar();
	DrawMenuBar();
	DisposeWindow(win);
	DisposDialog(dlg);
	ShowCursor();
}
