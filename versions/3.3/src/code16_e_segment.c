/*
 * Realmz 3.3 CODE 16 Part E (functions 74..90, 0x57B2..0x6A0B)
 * MADLibrary / PlayerPRO Sound Manager double-buffer driver,
 * audio interpolation, sequencer tick update, and MOD <-> MAD converters.
 */

#include <Memory.h>
#include <Files.h>
#include <Sound.h>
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
	char name[22];
	unsigned short length;
	unsigned char fineTune;
	unsigned char vol;
	unsigned short loopBeg;
	unsigned short loopSize;
} MODSample;

typedef struct {
	char name[20];
	MODSample fid[31];
	unsigned char numPointers;
	unsigned char restart;
	unsigned char oPointers[128];
	OSType sig;
} MODFile;

typedef struct {
	unsigned char b[4];
} MODCmd;

/* Inline SoundDispatch traps */
pascal OSErr SndManagerStatusTrap(short theLength, Ptr theStatus) = { 0x203C, 0x0014, 0x0008, 0xA800 };
pascal OSErr SndPlayDoubleBufferTrap(SndChannelPtr chan, SndDoubleBufferHeaderPtr theParams) = { 0x203C, 0x0020, 0x0008, 0xA800 };

/* Cross-segment MacTraps glue (CODE 15) */
extern pascal OSErr stub_FSOpen(Str255 fileName, short vRefNum, short *refNum);
extern pascal OSErr stub_GetEOF(short refNum, long *logEOF);
extern pascal OSErr stub_FSClose(short refNum);
extern pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
extern pascal long stub_GetPtrSize(Ptr p);
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define FSOpen stub_FSOpen
#define GetEOF stub_GetEOF
#define FSClose stub_FSClose
#define FSRead stub_FSRead
#define GetPtrSize stub_GetPtrSize
#define NumToString stub_NumToString

/* Globals */
extern MADMusic gMusic;
extern MADSpec *gCurMusic;
extern Channel gChan[32];
extern short gDriverMode;
extern short gPL;
extern short gPat;
extern short gPartitionReader;
extern short gSpeed;
extern short gTempo;
extern short gTempoDiv;
extern short gNumTracks;
extern Boolean gReading;
extern Boolean gMusicEnd;
extern Boolean gAntiAliasing;
extern short gSpeedCounter;
extern long gBufSize;
extern short gBufSizeW;
extern Ptr gIntDataPtr;
extern Ptr gIntDataPtr2;
extern Boolean gRepeatMusic;
extern Boolean gPlayMode;
extern short gPeriodTable[88][16];
extern long gTickDiv;
extern long gBufCounter;
extern long gTickCounter;
extern SndDoubleBufferHeader gDBHeader;
extern SndChannelPtr gSndChanDB;

/* External / cross-part functions */
extern void MADClearChannels(void);
extern void MADSetPeriod(Channel *ch, Boolean flag);
extern void MADDoTickEffect(Channel *ch, short speed);
extern void MADReadNote(Channel *ch, Cmd *cmd);
extern Cmd *GetMADCommand(short row, short track, PatHeader *pat);
extern void Sampler16Stereo(void);
extern void Sampler16StereoInterp(void);
extern void Sampler8StereoInterp(void);
extern void Sampler8Stereo(void);
extern void Sampler8Mono(void);

/* Forward declarations */
short StartDoubleBuffer(SndChannelPtr ch);
pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf);
short ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst);

/* [74] 0x57B2 (38B) */
SndChannelPtr CreateSndChannel(long init)
{
	SndChannelPtr ch;
	OSErr err;

	ch = 0L;
	err = SndNewChannel(&ch, sampledSynth, init, 0L);
	(void)err;
	return ch;
}

/* [75] 0x57D8 (58B) */
short CloseSndChannel(void)
{
	short i;
	OSErr err;

	err = SndDisposeChannel(gSndChanDB, true);
	(void)err;
	gSndChanDB = 0L;
	gDBHeader.dbhDoubleBack = 0L;
	for (i = 0; i <= 1; i++) {
		DisposePtr((Ptr)gDBHeader.dbhBufferPtr[i]);
		gDBHeader.dbhBufferPtr[i] = 0L;
	}
	return 0;
}

