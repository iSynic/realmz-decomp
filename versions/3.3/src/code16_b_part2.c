/*
 * Realmz 3.3 CODE 16 Part B2 (Segment 16, Functions 12..22)
 *
 * Functions:
 *  12: SampleInt8Stereo16  (0xA0102914,  386 B)
 *  13: SampleInt16Stereo16 (0xA0102A96,  390 B)
 *  14: SampleStereo16      (0xA0102C1C,   50 B)
 *  15: DirectSaveStereo16  (0xA0102C4E,  102 B)
 *  16: SampleInt8Stereo8   (0xA0102CB4,  374 B)
 *  17: SampleInt16Stereo8  (0xA0102E2A,  386 B)
 *  18: SampleStereo8       (0xA0102FAC,   50 B)
 *  19: DirectSaveStereo8   (0xA0102FDE,   80 B)
 *  20: GetMADCommand       (0xA010302E,   64 B)
 *  21: CleanDriver         (0xA010306E,  182 B)
 *  22: RInitMusic          (0xA0103124, 1670 B)
 */

typedef Ptr SndChannelPtr;
pascal OSErr SndNewChannel(SndChannelPtr *chan, short synth, long init, Ptr userRoutine)
	= 0xA807;

typedef struct {
	unsigned char *maxPtr;  /* +0x00 */
	unsigned char *curPtr;  /* +0x04 */
	long pad08;             /* +0x08 */
	long loopBeg;           /* +0x0C */
	long loopSize;          /* +0x10 */
	short ins;              /* +0x14 */
	short prevIns;          /* +0x16 */
	short fineTune;         /* +0x18 */
	short note;             /* +0x1A */
	short noteOld;          /* +0x1C */
	short periodOld;        /* +0x1E */
	short period;           /* +0x20 */
	short vibPeriod;        /* +0x22 */
	short vol;              /* +0x24 */
	short cmd;              /* +0x26 */
	unsigned char arg;      /* +0x28 */
	char pad29;             /* +0x29 */
	short arp[3];           /* +0x2A */
	short arpindex;         /* +0x30 */
	short viboffset;        /* +0x32 */
	short vibdepth;         /* +0x34 */
	short slide;            /* +0x36 */
	short pitchgoal;        /* +0x38 */
	short pitchrate;        /* +0x3A */
	short pitchrateOld;     /* +0x3C */
	short volcmd;           /* +0x3E */
	short vibrato;          /* +0x40 */
	short vibOld;           /* +0x42 */
	short pad44;            /* +0x44 */
	short ID;               /* +0x46 */
	short amp;              /* +0x48 */
	long curSample;         /* +0x4A */
	char pad4e;             /* +0x4E */
	char pad4f;             /* +0x4F */
} Channel;

typedef struct {
	long size;
	char pad[0x20];
	long Cmds[1];
} PatData;

typedef struct {
	long type;
	short count;
	char pad[0x116];
} SndOutParams;

pascal OSErr SndOpenOutput(long sig, short id, long *ref, SndOutParams *params)
	= { 0x203C, 0x001C, 0x0004, 0xA800 };

extern short **NoteTable[10];
extern Channel chan[32];
extern short gMode;
extern short gSpeed;
extern short gTempo;
extern unsigned char gTrackVol[32];
extern short gTrackPan[32];
extern short gMasterVol1;
extern short gMasterVol2;
extern short gNumTracks;
extern short gBits;
extern char gUseSysHeap;
extern char gPlaying;
extern char gEndReached;
extern char gAutoRepeat;
extern char gLoopMusic;
extern char gUseFilter;
extern char gStereo;
extern short gCurTrackCount;
extern long gBufSize;
extern long gSampleRateDiv;
extern long gBaseOffset;
extern Ptr gVolTable;
extern Ptr gMixOutBuf;
extern Ptr gMixOutBuf2;
extern long gSndRateFixed;
extern long gBufBytes;
extern long gCurTick;
extern long gMaxTick;
extern SndChannelPtr gSndChan;
extern long gSndOutRef;
extern long *gMixBuf16;
extern short *gMixBuf8;
extern unsigned char *gClipTab;

