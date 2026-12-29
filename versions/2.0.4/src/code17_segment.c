/*
 * Realmz 2.0.4 CODE 17 - 3D Dungeon View & GWorld Initialization
 * (MacrocosmMain.c / threed.c / GWorldInit.c)
 */

#include <QDOffscreen.h>

typedef struct {
	Point loc;
	char pillar[8];
	char hWall[15];
	char vWall[10];
} Player3D;

extern WindowPtr gWindow;
extern PixPatHandle gHilite, gNeutral, gShadow;
extern GWorldPtr gBackWorld, gFloorWorld, gHWallsWorld, gVWallsWorld, gPillarsWorld;
extern PixMapHandle gBackPix, gFloorPix, gHWallsPix, gVWallsPix, gPillarsPix;
extern Player3D gPlayer;

extern Rect WALLDEST[14];
extern Rect WALL1[4], WALL2[4], WALL3[4], WALL4[4];
extern Rect VERTDEST[10];
extern Rect VERTSOURCE[3][10];
extern Rect PILLAR_RECT_SOURCE[4];
extern Rect LEFT_PILLAR_RECT[4];
extern Rect RIGHT_PILLAR_RECT[4];

extern short field[90][90];
extern short viewdung[14];
extern short vviewdung[10];
extern short hm1, hm2, hm3, hm4;
extern short hp1, hp2, hp3, hp4;
extern short vm1, vm2, vm3, vm4;
extern short vp1, vp2, vp3, vp4;
extern short floorx, floory;
extern short t, tt;
extern short incombat;
extern short partycondition[20];
extern char head;
extern char viewtype;
extern char multiview;
extern Boolean updatedir;
extern Boolean needdungeonupdate;

extern void pict(short id, Rect r);
extern void updatefat(short show, short num, short erase);

void updatecompass(void);
void UpdateWindow(short titleonly);
void Render(void);
void SetViewVariables(void);
void GWorldInit(void);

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

/************************************** Render (CODE 17 + 0x02D8, 1406B) *******************************/
void Render(void)
{
	Rect source, dest;

	SetRect(&source, 0, 0, 256, 192);
	CopyBits((BitMap *)*gFloorPix, (BitMap *)*gBackPix, &source, &source, srcCopy, 0L);

	/* vwalls 5th row */
	if (gPlayer.vWall[0])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[0] - 1][0], &VERTDEST[0], transparent, 0L);
	}
	if (gPlayer.vWall[1])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[1] - 1][1], &VERTDEST[1], transparent, 0L);
	}

	/* 4th row */
	for (t = 0; t < 5; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL4[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	if (gPlayer.pillar[0])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[3], &LEFT_PILLAR_RECT[3], transparent, 0L);
	}
	if (gPlayer.pillar[1])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[3], &RIGHT_PILLAR_RECT[3], transparent, 0L);
	}

	/* vwalls 4th row */
	if (gPlayer.vWall[2])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[2] - 1][2], &VERTDEST[2], transparent, 0L);
	}
	if (gPlayer.vWall[3])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[3] - 1][3], &VERTDEST[3], transparent, 0L);
	}

	for (t = 5; t < 8; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL3[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	/* 3rd row */
	if (gPlayer.pillar[2])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &LEFT_PILLAR_RECT[2], transparent, 0L);
	}
	if (gPlayer.pillar[3])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &RIGHT_PILLAR_RECT[2], transparent, 0L);
	}

	/* vwalls 3rd row */
	if (gPlayer.vWall[4])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[4] - 1][4], &VERTDEST[4], transparent, 0L);
	}
	if (gPlayer.vWall[5])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[5] - 1][5], &VERTDEST[5], transparent, 0L);
	}

	for (t = 8; t < 11; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL2[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	/* 2nd row */
	if (gPlayer.pillar[4])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &LEFT_PILLAR_RECT[1], transparent, 0L);
	}
	if (gPlayer.pillar[5])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &RIGHT_PILLAR_RECT[1], transparent, 0L);
	}

	/* vwalls 2nd row */
	if (gPlayer.vWall[6])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[6] - 1][6], &VERTDEST[6], transparent, 0L);
	}
	if (gPlayer.vWall[7])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[7] - 1][7], &VERTDEST[7], transparent, 0L);
	}

	for (t = 11; t < 14; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL1[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	/* 1st row */
	if (gPlayer.pillar[6])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &LEFT_PILLAR_RECT[0], transparent, 0L);
	}
	if (gPlayer.pillar[7])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &RIGHT_PILLAR_RECT[0], transparent, 0L);
	}

	/* vwalls 1st row */
	if (gPlayer.vWall[8])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[8] - 1][8], &VERTDEST[8], transparent, 0L);
	}
	if (gPlayer.vWall[9])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[9] - 1][9], &VERTDEST[9], transparent, 0L);
	}
}

