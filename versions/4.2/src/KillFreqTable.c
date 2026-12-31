/* Realmz 3.3 -- KillFreqTable.c */

/* [34] 0x3C94 (58B) */
void KillFreqTable(void)
{
	short i;

	for (i = 0; i < 0x77E; i++) {
		if (gFreqTable[i])
			DisposePtr((Ptr)gFreqTable[i]);
		gFreqTable[i] = 0L;
	}
	DisposePtr((Ptr)gFreqTable);
	gFreqTable = 0L;
}
