/* Realmz 2.0.4 -- MacrocosmMain_seg17.c */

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
