/* Realmz 3.3 -- NoteTickUpdate.c */

/* [81] 0x59E6 (336B) */
void NoteTickUpdate(void)
{
	short i;

	while (gBufCounter + gBufSize / 2 > gTickCounter) {
		gSpeedCounter++;
		if (gSpeedCounter >= gMadSpeed) {
			gSpeedCounter = 0;
			if (gReading) {
				for (i = 0; i < gCurMusic->numChn; i++) {
					MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMadMusic.partition[gPat]));
					MADSetPeriod(&gChan[i], true);
				}
				gPartitionReader++;
				if (gPartitionReader >= gMadMusic.partition[gPat]->size) {
					gPartitionReader = 0;
					if (gPlayMode) {
						gPL++;
						gPat = gCurMusic->oPointers[gPL];
						if (gPL >= gCurMusic->numPointers) {
							gPL = 0;
							gPat = gCurMusic->oPointers[gPL];
							MADClearChannels();
							if (!gRepeatMusic)
								gReading = false;
							gMusicEnd = true;
						}
					}
				}
			}
		} else {
			for (i = 0; i < gNumTracks; i++) {
				MADDoTickEffect(&gChan[i], gSpeedCounter);
				MADSetPeriod(&gChan[i], true);
			}
		}
		gTickCounter += ((gTickDiv / gTempo) * 80L) / gTempoDiv;
	}
	gBufCounter += gBufSize;
}
