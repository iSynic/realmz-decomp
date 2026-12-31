/* Realmz 3.3 -- SampleStereo16.c */

/*************** SampleStereo16 (CODE 16 + 0x2C1C, 50 B) *********************/
void SampleStereo16(Channel *ch, long *buf)
{
	if (ch->amp == 16) SampleInt16Stereo16(ch, buf);
	else SampleInt8Stereo16(ch, buf);
}
