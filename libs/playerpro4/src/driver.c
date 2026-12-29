/*
 * driver.c -- PlayerPRO 4 / MADLibrary driver lifecycle, tables & playback API
 */

#include "PlayerPRO4.h"

void CleanDriver(void)
{
	short i, j;

	for (i = 0; i < P4_MAX_TRACKS; i++) {
		gChan[i].vol = 64;
		gChan[i].periodFreq = 170;
		gChan[i].period = 170;
		gChan[i].curPtr = 0L;
		gChan[i].maxPtr = 0L;
		gChan[i].vibOld = 0;
		gChan[i].pitchrateOld = 0;
		gChan[i].note = 0;
		gChan[i].noteOld = 20;
		gChan[i].loopBeg = 0;
		gChan[i].loopSize = 0;
		gChan[i].insOld = 0;
		gChan[i].ins = 0;
		gChan[i].cmd = 0;
		gChan[i].arg = 0;
		gChan[i].viboffset = 0;
		gChan[i].vibdepth = 0;
		gChan[i].slide = 0;
		gChan[i].pitchgoal = 0;
		gChan[i].pitchrate = 0;
		gChan[i].volcmd = 0;
		gChan[i].vibrato = 0;
		gChan[i].ID = i;
		gChan[i].ampBits = 8;
		gChan[i].samplePtr = 0L;
		gChan[i].loopFlag = false;
		for (j = 0; j < 3; j++)
			gChan[i].arp[j] = 0;
		gChan[i].arpindex = 0;
	}
	gBufCounter = 0;
	gTickCounter = 0;
}

short RInitMusic(short mode, short tracks, Boolean useSysHeap)
{
	short i, err;
	MIDIPortParams params;

	if (LoadPeriodTable() != 0)
		return P4_ERR_SNDMGR;

	for (i = 0; i < P4_MAX_TRACKS; i++) {
		gChanVol[i] = 64;
		if ((i % 2) == 0)
			gTrackPan[i] = 30;
		else
			gTrackPan[i] = 70;
	}

	gDriverMode = mode;
	gSysHeap = useSysHeap;
	gMusicEnd = false;
	gReading = false;
	gSpeedCounter = 0;
	gNumTracks = tracks;
	gRepeatMusic = true;
	gPlayMode = true;
	gAntiAliasing = true;

	if (tracks > P4_MAX_TRACKS)
		return P4_ERR_MEM;

	gTempoDiv = 80;
	gPitchDiv = 80;
	gSpeed = 6;
	gTempo = 125;
	gBufCounter = 0;
	gTickCounter = 0;

	if ((tracks % 2) != 0)
		tracks = (tracks / 2) * 2 + 1;

	CleanDriver();

	switch (gDriverMode) {
	case P4_MODE_ASC_STEREO:
		gSndChan = 0L;
		SndNewChannel(&gSndChan, 0, 0L, 0L);
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize * 2L);
		else
			gIntDataPtr = NewPtr(gBufSize * 2L);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++)
			((long *)gIntDataPtr)[i] = 0x80808080L;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		gTickDiv = 0xD953L;
		InitVBLTask();
		break;

	case P4_MODE_ASC_MONO:
		gSndChan = 0L;
		SndNewChannel(&gSndChan, 0, 0L, 0L);
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = false;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize);
		else
			gIntDataPtr = NewPtr(gBufSize);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		gTickDiv = 0xD953L;
		InitVBLTask();
		break;

	case P4_MODE_SM_8STEREO:
	case P4_MODE_SM_8STEREO_PAN:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 8;
		if (gDriverMode == P4_MODE_SM_8STEREO_PAN) {
			err = InitVolTable(1L, gOutBits, false);
			InitMixBuf(gDriverMode);
		} else {
			err = InitVolTable(gNumTracks, gOutBits, gStereo);
		}
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize * 2L);
		else
			gIntDataPtr = NewPtr(gBufSize * 2L);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++)
			((long *)gIntDataPtr)[i] = 0x80808080L;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		gTickDiv = 0xD953L;
		err = OpenSndChannel(0xC0L);
		if (err)
			return err;
		break;

	case P4_MODE_SM_8MONO:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = false;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize);
		else
			gIntDataPtr = NewPtr(gBufSize);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		gTickDiv = 0xD953L;
		err = OpenSndChannel(0xC0L);
		if (err)
			return err;
		break;

	case P4_MODE_MIDI:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = false;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize);
		else
			gIntDataPtr = NewPtr(gBufSize);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		gTickDiv = 0xD953L;
		InitVBLTask();
		params.type = 0x6F757420L;
		params.count = 2;
		P4_MIDISignIn(0x534E504CL, 300, &gMIDIRefNum, &params);
		break;

	case P4_MODE_AWAC_16STEREO:
		gSndChan = 0L;
		SndNewChannel(&gSndChan, 0, 0L, 0L);
		gBufSize = 0x400L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 16;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize * 4L);
		else
			gIntDataPtr = NewPtr(gBufSize * 4L);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		for (i = 0; i < gBufSize; i++)
			((long *)gIntDataPtr)[i] = 0L;
		err = InitFreqTable(0xAC44L, gBufSize);
		if (err)
			return err;
		gTickDiv = 0x1AEAAL;
		AWACReset();
		break;

	case P4_MODE_SM_16STEREO:
	case P4_MODE_SM_16STEREO_PAN:
		gBufSize = 0x2E4L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 16;
		if (gDriverMode == P4_MODE_SM_16STEREO_PAN) {
			err = InitVolTable(1L, gOutBits, false);
			InitMixBuf(gDriverMode);
		} else {
			err = InitVolTable(gNumTracks, gOutBits, gStereo);
		}
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr = NewPtrSys(gBufSize * 4L);
		else
			gIntDataPtr = NewPtr(gBufSize * 4L);
		if (!gIntDataPtr)
			return P4_ERR_MEM;
		for (i = 0; i < gBufSize; i++)
			((long *)gIntDataPtr)[i] = 0L;
		err = InitFreqTable(0xAC44L, gBufSize);
		if (err)
			return err;
		gTickDiv = 0x1AEAAL;
		err = OpenSndChannel(0xC0L);
		if (err)
			return err;
		break;

	default:
		return P4_ERR_MEM;
	}

	gIntDataPtr2 = gIntDataPtr;
	gMixTracks = tracks;
	if (gStereo && gDriverMode != P4_MODE_SM_16STEREO_PAN && gDriverMode != P4_MODE_SM_8STEREO_PAN)
		gMixTracks = tracks / 2;
	return P4_NO_ERR;
}

