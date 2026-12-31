/* Realmz 3.3 -- RestartDoubleBuffer.c */

/* [80] 0x59B0 (54B) */
void RestartDoubleBuffer(void)
{
	OSErr err;

	MyDoubleBackProc(gSndChanDB, gDBHeader.dbhBufferPtr[0]);
	MyDoubleBackProc(gSndChanDB, gDBHeader.dbhBufferPtr[1]);
	err = SndPlayDoubleBufferTrap(gSndChanDB, &gDBHeader);
	(void)err;
}
