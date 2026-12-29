/*
 * Realmz 3.3 CODE 16 Part D (functions 48..73, 0x49DE..0x57B1)
 * MADLibrary / PlayerPRO VBL/ASC helpers and 16-bit / 8-bit audio mixers.
 */

#include <Memory.h>
#include <Retrace.h>
#include <OSUtils.h>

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

/* Globals */
extern Channel gChan[32];
extern short gChanVol[32];
extern short gNumTracks;
extern short gMixTracks;
extern long gBufSize;
extern short gBufSizeW;
extern long gFreqBase;
extern unsigned short **gFreqTable;
extern Ptr gVBLStubPtr;
extern Ptr gVolTable;
extern Ptr gIntDataPtr;
extern MyVBLTask gVBLTask;

extern void VBLSoundProc(void);

/* Forward declarations */
void InstallVBLTask(VBLTask *vbl);

/* [48] 0x49DE (46B) */
void SetSoundVector(Ptr proc, long mask, long slot)
{
	long *tbl;

	tbl = *(long **)(*(char **)0x02B6L + 0x210);
	tbl[slot * 2 + 1] = mask;
	tbl[slot * 2 + 2] = (long)proc;
}

/* [49] 0x4A0C (44B) */
void ClearSoundVector(long slot)
{
	long *tbl;

	tbl = *(long **)(*(char **)0x02B6L + 0x210);
	tbl[slot * 2 + 1] = 0x60;
	tbl[slot * 2 + 2] = 0;
}

/* [50a] 0x4A38 (34B) */
void InitVBLTask0(void)
{
	long curA5;

	gVBLTask.task.qLink = 0L;
	gVBLTask.task.qType = 0;
	gVBLTask.task.vblCount = 0;
	gVBLTask.task.vblPhase = 0;
	asm {
		move.l a5, curA5
	}
	gVBLTask.savedA5 = curA5;
}

/* [50b] 0x4A5A (2B) */
void RemoveVBLDummy(void)
{
}

/* [51] 0x4A5C (52B) */
void InitVBLTask(void)
{
	long curA5;

	gVBLTask.task.qLink = 0L;
	gVBLTask.task.qType = vType;
	gVBLTask.task.vblAddr = (ProcPtr)VBLSoundProc;
	gVBLTask.task.vblCount = 0;
	gVBLTask.task.vblPhase = 0;
	asm {
		move.l a5, curA5
	}
	gVBLTask.savedA5 = curA5;
	InstallVBLTask(&gVBLTask.task);
}

/* [52] 0x4A90 (34B) */
void KillVBLTask(void)
{
	OSErr err;

	err = VRemove((QElemPtr)&gVBLTask.task);
	(void)err;
	if (gVBLStubPtr) {
		DisposePtr(gVBLStubPtr);
		gVBLStubPtr = 0L;
	}
}

/* [53] 0x4AB2 (80B) */
void InstallVBLTask(VBLTask *vbl)
{
	OSErr err;

	gVBLStubPtr = NewPtrSys(6);
	if (!gVBLStubPtr)
		DebugStr("\pNewPtrSys Error");
	*(short *)gVBLStubPtr = 0x4EF9;
	*(long *)(gVBLStubPtr + 2) = (long)vbl->vblAddr;
	vbl->vblAddr = (ProcPtr)gVBLStubPtr;
	err = VInstall((QElemPtr)vbl);
	if (err)
		DebugStr("\pError in VInstall");
}

/* [54] 0x4B02 (30B) */
void CopyASCMono(void)
{
	BlockMove(gIntDataPtr, *(Ptr *)0x0CC0L, 0x172L);
}

/* [55] 0x4B20 (48B) */
void CopyASCStereo(void)
{
	unsigned char *src;
	unsigned char *ascL;
	unsigned char *ascR;
	short i;

	src = (unsigned char *)gIntDataPtr;
	ascL = *(unsigned char **)0x0CC0L;
	ascR = ascL + 0x400;
	i = 0x172;
	while (i-- > 0) {
		*ascL++ = *src++;
		*ascR++ = *src++;
	}
}

