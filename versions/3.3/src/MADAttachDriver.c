/* Realmz 3.3 -- MADAttachDriver.c */

/* [39] 0x41B8 (70B) */
short MADAttachDriver(MADMusic music)
{
	Boolean oldReading;

	oldReading = gReading;
	gReading = false;
	MADReset();
	gBufCounter = 0;
	gTickCounter = 0;
	gSpeedCounter = 0;
	gMadMusic = music;
	gCurMusic = gMadMusic.header;
	MADReset();
	gReading = oldReading;
	return 0;
}
