/*
 * mixer_8.c -- PlayerPRO 4 / MADLibrary 8-bit mono/stereo/multi mixers
 */

#include "PlayerPRO4.h"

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
	period = ch->periodFreq;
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
	period = ch->periodFreq;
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
	period = ch->periodFreq;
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
	period = ch->periodFreq;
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

void SampleInt8(Channel *ch, unsigned char *dst)
{
	if (ch->ampBits == 16)
		SampleInt8_16(ch, dst);
	else
		SampleInt8_8(ch, dst);
}

void SampleInt8Multi(Channel *ch, unsigned char *dst, short stride)
{
	if (ch->ampBits == 16)
		SampleInt8Multi_16(ch, dst, stride);
	else
		SampleInt8Multi_8(ch, dst, stride);
}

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
