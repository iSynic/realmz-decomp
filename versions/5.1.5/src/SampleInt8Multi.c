/* Realmz 3.3 -- SampleInt8Multi.c */

/* [70] 0x5664 (62B) */
void SampleInt8Multi(Channel *ch, unsigned char *dst, short stride)
{
	if (ch->ampBits == 16)
		SampleInt8Multi_16(ch, dst, stride);
	else
		SampleInt8Multi_8(ch, dst, stride);
}
