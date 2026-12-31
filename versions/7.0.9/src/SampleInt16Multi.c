/* Realmz 3.3 -- SampleInt16Multi.c */

/* [62] 0x50FA (62B) */
void SampleInt16Multi(Channel *ch, short *dst, short stride)
{
	if (ch->ampBits == 16)
		SampleInt16Multi_16(ch, dst, stride);
	else
		SampleInt16Multi_8(ch, dst, stride);
}
