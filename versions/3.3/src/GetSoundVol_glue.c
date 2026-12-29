/* Realmz 3.3 -- GetSoundVol_glue.c */

/*********************** GetSoundVol_glue (CODE 15 + 0x4024, 6B) *************************/
void GetSoundVol_glue(short *level)
{
	short v;

	v = *(unsigned char *)0x0260 & 7;
	if (level) *level = v;
}
