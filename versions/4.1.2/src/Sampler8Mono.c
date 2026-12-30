/* Realmz 3.3 -- Sampler8Mono.c */

/* [71] 0x56A2 (84B) */
void Sampler8Mono(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = (short)(gBufSize / 4);
	while (i-- > 0)
		*p++ = 0x80808080L;
	*(short *)p = (short)0x8080;
	for (i = 0; i < gNumTracks; i++)
		SampleInt8Multi(&gChan[i], (unsigned char *)gIntDataPtr, 1);
}
