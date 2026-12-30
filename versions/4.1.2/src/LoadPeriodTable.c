/* Realmz 3.3 -- LoadPeriodTable.c */

/* [35] 0x3CCE (66B) */
short LoadPeriodTable(void)
{
	Handle h;

	h = GetResource('BGGB', 128);
	if (h) {
		HLock(h);
		BlockMove(*h, (Ptr)gPeriodTable, 0xB00L);
		HUnlock(h);
		ReleaseResource(h);
		return 0;
	}
	return -1;
}
