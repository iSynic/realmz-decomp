/* Realmz 3.3 -- CloseSndChannel.c */

/* [75] 0x57D8 (58B) */
short CloseSndChannel(void)
{
	short i;
	OSErr err;

	err = SndDisposeChannel(gSndChanDB, true);
	(void)err;
	gSndChanDB = 0L;
	gDBHeader.dbhDoubleBack = 0L;
	for (i = 0; i <= 1; i++) {
		DisposePtr((Ptr)gDBHeader.dbhBufferPtr[i]);
		gDBHeader.dbhBufferPtr[i] = 0L;
	}
	return 0;
}
