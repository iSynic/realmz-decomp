/* Realmz 3.3 -- SampleInt8.c */

/* [69] 0x5632 (50B) */
void SampleInt8(Channel *ch, unsigned char *dst)
{
	if (ch->ampBits == 16)
		SampleInt8_16(ch, dst);
	else
		SampleInt8_8(ch, dst);
}
