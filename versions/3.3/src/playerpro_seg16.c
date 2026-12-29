/* Realmz 3.3 -- playerpro_seg16.c */
/* [23] 0x37AA (68B) */
short MADLoadMusicRsrc(OSType resType, short resID)
{
	Handle h;

	SetResLoad(false);
	h = GetResource(resType, resID);
	if (!h)
		return -1;
	MADLoadMusic(0, 2, h, 0L);
	ReleaseResource(h);
	SetResLoad(true);
	MADReset();
	return 0;
}

/* [24] 0x37EE (28B) */
short MADLoadMusicPtr(Ptr memPtr)
{
	MADLoadMusic(0, 3, 0L, memPtr);
	MADReset();
	return 0;
}

/* [25] 0x380A (92B) */
short MADLoadMusicFile(Str255 fName)
{
	short refNum;
	long eof;
	short err;

	MADClearChannels();
	err = FSOpen(fName, 0, &refNum);
	if (err)
		return err;
	GetEOF(refNum, &eof);
	MADLoadMusic(refNum, 1, 0L, 0L);
	err = FSClose(refNum);
	MADReset();
	return 0;
}

/* [26] 0x3866 (84B) */
short MADStartDriver(void)
{
	gReading = false;
	gMusicEnd = false;
	MADClearChannels();
	switch (gDriverMode) {
	case 8:
		if ((*(unsigned char *)0x50F14006L) & 8) {
		}
		break;
	case 1:
	case 2:
	case 7:
		ASCSoundEnable();
		gVBLTask.task.vblCount = 1;
		break;
	case 3:
	case 4:
	case 5:
	case 9:
	case 10:
		RestartDoubleBuffer();
		break;
	}
	return 0;
}

/* [27] 0x38BA (64B) */
short MADStopDriver(void)
{
	switch (gDriverMode) {
	case 1:
	case 2:
	case 7:
		gVBLTask.task.vblCount = 0;
		*(unsigned char *)0x027EL = 0;
		break;
	case 3:
	case 4:
	case 5:
	case 9:
	case 10:
		StopDoubleBuffer();
		break;
	}
	MADClearChannels();
	return 0;
}

/* [28a] 0x38FA (202B) */
short MADDisposeDriver(void)
{
	gReading = false;
	MADClearChannels();
	switch (gDriverMode) {
	case 7:
		KillVBLTask();
		MIDISignOut(gMIDIRefNum);
		break;
	case 1:
	case 2:
		KillVBLTask();
		SndDisposeChannel(gSndChan, true);
		gSndChan = 0L;
		break;
	case 8:
		RemoveVBLDummy();
		if (SndDisposeChannel(gSndChan, true))
			DebugStr("\pSndDisposeAWAC");
		gSndChan = 0L;
		break;
	case 9:
		MADDriverInitMode(9);
		CloseSndChannel();
		break;
	case 10:
		MADDriverInitMode(10);
		CloseSndChannel();
		break;
	case 3:
	case 4:
	case 5:
		CloseSndChannel();
		break;
	}
	DisposePtr(gIntDataPtr);
	gIntDataPtr = 0L;
	if (*(short *)0x0220L)
		return -1;
	KillVolTable();
	KillFreqTable();
	if (*(short *)0x0220L)
		return -1;
	return 0;
}

/* [28b] 0x39C4 (58B) */
short MADReset(void)
{
	MADClearChannels();
	gBufCounter = 0;
	gTickCounter = 0;
	gSpeedCounter = 0;
	gPL = 0;
	gPartitionReader = 0;
	gPat = gCurMusic->oPointers[gPL];
	gMadSpeed = 6;
	gTempo = 125;
	return 0;
}

/* [29] 0x39FE (152B) */
short MADDisposeMusic(void)
{
	short i;

	gReading = false;
	MADClearChannels();
	if (!gCurMusic)
		return 0;
	for (i = 0; i < gCurMusic->numPat; i++) {
		if (gMadMusic.partition[i])
			DisposePtr((Ptr)gMadMusic.partition[i]);
		gMadMusic.partition[i] = 0L;
	}
	for (i = gCurMusic->numPat; i < 200; i++) {
		if (gMadMusic.partition[i])
			DebugStr("\pVBLStereo Pattern !");
	}
	if (gMadMusic.header)
		DisposePtr((Ptr)gMadMusic.header);
	gMadMusic.header = 0L;
	for (i = 0; i < 64; i++) {
		if (gMadMusic.sample[i])
			DisposePtr(gMadMusic.sample[i]);
		gMadMusic.sample[i] = 0L;
	}
	gCurMusic = 0L;
	return 0;
}