/* [56] 0x4B50 (288B) */
void SampleInt16_8(Channel *ch, short *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	short *vtbl;
	short period, vol, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	vol = (short)(((long)gChanVol[ch->ID] * ch->vol) / 64);
	vtbl = (short *)gVolTable + ((long)vol << 8);
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *ftbl >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				*dst += vtbl[cur[*ftbl++]];
				dst += 2;
			}
			ch->curPtr = (char *)(cur + *ftbl);
		} else {
			count = (short)(((long)(maxP - cur) * (long)period) / gFreqBase) - 1;
			while (count-- > 0) {
				*dst += vtbl[cur[*ftbl++]];
				dst += 2;
			}
			if (ch->loopFlag)
				ch->curPtr = ch->begPtr;
			else
				ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += vtbl[cur[*ftbl++]];
			dst += 2;
		}
		ch->curPtr = (char *)(cur + *ftbl);
	}
}

/* [57] 0x4C70 (332B) */
void SampleInt16_16(Channel *ch, short *dst)
{
	short *cur;
	short *maxP;
	unsigned short *ftbl;
	short period, divVal, count;
	long vol;

	cur = (short *)ch->curPtr;
	maxP = (short *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	divVal = gMixTracks << 6;
	vol = ((long)gChanVol[ch->ID] * ch->vol) / 64;
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *ftbl >= (short *)ch->maxPtr)
					cur -= ch->loopSize / 2;
				*dst += (short)(((long)cur[*ftbl++] * vol) / divVal);
				dst += 2;
			}
			ch->curPtr = (char *)(cur + *ftbl);
		} else {
			count = (short)((((long)((char *)maxP - (char *)cur) * (long)period) / gFreqBase) / 2) - 1;
			while (count-- > 0) {
				*dst += (short)(((long)cur[*ftbl++] * vol) / divVal);
				dst += 2;
			}
			if (ch->loopFlag)
				ch->curPtr = ch->begPtr;
			else
				ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += (short)(((long)cur[*ftbl++] * vol) / divVal);
			dst += 2;
		}
		ch->curPtr = (char *)(cur + *ftbl);
	}
}

/* [58] 0x4DBC (50B) */
void SampleInt16(Channel *ch, short *dst)
{
	if (ch->ampBits == 16)
		SampleInt16_16(ch, dst);
	else
		SampleInt16_8(ch, dst);
}

/* [59] 0x4DEE (90B) */
void Sampler16Stereo(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = gBufSizeW;
	while (i != 0) {
		i--;
		p[i] = 0;
	}
	for (i = 0; i < gNumTracks; i++) {
		SampleInt16(&gChan[i], (short *)gIntDataPtr);
		i++;
		SampleInt16(&gChan[i], (short *)gIntDataPtr + 1);
	}
}

/* [60] 0x4E48 (326B) */
void SampleInt16Multi_8(Channel *ch, short *dst, short stride)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	short *vtbl;
	short period, vol, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	vol = (short)(((long)gChanVol[ch->ID] * ch->vol) / 64);
	vtbl = (short *)gVolTable + ((long)vol << 8);
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *ftbl >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				*dst += vtbl[cur[*ftbl++]];
				dst += stride;
			}
			ch->curPtr = (char *)(cur + *ftbl);
		} else {
			count = (short)(((long)(maxP - cur) * (long)period) / gFreqBase) - 1;
			while (count-- > 0) {
				*dst += vtbl[cur[*ftbl++]];
				dst += stride;
			}
			if (ch->loopFlag)
				ch->curPtr = ch->begPtr;
			else
				ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += vtbl[cur[*ftbl++]];
			dst += stride;
		}
		ch->curPtr = (char *)(cur + *ftbl);
	}
}

