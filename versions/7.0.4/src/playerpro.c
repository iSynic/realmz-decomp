/* Realmz 5.1.5 -- playerpro.c */

/*************** RInitMusic (CODE 16 + 0x3A68, 1738 B) ***********************/
short RInitMusic(short mode, short tracks, Boolean useSysHeap)
{
	short i, err;
	SndOutParams params;

	if (CheckSoundManager() != 0) return -5;

	for (i = 0; i < 32; i++) {
		gTrackVol[i] = 64;
		if ((i % 2) == 0) gTrackPan[i] = 30;
		else gTrackPan[i] = 70;
	}

	gMode = mode;
	gAutoRepeat = useSysHeap;
	gEndReached = 0;
	gPlaying = 0;
	gBaseOffset = 0;
	gNumTracks = tracks;
	gLoopMusic = 1;
#ifdef REALMZ_UNIFIED_BUILD
	gPlayMode = 1;
#endif
	gUseFilter = 1;

	if (tracks > 32) return -1;

	gMasterVol1 = 80;
	gMasterVol2 = 80;
	gMadSpeed = 6;
	gTempo = 125;
	gCurTick = 0;
	gMaxTick = 0;

	if ((tracks % 2) != 0) tracks = (tracks / 2) * 2 + 1;

	CleanDriver();

	switch (gMode) {
	case 2:
		gSndChan = 0L;
		SndNewChannel(&gSndChan, 0, 0L, 0L);
		gBufSize = 0x172L;
		gStereo = 1;
		gBits = 8;
		err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize * 2L);
		else gMixOutBuf = NewPtr(gBufSize * 2L);
		if (!gMixOutBuf) return -1;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++) ((long *)gMixOutBuf)[i] = 0x80808080L;
		err = CreateNoteTable(0x56EEL, gBufSize);
		if (err) return err;
		gBufBytes = 0xD953L;
		InstallDBRoutine();
		break;

	case 1:
		gSndChan = 0L;
		SndNewChannel(&gSndChan, 0, 0L, 0L);
		gBufSize = 0x172L;
		gStereo = 0;
		gBits = 8;
		err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize);
		else gMixOutBuf = NewPtr(gBufSize);
		if (!gMixOutBuf) return -1;
		err = CreateNoteTable(0x56EEL, gBufSize);
		if (err) return err;
		gBufBytes = 0xD953L;
		InstallDBRoutine();
		break;

	case 4:
	case 10:
		gBufSize = 0x172L;
		gStereo = 1;
		gBits = 8;
		if (gMode == 10) {
			err = CreateVolumeTable(1L, gBits, 0);
			InitMixBuf(gMode);
		} else {
			err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		}
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize * 2L);
		else gMixOutBuf = NewPtr(gBufSize * 2L);
		if (!gMixOutBuf) return -1;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++) ((long *)gMixOutBuf)[i] = 0x80808080L;
		err = CreateNoteTable(0x56EEL, gBufSize);
		if (err) return err;
		gBufBytes = 0xD953L;
		err = InitDirectSound(0xC0L);
		if (err) return err;
		break;

	case 3:
		gBufSize = 0x172L;
		gStereo = 0;
		gBits = 8;
		err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize);
		else gMixOutBuf = NewPtr(gBufSize);
		if (!gMixOutBuf) return -1;
		err = CreateNoteTable(0x56EEL, gBufSize);
		if (err) return err;
		gBufBytes = 0xD953L;
		err = InitDirectSound(0xC0L);
		if (err) return err;
		break;

	case 7:
		gBufSize = 0x172L;
		gStereo = 0;
		gBits = 8;
		err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize);
		else gMixOutBuf = NewPtr(gBufSize);
		if (!gMixOutBuf) return -1;
		err = CreateNoteTable(0x56EEL, gBufSize);
		if (err) return err;
		gBufBytes = 0xD953L;
		InstallDBRoutine();
		params.type = 0x6F757420L;
		params.count = 2;
		SndOpenOutput(0x534E504CL, 300, &gSndOutRef, &params);
		break;

	case 8:
		gSndChan = 0L;
		SndNewChannel(&gSndChan, 0, 0L, 0L);
		gBufSize = 0x400L;
		gStereo = 1;
		gBits = 16;
		err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize * 4L);
		else gMixOutBuf = NewPtr(gBufSize * 4L);
		if (!gMixOutBuf) return -1;
		for (i = 0; i < gBufSize; i++) ((long *)gMixOutBuf)[i] = 0L;
		err = CreateNoteTable(0xAC44L, gBufSize);
		if (err) return err;
		gBufBytes = 0x1AEAAL;
		InitVBLTask0();
		break;

	case 5:
	case 9:
		gBufSize = 0x2E4L;
		gStereo = 1;
		gBits = 16;
		if (gMode == 9) {
			err = CreateVolumeTable(1L, gBits, 0);
			InitMixBuf(gMode);
		} else {
			err = CreateVolumeTable(gNumTracks, gBits, gStereo);
		}
		if (err) return err;
		if (gUseSysHeap) gMixOutBuf = NewPtrSys(gBufSize * 4L);
		else gMixOutBuf = NewPtr(gBufSize * 4L);
		if (!gMixOutBuf) return -1;
		for (i = 0; i < gBufSize; i++) ((long *)gMixOutBuf)[i] = 0L;
		err = CreateNoteTable(0xAC44L, gBufSize);
		if (err) return err;
		gBufBytes = 0x1AEAAL;
		err = InitDirectSound(0xC0L);
		if (err) return err;
		break;

	default:
		return -1;
	}

	gMixOutBuf2 = gMixOutBuf;
	gCurTrackCount = tracks;
	if (gStereo && gMode != 9 && gMode != 10) {
		gCurTrackCount = tracks / 2;
	}
	return 0;
}
