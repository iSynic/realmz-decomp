/* Realmz 3.3 -- SetSoundVector.c */
/* [48] 0x49DE (46B) */
void SetSoundVector(Ptr proc, long mask, long slot)
{
	long *tbl;

	tbl = *(long **)(*(char **)0x02B6L + 0x210);
	tbl[slot * 2 + 1] = mask;
	tbl[slot * 2 + 2] = (long)proc;
}
