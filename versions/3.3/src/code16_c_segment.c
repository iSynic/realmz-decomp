/*
 * Realmz 3.3 CODE 16 Part C (functions 23..47, 0x37AA..0x49DD)
 * MADLibrary / PlayerPRO music driver core: loading, playback control,
 * MIDI, volume/frequency tables, MAD1 compression, AWAC & VBL drivers.
 */

#include <Memory.h>
#include <Resources.h>
#include <Files.h>
#include <Sound.h>
#include <Retrace.h>
#include <OSUtils.h>

typedef struct {
	unsigned char ins;
	unsigned char note;
	unsigned char cmd;
	unsigned char arg;
} Cmd;

typedef struct {
	long size;
	OSType compMode;
	char name[20];
	long patBytes;
	long unused2;
} PatHeader;

typedef struct {
	char name[32];
	long size;
	unsigned char fineTune;
	unsigned char vol;
	short amp;
	short numSamples;
	unsigned char bits;
	unsigned char pad2b;
	long loopBeg;
	long loopSize;
} InstrData;

typedef struct {
	OSType MAD;
	char name[32];
	InstrData fid[64];
	unsigned char numPat;
	unsigned char numPointers;
	unsigned char oPointers[128];
	unsigned char numChn;
	unsigned char padDA7;
} MADSpec;

typedef struct {
	MADSpec *header;
	PatHeader *partition[200];
	char *sample[64];
} MADMusic;

typedef struct {
	char *maxPtr;
	char *curPtr;
	char *begPtr;
	long loopBeg;
	long loopSize;
	short ins;
	short insOld;
	short fineTune;
	short note;
	short noteOld;
	short period;
	short periodOld;
	short pad22;
	short vol;
	short cmd;
	unsigned char arg;
	unsigned char pad29;
	char pad2a[8];
	short amp;
	char pad34[18];
	short ID;
	short ampBits;
	char *samplePtr;
	Boolean loopFlag;
	char pad4f;
} Channel;

typedef struct {
	VBLTask task;
	long savedA5;
} MyVBLTask;

/* Inline SoundDispatch / ResourceDispatch traps */
pascal void MIDISignOut(short refNum) = { 0x203C, 0x004C, 0x0004, 0xA800 };
pascal short MIDIWritePacket(short refNum, Ptr packet) = { 0x203C, 0x006C, 0x0004, 0xA800 };
pascal void Exp1to6Trap(Ptr inBuf, Ptr outBuf, unsigned long cnt, Ptr inState, Ptr outState, unsigned long numChannels, unsigned long whichChannel) = { 0x203C, 0x0008, 0x0010, 0xA800 };
pascal void ReadPartialResourceTrap(Handle theResource, long offset, Ptr buffer, long count) = { 0x7001, 0xA822 };

/* File Manager glue (cross-segment MacTraps in CODE 15) */
extern pascal OSErr stub_FSOpen(Str255 fileName, short vRefNum, short *refNum);
extern pascal OSErr stub_GetEOF(short refNum, long *logEOF);
extern pascal OSErr stub_FSClose(short refNum);
extern pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
extern pascal OSErr stub_SetFPos(short refNum, short posMode, long posOff);
#define FSOpen stub_FSOpen
#define GetEOF stub_GetEOF
#define FSClose stub_FSClose
#define FSRead stub_FSRead
#define SetFPos stub_SetFPos

/* MADDriver globals */
extern MADMusic gMusic;
extern MADSpec *gCurMusic;
extern Channel gChan[32];
extern short gDriverMode;
extern short gTrackVol[32];
extern short gPL;
extern short gPat;
extern short gPartitionReader;
extern short gChanVol[32];
extern short gSpeed;
extern short gTempo;
extern short gInsVol[64];
extern short gTempoDiv;
extern short gNumTracks;
extern short gOutBits;
extern Boolean gSysHeap;
extern Boolean gReading;
extern Boolean gMusicEnd;
extern Boolean gAntiAliasing;
extern short gSpeedCounter;
extern short gMixTracks;
extern long gBufSize;
extern short gBufSizeW;
extern long gFreqBase;
extern unsigned short **gFreqTable;
extern short gInsChan[64];
extern Ptr gVBLStubPtr;
extern Ptr gVolTable;
extern Ptr gIntDataPtr;
extern Ptr gIntDataPtr2;
extern Boolean gRepeatMusic;
extern Boolean gPlayMode;
extern Boolean gStereo;
extern short gPeriodTable[88][16];
extern long gTickDiv;
extern long gBufCounter;
extern long gTickCounter;
extern MyVBLTask gVBLTask;
extern short gMIDIRefNum;
extern SndChannelPtr gSndChan;
extern short gMIDIIns[32];
extern short gMIDINote[32];
extern short gMIDIVel[32];