short MADStartDriver(void)
{
	gReading = false;
	gMusicEnd = false;
	CleanDriver();
	switch (gDriverMode) {
	case P4_MODE_AWAC_16STEREO:
		if ((*(unsigned char *)0x50F14006L) & 8) {
		}
		break;
	case P4_MODE_ASC_MONO:
	case P4_MODE_ASC_STEREO:
	case P4_MODE_MIDI:
		ASCSoundEnable();
		gVBLTask.task.vblCount = 1;
		break;
	case P4_MODE_SM_8MONO:
	case P4_MODE_SM_8STEREO:
	case P4_MODE_SM_16STEREO:
	case P4_MODE_SM_16STEREO_PAN:
	case P4_MODE_SM_8STEREO_PAN:
		RestartDoubleBuffer();
		break;
	}
	return P4_NO_ERR;
}

short MADStopDriver(void)
{
	switch (gDriverMode) {
	case P4_MODE_ASC_MONO:
	case P4_MODE_ASC_STEREO:
	case P4_MODE_MIDI:
		gVBLTask.task.vblCount = 0;
		*(unsigned char *)0x027EL = 0;
		break;
	case P4_MODE_SM_8MONO:
	case P4_MODE_SM_8STEREO:
	case P4_MODE_SM_16STEREO:
	case P4_MODE_SM_16STEREO_PAN:
	case P4_MODE_SM_8STEREO_PAN:
		StopDoubleBuffer();
		break;
	}
	CleanDriver();
	return P4_NO_ERR;
}

