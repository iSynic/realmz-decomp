/*
 * driver.c -- Early PlayerPRO 4 / MADLibrary driver lifecycle & table setup
 */

#include "PlayerPRO4Early.h"

void UpdateTickRate(void)
{
	gTickStep = 1;
	gBufCounter = 0;
	gTickTarget = 0x11940L / ((long)gTempoDiv * gTickRate);
	gTickStep++;
}

void CleanDriver(void)
{
	short i, j;

	for (i = 0; i < P4E_MAX_TRACKS; i++) {
		gChan[i].vol = 64;
		gChan[i].periodFreq = 0x168;
		gChan[i].period = 0xE18;
		gChan[i].curPtr = 0L;
		gChan[i].maxPtr = 0L;
		gChan[i].vibOld = 0;
		gChan[i].pitchrateOld = 0;
		gChan[i].note = 0;
		gChan[i].noteOld = 0;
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
		for (j = 0; j < 3; j++)
			gChan[i].arp[j] = 0;
		gChan[i].arpindex = 0;
		gChanVol[i] = 64;
	}
}

short RInitMusic(short mode, short tracks)
{
	short i, err;
	MIDIPortParams params;

	gDriverMode = mode;
	gMusicEnd = false;
	gReading = false;
	gBufCounter = 0;
	gTickStep = 0;
	gTickTarget = 0;
	gSpeedCounter = 0;
	gNumTracks = tracks;
	gPlayMode = true;
	gRepeatMusic = true;

	if (gNumTracks > P4E_MAX_TRACKS)
		return P4E_ERR_MEM;

	gTempoDiv = 80;
	gPitchDiv = 80;
	gSpeed = 6;
	gTempo = 125;
	gTickRate = (long)(6 * gTempo);
	gIntDataCur[0] = (Ptr)(-1L);
	gIntDataCur[1] = (Ptr)(-1L);
	gCurBuf = 0;

	if ((tracks % 2) != 0)
		tracks = (tracks / 2) * 2 + 1;

	CleanDriver();

	switch (gDriverMode) {
	case P4E_MODE_ASC_STEREO:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr[0] = NewPtrSys(gBufSize * 2L + 20L);
		else
			gIntDataPtr[0] = NewPtr(gBufSize * 2L + 20L);
		if (!gIntDataPtr[0])
			return P4E_ERR_MEM;
		if (gSysHeap)
			gIntDataPtr[1] = NewPtrSys(gBufSize * 2L + 20L);
		else
			gIntDataPtr[1] = NewPtr(gBufSize * 2L + 20L);
		if (!gIntDataPtr[1])
			return P4E_ERR_MEM;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++)
			((long *)gIntDataPtr[0])[i] = 0x80808080L;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++)
			((long *)gIntDataPtr[1])[i] = 0x80808080L;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		InitVBLTask();
		break;

	case P4E_MODE_ASC_MONO:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = false;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr[0] = NewPtrSys(gBufSize + 20L);
		else
			gIntDataPtr[0] = NewPtr(gBufSize + 20L);
		if (!gIntDataPtr[0])
			return P4E_ERR_MEM;
		if (gSysHeap)
			gIntDataPtr[1] = NewPtrSys(gBufSize + 20L);
		else
			gIntDataPtr[1] = NewPtr(gBufSize + 20L);
		if (!gIntDataPtr[1])
			return P4E_ERR_MEM;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		InitVBLTask();
		break;

	case P4E_MODE_SM_8STEREO:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr[0] = NewPtrSys(gBufSize * 2L + 20L);
		else
			gIntDataPtr[0] = NewPtr(gBufSize * 2L + 20L);
		if (!gIntDataPtr[0])
			return P4E_ERR_MEM;
		if (gSysHeap)
			gIntDataPtr[1] = NewPtrSys(gBufSize * 2L + 20L);
		else
			gIntDataPtr[1] = NewPtr(gBufSize * 2L + 20L);
		if (!gIntDataPtr[1])
			return P4E_ERR_MEM;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++)
			((long *)gIntDataPtr[0])[i] = 0x80808080L;
		for (i = 0; i < (gBufSize * 2L) / 4L; i++)
			((long *)gIntDataPtr[1])[i] = 0x80808080L;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		err = OpenSndChannel(0xCCL);
		if (err)
			return err;
		break;

	case P4E_MODE_SM_8MONO:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = false;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr[0] = NewPtrSys(10L);
		else
			gIntDataPtr[0] = NewPtr(10L);
		if (!gIntDataPtr[0])
			return P4E_ERR_MEM;
		if (gSysHeap)
			gIntDataPtr[1] = NewPtrSys(10L);
		else
			gIntDataPtr[1] = NewPtr(10L);
		if (!gIntDataPtr[1])
			return P4E_ERR_MEM;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		err = OpenSndChannel(0x8CL);
		if (err)
			return err;
		break;

	case P4E_MODE_MIDI:
		gBufSize = 0x172L;
		gBufSizeW = (short)gBufSize;
		gStereo = false;
		gOutBits = 8;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr[0] = NewPtrSys(gBufSize + 20L);
		else
			gIntDataPtr[0] = NewPtr(gBufSize + 20L);
		if (!gIntDataPtr[0])
			return P4E_ERR_MEM;
		if (gSysHeap)
			gIntDataPtr[1] = NewPtrSys(gBufSize + 20L);
		else
			gIntDataPtr[1] = NewPtr(gBufSize + 20L);
		if (!gIntDataPtr[1])
			return P4E_ERR_MEM;
		err = InitFreqTable(0x56EEL, gBufSize);
		if (err)
			return err;
		InitVBLTask();
		params.type = 0x6F757420L;
		params.count = 2;
		params.reserved = 0;
		params.flags = (long)0x80000000UL;
		params.timeBase = 0;
		params.refCon = 0;
		P4E_MIDISignIn(0x534E504CL, 300, &gMIDIRefNum, &params);
		break;

	case P4E_MODE_SM_16STEREO:
		gBufSize = 0x2E4L;
		gBufSizeW = (short)gBufSize;
		gStereo = true;
		gOutBits = 16;
		err = InitVolTable(gNumTracks, gOutBits, gStereo);
		if (err)
			return err;
		if (gSysHeap)
			gIntDataPtr[0] = NewPtrSys(gBufSize * 4L + 20L);
		else
			gIntDataPtr[0] = NewPtr(gBufSize * 4L + 10L);
		if (!gIntDataPtr[0])
			return P4E_ERR_MEM;
		if (gSysHeap)
			gIntDataPtr[1] = NewPtrSys(gBufSize * 4L + 20L);
		else
			gIntDataPtr[1] = NewPtr(gBufSize * 4L + 10L);
		if (!gIntDataPtr[1])
			return P4E_ERR_MEM;
		for (i = 0; i < gBufSize; i++)
			((long *)gIntDataPtr[0])[i] = (long)0x80008000UL;
		for (i = 0; i < gBufSize; i++)
			((long *)gIntDataPtr[1])[i] = (long)0x80008000UL;
		err = InitFreqTable(0xAC44L, gBufSize);
		if (err)
			return err;
		err = OpenSndChannel(0xCCL);
		if (err)
			return err;
		break;

	default:
		return P4E_ERR_MEM;
	}

	gIntDataCur[0] = gIntDataPtr[0];
	gIntDataCur[1] = gIntDataPtr[1];
	gCurBuf = 0;
	gMixTracks = tracks;
	if (gStereo)
		gMixTracks = tracks / 2;
	return P4E_NO_ERR;
}