/* External / cross-part functions */
extern void MADClearChannels(void);
extern void MADSetPeriod(Channel *ch, Boolean flag);
extern void MADDoEffect(Channel *ch);
extern void MADDoTickEffect(Channel *ch, short speed);
extern void MADDriverInitMode(short mode);
extern void Sampler16StereoInterp(void);
extern void Sampler8StereoInterp(void);
extern Cmd *GetMADCommand(short row, short track, PatHeader *pat);
extern void Sampler16Stereo(void);
extern void Sampler16Multi(void);
extern void Sampler16Mono(void);
extern void Sampler8Mono(void);
extern void Sampler8Stereo(void);
extern void Sampler8Multi(void);
extern void CloseSndChannel(void);
extern void StopDoubleBuffer(void);
extern void RestartDoubleBuffer(void);
extern void NoteTickUpdate(void);
extern void Interpolate16Stereo(Ptr buf);
extern void RemoveVBLDummy(void);
extern void KillVBLTask(void);
extern void CopyASCMono(void);
extern void CopyASCStereo(void);

/* Forward declarations within Part C */
short MADReset(void);
void KillVolTable(void);
void KillFreqTable(void);
void MIDINoteOff(short ch, short note, short vel);
void MIDINoteOn(Channel *chan, short ch, short note);
void ASCSoundEnable(void);
void ASCSoundWait(void);
void ASCSoundClear(void);
PatHeader *DecompressMAD1(PatHeader *pat);
short MADLoadMusic(short refNum, short mode, Handle rsrcH, Ptr memPtr);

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
	gSpeed = 6;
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
		if (gMusic.partition[i])
			DisposePtr((Ptr)gMusic.partition[i]);
		gMusic.partition[i] = 0L;
	}
	for (i = gCurMusic->numPat; i < 200; i++) {
		if (gMusic.partition[i])
			DebugStr("\pVBLStereo Pattern !");
	}
	if (gMusic.header)
		DisposePtr((Ptr)gMusic.header);
	gMusic.header = 0L;
	for (i = 0; i < 64; i++) {
		if (gMusic.sample[i])
			DisposePtr(gMusic.sample[i]);
		gMusic.sample[i] = 0L;
	}
	gCurMusic = 0L;
	return 0;
}

/* [30] 0x3A96 (64B) */
void MIDINoteOff(short ch, short note, short vel)
{
	unsigned char pkt[256];

	(void)ch;
	(void)vel;
	pkt[0] = 0x80;
	pkt[1] = 0x09;
	*(long *)(pkt + 2) = 0;
	pkt[6] = 0x80;
	pkt[7] = (unsigned char)(note + 47);
	pkt[8] = 0x78;
	MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}

/* [31a] 0x3AD6 (64B) */
void MIDINoteOn(Channel *chan, short ch, short note)
{
	unsigned char pkt[256];

	(void)chan;
	(void)ch;
	pkt[0] = 0x80;
	pkt[1] = 0x09;
	*(long *)(pkt + 2) = 0;
	pkt[6] = 0x90;
	pkt[7] = (unsigned char)(note + 47);
	pkt[8] = 0x78;
	MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}

/* [31b] 0x3B16 (12B) */
void KillVolTable(void)
{
	DisposePtr(gVolTable);
	gVolTable = 0L;
}

/* [32] 0x3B22 (266B) */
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
	return 0;
}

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

/* [34] 0x3C94 (58B) */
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

/* [35] 0x3CCE (66B) */
short LoadPeriodTable(void)
{
	Handle h;

	h = GetResource('BGGB', 128);
	if (h) {
		HLock(h);
		BlockMove(*h, (Ptr)gPeriodTable, 0xB00L);
		HUnlock(h);
		ReleaseResource(h);
		return 0;
	}
	return -1;
}

