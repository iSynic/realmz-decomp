/* Realmz 3.3 -- KillVolTable.c */

/* [31b] 0x3B16 (12B) */
void KillVolTable(void)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
}
