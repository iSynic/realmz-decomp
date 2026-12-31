/* Realmz 3.3 -- InitFreqTable.c */

/* [36] 0x3D10 (240B) */
short InitFreqTable(long rate, long bufSize)
{
	long note, ft, period, freq, i;
	unsigned short *tbl;

	if (gSysHeap)
		gFreqTable = (unsigned short **)NewPtrSysClear(0x1E0CL);
	else
		gFreqTable = (unsigned short **)NewPtrClear(0x1E0CL);
	if (!gFreqTable)
		return -1;
	gFreqBase = 0x369040L / rate + 1;
	for (note = 1; note < 88; note++) {
		for (ft = 0; ft < 16; ft++) {
			period = gPeriodTable[note][ft];
			if (!gFreqTable[period]) {
				freq = 0x369040L / period;
				if (gSysHeap)
					tbl = gFreqTable[period] = (unsigned short *)NewPtrSys(bufSize * 2 + 8);
				else
					tbl = gFreqTable[period] = (unsigned short *)NewPtr(bufSize * 2 + 8);
				if (!tbl)
					DebugStr("\pMemoryError in FreqSetUp");
				for (i = 0; i <= bufSize; i++)
					tbl[i] = (unsigned short)((freq * i) / rate);
			}
		}
	}
	return 0;
}