short MADStartDriver(void)
{
	gReading = false;
	gMusicEnd = false;
	CleanDriver();
	switch (gDriverMode) {
	case P4E_MODE_ASC_MONO:
	case P4E_MODE_ASC_STEREO:
	case P4E_MODE_MIDI:
		ASCSoundEnable();
		gVBLTask.task.vblCount = 1;
		break;
	case P4E_MODE_SM_8MONO:
	case P4E_MODE_SM_8STEREO:
	case P4E_MODE_SM_16STEREO:
		RestartDoubleBuffer();
		break;
	}
	return P4E_NO_ERR;
}

short MADStopDriver(void)
{
	switch (gDriverMode) {
	case P4E_MODE_ASC_MONO:
	case P4E_MODE_ASC_STEREO:
	case P4E_MODE_MIDI:
		gVBLTask.task.vblCount = 0;
		*(unsigned char *)0x027EL = 0;
		break;
	case P4E_MODE_SM_8MONO:
	case P4E_MODE_SM_8STEREO:
	case P4E_MODE_SM_16STEREO:
		StopDoubleBuffer();
		break;
	}
	gBufCounter = 0;
	gTickTarget = 0;
	gTickStep = 0;
	CleanDriver();
	return P4E_NO_ERR;
}

short MADDisposeDriver(void)
{
	gReading = false;
	CleanDriver();
	switch (gDriverMode) {
	case P4E_MODE_MIDI:
		KillVBLTask();
		P4E_MIDISignOut(gMIDIRefNum);
		break;
	case P4E_MODE_ASC_MONO:
	case P4E_MODE_ASC_STEREO:
		KillVBLTask();
		break;
	case P4E_MODE_SM_8MONO:
	case P4E_MODE_SM_8STEREO:
	case P4E_MODE_SM_16STEREO:
		CloseSndChannel();
		break;
	}
	DisposePtr(gIntDataPtr[0]);
	gIntDataPtr[0] = 0L;
	if (*(short *)0x0220L)
		return P4E_ERR_MEM;
	DisposePtr(gIntDataPtr[1]);
	gIntDataPtr[1] = 0L;
	if (*(short *)0x0220L)
		return P4E_ERR_MEM;
	KillVolTable();
	KillFreqTable();
	if (*(short *)0x0220L)
		return P4E_ERR_MEM;
	return P4E_NO_ERR;
}