/* [76] 0x5812 (54B) */
short OpenSndChannel(long init)
{
	short err;

	err = 0;
	gSndChanDB = 0L;
	gSndChanDB = CreateSndChannel(init);
	if (!gSndChanDB)
		return -1;
	err = StartDoubleBuffer(gSndChanDB);
	return err;
}

/* [77] 0x5848 (34B) */
short GetSoundHeaderLen(void)
{
	short status[3];
	OSErr err;

	err = SndManagerStatusTrap(6, (Ptr)status);
	(void)err;
	return status[2];
}

/* [78] 0x586A (266B) */
short StartDoubleBuffer(SndChannelPtr ch)
{
	short i, err;
	SndDoubleBufferPtr db;
	long curA5;

	i = 0;
	gDBHeader.dbhCompressionID = 0;
	gDBHeader.dbhPacketSize = 0;
	gDBHeader.dbhDoubleBack = (ProcPtr)MyDoubleBackProc;
	for (i = 0; i <= 1; i++) {
		switch (gDriverMode) {
		case 3:
			gDBHeader.dbhSampleRate = 0x56EE8BA3L;
			gDBHeader.dbhSampleSize = 8;
			gDBHeader.dbhNumChannels = 1;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize + 0x26);
			break;
		case 4:
		case 10:
			gDBHeader.dbhSampleRate = 0x56EE8BA3L;
			gDBHeader.dbhSampleSize = 8;
			gDBHeader.dbhNumChannels = 2;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 2 + 0x26);
			break;
		case 5:
		case 9:
			gDBHeader.dbhSampleRate = 0xAC440000L;
			gDBHeader.dbhSampleSize = 16;
			gDBHeader.dbhNumChannels = 2;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 8 + 0x26);
			break;
		}
		if (!db)
			return *(short *)0x0220L;
		db->dbNumFrames = 0;
		db->dbFlags = 0;
		asm {
			move.l a5, curA5
		}
		db->dbUserInfo[0] = curA5;
		MyDoubleBackProc(ch, db);
		gDBHeader.dbhBufferPtr[i] = db;
	}
	err = SndPlayDoubleBufferTrap(ch, &gDBHeader);
	if (err)
		DebugStr("\pError in SndPlayDoubleBuffer");
	return err;
}

/* [79] 0x5974 (60B) */
void StopDoubleBuffer(void)
{
	SndCommand cmd;

	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0;
	SndDoImmediate(gSndChanDB, &cmd);
	cmd.cmd = flushCmd;
	cmd.param1 = 0;
	cmd.param2 = 0;
	SndDoImmediate(gSndChanDB, &cmd);
}

/* [80] 0x59B0 (54B) */
void RestartDoubleBuffer(void)
{
	OSErr err;

	MyDoubleBackProc(gSndChanDB, gDBHeader.dbhBufferPtr[0]);
	MyDoubleBackProc(gSndChanDB, gDBHeader.dbhBufferPtr[1]);
	err = SndPlayDoubleBufferTrap(gSndChanDB, &gDBHeader);
	(void)err;
}

/* [81] 0x59E6 (336B) */
void NoteTickUpdate(void)
{
	short i;

	while (gBufCounter + gBufSize / 2 > gTickCounter) {
		gSpeedCounter++;
		if (gSpeedCounter >= gSpeed) {
			gSpeedCounter = 0;
			if (gReading) {
				for (i = 0; i < gCurMusic->numChn; i++) {
					MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMusic.partition[gPat]));
					MADSetPeriod(&gChan[i], true);
				}
				gPartitionReader++;
				if (gPartitionReader >= gMusic.partition[gPat]->size) {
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

/* [82] 0x5B36 (54B) */
void Interpolate8Mono(unsigned char *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (unsigned char)(((short)*buf - (short)buf[1]) >> 1);
		buf++;
	}
}

/* [83] 0x5B6C (54B) */
void Interpolate8Stereo(unsigned char *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (unsigned char)(((short)*buf - (short)buf[2]) >> 1);
		buf += 2;
	}
}

/* [84] 0x5BA2 (48B) */
void Interpolate16Stereo(short *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (*buf - buf[2]) >> 1;
		buf += 2;
	}
}

