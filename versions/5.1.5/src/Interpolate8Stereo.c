/* Realmz 3.3 -- Interpolate8Stereo.c */

/* [83] 0x5B6C (54B) */
void Interpolate8Stereo(unsigned char *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (unsigned char)(((short)*buf - (short)buf[2]) >> 1);
		buf += 2;
	}
}
