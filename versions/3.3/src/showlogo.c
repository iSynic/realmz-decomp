/* Realmz 3.3 -- showlogo.c */

/************************* HideMenuBar (CODE 14 + 0x12B8, 108B) **************************/
void HideMenuBar(void)
{
	Rect screenRect;
	RgnHandle desktopRgn;
	GDHandle mainDev;

	oldMBarHeight = MBarHeight;
	MBarHeight = 0;
	oldGrayRgn = NewRgn();
	CopyRgn(GrayRgn, oldGrayRgn);
	desktopRgn = NewRgn();
	mainDev = GetMainDevice();
	screenRect = (**mainDev).gdRect;
	RectRgn(desktopRgn, &screenRect);
	UnionRgn(oldGrayRgn, desktopRgn, GrayRgn);
	PaintOne(0L, oldGrayRgn);
}

/************************* ShowMenuBar (CODE 14 + 0x1324, 28B) ***************************/
void ShowMenuBar(void)
{
	MBarHeight = oldMBarHeight;
	SectRgn(oldGrayRgn, GrayRgn, GrayRgn);
	DrawMenuBar();
}
