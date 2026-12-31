/* Realmz 3.3 -- MacrocosmMain.c */
/**************************** updatecompass (CODE 14 + 0x1340, 202B) *********************/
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

/************************* UpdateWindow (0xA00419B8, 1416B) ******************************/
/* Updated in 8.0.7 Beta: 800x600 centered 3D dungeon frame (+extrax/2, +extray/2) */
void UpdateWindow(short titleonly)
{
	Rect source, dest;
	RGBColor color;

	if ((incombat33) || (viewtype != 1)) return;

	if (FrontWindow() != gWindow) SelectWindow(gWindow);

	SetPort(gWindow);
	ForeColor(blackColor);
	BackColor(whiteColor);

	PenPixPat(gNeutral);

	if (titleonly) SetRect(&dest, 40 + extrax / 2, 12 + extray / 2, 275 + extrax / 2, 30 + extray / 2);
	else SetRect(&dest, 0, 0, 320 + extrax, 320 + extray);

	PaintRect(&dest);

	PenPixPat(gHilite);
	MoveTo(28 + extrax / 2, 225 + extray / 2);
	LineTo(28 + extrax / 2, 10 + extray / 2);
	LineTo(291 + extrax / 2, 10 + extray / 2);
	MoveTo(32 + extrax / 2, 222 + extray / 2);
	LineTo(288 + extrax / 2, 222 + extray / 2);
	LineTo(288 + extrax / 2, 30 + extray / 2);

	PenPixPat(gShadow);
	MoveTo(29 + extrax / 2, 225 + extray / 2);
	LineTo(291 + extrax / 2, 225 + extray / 2);
	LineTo(291 + extrax / 2, 11 + extray / 2);
	MoveTo(31 + extrax / 2, 222 + extray / 2);
	LineTo(31 + extrax / 2, 29 + extray / 2);
	LineTo(288 + extrax / 2, 29 + extray / 2);

	TextFont(0);
	TextSize(12);
	color.red = 39384;
	color.green = 36384;
	color.blue = 39384;
	RGBForeColor(&color);

	if ((multiview) || (partycondition[4]))
	{
		MoveTo(81 + extrax / 2, 24 + extray / 2);
		MyrDrawCString("Space bar to toggle view.");
	}
	else
	{
		MoveTo(81 + extrax / 2, 24 + extray / 2);
		MyrDrawCString("       3D View Only.");
	}

	color.red = 12384;
	color.green = 10384;
	color.blue = 12384;
	RGBForeColor(&color);

	if ((multiview) || (partycondition[4]))
	{
		MoveTo(81 + extrax / 2, 24 + extray / 2);
		MyrDrawCString("Space bar to toggle view.");
	}
	else
	{
		MoveTo(81 + extrax / 2, 24 + extray / 2);
		MyrDrawCString("       3D View Only.");
	}

	ForeColor(blackColor);
	BackColor(whiteColor);

	if (titleonly) return;

	SetViewVariables();
	Render();
	SetRect(&source, 0, 0, 256, 192);
	SetRect(&dest, 32 + extrax / 2, 30 + extray / 2, 288 + extrax / 2, 222 + extray / 2);

	CopyBits((BitMap *)*gBackPix, &thePort->portBits, &source, &dest, srcCopy, 0L);

	updatecompass();
	updatefat(TRUE, 0, FALSE);
	BeginUpdate(gWindow);
	EndUpdate(gWindow);
	needdungeonupdate = FALSE;
}
