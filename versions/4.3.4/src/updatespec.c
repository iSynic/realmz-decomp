/* Realmz 4.3.4 -- updatespec.c */
/****************************** updatespec (CODE 11 + 0x593A, 670B) **************************/
/* Updated in 4.3.4: exact DATA 0 cbase/cgain + 14-column demodif/stmodif/range_tbl */
void updatespec(short caste, short mode)
{
	char cbase[12][8] = {
		0,0,0,0,2,0,0,0,
		0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,
		5,3,3,3,0,0,0,0,
		1,2,3,5,15,5,5,10,
		6,5,6,6,8,2,5,3,
		2,3,2,10,20,3,2,5,
		1,5,1,1,15,1,1,1,
		0,0,0,0,0,0,0,0,
		12,10,10,10,1,1,10,1,
		0,0,0,0,0,0,0,0,
		1,10,1,1,25,1,1,1
	};
	char cgain[12][8] = {
		0,0,0,0,2,0,0,0,
		0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,
		0,1,0,0,0,0,0,0,
		0,0,0,0,3,2,1,2,
		0,0,0,0,3,0,0,0,
		2,3,2,4,4,0,0,0,
		0,2,0,0,3,0,0,0,
		0,0,0,0,0,0,0,0,
		2,1,2,1,1,0,0,0,
		0,0,0,0,0,0,0,0,
		0,1,0,0,3,0,0,0
	};
	char rbase[12][9] = {
		0,2,2,-2,2,-3,-4,1,-1,
		0,15,-10,10,0,5,5,-5,5,
		85,75,75,90,80,90,95,80,90,
		0,0,0,0,0,0,0,0,0,
		0,10,10,-5,5,5,15,2,-2,
		0,5,0,3,0,4,5,0,2,
		0,5,-3,8,3,0,0,0,4,
		0,2,-5,5,1,0,0,0,2,
		0,0,0,10,0,0,0,0,5,
		0,0,0,0,0,0,0,0,0,
		0,5,5,-5,10,-3,-5,2,-2,
		0,3,3,-5,10,-3,-5,1,-2
	};
	signed char demodif[12][14] = {
		{-5,-4,-3,-2,-1,1,1,2,2,3,3,4,4,4},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-20,-15,-10,-5,-2,5,8,11,15,20,25,30,35,40},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-25,-20,-15,-10,-5,5,10,15,20,25,30,35,40,45},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-25,-20,-15,-10,-5,5,10,15,20,25,30,35,40,45}
	};
	unsigned char range_tbl[14] = { 3,4,5,6,7,17,18,19,20,21,22,23,24,25 };
	signed char stmodif[12][14] = {
		{-5,-4,-3,-2,-1,1,1,1,2,2,2,3,3,3},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-5,-4,-3,-2,-1,1,1,2,2,3,3,4,4,4},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-75,-60,-45,-30,-15,5,10,15,20,25,30,35,40,45},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-10,-8,-6,-4,-2,2,4,6,8,10,12,14,16,18},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{-75,-60,-45,-30,-15,5,10,15,20,25,30,35,40,45},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0}
	};

	switch (mode) {
		case 1:
			t = 0;
			while (t < 12) {
				characterl.spec[t] = rbase[t][characterl.race - 1] + cbase[t][caste - 1];
				t++;
			}
			for (tt = 0; tt < 14; tt++) {
				if (range_tbl[tt] == (unsigned char)characterl.st) {
					for (t = 0; t < 12; t++) characterl.spec[t] += (short)stmodif[t][tt];
				}
			}
			for (tt = 0; tt < 14; tt++) {
				if (range_tbl[tt] == (unsigned char)characterl.de) {
					for (t = 0; t < 12; t++) characterl.spec[t] += (short)demodif[t][tt];
				}
			}
			if (characterl.spec[4] < 1) characterl.spec[4] = 1;
			if (characterl.spec[6] < 1) characterl.spec[6] = 1;
			if (characterl.spec[7] < 1) characterl.spec[7] = 1;
			break;
		default:
			for (t = 0; t < 12; t++) {
				if (cgain[t][caste - 1]) characterl.spec[t] += Rand(cgain[t][caste - 1]);
			}
			break;
	}
	if (caste > 4) characterl.spec[3] = 0;
	if (caste != 5) characterl.spec[0] = 0;
	for (t = 0; t < 12; t++) {
		if (characterl.spec[t] > 100) characterl.spec[t] = 100;
	}
	if (characterl.dodge > 100) characterl.dodge = 100;
	if (characterl.missile > 100) characterl.missile = 100;
	if (characterl.pad0c > 100) characterl.pad0c = 100;
	if ((unsigned char)characterl.magres > 100) characterl.magres = 100;
	if ((unsigned char)characterl.damage > 100) characterl.damage = 100;
	if (characterl.f1ef > 100) characterl.f1ef = 100;
}
