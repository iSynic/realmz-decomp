/* Realmz 3.3 -- Sampler8Stereo.c */

/* [72] 0x56F6 (102B) */
void Sampler8Stereo(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = (short)((gBufSize * 2) / 4);
	while (i != 0) {
		i--;
		p[i] = 0x80808080L;
	}
	for (i = 0; i < gNumTracks; i++) {
		SampleInt8(&gChan[i], (unsigned char *)gIntDataPtr);
		i++;
		SampleInt8(&gChan[i], (unsigned char *)gIntDataPtr + 1);
	}
}
