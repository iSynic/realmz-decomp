/*
 * Realmz 3.3 CODE 14 Part A (Segment 2):
 *   updatecompass, UpdateWindow, Render, SetViewVariables
 *   (0x1340..0x28D7, 5,528 bytes)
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
extern short incombat33;
extern short partycondition[20];
extern char head;
extern char viewtype;
extern char multiview;
extern char updatedir;
extern Boolean needdungeonupdate;

extern void pict(short id, Rect r);
extern void updatefat(short show, short num, short erase);

void updatecompass(void);
void UpdateWindow(short titleonly);
void Render(void);
void SetViewVariables(void);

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

/************************* UpdateWindow (CODE 14 + 0x140A, 522B) *************************/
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
	color.red = 39384;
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

	color.red = 12384;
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

/********************************* Render (CODE 14 + 0x1614, 1406B) **********************/
void Render(void)
{
	Rect source, dest;

	SetRect(&source, 0, 0, 256, 192);
	CopyBits((BitMap *)*gFloorPix, (BitMap *)*gBackPix, &source, &source, srcCopy, 0L);

	if (gPlayer.vWall[0])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[0] - 1][0], &VERTDEST[0], transparent, 0L);
	}
	if (gPlayer.vWall[1])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[1] - 1][1], &VERTDEST[1], transparent, 0L);
	}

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

	if (gPlayer.pillar[2])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &LEFT_PILLAR_RECT[2], transparent, 0L);
	}
	if (gPlayer.pillar[3])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &RIGHT_PILLAR_RECT[2], transparent, 0L);
	}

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

	if (gPlayer.pillar[4])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &LEFT_PILLAR_RECT[1], transparent, 0L);
	}
	if (gPlayer.pillar[5])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &RIGHT_PILLAR_RECT[1], transparent, 0L);
	}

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

	if (gPlayer.pillar[6])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &LEFT_PILLAR_RECT[0], transparent, 0L);
	}
	if (gPlayer.pillar[7])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &RIGHT_PILLAR_RECT[0], transparent, 0L);
	}

	if (gPlayer.vWall[8])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[8] - 1][8], &VERTDEST[8], transparent, 0L);
	}
	if (gPlayer.vWall[9])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[9] - 1][9], &VERTDEST[9], transparent, 0L);
	}
}

/**************************** SetViewVariables (CODE 14 + 0x1B92, 3398B) *****************/
void SetViewVariables(void)
{
	short v, h;
	short temphead = 1;

	v = floorx;
	h = floory;

	if (head > 2) temphead = 2;

	switch (temphead)
	{
		case 1:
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

		case 2:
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
		case 1:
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
				gPlayer.hWall[t] = BitTst(&viewdung[t], 15);
				if (BitTst(&viewdung[t], 14)) gPlayer.hWall[t] = 4;
				if (BitTst(&viewdung[t], 2)) gPlayer.hWall[t] = 3;
				if (BitTst(&viewdung[t], 12)) gPlayer.hWall[t] = 2;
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
				gPlayer.vWall[t] = BitTst(&vviewdung[t], 15);
				if (BitTst(&vviewdung[t], 13)) gPlayer.vWall[t] = 3;
				if (BitAnd(vviewdung[t], 8200)) gPlayer.vWall[t] = 2;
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

		case 2:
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
				gPlayer.hWall[t] = BitTst(&viewdung[t], 15);
				if (BitTst(&viewdung[t], 13)) gPlayer.hWall[t] = 4;
				if (BitTst(&viewdung[t], 2)) gPlayer.hWall[t] = 3;
				if (BitTst(&viewdung[t], 12)) gPlayer.hWall[t] = 2;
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
				gPlayer.vWall[t] = BitTst(&vviewdung[t], 15);
				if (BitTst(&vviewdung[t], 14)) gPlayer.vWall[t] = 3;
				if (BitAnd(vviewdung[t], 8200)) gPlayer.vWall[t] = 2;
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
