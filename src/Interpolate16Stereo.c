/* Realmz 3.3 -- Interpolate16Stereo.c */

/* [84] 0x5BA2 (48B) */
void Interpolate16Stereo(short *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (*buf - buf[2]) >> 1;
		buf += 2;
	}
}
