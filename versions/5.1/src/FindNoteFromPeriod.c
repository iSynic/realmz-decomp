/* Realmz 3.3 -- FindNoteFromPeriod.c */

/* [86] 0x60A0 (50B) */
short FindNoteFromPeriod(short period)
{
	short i;

	for (i = 1; i < 85; i++) {
		if (period >= gPeriodTable[i][0])
			return i;
	}
	return 0;
}