extern void InitMixBuf(short mode);
extern short CheckSoundManager(void);
extern short CreateVolumeTable(long tracks, long bits, Boolean stereo);
extern short CreateNoteTable(long rate, long bufSize);
extern void InstallDBRoutine(void);
extern void InitCase8(void);
extern short InitDirectSound(long flags);

/************* SampleInt8Stereo16 (CODE 16 + 0x2914, 386 B) ******************/
void SampleInt8Stereo16(Channel *ch, long *buf)
{
	long pan;
	unsigned char *cur, *maxp;
	short *ntab;
	short *vtabL, *vtabR;
	short i;
	short v;

	pan = gTrackPan[ch->ID];
	cur = ch->curPtr;
	maxp = ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vtabL = (short *)(gVolTable + ((pan * (short)(gTrackVol[ch->ID] * ch->vol)) / 8000L) * 512L);
		vtabR = (short *)(gVolTable + (((100L - pan) * (short)(gTrackVol[ch->ID] * ch->vol)) / 8000L) * 512L);

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = cur + *ntab;
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodOld) / gSampleRateDiv);
			while (--i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->curSample = 0;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= ch->maxPtr) cur -= ch->loopSize;
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = cur + *ntab;
		}
	}
}

/************* SampleInt16Stereo16 (CODE 16 + 0x2A96, 390 B) *****************/
void SampleInt16Stereo16(Channel *ch, long *buf)
{
	long pan, vL, vR;
	short *cur, *maxp;
	short *ntab;
	short i, s;

	pan = gTrackPan[ch->ID];
	cur = (short *)ch->curPtr;
	maxp = (short *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vL = (pan * (long)(short)gTrackVol[ch->ID] * (long)ch->vol) / 8000L;
		vR = ((100L - pan) * (long)(short)gTrackVol[ch->ID] * (long)ch->vol) / 8000L;

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
				i--;
			}
			ch->curPtr = (unsigned char *)(cur + *ntab);
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)((unsigned char *)maxp - (unsigned char *)cur) * (long)ch->periodOld) / gSampleRateDiv) / 2;
			while (--i > 0) {
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->curSample = 0;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= (short *)ch->maxPtr) cur -= ch->loopSize / 2;
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
				i--;
			}
			ch->curPtr = (unsigned char *)(cur + *ntab);
		}
	}
}

/*************** SampleStereo16 (CODE 16 + 0x2C1C, 50 B) *********************/
void SampleStereo16(Channel *ch, long *buf)
{
	if (ch->amp == 16) SampleInt16Stereo16(ch, buf);
	else SampleInt8Stereo16(ch, buf);
}

/*************** DirectSaveStereo16 (CODE 16 + 0x2C4E, 102 B) ****************/
void DirectSaveStereo16(void)
{
	short i;
	short *dst;
	long *src;

	for (i = 0; i < gNumTracks; i++) {
		SampleStereo16(&chan[i], gMixBuf16);
	}
	dst = (short *)gMixOutBuf;
	src = gMixBuf16;
	i = (short)gBufSize * 2;
	while (i > 0) {
		if (*src >= 0x8000L) *dst = 0x7FFF;
		else if (*src < -0x7FFFL) *dst = -0x7FFF;
		else *dst = (short)*src;
		dst++;
		*src++ = 0;
		i--;
	}
}

/*************** SampleInt8Stereo8 (CODE 16 + 0x2CB4, 374 B) *****************/
void SampleInt8Stereo8(Channel *ch, short *buf)
{
	short pan;
	unsigned char *cur, *maxp;
	short *ntab;
	char *vtabL, *vtabR;
	short i;
	unsigned char v;

	pan = gTrackPan[ch->ID];
	cur = ch->curPtr;
	maxp = ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vtabL = (char *)(gVolTable + (((long)(short)gTrackVol[ch->ID] * (long)ch->vol * (long)pan) / 8000L) * 256L);
		vtabR = (char *)(gVolTable + (((long)(short)gTrackVol[ch->ID] * (long)ch->vol * (long)(100 - pan)) / 8000L) * 256L);

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = cur + *ntab;
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodOld) / gSampleRateDiv);
			while (--i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->curSample = 0;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= ch->maxPtr) cur -= ch->loopSize;
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = cur + *ntab;
		}
	}
}

