/* Realmz 7.0.9 (Divine Right 7.0.9) -- updatespec.c */
/****************************** updatespec (0xA00863B6, 812B) ******************************/
/* Updated in 7.0.9: stat bonus tables expanded from 14 -> 19 entries (stats 3..7, 17..30)
 * matching DATA 0 +0x041C..+0x05F9 byte-for-byte; stmodif[3] (Brawn dmg) linear +1..+14. */
void updatespec(short caste, short mode)
{
	signed char demodif[14][19] = {
		{ -5, -4, -3, -2, -1,  1,  1,  2,  2,  3,  3,  4,  4,  4,  5,  5,  5,  5,  5 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{-20,-15,-10, -5, -2,  5,  8, 11, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{-25,-20,-15,-10, -5,  5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{-25,-20,-15,-10, -5,  5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 }
	};
	unsigned char range_tbl[19] = { 3, 4, 5, 6, 7, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30 };
	signed char stmodif[14][19] = {
		{ -5, -4, -3, -2, -1,  1,  1,  1,  2,  2,  2,  3,  3,  3,  4,  4,  4,  4,  4 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{ -5, -4, -3, -2, -1,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{-75,-60,-45,-30,-15,  5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{-10, -8, -6, -4, -2,  2,  4,  6,  8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{-75,-60,-45,-30,-15,  5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
		{  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 }
	};
	short *race_spec;
	short *caste_base;
	short *caste_gain;

	load_race_caste_515(characterl.race, caste);
	race_spec = (short *)(race_rec_515 + 0x10);
	caste_base = (short *)(caste_rec_515 + 0x00);
	caste_gain = (short *)(caste_rec_515 + 0x1C);

	if (mode == 1) {
		for (t = 0; t < 14; t++) {
			if (caste_base[t] == 0)
				characterl.spec[t] = 0;
			else
				characterl.spec[t] = race_spec[t] + caste_base[t];
		}
		for (tt = 0; tt < 19; tt++) {
			if (range_tbl[tt] == (unsigned char)characterl.st) {
				for (t = 0; t < 14; t++) {
					if (caste_base[t] != 0)
						characterl.spec[t] += (short)stmodif[t][tt];
				}
			}
		}
		for (tt = 0; tt < 19; tt++) {
			if (range_tbl[tt] == (unsigned char)characterl.de) {
				for (t = 0; t < 14; t++) {
					if (caste_base[t] != 0)
						characterl.spec[t] += (short)demodif[t][tt];
				}
			}
		}
	} else {
		for (t = 0; t < 14; t++) {
			if (caste_gain[t] != 0)
				characterl.spec[t] += Rand(caste_gain[t]);
		}
	}

	for (t = 0; t < 12; t++) {
		characterl.spec[t] = clamp_515(characterl.spec[t], 0, 100);
	}
	characterl.dodge = (char)clamp_515(characterl.dodge, 0, 100);
	characterl.missile = (char)clamp_515(characterl.missile, 0, 100);
	characterl.magres = (char)clamp_515((unsigned char)characterl.magres, 0, 100);
	characterl.pad0c = (char)clamp_515(characterl.pad0c, 0, 100);
	characterl.damage = (char)clamp_515((unsigned char)characterl.damage, 0, 100);
	characterl.spec[0] = (char)clamp_515(characterl.spec[0], 0, 100);
}
