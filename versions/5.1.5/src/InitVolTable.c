/* Realmz 3.3 -- InitVolTable.c */

/* [32] 0x3B22 (266B) */
short InitVolTable(long numChn, long bits, Boolean stereo)
{
	long vol, i, s;

	if (stereo)
		numChn /= 2;
	if (gSysHeap)
		gVolTable = NewPtrSys((0x4200L * bits) / 8L);
	else
		gVolTable = NewPtr((0x4200L * bits) / 8L);
	if (bits == 16) {
		short *tbl16 = (short *)gVolTable;
		for (vol = 0; vol <= 64; vol++) {
			for (i = 0; i <= 255; i++) {
				s = i;
				if (s >= 128)
					s -= 255;
				tbl16[(vol << 8) + i] = (short)((s * vol * 4L) / numChn);
			}
		}
	} else {
		long denom = numChn << 6;
		for (vol = 0; vol <= 64; vol++) {
			for (i = 0; i <= 255; i++) {
				s = i;
				if (s >= 128)
					s -= 255;
				gVolTable[(vol << 8) + i] = (char)((s * vol) / denom);
			}
		}
	}
	return 0;
}