short MADReset(void)
{
	CleanDriver();
	gTickStep = 1;
	gBufCounter = 0;
	gTickTarget = 0;
	gSpeedCounter = 0;
	gPL = 0;
	gPartitionReader = 0;
	gPat = gCurMusic->oPointers[gPL];
	return P4E_NO_ERR;
}

short MADDisposeMusic(void)
{
	short i;

	gReading = false;
	CleanDriver();
	if (!gCurMusic)
		return P4E_NO_ERR;
	for (i = 0; i < gCurMusic->numPat; i++) {
		if (gMusic.partition[i])
			DisposePtr((Ptr)gMusic.partition[i]);
		gMusic.partition[i] = 0L;
	}
	if (gMusic.header)
		DisposePtr((Ptr)gMusic.header);
	gMusic.header = 0L;
	for (i = 0; i < P4E_MAX_INSTRUMENTS; i++) {
		if (gMusic.sample[i])
			DisposePtr(gMusic.sample[i]);
		gMusic.sample[i] = 0L;
	}
	gCurMusic = 0L;
	return P4E_NO_ERR;
}

short MADAttachDriver(MADMusic music)
{
	gSpeed = 6;
	gTempo = 125;
	gTickRate = (long)(6 * gTempo);
	gTickStep = 1;
	gBufCounter = 0;
	gTickTarget = 0;
	gSpeedCounter = 0;
	gMusic = music;
	gCurMusic = gMusic.header;
	MADReset();
	return P4E_NO_ERR;
}

void KillVolTable(void)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
}