/* [61] 0x4F8E (364B) */
void SampleInt16Multi_16(Channel *ch, short *dst, short stride)
{
	short *cur;
	short *maxP;
	unsigned short *ftbl;
	short period, divVal, count;
	long vol;

	cur = (short *)ch->curPtr;
	maxP = (short *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	divVal = gMixTracks << 6;
	vol = ((long)gChanVol[ch->ID] * ch->vol) / 64;
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *ftbl >= (short *)ch->maxPtr)
					cur -= ch->loopSize / 2;
				*dst += (short)(((long)cur[*ftbl++] * vol) / divVal);
				dst += stride;
			}
			ch->curPtr = (char *)(cur + *ftbl);
		} else {
			count = (short)((((long)((char *)maxP - (char *)cur) * (long)period) / gFreqBase) / 2) - 1;
			while (count-- > 0) {
				*dst += (short)(((long)cur[*ftbl++] * vol) / divVal);
				dst += stride;
			}
			if (ch->loopFlag)
				ch->curPtr = ch->begPtr;
			else
				ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += (short)(((long)cur[*ftbl++] * vol) / divVal);
			dst += stride;
		}
		ch->curPtr = (char *)(cur + *ftbl);
	}
}

/* [62] 0x50FA (62B) */
void SampleInt16Multi(Channel *ch, short *dst, short stride)
{
	if (ch->ampBits == 16)
		SampleInt16Multi_16(ch, dst, stride);
	else
		SampleInt16Multi_8(ch, dst, stride);
}

/* [63] 0x5138 (90B) */
void Sampler16Multi(void)
{
	long *p;
	long i;

	p = (long *)gIntDataPtr;
	i = ((long)gNumTracks * gBufSize) / 2;
	while (i-- > 0)
		*p++ = 0;
	for (i = 0; i < gNumTracks; i++)
		SampleInt16Multi(&gChan[i], (short *)gIntDataPtr + i, gNumTracks);
}

/* [64] 0x5192 (74B) */
void Sampler16Mono(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = (short)(gBufSize / 2);
	while (i-- > 0)
		*p++ = 0;
	for (i = 0; i < gNumTracks; i++)
		SampleInt16Multi(&gChan[i], (short *)gIntDataPtr, 1);
}

/* [65] 0x51DC (264B) */
void SampleInt8_8(Channel *ch, unsigned char *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	char *vtbl;
	short period, vol, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	vol = (short)(((long)gChanVol[ch->ID] * ch->vol) / 64);
	vtbl = gVolTable + ((long)vol << 8);
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *ftbl >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				*dst += vtbl[cur[*ftbl++]];
				dst += 2;
			}
			ch->curPtr = (char *)(cur + *ftbl);
		} else {
			count = (short)(((long)(maxP - cur) * (long)period) / gFreqBase) - 1;
			while (count-- > 0) {
				*dst += vtbl[cur[*ftbl++]];
				dst += 2;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += vtbl[cur[*ftbl++]];
			dst += 2;
		}
		ch->curPtr = (char *)(cur + *ftbl);
	}
}

/* [66] 0x52E4 (278B) */
void SampleInt8_16(Channel *ch, unsigned char *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	char *vtbl;
	short period, vol, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	vol = (short)(((long)gChanVol[ch->ID] * ch->vol) / 64);
	vtbl = gVolTable + ((long)vol << 8);
	if (cur + ((long)ftbl[gBufSize - 1] << 1) >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + ((long)*ftbl << 1) >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				*dst += vtbl[cur[(long)*ftbl++ << 1]];
				dst += 2;
			}
			ch->curPtr = (char *)(cur + ((long)*ftbl << 1));
		} else {
			count = (short)((((long)(maxP - cur) * (long)period) / gFreqBase) / 2) - 1;
			while (count-- > 0) {
				*dst += vtbl[cur[(long)*ftbl++ << 1]];
				dst += 2;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += vtbl[cur[(long)*ftbl++ << 1]];
			dst += 2;
		}
		ch->curPtr = (char *)(cur + ((long)*ftbl << 1));
	}
}

