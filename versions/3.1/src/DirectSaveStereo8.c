/* Realmz 3.3 -- DirectSaveStereo8.c */

/*************** DirectSaveStereo8 (CODE 16 + 0x2FDE, 80 B) ******************/
void DirectSaveStereo8(void)
{
	short i;
	unsigned char *dst;
	short *src;

	for (i = 0; i < gNumTracks; i++) {
		SampleStereo8(&chan[i], gMixBuf8);
	}
	dst = (unsigned char *)gMixOutBuf;
	src = gMixBuf8;
	i = (short)gBufSize * 2;
	while (i > 0) {
		*dst++ = gClipTab[*src];
		*src++ = 0;
		i--;
	}
}