/* [36] 0x3D10 (240B) */
short InitFreqTable(long rate, long bufSize)
{
	long note, ft, period, freq, i;
	unsigned short *tbl;

	if (gSysHeap)
		gFreqTable = (unsigned short **)NewPtrSysClear(0x1E0CL);
	else
		gFreqTable = (unsigned short **)NewPtrClear(0x1E0CL);
	if (!gFreqTable)
		return -1;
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
	return 0;
}

/* [37] 0x3E00 (244B) */
short MADPlaySoundData(Ptr soundPtr, long size, long ch, long note, long ampBits, long loopBeg, long loopSize)
{
	Channel *c;

	if (ch < 0)
		return -1;
	if (ch >= gNumTracks)
		return -1;
	c = &gChan[ch];
	c->begPtr = soundPtr;
	c->curPtr = soundPtr;
	c->maxPtr = soundPtr + (size - 1);
	if (note == 0)
		c->note = 42;
	else
		c->note = (short)note;
	c->ins = 0;
	c->amp = 0;
	c->ampBits = (short)ampBits;
	c->fineTune = 0;
	c->periodOld = gPeriodTable[c->note][0];
	MADSetPeriod(c, true);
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
	return 0;
}

/* [38a] 0x3EF4 (632B) */
void MADReadNote(Channel *ch, Cmd *cmd)
{
	short insIdx;
	InstrData *ins;
	unsigned char b;

	if (gDriverMode == 7) {
		if (gMIDINote[ch->ID] != -1)
			MIDINoteOff(gMIDIIns[ch->ID], gMIDINote[ch->ID], gMIDIVel[ch->ID]);
		gMIDINote[ch->ID] = -1;
	}
	if (ch->samplePtr)
		return;
	b = cmd->ins;
	if (b != 0 || cmd->note != 0) {
		if (b == 0)
			cmd->ins = (unsigned char)ch->insOld;
		else
			ch->insOld = cmd->ins;
		b = cmd->ins;
		if (b != 0 && cmd->note != 0) {
			insIdx = (short)b - 1;
			ch->ins = insIdx;
			ins = &gCurMusic->fid[insIdx];
			ch->ampBits = ins->bits;
			if (cmd->cmd != 3 && cmd->cmd != 5) {
				ch->begPtr = gMusic.sample[insIdx];
				ch->curPtr = ch->begPtr;
				ch->maxPtr = ch->begPtr + ins->size;
				if (ins->loopSize > 2) {
					ch->loopBeg = ins->loopBeg;
					ch->loopSize = ins->loopSize;
					ch->maxPtr = gMusic.sample[insIdx] + ins->loopBeg + ins->loopSize;
				} else {
					ch->loopBeg = 0;
					ch->loopSize = 0;
				}
				ch->amp = 0;
				ch->vol = ins->vol;
				if (ch->vol > 64)
					ch->vol = 64;
			}
			gInsVol[insIdx] = 64;
			gInsChan[insIdx] = ch->ID;
		}
		if (cmd->note != 0) {
			if (ch->note != 0)
				ch->noteOld = ch->note;
			ch->note = cmd->note;
			ins = &gCurMusic->fid[insIdx];
			if (ins->numSamples > 0) {
				ch->fineTune = ins->fineTune;
				ch->periodOld = (short)(((long)gPeriodTable[ch->note][ch->fineTune] * (long)gTempoDiv) / (80L * (long)ins->numSamples));
				ch->loopFlag = false;
			}
		} else {
			if (ch->note != 0)
				ch->noteOld = ch->note;
			ch->note = 0;
			ch->loopBeg = 0;
			ch->loopSize = 0;
		}
		if (gDriverMode == 7) {
			MIDINoteOn(ch, ch->ID, cmd->note);
			gMIDIIns[ch->ID] = ch->ins;
			gMIDINote[ch->ID] = cmd->note;
			gMIDIVel[ch->ID] = 120;
		}
	} else {
		if (ch->note != 0)
			ch->noteOld = ch->note;
		ch->note = 0;
	}
	ch->cmd = cmd->cmd;
	ch->arg = cmd->arg;
	MADSetPeriod(ch, true);
	MADDoEffect(ch);
	if (cmd->ins != 0 && cmd->note != 0)
		gTrackVol[ch->ID] = ch->vol;
}