/*************** SampleInt16Stereo8 (CODE 16 + 0x2E2A, 386 B) ****************/
void SampleInt16Stereo8(Channel *ch, short *buf)
{
	short pan;
	unsigned char *cur, *maxp;
	short *ntab;
	char *vtabL, *vtabR;
	short i;
	unsigned char v;

	pan = gTrackPan[ch->ID];
	cur = ch->curPtr;
	maxp = ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vtabL = (char *)(gVolTable + (((long)(short)gTrackVol[ch->ID] * (long)ch->vol * (long)pan) / 8000L) * 256L);
		vtabR = (char *)(gVolTable + (((long)(short)gTrackVol[ch->ID] * (long)ch->vol * (long)(100 - pan)) / 8000L) * 256L);

		if (cur + ntab[gBufSize - 1] * 2 < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[*ntab * 2];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = cur + *ntab * 2;
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodOld) / gSampleRateDiv) / 2;
			while (--i > 0) {
				v = cur[*ntab * 2];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->curSample = 0;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab * 2 >= ch->maxPtr) cur -= ch->loopSize;
				v = cur[*ntab * 2];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = cur + *ntab * 2;
		}
	}
}

/*************** SampleStereo8 (CODE 16 + 0x2FAC, 50 B) **********************/
void SampleStereo8(Channel *ch, short *buf)
{
	if (ch->amp == 16) SampleInt16Stereo8(ch, buf);
	else SampleInt8Stereo8(ch, buf);
}

/*************** DirectSaveStereo8 (CODE 16 + 0x2FDE, 80 B) ******************/
void DirectSaveStereo8(void)
{
	short i;
	unsigned char *dst;
	short *src;

	for (i = 0; i < gNumTracks; i++) {
		SampleStereo8(&chan[i], gMixBuf8);
	}
	dst = (unsigned char *)gMixOutBuf;
	src = gMixBuf8;
	i = (short)gBufSize * 2;
	while (i > 0) {
		*dst++ = gClipTab[*src];
		*src++ = 0;
		i--;
	}
}

/*************** GetMADCommand (CODE 16 + 0x302E, 64 B) **********************/
long *GetMADCommand(short row, short track, PatData *pat)
{
	if (row < 0) row = 0;
	else if (row >= pat->size) row = (short)pat->size - 1;
	return &pat->Cmds[pat->size * track + row];
}

/*************** CleanDriver (CODE 16 + 0x306E, 182 B) ***********************/
void CleanDriver(void)
{
	short i, j;

	for (i = 0; i < 32; i++) {
		chan[i].vol = 64;
		chan[i].periodOld = 170;
		chan[i].period = 170;
		chan[i].curPtr = 0L;
		chan[i].maxPtr = 0L;
		chan[i].vibOld = 0;
		chan[i].pitchrateOld = 0;
		chan[i].note = 0;
		chan[i].noteOld = 20;
		chan[i].loopBeg = 0;
		chan[i].loopSize = 0;
		chan[i].prevIns = 0;
		chan[i].ins = 0;
		chan[i].cmd = 0;
		chan[i].arg = 0;
		chan[i].viboffset = 0;
		chan[i].vibdepth = 0;
		chan[i].slide = 0;
		chan[i].pitchgoal = 0;
		chan[i].pitchrate = 0;
		chan[i].volcmd = 0;
		chan[i].vibrato = 0;
		chan[i].ID = i;
		chan[i].amp = 8;
		chan[i].curSample = 0;
		chan[i].pad4e = 0;
		for (j = 0; j < 3; j++) chan[i].arp[j] = 0;
		chan[i].arpindex = 0;
	}
	gCurTick = 0;
	gMaxTick = 0;
}

/*************** RInitMusic (CODE 16 + 0x3124, 1670 B) ***********************/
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
	gUseFilter = 1;

	if (tracks > 32) return -1;

	gMasterVol1 = 80;
	gMasterVol2 = 80;
	gSpeed = 6;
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
		InitCase8();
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