/********************************** SetViewVariables (CODE 17 + 0x0856, 3398B) ********************/
void SetViewVariables(void)
{
	short v, h;
	short temphead = 1;

	v = floorx;
	h = floory;

	if (head > 2) temphead = 2;

	switch (temphead)
	{
		case 1: /* north/east */
			hm1 = h - 1;
			hm2 = h - 2;
			hm3 = h - 3;
			hm4 = h - 4;

			hp1 = h + 1;
			hp2 = h + 2;
			hp3 = h + 3;
			hp4 = h + 4;

			vm1 = v - 1;
			vm2 = v - 2;
			vm3 = v - 3;
			vm4 = v - 4;

			vp1 = v + 1;
			vp2 = v + 2;
			vp3 = v + 3;
			vp4 = v + 4;
			break;

		case 2: /* south/west */
			hp1 = h - 1;
			hp2 = h - 2;
			hp3 = h - 3;
			hp4 = h - 4;

			hm1 = h + 1;
			hm2 = h + 2;
			hm3 = h + 3;
			hm4 = h + 4;

			vp1 = v - 1;
			vp2 = v - 2;
			vp3 = v - 3;
			vp4 = v - 4;

			vm1 = v + 1;
			vm2 = v + 2;
			vm3 = v + 3;
			vm4 = v + 4;
			break;
	}

	temphead = 1;

	if ((head == 2) || (head == 4)) temphead = 2;

	switch (temphead)
	{
		case 1: /* north/south */
			viewdung[0] = field[hm4][vm2];
			viewdung[1] = field[hm4][vm1];
			viewdung[2] = field[hm4][v];
			viewdung[3] = field[hm4][vp1];
			viewdung[4] = field[hm4][vp2];

			viewdung[5] = field[hm3][vm1];
			viewdung[6] = field[hm3][v];
			viewdung[7] = field[hm3][vp1];

			viewdung[8] = field[hm2][vm1];
			viewdung[9] = field[hm2][v];
			viewdung[10] = field[hm2][vp1];

			viewdung[11] = field[hm1][vm1];
			viewdung[12] = field[hm1][v];
			viewdung[13] = field[hm1][vp1];

			for (t = 0; t < 14; t++)
			{
				gPlayer.hWall[t] = BitTst(&viewdung[t], 15); /* Wall */
				if (BitTst(&viewdung[t], 14)) gPlayer.hWall[t] = 4; /* Door */
				if (BitTst(&viewdung[t], 2)) gPlayer.hWall[t] = 3; /* Arch */
				if (BitTst(&viewdung[t], 12)) gPlayer.hWall[t] = 2; /* Stair */
			}

			vviewdung[0] = viewdung[1];
			vviewdung[1] = viewdung[3];
			vviewdung[2] = viewdung[5];
			vviewdung[3] = viewdung[7];
			vviewdung[4] = viewdung[8];
			vviewdung[5] = viewdung[10];
			vviewdung[6] = viewdung[11];
			vviewdung[7] = viewdung[13];
			vviewdung[8] = field[h][vm1];
			vviewdung[9] = field[h][vp1];

			for (t = 0; t < 10; t++)
			{
				gPlayer.vWall[t] = BitTst(&vviewdung[t], 15); /* Wall */
				if (BitTst(&vviewdung[t], 13)) gPlayer.vWall[t] = 3; /* vertical door */
				if (BitAnd(vviewdung[t], 8200)) gPlayer.vWall[t] = 2; /* arch stair door */
			}

			gPlayer.pillar[0] = BitTst(&viewdung[1], 11) + BitTst(&viewdung[2], 11) + BitTst(&viewdung[5], 11) + BitTst(&viewdung[6], 11);
			gPlayer.pillar[1] = BitTst(&viewdung[3], 11) + BitTst(&viewdung[2], 11) + BitTst(&viewdung[7], 11) + BitTst(&viewdung[6], 11);
			gPlayer.pillar[2] = BitTst(&viewdung[5], 11) + BitTst(&viewdung[6], 11) + BitTst(&viewdung[8], 11) + BitTst(&viewdung[9], 11);
			gPlayer.pillar[3] = BitTst(&viewdung[7], 11) + BitTst(&viewdung[6], 11) + BitTst(&viewdung[10], 11) + BitTst(&viewdung[9], 11);
			gPlayer.pillar[4] = BitTst(&viewdung[8], 11) + BitTst(&viewdung[9], 11) + BitTst(&viewdung[11], 11) + BitTst(&viewdung[12], 11);
			gPlayer.pillar[5] = BitTst(&viewdung[10], 11) + BitTst(&viewdung[9], 11) + BitTst(&viewdung[13], 11) + BitTst(&viewdung[12], 11);
			gPlayer.pillar[6] = BitTst(&viewdung[11], 11) + BitTst(&viewdung[12], 11) + BitTst(&vviewdung[8], 11) + BitTst(&field[h][v], 11);
			gPlayer.pillar[7] = BitTst(&viewdung[13], 11) + BitTst(&viewdung[12], 11) + BitTst(&vviewdung[9], 11) + BitTst(&field[h][v], 11);
			break;

		case 2: /* east/west */
			viewdung[0] = field[hm2][vp4];
			viewdung[1] = field[hm1][vp4];
			viewdung[2] = field[h][vp4];
			viewdung[3] = field[hp1][vp4];
			viewdung[4] = field[hp2][vp4];

			viewdung[5] = field[hm1][vp3];
			viewdung[6] = field[h][vp3];
			viewdung[7] = field[hp1][vp3];

			viewdung[8] = field[hm1][vp2];
			viewdung[9] = field[h][vp2];
			viewdung[10] = field[hp1][vp2];

			viewdung[11] = field[hm1][vp1];
			viewdung[12] = field[h][vp1];
			viewdung[13] = field[hp1][vp1];

			for (t = 0; t < 14; t++)
			{
				gPlayer.hWall[t] = BitTst(&viewdung[t], 15); /* wall */
				if (BitTst(&viewdung[t], 13)) gPlayer.hWall[t] = 4; /* horizontal door */
				if (BitTst(&viewdung[t], 2)) gPlayer.hWall[t] = 3; /* horizontal arch */
				if (BitTst(&viewdung[t], 12)) gPlayer.hWall[t] = 2; /* horizontal stair */
			}

			vviewdung[0] = viewdung[1];
			vviewdung[1] = viewdung[3];
			vviewdung[2] = viewdung[5];
			vviewdung[3] = viewdung[7];
			vviewdung[4] = viewdung[8];
			vviewdung[5] = viewdung[10];
			vviewdung[6] = viewdung[11];
			vviewdung[7] = viewdung[13];
			vviewdung[8] = field[hm1][v];
			vviewdung[9] = field[hp1][v];

			for (t = 0; t < 10; t++)
			{
				gPlayer.vWall[t] = BitTst(&vviewdung[t], 15); /* wall */
				if (BitTst(&vviewdung[t], 14)) gPlayer.vWall[t] = 3; /* vertical door */
				if (BitAnd(vviewdung[t], 8200)) gPlayer.vWall[t] = 2; /* vertical arch/stair */
			}

			gPlayer.pillar[0] = BitTst(&viewdung[1], 11) + BitTst(&viewdung[2], 11) + BitTst(&viewdung[5], 11) + BitTst(&viewdung[6], 11);
			gPlayer.pillar[1] = BitTst(&viewdung[3], 11) + BitTst(&viewdung[2], 11) + BitTst(&viewdung[7], 11) + BitTst(&viewdung[6], 11);
			gPlayer.pillar[2] = BitTst(&viewdung[5], 11) + BitTst(&viewdung[6], 11) + BitTst(&viewdung[8], 11) + BitTst(&viewdung[9], 11);
			gPlayer.pillar[3] = BitTst(&viewdung[7], 11) + BitTst(&viewdung[6], 11) + BitTst(&viewdung[10], 11) + BitTst(&viewdung[9], 11);
			gPlayer.pillar[4] = BitTst(&viewdung[8], 11) + BitTst(&viewdung[9], 11) + BitTst(&viewdung[11], 11) + BitTst(&viewdung[12], 11);
			gPlayer.pillar[5] = BitTst(&viewdung[10], 11) + BitTst(&viewdung[9], 11) + BitTst(&viewdung[13], 11) + BitTst(&viewdung[12], 11);
			gPlayer.pillar[6] = BitTst(&viewdung[11], 11) + BitTst(&viewdung[12], 11) + BitTst(&field[hm1][v], 11) + BitTst(&field[h][v], 11);
			gPlayer.pillar[7] = BitTst(&viewdung[13], 11) + BitTst(&viewdung[12], 11) + BitTst(&field[hp1][v], 11) + BitTst(&field[h][v], 11);
			break;
	}
}