short MADDisposeDriver(void)
{
	gReading = false;
	CleanDriver();
	switch (gDriverMode) {
	case P4_MODE_MIDI:
		KillVBLTask();
		P4_MIDISignOut(gMIDIRefNum);
		break;
	case P4_MODE_ASC_MONO:
	case P4_MODE_ASC_STEREO:
		KillVBLTask();
		SndDisposeChannel(gSndChan, true);
		gSndChan = 0L;
		break;
	case P4_MODE_AWAC_16STEREO:
		RemoveVBLDummy();
		if (SndDisposeChannel(gSndChan, true))
			DebugStr("\pSndDisposeAWAC");
		gSndChan = 0L;
		break;
	case P4_MODE_SM_16STEREO_PAN:
		CloseMixBuf(P4_MODE_SM_16STEREO_PAN);
		CloseSndChannel();
		break;
	case P4_MODE_SM_8STEREO_PAN:
		CloseMixBuf(P4_MODE_SM_8STEREO_PAN);
		CloseSndChannel();
		break;
	case P4_MODE_SM_8MONO:
	case P4_MODE_SM_8STEREO:
	case P4_MODE_SM_16STEREO:
		CloseSndChannel();
		break;
	}
	DisposePtr(gIntDataPtr);
	gIntDataPtr = 0L;
	if (*(short *)0x0220L)
		return P4_ERR_MEM;
	KillVolTable();
	KillFreqTable();
	if (*(short *)0x0220L)
		return P4_ERR_MEM;
	return P4_NO_ERR;
}

short MADReset(void)
{
	CleanDriver();
	gBufCounter = 0;
	gTickCounter = 0;
	gSpeedCounter = 0;
	gPL = 0;
	gPartitionReader = 0;
	gPat = gCurMusic->oPointers[gPL];
	gSpeed = 6;
	gTempo = 125;
	return P4_NO_ERR;
}

short MADDisposeMusic(void)
{
	short i;

	gReading = false;
	CleanDriver();
	if (!gCurMusic)
		return P4_NO_ERR;
	for (i = 0; i < gCurMusic->numPat; i++) {
		if (gMusic.partition[i])
			DisposePtr((Ptr)gMusic.partition[i]);
		gMusic.partition[i] = 0L;
	}
	for (i = gCurMusic->numPat; i < P4_MAX_PATTERNS; i++) {
		if (gMusic.partition[i])
			DebugStr("\pVBLStereo Pattern !");
	}
	if (gMusic.header)
		DisposePtr((Ptr)gMusic.header);
	gMusic.header = 0L;
	for (i = 0; i < P4_MAX_INSTRUMENTS; i++) {
		if (gMusic.sample[i])
			DisposePtr(gMusic.sample[i]);
		gMusic.sample[i] = 0L;
	}
	gCurMusic = 0L;
	return P4_NO_ERR;
}

short MADAttachDriver(MADMusic music)
{
	Boolean oldReading;

	oldReading = gReading;
	gReading = false;
	MADReset();
	gBufCounter = 0;
	gTickCounter = 0;
	gSpeedCounter = 0;
	gMusic = music;
	gCurMusic = gMusic.header;
	MADReset();
	gReading = oldReading;
	return P4_NO_ERR;
}

void MADChangeTracks(short numTracks)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
	gNumTracks = numTracks;
	if (gDriverMode == P4_MODE_SM_16STEREO_PAN)
		InitVolTable(1, gOutBits, false);
	else
		InitVolTable(gNumTracks, gOutBits, gStereo);
	gMixTracks = gNumTracks;
	if (gStereo)
		gMixTracks /= 2;
}

short MADPlaySoundData(Ptr soundPtr, long size, long ch, long note, long ampBits, long loopBeg, long loopSize)
{
	Channel *c;

	if (ch < 0)
		return P4_ERR_MEM;
	if (ch >= gNumTracks)
		return P4_ERR_MEM;
	c = &gChan[ch];
	c->begPtr = soundPtr;
	c->curPtr = soundPtr;
	c->maxPtr = soundPtr + (size - 1);
	if (note == 0)
		c->note = 42;
	else
		c->note = (short)note;
	c->ins = 0;
	c->viboffset = 0;
	c->ampBits = (short)ampBits;
	c->fineTune = 0;
	c->period = gPeriodTable[c->note][0];
	CheckPeriod(c, true);
	if (size < loopBeg) {
		loopBeg = 0;
		loopSize = 0;
	}
	if (size < loopBeg + loopSize) {
		loopBeg = 0;
		loopSize = 0;
	}
	c->loopBeg = loopBeg;
	c->loopSize = loopSize;
	if (loopSize > 0)
		c->maxPtr = c->curPtr + loopBeg + loopSize;
	c->vol = 64;
	c->samplePtr = soundPtr;
	return P4_NO_ERR;
}

void KillVolTable(void)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
}

