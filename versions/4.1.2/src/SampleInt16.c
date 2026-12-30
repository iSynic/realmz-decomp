/* Realmz 3.3 -- SampleInt16.c */

/* [58] 0x4DBC (50B) */
void SampleInt16(Channel *ch, short *dst)
{
	if (ch->ampBits == 16)
		SampleInt16_16(ch, dst);
	else
		SampleInt16_8(ch, dst);
}