/* [38b] 0x416C (38B) */
void ASCSoundEnable(void)
{
	unsigned char *via;
	unsigned char *asc;

	via = *(unsigned char **)0x01D4L;
	*via |= 0x80;
	asc = *(unsigned char **)0x0CC0L;
	if (asc[0x801] == 0) {
		asc[0x801] = 1;
		asc[0x806] = 0xFF;
	}
	asc[0x802] |= 2;
}

/* [38c] 0x4192 (16B) */
void ASCSoundWait(void)
{
	unsigned char *via;

	via = *(unsigned char **)0x01D4L;
	*via |= 0x80;
	*(unsigned char *)0x027EL = 5;
}

/* [38d] 0x41A2 (22B) */
void ASCSoundClear(void)
{
	unsigned char *via;

	via = *(unsigned char **)0x01D4L;
	if (*via & 0x80) {
		*via &= ~0x80;
		*(unsigned char *)0x027EL = 5;
	}
}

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
	gMusic = music;
	gCurMusic = gMusic.header;
	MADReset();
	gReading = oldReading;
	return 0;
}

/* [40] 0x41FE (194B) */
PatHeader *DecompressMAD1(PatHeader *src)
{
	PatHeader *dst;
	unsigned char *inPtr;
	Cmd *outPtr;
	short count;
	long sz;

	sz = (long)gCurMusic->numChn * src->size * 4L + sizeof(PatHeader);
	if (gSysHeap)
		dst = (PatHeader *)NewPtrSys(sz);
	else
		dst = (PatHeader *)NewPtr(sz);
	if (!dst)
		Debugger();
	BlockMove((Ptr)src, (Ptr)dst, sizeof(PatHeader));
	inPtr = (unsigned char *)src + sizeof(PatHeader);
	outPtr = (Cmd *)((char *)dst + sizeof(PatHeader));
	count = (short)((short)gCurMusic->numChn * (short)dst->size);
	while (count != 0) {
		count--;
		switch (*inPtr) {
		case 3:
			inPtr++;
			*(short *)outPtr = *(short *)inPtr;
			*((short *)outPtr + 1) = *((short *)inPtr + 1);
			inPtr += 4;
			break;
		case 2:
			inPtr++;
			*(short *)outPtr = *(short *)inPtr;
			*((short *)outPtr + 1) = 0;
			inPtr += 2;
			break;
		case 1:
			inPtr++;
			*(short *)outPtr = 0;
			*((short *)outPtr + 1) = *(short *)inPtr;
			inPtr += 2;
			break;
		case 0:
			inPtr++;
			*(long *)outPtr = 0;
			break;
		default:
			DebugStr("\pDecompress MAD1 failed.");
			break;
		}
		outPtr++;
	}
	return dst;
}

/* [41] 0x42C0 (174B) */
PatHeader *CompressMAD1(PatHeader *src)
{
	PatHeader *dst;
	unsigned char *outPtr;
	Cmd *inPtr;
	short count;
	long bytes;

	dst = (PatHeader *)NewPtr((long)gCurMusic->numChn * src->size * 5L + sizeof(PatHeader));
	if (!dst)
		Debugger();
	BlockMove((Ptr)src, (Ptr)dst, sizeof(PatHeader));
	outPtr = (unsigned char *)dst + sizeof(PatHeader);
	inPtr = (Cmd *)((char *)src + sizeof(PatHeader));
	count = (short)((short)gCurMusic->numChn * (short)src->size);
	bytes = 0;
	while (count != 0) {
		count--;
		if (*(long *)inPtr == 0) {
			*outPtr++ = 0;
			bytes += 1;
		} else if (*(short *)inPtr == 0) {
			*outPtr++ = 1;
			*(short *)outPtr = *((short *)inPtr + 1);
			outPtr += 2;
			bytes += 3;
		} else if (*((short *)inPtr + 1) == 0) {
			*outPtr++ = 2;
			*(short *)outPtr = *(short *)inPtr;
			outPtr += 2;
			bytes += 3;
		} else {
			*outPtr++ = 3;
			*(long *)outPtr = *(long *)inPtr;
			outPtr += 4;
			bytes += 5;
		}
		inPtr++;
	}
	dst->patBytes = bytes;
	SetPtrSize((Ptr)dst, bytes + sizeof(PatHeader));
	return dst;
}

