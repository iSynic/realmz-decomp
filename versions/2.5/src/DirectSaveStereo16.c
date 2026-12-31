/* Realmz 3.3 -- DirectSaveStereo16.c */

/*************** DirectSaveStereo16 (CODE 16 + 0x2C4E, 102 B) ****************/
void DirectSaveStereo16(void)
{
	short i;
	short *dst;
	long *src;

	for (i = 0; i < gNumTracks; i++) {
		SampleStereo16(&chan[i], gMixBuf16);
	}
	dst = (short *)gMixOutBuf;
	src = gMixBuf16;
	i = (short)gBufSize * 2;
	while (i > 0) {
		if (*src >= 0x8000L) *dst = 0x7FFF;
		else if (*src < -0x7FFFL) *dst = -0x7FFF;
		else *dst = (short)*src;
		dst++;
		*src++ = 0;
		i--;
	}
}
