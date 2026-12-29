/*
 * mixer_16.c -- PlayerPRO 4 / MADLibrary 16-bit mono/stereo/multi mixers
 */

#include "PlayerPRO4.h"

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
	period = ch->periodFreq;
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
	period = ch->periodFreq;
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

void SampleInt16(Channel *ch, short *dst)
{
	if (ch->ampBits == 16)
		SampleInt16_16(ch, dst);
	else
		SampleInt16_8(ch, dst);
}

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
	period = ch->periodFreq;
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
	period = ch->periodFreq;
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

void SampleInt16Multi(Channel *ch, short *dst, short stride)
{
	if (ch->ampBits == 16)
		SampleInt16Multi_16(ch, dst, stride);
	else
		SampleInt16Multi_8(ch, dst, stride);
}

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