/* [42] 0x436E (110B) */
Ptr MACEExpand(Ptr src, long *sizePtr)
{
	Ptr outState, inState, dst;

	outState = NewPtrClear(128);
	inState = NewPtrClear(128);
	dst = NewPtr((*sizePtr) * 6L);
	if (!dst)
		DebugStr("\pMusicDriver needs more memory");
	Exp1to6Trap(src, dst, *sizePtr, inState, outState, 1, 1);
	DisposePtr(src);
	src = dst;
	DisposePtr(inState);
	DisposePtr(outState);
	return src;
}

/* [43] 0x43DC (12B) */
long MADIdentity(long val)
{
	char unused[16];

	(void)unused;
	return val;
}

/* [44a] 0x43E8 (804B) */
short MADLoadMusic(short refNum, short mode, Handle rsrcH, Ptr memPtr)
{
	long inOutCount;
	PatHeader tmpPat;
	long offset;
	short i, j;
	Boolean isMADF;
	long sig;
	PatHeader *unpacked;

	sig = 0;
	isMADF = false;
	inOutCount = sizeof(MADSpec);
	if (gSysHeap)
		gMusic.header = (MADSpec *)NewPtrSys(inOutCount);
	else
		gMusic.header = (MADSpec *)NewPtr(inOutCount);
	if (!gMusic.header)
		DebugStr("\pMemory Prob3");

	switch (mode) {
	case 2:
		offset = 0;
		ReadPartialResourceTrap(rsrcH, 0, (Ptr)gMusic.header, inOutCount);
		offset += inOutCount;
		break;
	case 3:
		offset = 0;
		BlockMove(memPtr, (Ptr)gMusic.header, inOutCount);
		offset += inOutCount;
		break;
	case 1:
		sig = FSRead(refNum, &inOutCount, (Ptr)gMusic.header);
		break;
	}

	gCurMusic = gMusic.header;
	sig = gCurMusic->MAD;
	if (sig == 'MADF')
		isMADF = true;
	else if (sig == 'MADG')
		isMADF = false;
	else
		return -3;

	for (i = gCurMusic->numPat; i < 200; i++)
		gMusic.partition[i] = 0L;

	for (i = 0; i < gCurMusic->numPat; i++) {
		if (!isMADF) {
			inOutCount = sizeof(PatHeader);
			switch (mode) {
			case 2:
				ReadPartialResourceTrap(rsrcH, offset, (Ptr)&tmpPat, inOutCount);
				break;
			case 3:
				BlockMove(memPtr + offset, (Ptr)&tmpPat, inOutCount);
				break;
			case 1:
				sig = FSRead(refNum, &inOutCount, (Ptr)&tmpPat);
				sig = SetFPos(refNum, fsFromMark, -(long)sizeof(PatHeader));
				break;
			}
		} else {
			tmpPat.size = 64;
		}
		if (tmpPat.compMode == 'MAD1')
			inOutCount = tmpPat.patBytes + sizeof(PatHeader);
		else
			inOutCount = (long)gCurMusic->numChn * tmpPat.size * 4L + sizeof(PatHeader);

		if (gSysHeap)
			gMusic.partition[i] = (PatHeader *)NewPtrSys(inOutCount);
		else
			gMusic.partition[i] = (PatHeader *)NewPtr(inOutCount);
		if (!gMusic.partition[i])
			DebugStr("\pMemory Prob1");

		if (isMADF) {
			gMusic.partition[i] = (PatHeader *)((char *)gMusic.partition[i] + sizeof(PatHeader));
			inOutCount -= sizeof(PatHeader);
		}
		switch (mode) {
		case 2:
			ReadPartialResourceTrap(rsrcH, offset, (Ptr)gMusic.partition[i], inOutCount);
			offset += inOutCount;
			break;
		case 3:
			BlockMove(memPtr + offset, (Ptr)gMusic.partition[i], inOutCount);
			offset += inOutCount;
			break;
		case 1:
			sig = FSRead(refNum, &inOutCount, (Ptr)gMusic.partition[i]);
			break;
		}
		if (isMADF) {
			gMusic.partition[i] = (PatHeader *)((char *)gMusic.partition[i] - sizeof(PatHeader));
			gMusic.partition[i]->size = 64;
			gMusic.partition[i]->compMode = 'NONE';
			for (j = 0; j < 20; j++)
				gMusic.partition[i]->name[j] = 0;
			gMusic.partition[i]->unused2 = 0;
		}
		if (gMusic.partition[i]->compMode == 'MAD1') {
			unpacked = DecompressMAD1(gMusic.partition[i]);
			DisposePtr((Ptr)gMusic.partition[i]);
			gMusic.partition[i] = unpacked;
		}
	}

	for (i = 0; i < 64; i++) {
		long sSize = gCurMusic->fid[i].size;
		if (sSize > 0) {
			inOutCount = sSize;
			if (gSysHeap)
				gMusic.sample[i] = NewPtrSys(inOutCount);
			else
				gMusic.sample[i] = NewPtr(inOutCount);
			if (!gMusic.sample[i])
				DebugStr("\pMemory Prob1");
			switch (mode) {
			case 2:
				ReadPartialResourceTrap(rsrcH, offset, gMusic.sample[i], inOutCount);
				offset += inOutCount;
				break;
			case 3:
				BlockMove(memPtr + offset, gMusic.sample[i], inOutCount);
				offset += inOutCount;
				break;
			case 1:
				sig = FSRead(refNum, &inOutCount, gMusic.sample[i]);
				break;
			}
			if (gCurMusic->fid[i].amp != 0) {
			}
		} else {
			gMusic.sample[i] = 0L;
		}
	}
	gCurMusic->MAD = 'MADG';
	MADClearChannels();
	return 0;
}

