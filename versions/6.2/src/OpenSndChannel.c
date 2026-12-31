/* Realmz 3.3 -- OpenSndChannel.c */

/* [76] 0x5812 (54B) */
short OpenSndChannel(long init)
{
	short err;

	err = 0;
	gSndChanDB = 0L;
	gSndChanDB = CreateSndChannel(init);
	if (!gSndChanDB)
		return -1;
	err = StartDoubleBuffer(gSndChanDB);
	return err;
}