/************************* GWorldInit (CODE 17 + 0x159C, 1754B) ******************************/
void GWorldInit(void)
{
	CGrafPtr savedPort;
	GDHandle savedDevice;
	PicHandle picture;

	gHilite = GetPixPat(128);
	gNeutral = GetPixPat(129);
	gShadow = GetPixPat(130);

	/* horizontal Rectangles */
	SetRect(&WALLDEST[0], -62, 45, 14, 102);
	SetRect(&WALLDEST[1], 14, 45, 90, 102);
	SetRect(&WALLDEST[2], 90, 45, 166, 102);
	SetRect(&WALLDEST[3], 166, 45, 242, 102);
	SetRect(&WALLDEST[4], 242, 45, 318, 102);

	SetRect(&WALLDEST[5], -16, 40, 80, 112);
	SetRect(&WALLDEST[6], 80, 40, 176, 112);
	SetRect(&WALLDEST[7], 176, 40, 272, 112);

	SetRect(&WALLDEST[8], -64, 32, 64, 128);
	SetRect(&WALLDEST[9], 64, 32, 192, 128);
	SetRect(&WALLDEST[10], 192, 32, 320, 128);

	SetRect(&WALLDEST[11], -160, 16, 32, 160);
	SetRect(&WALLDEST[12], 32, 16, 224, 160);
	SetRect(&WALLDEST[13], 224, 16, 416, 160);

	/* Wall1 source rectangles */
	SetRect(&WALL1[0], 0, 0, 192, 144);
	SetRect(&WALL1[1], 128, 225, 320, 369);
	SetRect(&WALL1[2], 320, 0, 512, 144);
	SetRect(&WALL1[3], 448, 225, 640, 369);

	/* Wall2 source rectangles */
	SetRect(&WALL2[0], 0, 144, 128, 240);
	SetRect(&WALL2[1], 192, 129, 320, 225);
	SetRect(&WALL2[2], 320, 144, 448, 240);
	SetRect(&WALL2[3], 512, 129, 640, 225);

	/* Wall3 source rectangles */
	SetRect(&WALL3[0], 0, 240, 96, 312);
	SetRect(&WALL3[1], 224, 57, 320, 129);
	SetRect(&WALL3[2], 320, 240, 416, 312);
	SetRect(&WALL3[3], 544, 57, 640, 129);

	/* Wall4 source rectangles */
	SetRect(&WALL4[0], 0, 312, 76, 369);
	SetRect(&WALL4[1], 244, 0, 320, 57);
	SetRect(&WALL4[2], 320, 312, 396, 369);
	SetRect(&WALL4[3], 564, 0, 640, 57);

	/* perspective walls dest rectangles */
	SetRect(&VERTDEST[0], 90, 45, 98, 102);
	SetRect(&VERTDEST[1], 158, 45, 166, 102);
	SetRect(&VERTDEST[2], 80, 40, 90, 112);
	SetRect(&VERTDEST[3], 166, 40, 176, 112);
	SetRect(&VERTDEST[4], 64, 32, 80, 128);
	SetRect(&VERTDEST[5], 176, 32, 192, 128);
	SetRect(&VERTDEST[6], 32, 16, 64, 160);
	SetRect(&VERTDEST[7], 192, 16, 224, 160);
	SetRect(&VERTDEST[8], 0, 0, 32, 192);
	SetRect(&VERTDEST[9], 224, 0, 256, 192);

	/* perspective walls source rectangles */
	for (tt = 0; tt < 3; tt++)
	{
		for (t = 0; t < 10; t++)
		{
			VERTSOURCE[tt][t] = VERTDEST[t];
			OffsetRect(&VERTSOURCE[tt][t], 0, 192 * tt);
		}
		OffsetRect(&VERTSOURCE[tt][1], -60, 0);
		OffsetRect(&VERTSOURCE[tt][3], -60, 0);
		OffsetRect(&VERTSOURCE[tt][5], -60, 0);
		OffsetRect(&VERTSOURCE[tt][7], -60, 0);
		OffsetRect(&VERTSOURCE[tt][9], -60, 0);
	}

	/* pillar rects */
	SetRect(&PILLAR_RECT_SOURCE[0], 0, 0, 32, 150);
	SetRect(&PILLAR_RECT_SOURCE[1], 32, 0, 48, 96);
	SetRect(&PILLAR_RECT_SOURCE[2], 48, 0, 60, 72);
	SetRect(&PILLAR_RECT_SOURCE[3], 60, 0, 70, 57);

	SetRect(&LEFT_PILLAR_RECT[0], 16, 16, 48, 166);
	SetRect(&LEFT_PILLAR_RECT[1], 56, 32, 72, 128);
	SetRect(&LEFT_PILLAR_RECT[2], 74, 40, 86, 112);
	SetRect(&LEFT_PILLAR_RECT[3], 86, 45, 96, 102);

	SetRect(&RIGHT_PILLAR_RECT[0], 208, 16, 240, 166);
	SetRect(&RIGHT_PILLAR_RECT[1], 184, 32, 200, 128);
	SetRect(&RIGHT_PILLAR_RECT[2], 170, 40, 182, 112);
	SetRect(&RIGHT_PILLAR_RECT[3], 162, 45, 172, 102);

	GetGWorld(&savedPort, &savedDevice);

	/* Back PICT */
	picture = GetPicture(50);
	NewGWorld(&gBackWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gBackWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gBackPix = gBackWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* floor PICT */
	NewGWorld(&gFloorWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gFloorWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gFloorPix = gFloorWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* h wall PICT */
	picture = GetPicture(51);
	NewGWorld(&gHWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gHWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gHWallsPix = gHWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* v wall PICT */
	picture = GetPicture(52);
	NewGWorld(&gVWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gVWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gVWallsPix = gVWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* pillars PICT */
	picture = GetPicture(55);
	NewGWorld(&gPillarsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gPillarsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gPillarsPix = gPillarsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	SetGWorld(savedPort, savedDevice);
	SetPort(gWindow);
	ForeColor(blackColor);
	BackColor(whiteColor);
}
