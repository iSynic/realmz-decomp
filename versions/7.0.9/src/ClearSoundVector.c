/* Realmz 3.3 -- ClearSoundVector.c */

/* [49] 0x4A0C (44B) */
void ClearSoundVector(long slot)
{
	long *tbl;

	tbl = *(long **)(*(char **)0x02B6L + 0x210);
	tbl[slot * 2 + 1] = 0x60;
	tbl[slot * 2 + 2] = 0;
}
