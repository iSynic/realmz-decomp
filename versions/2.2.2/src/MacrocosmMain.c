/* Realmz 2.0.4 -- MacrocosmMain.c */
/**************************** updatecompass (CODE 17 + 0x0004, 202B) ************************/
void updatecompass(void)
{
	Rect testRect;
	short temphead;

	testRect.top = 251;
	testRect.bottom = testRect.top + 69;
	testRect.left = 93;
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

/************************* UpdateWindow (CODE 17 + 0x00CE, 522B) *******************/
void UpdateWindow(short titleonly)
{
	Rect source, dest;
	RGBColor color;

	if ((incombat) || (viewtype != 1)) return;

	if (FrontWindow() != gWindow) SelectWindow(gWindow);

	SetPort(gWindow);
	ForeColor(blackColor);
	BackColor(whiteColor);

	PenPixPat(gNeutral);

	if (titleonly) SetRect(&dest, 40, 12, 275, 30);
	else SetRect(&dest, 0, 0, 320, 320);

	PaintRect(&dest);

	PenPixPat(gHilite);
	MoveTo(28, 225);
	LineTo(28, 10);
	LineTo(291, 10);
	MoveTo(32, 222);
	LineTo(288, 222);
	LineTo(288, 30);

	PenPixPat(gShadow);
	MoveTo(29, 225);
	LineTo(291, 225);
	LineTo(291, 11);
	MoveTo(31, 222);
	LineTo(31, 29);
	LineTo(288, 29);

	TextFont(0);
	TextSize(12);
	color.red = 39384; /* title highlight */
	color.green = 36384;
	color.blue = 39384;
	RGBForeColor(&color);

	if ((multiview) || (partycondition[4]))
	{
		MoveTo(81, 24);
		DrawString("\pSpace bar to toggle view.");
	}
	else
	{
		MoveTo(81, 24);
		DrawString("\p       3D View Only.");
	}

	color.red = 12384; /* title shadow */
	color.green = 10384;
	color.blue = 12384;
	RGBForeColor(&color);

	if ((multiview) || (partycondition[4]))
	{
		MoveTo(80, 23);
		DrawString("\pSpace bar to toggle view.");
	}
	else
	{
		MoveTo(80, 23);
		DrawString("\p       3D View Only.");
	}

	ForeColor(blackColor);
	BackColor(whiteColor);

	if (titleonly) return;

	SetViewVariables();
	Render();
	SetRect(&source, 0, 0, 256, 192);
	SetRect(&dest, 32, 30, 288, 222);

	CopyBits((BitMap *)*gBackPix, &thePort->portBits, &source, &dest, srcCopy, 0L);

	updatecompass();
	updatefat(TRUE, 0, FALSE);
	BeginUpdate(gWindow);
	EndUpdate(gWindow);
	needdungeonupdate = FALSE;
}
