/* Realmz 3.3 -- MADDirectSave.c */

/* [47] 0x4832 (428B) */
Boolean MADDirectSave(Ptr buf, short mode, short bits)
{
	short i;
	Ptr savedPtr;

	while (gBufCounter + gBufSize / 2 > gTickCounter) {
		gSpeedCounter++;
		if (gSpeedCounter >= gMadSpeed) {
			gSpeedCounter = 0;
			for (i = 0; i < gCurMusic->numChn; i++)
				MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMadMusic.partition[gPat]));
			gPartitionReader++;
			if (gPartitionReader >= gMadMusic.partition[gPat]->size) {
				gPartitionReader = 0;
				gPL++;
				gPat = gCurMusic->oPointers[gPL];
				if (gPL >= gCurMusic->numPointers)
					return false;
			}
		} else {
			for (i = 0; i < gNumTracks; i++) {
				MADDoTickEffect(&gChan[i], gSpeedCounter);
				MADSetPeriod(&gChan[i], true);
			}
			if (gMusicEnd == true)
				return false;
		}
		gTickCounter += ((gTickDiv / gTempo) * 80L) / gTempoDiv;
	}
	gBufCounter += gBufSize;
	savedPtr = gIntDataPtr;
	gIntDataPtr = buf;
	switch (mode) {
	case 6:
		if (bits == 8)
			Sampler8Multi();
		else
			Sampler16Multi();
		break;
	case 2:
	case 4:
		if (bits == 8)
			Sampler8Stereo();
		else
			Sampler16Stereo();
		break;
	case 1:
	case 3:
		if (bits == 8)
			Sampler8Mono();
		else
			Sampler16Mono();
		break;
	case 9:
	case 10:
		if (bits == 8)
			Sampler8StereoInterp();
		else
			Sampler16StereoInterp();
		break;
	case 5:
		Sampler16Stereo();
		break;
	}
	gIntDataPtr = savedPtr;
	return true;
}