/* [85a] 0x5BD2 (262B) */
pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf)
{
	long oldA5, newA5;
	Ptr savedPtr;

	(void)ch;
	newA5 = buf->dbUserInfo[0];
	asm {
		move.l newA5, d0
		exg d0, a5
		move.l d0, oldA5
	}
	NoteTickUpdate();
	savedPtr = gIntDataPtr;
	gIntDataPtr = (Ptr)&buf->dbSoundData[0];
	switch (gDriverMode) {
	case 5:
		Sampler16Stereo();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		break;
	case 9:
		Sampler16StereoInterp();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		break;
	case 10:
		Sampler8StereoInterp();
		if (gAntiAliasing) {
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[0]);
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[1]);
		}
		break;
	case 4:
		Sampler8Stereo();
		if (gAntiAliasing) {
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[0]);
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[1]);
		}
		break;
	case 3:
		Sampler8Mono();
		if (gAntiAliasing)
			Interpolate8Mono((unsigned char *)&buf->dbSoundData[0]);
		break;
	}
	gIntDataPtr = savedPtr;
	gIntDataPtr2 = (Ptr)&buf->dbSoundData[0];
	buf->dbNumFrames = gBufSize;
	buf->dbFlags |= dbBufferReady;
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
}

/* [85b] 0x5CD8 (968B) */
void TestMODFormat(OSType sig, short *numIns, long *patSize, short *numChn, Ptr modPtr)
{
	*numIns = 31;
	switch (sig) {
	case 'M.K.':
	case 'M!K!':
	case 'FLT4':
		*patSize = 0x400;
		*numChn = 4;
		break;
	case '5CHN':
		*patSize = 0x500;
		*numChn = 5;
		break;
	case '6CHN':
		*patSize = 0x600;
		*numChn = 6;
		break;
	case '7CHN':
		*patSize = 0x700;
		*numChn = 7;
		break;
	case '8CHN':
		*patSize = 0x800;
		*numChn = 8;
		break;
	case '9CHN':
		*patSize = 0x900;
		*numChn = 9;
		break;
	case '10CH':
		*patSize = 0xA00;
		*numChn = 10;
		break;
	case '11CH':
		*patSize = 0xB00;
		*numChn = 11;
		break;
	case '12CH':
		*patSize = 0xC00;
		*numChn = 12;
		break;
	case '13CH':
		*patSize = 0xD00;
		*numChn = 13;
		break;
	case '14CH':
		*patSize = 0xE00;
		*numChn = 14;
		break;
	case '15CH':
		*patSize = 0xF00;
		*numChn = 15;
		break;
	case '16CH':
		*patSize = 0x1000;
		*numChn = 16;
		break;
	case '17CH':
		*patSize = 0x1100;
		*numChn = 17;
		break;
	case '18CH':
		*patSize = 0x1200;
		*numChn = 18;
		break;
	case '19CH':
		*patSize = 0x1300;
		*numChn = 19;
		break;
	case '20CH':
		*patSize = 0x1400;
		*numChn = 20;
		break;
	case '21CH':
		*patSize = 0x1500;
		*numChn = 21;
		break;
	case '22CH':
		*patSize = 0x1600;
		*numChn = 22;
		break;
	case '23CH':
		*patSize = 0x1700;
		*numChn = 23;
		break;
	case '24CH':
		*patSize = 0x1800;
		*numChn = 24;
		break;
	case '25CH':
		*patSize = 0x1900;
		*numChn = 25;
		break;
	case '26CH':
		*patSize = 0x1A00;
		*numChn = 26;
		break;
	case '27CH':
		*patSize = 0x1B00;
		*numChn = 27;
		break;
	case '28CH':
		*patSize = 0x1C00;
		*numChn = 28;
		break;
	case '29CH':
		*patSize = 0x1D00;
		*numChn = 29;
		break;
	case '30CH':
		*patSize = 0x1E00;
		*numChn = 30;
		break;
	case '31CH':
		*patSize = 0x1F00;
		*numChn = 31;
		break;
	case '32CH':
		*patSize = 0x2000;
		*numChn = 32;
		break;
	default:
		{
			Boolean ok = true;
			long totalLen = 0;
			long i;
			MODSample *s;

			*patSize = 0x400;
			*numChn = 4;
			for (i = 0; i < 15; i++) {
				unsigned short len, lim;
				s = (MODSample *)(modPtr + 20 + i * 30);
				len = s->length;
				lim = len + 2;
				if (s->loopBeg > lim)
					ok = false;
				if (s->loopSize > lim)
					ok = false;
				if (s->vol > 64)
					ok = false;
				totalLen += len;
			}
			if (totalLen == 0)
				ok = false;
			if (ok)
				*numIns = 15;
			else
				*numIns = 0;
		}
		break;
	}
}

