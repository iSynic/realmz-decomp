/* Realmz 2.0.4 -- GWorldInit_seg17.c */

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
