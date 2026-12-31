/* Realmz 3.3 -- CreateSndChannel.c */
/* [74] 0x57B2 (38B) */
SndChannelPtr CreateSndChannel(long init)
{
	SndChannelPtr ch;
	OSErr err;

	ch = 0L;
	err = SndNewChannel(&ch, sampledSynth, init, 0L);
	(void)err;
	return ch;
}
