/* Realmz 3.3 -- SampleStereo8.c */

/*************** SampleStereo8 (CODE 16 + 0x2FAC, 50 B) **********************/
void SampleStereo8(Channel *ch, short *buf)
{
	if (ch->amp == 16) SampleInt16Stereo8(ch, buf);
	else SampleInt8Stereo8(ch, buf);
}
