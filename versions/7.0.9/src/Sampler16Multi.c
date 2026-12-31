/* Realmz 3.3 -- Sampler16Multi.c */

/* [63] 0x5138 (90B) */
void Sampler16Multi(void)
{
	long *p;
	long i;

	p = (long *)gIntDataPtr;
	i = ((long)gNumTracks * gBufSize) / 2;
	while (i-- > 0)
		*p++ = 0;
	for (i = 0; i < gNumTracks; i++)
		SampleInt16Multi(&gChan[i], (short *)gIntDataPtr + i, gNumTracks);
}
