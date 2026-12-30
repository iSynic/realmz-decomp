/* Realmz 3.3 -- MADChangeTracks.c */

/* [33] 0x3C2C (104B) */
void MADChangeTracks(short numTracks)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
	gNumTracks = numTracks;
	if (gDriverMode == 9)
		InitVolTable(1L, (long)gOutBits, false);
	else
		InitVolTable((long)gNumTracks, (long)gOutBits, gStereo);
	gMixTracks = gNumTracks;
	if (gStereo)
		gMixTracks /= 2;
}
