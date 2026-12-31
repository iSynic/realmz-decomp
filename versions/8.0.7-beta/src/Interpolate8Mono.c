/* Realmz 3.3 -- Interpolate8Mono.c */

/* [82] 0x5B36 (54B) */
void Interpolate8Mono(unsigned char *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (unsigned char)(((short)*buf - (short)buf[1]) >> 1);
		buf++;
	}
}