short InitVolTable(long numChn, long bits, Boolean stereo)
{
	long vol, i, s;

	if (stereo)
		numChn /= 2;
	if (gSysHeap)
		gVolTable = NewPtrSys((0x4200L * bits) / 8L);
	else
		gVolTable = NewPtr((0x4200L * bits) / 8L);
	if (bits == 16) {
		short *tbl16 = (short *)gVolTable;
		for (vol = 0; vol <= 64; vol++) {
			for (i = 0; i <= 255; i++) {
				s = i;
				if (s >= 128)
					s -= 255;
				tbl16[(vol << 8) + i] = (short)((s * vol * 4L) / numChn);
			}
		}
	} else {
		long denom = numChn << 6;
		for (vol = 0; vol <= 64; vol++) {
			for (i = 0; i <= 255; i++) {
				s = i;
				if (s >= 128)
					s -= 255;
				gVolTable[(vol << 8) + i] = (char)((s * vol) / denom);
			}
		}
	}
	return P4_NO_ERR;
}

void KillFreqTable(void)
{
	short i;

	for (i = 0; i < 0x77E; i++) {
		if (gFreqTable[i])
			DisposePtr((Ptr)gFreqTable[i]);
		gFreqTable[i] = 0L;
	}
	DisposePtr((Ptr)gFreqTable);
	gFreqTable = 0L;
}

short LoadPeriodTable(void)
{
	Handle h;

	h = GetResource('BGGB', 128);
	if (h) {
		HLock(h);
		BlockMove(*h, (Ptr)gPeriodTable, 0xB00L);
		HUnlock(h);
		ReleaseResource(h);
		return P4_NO_ERR;
	}
	return P4_ERR_MEM;
}

short InitFreqTable(long rate, long bufSize)
{
	long note, ft, period, freq, i;
	unsigned short *tbl;

	if (gSysHeap)
		gFreqTable = (unsigned short **)NewPtrSysClear(0x1E0CL);
	else
		gFreqTable = (unsigned short **)NewPtrClear(0x1E0CL);
	if (!gFreqTable)
		return P4_ERR_MEM;
	gFreqBase = 0x369040L / rate + 1;
	for (note = 1; note < 88; note++) {
		for (ft = 0; ft < 16; ft++) {
			period = gPeriodTable[note][ft];
			if (!gFreqTable[period]) {
				freq = 0x369040L / period;
				if (gSysHeap)
					tbl = gFreqTable[period] = (unsigned short *)NewPtrSys(bufSize * 2 + 8);
				else
					tbl = gFreqTable[period] = (unsigned short *)NewPtr(bufSize * 2 + 8);
				if (!tbl)
					DebugStr("\pMemoryError in FreqSetUp");
				for (i = 0; i <= bufSize; i++)
					tbl[i] = (unsigned short)((freq * i) / rate);
			}
		}
	}
	return P4_NO_ERR;
}

void InitMixBuf(short mode)
{
	short i, j;

	if (mode == P4_MODE_SM_16STEREO_PAN) {
		gMixBuf16 = (long *)NewPtrClear(gBufSize * 8L + 20L);
		if (!gMixBuf16)
			Debugger();
	}
	if (mode == P4_MODE_SM_8STEREO_PAN) {
		gMixBuf8 = (short *)NewPtrClear(gBufSize * 4L + 20L);
		if (!gMixBuf8)
			Debugger();
		gClipTab = (unsigned char *)NewPtrClear(0x2000L);
		for (i = 0; i < 0x1000; i++)
			gClipTab[i] = 0;
		for (i = 0x1000, j = 0; i < 0x1100; i++, j++)
			gClipTab[i] = (unsigned char)j;
		for (i = 0x1100; i < 0x2000; i++)
			gClipTab[i] = 0xFF;
		gClipTab += 0x1000;
		gClipTab += 0x80;
	}
}

void CloseMixBuf(short mode)
{
	if (mode == P4_MODE_SM_16STEREO_PAN) {
		DisposePtr((Ptr)gMixBuf16);
		gMixBuf16 = 0L;
	}
	if (mode == P4_MODE_SM_8STEREO_PAN) {
		gClipTab -= 0x80;
		gClipTab -= 0x1000;
		DisposePtr((Ptr)gClipTab);
		gClipTab = 0L;
	}
}

long MADIdentity(long val)
{
	return val;
}

short MADStubZero(void)
{
	return 0;
}