/* [44b] 0x470C (10B) */
void AWACReset(void)
{
	*(unsigned char *)0x50F14010L |= 1;
}

/* [45] 0x4716 (192B) */
void AWACInterrupt(void)
{
	Ptr savedPtr;
	Ptr dmaPtr;
	Boolean ready;
	long off;

	savedPtr = 0L;
	ready = false;
	if ((*(unsigned char *)0x50F14018L) & 0x40) {
		off = 0x10000L;
		*(unsigned char *)0x50F14018L |= 0x40;
		dmaPtr = (Ptr)(0x61000000L + off);
		ready = true;
	}
	if ((*(signed char *)0x50F14018L) < 0) {
		off = 0x12000L;
		*(unsigned char *)0x50F14018L |= 0x80;
		dmaPtr = (Ptr)(0x61000000L + off);
		ready = true;
	}
	if ((*(unsigned char *)0x50F14018L) & 0x20) {
		*(unsigned char *)0x50F14018L |= 0x20;
		*(unsigned char *)0x50F14010L |= 1;
		return;
	}
	if (ready) {
		savedPtr = gIntDataPtr;
		gIntDataPtr = dmaPtr;
		*(unsigned char *)0x50F14018L &= 0xF1;
		Sampler16Stereo();
		if (gAntiAliasing) {
			Interpolate16Stereo(gIntDataPtr);
			Interpolate16Stereo(gIntDataPtr + 2);
		}
		*(unsigned char *)0x50F14018L |= 0x0E;
		gIntDataPtr2 = gIntDataPtr;
		gIntDataPtr = savedPtr;
		NoteTickUpdate();
	}
}

/* [46] 0x47D6 (92B) */
void VBLSoundProc(void)
{
	MyVBLTask *vbl;
	long oldA5;

	asm {
		move.l a0, vbl
	}
	{
		long newA5 = vbl->savedA5;
		asm {
			move.l newA5, d0
			exg d0, a5
			move.l d0, oldA5
		}
	}
	vbl->task.vblCount = 1;
	NoteTickUpdate();
	ASCSoundEnable();
	switch (gDriverMode) {
	case 2:
		Sampler8Stereo();
		ASCSoundWait();
		CopyASCStereo();
		ASCSoundClear();
		break;
	case 1:
		Sampler8Mono();
		ASCSoundWait();
		CopyASCMono();
		ASCSoundClear();
		break;
	}
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
}

/* [47] 0x4832 (428B) */
Boolean MADDirectSave(Ptr buf, short mode, short bits)
{
	short i;
	Ptr savedPtr;

	while (gBufCounter + gBufSize / 2 > gTickCounter) {
		gSpeedCounter++;
		if (gSpeedCounter >= gSpeed) {
			gSpeedCounter = 0;
			for (i = 0; i < gCurMusic->numChn; i++)
				MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMusic.partition[gPat]));
			gPartitionReader++;
			if (gPartitionReader >= gMusic.partition[gPat]->size) {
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