/* [67] 0x53FA (278B) */
void SampleInt8Multi_8(Channel *ch, unsigned char *dst, short stride)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	char *vtbl;
	short period, vol, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	vol = (short)(((long)gChanVol[ch->ID] * ch->vol) / 64);
	vtbl = gVolTable + ((long)vol << 8);
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *ftbl >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				*dst += vtbl[cur[*ftbl++]];
				dst += stride;
			}
			ch->curPtr = (char *)(cur + *ftbl);
		} else {
			count = (short)(((long)(maxP - cur) * (long)period) / gFreqBase) - 1;
			while (count-- > 0) {
				*dst += vtbl[cur[*ftbl++]];
				dst += stride;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += vtbl[cur[*ftbl++]];
			dst += stride;
		}
		ch->curPtr = (char *)(cur + *ftbl);
	}
}

/* [68] 0x5510 (290B) */
void SampleInt8Multi_16(Channel *ch, unsigned char *dst, short stride)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	char *vtbl;
	short period, vol, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP && ch->loopSize == 0)
		return;
	period = ch->period;
	ftbl = gFreqTable[period];
	vol = (short)(((long)gChanVol[ch->ID] * ch->vol) / 64);
	vtbl = gVolTable + ((long)vol << 8);
	if (cur + ((long)ftbl[gBufSize - 1] << 1) >= maxP) {
		if (ch->loopSize > 0) {
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + ((long)*ftbl << 1) >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				*dst += vtbl[cur[(long)*ftbl++ << 1]];
				dst += stride;
			}
			ch->curPtr = (char *)(cur + ((long)*ftbl << 1));
		} else {
			count = (short)((((long)(maxP - cur) * (long)period) / gFreqBase) / 2) - 1;
			while (count-- > 0) {
				*dst += vtbl[cur[(long)*ftbl++ << 1]];
				dst += stride;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		}
	} else {
		count = gBufSizeW;
		while (count-- > 0) {
			*dst += vtbl[cur[(long)*ftbl++ << 1]];
			dst += stride;
		}
		ch->curPtr = (char *)(cur + ((long)*ftbl << 1));
	}
}

/* [69] 0x5632 (50B) */
void SampleInt8(Channel *ch, unsigned char *dst)
{
	if (ch->ampBits == 16)
		SampleInt8_16(ch, dst);
	else
		SampleInt8_8(ch, dst);
}

/* [70] 0x5664 (62B) */
void SampleInt8Multi(Channel *ch, unsigned char *dst, short stride)
{
	if (ch->ampBits == 16)
		SampleInt8Multi_16(ch, dst, stride);
	else
		SampleInt8Multi_8(ch, dst, stride);
}

/* [71] 0x56A2 (84B) */
void Sampler8Mono(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = (short)(gBufSize / 4);
	while (i-- > 0)
		*p++ = 0x80808080L;
	*(short *)p = (short)0x8080;
	for (i = 0; i < gNumTracks; i++)
		SampleInt8Multi(&gChan[i], (unsigned char *)gIntDataPtr, 1);
}

/* [72] 0x56F6 (102B) */
void Sampler8Stereo(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr;
	i = (short)((gBufSize * 2) / 4);
	while (i != 0) {
		i--;
		p[i] = 0x80808080L;
	}
	for (i = 0; i < gNumTracks; i++) {
		SampleInt8(&gChan[i], (unsigned char *)gIntDataPtr);
		i++;
		SampleInt8(&gChan[i], (unsigned char *)gIntDataPtr + 1);
	}
}

/* [73a] 0x575C (82B) */
void Sampler8Multi(void)
{
	unsigned char *p;
	long i;

	p = (unsigned char *)gIntDataPtr;
	i = (long)gNumTracks * gBufSize;
	while (i-- > 0)
		*p++ = 0x80;
	for (i = 0; i < gNumTracks; i++)
		SampleInt8Multi(&gChan[i], (unsigned char *)gIntDataPtr + i, gNumTracks);
}

/* [73b] 0x57AE (4B) */
short MADStubZero(void)
{
	return 0;
}
