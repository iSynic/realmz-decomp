/* Realmz 3.3 -- Sampler16Stereo.c */

/* [59] 0x4DEE (90B) */
void Sampler16Stereo(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = gBufSizeW;
	while (i != 0) {
		i--;
		p[i] = 0;
	}
	for (i = 0; i < gNumTracks; i++) {
		SampleInt16(&gChan[i], (short *)gIntDataPtr);
		i++;
		SampleInt16(&gChan[i], (short *)gIntDataPtr + 1);
	}
}
