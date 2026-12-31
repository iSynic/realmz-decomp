/* Realmz 3.3 -- Sampler16Mono.c */

/* [64] 0x5192 (74B) */
void Sampler16Mono(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = (short)(gBufSize / 2);
	while (i-- > 0)
		*p++ = 0;
	for (i = 0; i < gNumTracks; i++)
		SampleInt16Multi(&gChan[i], (short *)gIntDataPtr, 1);
}
