/* Realmz 3.3 -- MacrocosmMain.c */
/**************************** updatecompass (CODE 14 + 0x1340, 202B) *********************/
void updatecompass(void)
{
	Rect testRect;
	short temphead;

	testRect.bottom = lookrect.bottom;
	testRect.top = testRect.bottom - 69;
	testRect.left = 93 + gHOffset / 2;
	testRect.right = testRect.left + 133;

	temphead = head * updatedir;

	switch (temphead)
	{
		case 1:
			pict(10134, testRect);
			break;

		case 2:
			pict(10135, testRect);
			break;

		case 3:
			pict(10136, testRect);
			break;

		case 4:
			pict(10137, testRect);
			break;

		default:
			pict(10138, testRect);
			break;
	}
	ForeColor(blackColor);
}

/************************* UpdateWindow (CODE 14 + 0x140A, 522B) *************************/
void UpdateWindow(short titleonly)
{
	Rect source, dest;
	RGBColor color;

	if ((incombat33) || (viewtype != 1)) return;

	if (FrontWindow() != gWindow) {
		SelectWindow(gWindow);
		titleonly = FALSE;
	}

	SetPort(gWindow);
	ForeColor(blackColor);
	BackColor(whiteColor);

	PenPixPat(gNeutral);

	if (titleonly) SetRect(&dest, 40 + gHOffset / 2, 12 + gVOffset / 2, 275 + gHOffset / 2, 30 + gVOffset / 2);
	else SetRect(&dest, 0, 0, 320 + gHOffset, 320 + gVOffset);

	PaintRect(&dest);

	PenPixPat(gHilite);
	MoveTo(28 + gHOffset / 2, 225 + gVOffset / 2);
	LineTo(28 + gHOffset / 2, 10 + gVOffset / 2);
	LineTo(291 + gHOffset / 2, 10 + gVOffset / 2);
	MoveTo(32 + gHOffset / 2, 222 + gVOffset / 2);
	LineTo(288 + gHOffset / 2, 222 + gVOffset / 2);
	LineTo(288 + gHOffset / 2, 30 + gVOffset / 2);

	PenPixPat(gShadow);
	MoveTo(29 + gHOffset / 2, 225 + gVOffset / 2);
	LineTo(291 + gHOffset / 2, 225 + gVOffset / 2);
	LineTo(291 + gHOffset / 2, 11 + gVOffset / 2);
	MoveTo(31 + gHOffset / 2, 222 + gVOffset / 2);
	LineTo(31 + gHOffset / 2, 29 + gVOffset / 2);
	LineTo(288 + gHOffset / 2, 29 + gVOffset / 2);

	TextFont(0);
	TextSize(12);
	color.red = 39384;
	color.green = 36384;
	color.blue = 39384;
	RGBForeColor(&color);

	if ((multiview) || (partycondition[4]))
	{
		MoveTo(81 + gHOffset / 2, 24 + gVOffset / 2);
		DrawString("\pSpace bar to toggle view.");
	}
	else
	{
		MoveTo(81 + gHOffset / 2, 24 + gVOffset / 2);
		DrawString("\p       3D View Only.");
	}

	color.red = 12384;
	color.green = 10384;
	color.blue = 12384;
	RGBForeColor(&color);

	if ((multiview) || (partycondition[4]))
	{
		MoveTo(81 + gHOffset / 2, 24 + gVOffset / 2);
		DrawString("\pSpace bar to toggle view.");
	}
	else
	{
		MoveTo(81 + gHOffset / 2, 24 + gVOffset / 2);
		DrawString("\p       3D View Only.");
	}

	ForeColor(blackColor);
	BackColor(whiteColor);

	if (titleonly) return;

	SetViewVariables();
	Render();
	SetRect(&source, 0, 0, 256, 192);
	SetRect(&dest, 32 + gHOffset / 2, 30 + gVOffset / 2, 288 + gHOffset / 2, 222 + gVOffset / 2);

	CopyBits((BitMap *)*gBackPix, &thePort->portBits, &source, &dest, srcCopy, 0L);

	updatecompass();
	updatefat(TRUE, 0, FALSE);
	BeginUpdate(gWindow);
	EndUpdate(gWindow);
	needdungeonupdate = FALSE;
}
