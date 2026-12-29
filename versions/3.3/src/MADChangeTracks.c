/* Realmz 3.3 -- MADChangeTracks.c */

/* [33] 0x3C2C (104B) */
void MADChangeTracks(short numTracks)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
	gNumTracks = numTracks;
	if (gDriverMode == 9)
		InitVolTable(1, gOutBits, false);
	else
		InitVolTable(gNumTracks, gOutBits, gStereo);
	gMixTracks = gNumTracks;
	if (gStereo)
		gMixTracks /= 2;
}