short InitVolTable(long numChn, long bits, Boolean stereo)
{
	long vol, i, s;

	if (gSysHeap)
		gVolTable = NewPtrSys((0x4200L * bits) / 8L);
	else
		gVolTable = NewPtr((0x4200L * bits) / 8L);
	if (stereo)
		numChn /= 2;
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
	return P4E_NO_ERR;
}

void MADChangeTracks(short numTracks)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
	gNumTracks = numTracks;
	InitVolTable(gNumTracks, gOutBits, gStereo);
}

void KillFreqTable(void)
{
	short i;

	for (i = 0; i < P4E_FREQ_TABLE_ENTRIES; i++) {
		if (gFreqTable[i])
			DisposePtr((Ptr)gFreqTable[i]);
		gFreqTable[i] = 0L;
	}
	DisposePtr((Ptr)gFreqTable);
	gFreqTable = 0L;
}

short InitFreqTable(long rate, long bufSize)
{
	long note, p, idx, freq, i;
	unsigned short *tbl;

	if (gSysHeap)
		gFreqTable = (unsigned short **)NewPtrSysClear(P4E_FREQ_TABLE_BYTES);
	else
		gFreqTable = (unsigned short **)NewPtrClear(P4E_FREQ_TABLE_BYTES);
	if (!gFreqTable)
		return P4E_ERR_MEM;

	/* Pass 1: exact note periods (1..84) from static gPeriodTable */
	for (note = 1; note <= P4E_NUM_NOTES; note++) {
		p = gPeriodTable[note];
		idx = p / 10L;
		if (!gFreqTable[idx]) {
			if (idx * 4L >= P4E_FREQ_TABLE_BYTES)
				Debugger();
			freq = P4E_FREQ_CLOCK / p;
			if (gSysHeap)
				tbl = gFreqTable[idx] = (unsigned short *)NewPtrSys(bufSize * 2L + 8L);
			else
				tbl = gFreqTable[idx] = (unsigned short *)NewPtr(bufSize * 2L + 8L);
			if (!tbl)
				DebugStr("\pMemoryError in FreqSetUp");
			for (i = 0; i <= bufSize; i++)
				tbl[i] = (unsigned short)((freq * i) / rate);
		}
	}

	/* Pass 2: coarse intermediate periods (0x0C46..0x4240, step 0xC8) */
	for (p = 0x0C46L; p < 0x4241L; p += 0xC8L) {
		idx = p / 10L;
		if (!gFreqTable[idx]) {
			if (idx * 4L >= P4E_FREQ_TABLE_BYTES)
				Debugger();
			freq = P4E_FREQ_CLOCK / p;
			if (gSysHeap)
				tbl = gFreqTable[idx] = (unsigned short *)NewPtrSys(bufSize * 2L + 8L);
			else
				tbl = gFreqTable[idx] = (unsigned short *)NewPtr(bufSize * 2L + 8L);
			if (!tbl)
				return P4E_ERR_MEM;
			for (i = 0; i <= bufSize; i++)
				tbl[i] = (unsigned short)((freq * i) / rate);
		}
	}

	/* Pass 3: fine intermediate periods (0x008E..0x0C45, step 0x28) */
	for (p = 0x008EL; p < 0x0C46L; p += 0x28L) {
		idx = p / 10L;
		if (!gFreqTable[idx]) {
			if (idx * 4L >= P4E_FREQ_TABLE_BYTES)
				Debugger();
			freq = P4E_FREQ_CLOCK / p;
			if (gSysHeap)
				tbl = gFreqTable[idx] = (unsigned short *)NewPtrSys(bufSize * 2L + 8L);
			else
				tbl = gFreqTable[idx] = (unsigned short *)NewPtr(bufSize * 2L + 8L);
			if (!tbl)
				return P4E_ERR_MEM;
			for (i = 0; i <= bufSize; i++)
				tbl[i] = (unsigned short)((freq * i) / rate);
		}
	}

	return P4E_NO_ERR;
}
