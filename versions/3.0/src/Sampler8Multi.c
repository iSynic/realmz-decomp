/* Realmz 3.3 -- Sampler8Multi.c */

/* [73a] 0x575C (82B) */
void Sampler8Multi(void)
{
	unsigned char *p;
	long i;

	p = (unsigned char *)gIntDataPtr;
	i = (long)gNumTracks * gBufSize;
	while (i-- > 0)
		*p++ = 0x80;
	for (i = 0; i < gNumTracks; i++)
		SampleInt8Multi(&gChan[i], (unsigned char *)gIntDataPtr + i, gNumTracks);
}