/* [86] 0x60A0 (50B) */
short FindNoteFromPeriod(short period)
{
	short i;

	for (i = 1; i < 85; i++) {
		if (period >= gPeriodTable[i][0])
			return i;
	}
	return 0;
}

/* [87] 0x60D2 (106B) */
void LoadMODFile(Str255 fName, short vRefNum)
{
	short refNum;
	long eof;
	Ptr buf;
	OSErr err;
	MADMusic tmp;

	err = FSOpen(fName, vRefNum, &refNum);
	GetEOF(refNum, &eof);
	buf = NewPtr(eof);
	err = FSRead(refNum, &eof, buf);
	FSClose(refNum);
	ConvertMODToMAD(buf, eof, &tmp);
	DisposePtr(buf);
	(void)err;
}

/* [88] 0x613C (68B) */
MODCmd *GetMODCommandPtr(short row, short track, short pat, short numChn, Ptr patBase)
{
	Ptr p;

	p = patBase + (long)pat * 64L * (long)numChn * 4L + (long)row * (long)numChn * 4L;
	return (MODCmd *)(p + (long)track * 4L);
}

/* [89] 0x6180 (1260B) */
short ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst)
{
	short numIns, numChn, maxPat, i, j, k;
	long patSize, off;
	Ptr modEnd, patBase;
	Ptr samplePtrs[64];
	MODFile *mod;
	MODFile *modAdj;
	Cmd *cmdOut;
	MODCmd *mc;
	Ptr patEnd;

	mod = (MODFile *)modPtr;
	modEnd = modPtr + modSize;
	TestMODFormat(mod->sig, &numIns, &patSize, &numChn, modPtr);
	if (numIns == 0)
		return -888;
	if (numIns == 15) {
		modAdj = (MODFile *)(modPtr - 0x1E0);
		patBase = (Ptr)modAdj + 0x438;
		maxPat = 0;
		for (i = 0; i < 64; i++) {
			if (modAdj->oPointers[i] > 128)
				modAdj->oPointers[i] = 0;
			if (modAdj->oPointers[i] >= maxPat)
				maxPat = modAdj->oPointers[i];
		}
		maxPat++;
		off = (long)maxPat * patSize + 0x258;
	} else {
		modAdj = mod;
		patBase = (Ptr)modAdj + 0x43C;
		maxPat = 0;
		for (i = 0; i < 128; i++) {
			if (modAdj->oPointers[i] > 128)
				modAdj->oPointers[i] = 0;
			if (modAdj->oPointers[i] >= maxPat)
				maxPat = modAdj->oPointers[i];
		}
		maxPat++;
		off = (long)maxPat * patSize + 0x43C;
	}

	for (i = 0; i < numIns; i++) {
		long lenW, lenB;
		MODSample *ms = &mod->fid[i];

		samplePtrs[i] = modPtr + off;
		lenW = ms->length;
		lenB = lenW * 2;
		if (samplePtrs[i] + lenB > modEnd) {
			ms->length = (unsigned short)(modEnd - samplePtrs[i]);
			ms->length = (unsigned short)((long)ms->length / 2);
			lenW = ms->length;
			lenB = lenW * 2;
		}
		off += lenB;
		if (ms->loopSize > 2 && lenB > 0) {
			if ((long)ms->loopBeg + (long)ms->loopSize > lenW) {
				ms->loopSize = ms->length - ms->loopBeg;
				if ((long)ms->loopBeg + (long)ms->loopSize > (long)ms->length) {
					ms->loopBeg = 0;
					ms->loopSize = 0;
				}
			}
		} else {
			ms->loopBeg = 0;
			ms->loopSize = 0;
		}
	}

	dst->header = (MADSpec *)NewPtrClear(sizeof(MADSpec));
	if (!dst->header)
		DebugStr("\pHeader: I NEED MEMORY !!! NOW !");
	dst->header->MAD = 'MADG';
	for (i = 0; i < 22; i++)
		dst->header->name[i] = mod->name[i];
	dst->header->numPat = (unsigned char)maxPat;
	dst->header->numPointers = modAdj->numPointers;
	for (i = 0; i < 128; i++)
		dst->header->oPointers[i] = modAdj->oPointers[i];
	dst->header->numChn = (unsigned char)numChn;

	for (i = 0; i < numIns; i++) {
		MODSample *ms = &mod->fid[i];
		InstrData *id = &dst->header->fid[i];

		for (j = 0; j < 22; j++)
			id->name[j] = ms->name[j];
		id->size = (long)ms->length * 2;
		id->fineTune = ms->fineTune;
		id->vol = ms->vol;
		id->numSamples = 1;
		id->bits = 8;
		id->loopBeg = (long)ms->loopBeg * 2;
		id->loopSize = (long)ms->loopSize * 2;
		if (id->size > 0) {
			dst->sample[i] = NewPtr(id->size);
			if (!dst->sample[i])
				DebugStr("\pInstruments: I NEED MEMORY !!! NOW !");
			BlockMove(samplePtrs[i], dst->sample[i], id->size);
		} else {
			dst->sample[i] = 0L;
		}
	}
	for (i = numIns; i < 64; i++) {
		dst->sample[i] = 0L;
		dst->header->fid[i].vol = 64;
		dst->header->fid[i].numSamples = 1;
		dst->header->fid[i].bits = 8;
	}

	for (i = 0; i < dst->header->numPat; i++) {
		long pSz = (long)dst->header->numChn * 64L * 4L + sizeof(PatHeader);
		dst->partition[i] = (PatHeader *)NewPtrClear(pSz);
		if (!dst->partition[i])
			DebugStr("\p!Patterns: I NEED MEMORY !!! NOW !");
		dst->partition[i]->size = 64;
		dst->partition[i]->compMode = 'NONE';
		for (j = 0; j < 20; j++)
			dst->partition[i]->name[j] = 0;
		dst->partition[i]->patBytes = 0;
		dst->partition[i]->unused2 = 0;
		patEnd = (Ptr)dst->partition[i] + pSz;
		for (j = 0; j < 64; j++) {
			for (k = 0; k < dst->header->numChn; k++) {
				short period;
				cmdOut = GetMADCommand(j, k, dst->partition[i]);
				if ((Ptr)cmdOut + 4 > patEnd)
					DebugStr("\pConversion ERROR");
				mc = GetMODCommandPtr(j, k, i, dst->header->numChn, patBase);
				cmdOut->ins = (unsigned char)(((mc->b[0] & 0xF0)) + ((mc->b[2] >> 4) & 0x0F));
				period = (short)(((short)(mc->b[0] & 0x0F) << 8) | mc->b[1]);
				cmdOut->note = (unsigned char)FindNoteFromPeriod(period);
				cmdOut->cmd = (unsigned char)(mc->b[2] & 0x0F);
				cmdOut->arg = mc->b[3];
			}
		}
	}
	for (i = dst->header->numPat; i < 200; i++)
		dst->partition[i] = 0L;
	return 0;
}

/* [90] 0x666C (928B) */
Ptr ConvertMADToMOD(MADMusic *src)
{
	static short kPeriods[65] = {
		0,
		1712, 1616, 1525, 1440, 1357, 1281, 1209, 1141, 1077, 1017, 961, 907,
		856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453,
		428, 404, 381, 360, 339, 320, 302, 285, 269, 254, 240, 226,
		214, 202, 190, 180, 170, 160, 151, 143, 135, 127, 120, 113,
		107, 101, 95, 90, 85, 80, 76, 71, 67, 64, 60, 57,
		0, 0, 0, 0
	};
	short periods[65];
	short numIns, i, j, k;
	long totalSize, sampleTotal, patBytes;
	Ptr samplePtrs[64];
	MODFile *mod;
	Ptr modEnd;
	Boolean foundMax;
	Str255 numStr;
	char sigBuf[4];

	BlockMove((Ptr)kPeriods, (Ptr)periods, sizeof(periods));
	numIns = 31;
	totalSize = (long)src->header->numChn * (long)src->header->numPat * 256L + sizeof(MADSpec);
	sampleTotal = 0;
	for (i = 0; i < numIns; i++) {
		long sLen;
		samplePtrs[i] = src->sample[i];
		sLen = src->header->fid[i].size;
		totalSize += sLen;
		sampleTotal += sLen;
	}
	mod = (MODFile *)NewPtr((long)src->header->numChn * 64L * (long)src->header->numPat * 4L + sampleTotal + 0x43C);
	mod->sig = 'M.K.';
	if (src->header->numChn > 4) {
		NumToString((long)src->header->numChn, numStr);
		if (numStr[0] == 2) {
			sigBuf[0] = (char)numStr[1];
			sigBuf[1] = (char)numStr[2];
			sigBuf[2] = 'C';
			sigBuf[3] = 'H';
		} else if (numStr[0] == 1) {
			sigBuf[0] = (char)numStr[1];
			sigBuf[1] = 'C';
			sigBuf[2] = 'H';
			sigBuf[3] = 'N';
		} else {
			DebugStr("\pYaouauyua o!");
		}
		mod->sig = *(OSType *)sigBuf;
	}
	modEnd = (Ptr)mod + GetPtrSize((Ptr)mod);
	for (i = 0; i < 20; i++)
		mod->name[i] = src->header->name[i];
	foundMax = false;
	mod->numPointers = src->header->numPointers;
	for (i = 0; i < 128; i++) {
		mod->oPointers[i] = src->header->oPointers[i];
		if (mod->oPointers[i] == src->header->numPat - 1)
			foundMax = true;
	}
	if (!foundMax)
		mod->oPointers[mod->numPointers + 1] = src->header->numPat - 1;

	for (i = 0; i < numIns; i++) {
		MODSample *ms = &mod->fid[i];
		InstrData *id = &src->header->fid[i];

		for (j = 0; j < 22; j++)
			ms->name[j] = id->name[j];
		if (id->size / 2 > 0xFFFFL)
			ms->length = 0xFFFF;
		else
			ms->length = (unsigned short)(id->size / 2);
		ms->fineTune = id->fineTune;
		ms->vol = id->vol;
		ms->loopBeg = (unsigned short)(id->loopBeg / 2);
		ms->loopSize = (unsigned short)(id->loopSize / 2);
	}

	sampleTotal = 0;
	patBytes = (long)src->header->numPat * 256L * (long)src->header->numChn + 0x43C;
	for (i = 0; i < numIns; i++) {
		Ptr dstS = (Ptr)mod + patBytes + sampleTotal;
		long lenB = (long)mod->fid[i].length * 2;
		if (dstS + lenB <= modEnd)
			BlockMove(samplePtrs[i], dstS, lenB);
		else
			DebugStr("\pInstrument Error");
		sampleTotal += lenB;
	}

	for (i = 0; i < src->header->numPat; i++) {
		for (j = 0; j < 64; j++) {
			for (k = 0; k < src->header->numChn; k++) {
				Cmd *c = GetMADCommand(j, k, src->partition[i]);
				MODCmd *mc = GetMODCommandPtr(j, k, i, src->header->numChn, (Ptr)mod + 0x43C);
				short per;

				if ((Ptr)mc > modEnd)
					DebugStr("\pCommand Error");
				per = (c->note > 0) ? periods[c->note - 1] : 0;
				mc->b[0] = (unsigned char)((c->ins & 0xF0) | ((per >> 8) & 0x0F));
				mc->b[1] = (unsigned char)(per & 0xFF);
				mc->b[2] = (unsigned char)(((c->ins & 0x0F) << 4) | (c->cmd & 0x0F));
				mc->b[3] = c->arg;
			}
		}
	}
	return (Ptr)mod;
}
