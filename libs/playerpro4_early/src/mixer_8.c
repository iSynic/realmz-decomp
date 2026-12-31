/*
 * mixer_8.c -- Early PlayerPRO 4 / MADLibrary 8-bit planar mixers
 */

#include "PlayerPRO4Early.h"

void SampleInt8_8(Channel *ch, unsigned char *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	unsigned short *fcur;
	char *vtbl;
	short period, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP)
		return;
	period = ch->periodFreq;
	ftbl = gFreqTable[period];
	vtbl = gVolTable + ((long)ch->vol << 8);
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			fcur = ftbl;
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *fcur >= (unsigned char *)ch->maxPtr) {
					cur = (unsigned char *)(ch->begPtr + ch->loopBeg);
					fcur = ftbl;
				}
				*dst++ += (unsigned char)vtbl[cur[*fcur++]];
			}
			ch->curPtr = (char *)(cur + *(fcur - 1));
		} else {
			count = (short)(((long)(maxP - cur) * (long)period) / 0x98L) - 1;
			fcur = ftbl;
			while (count-- > 0)
				*dst++ += (unsigned char)vtbl[cur[*fcur++]];
			ch->curPtr = ch->maxPtr;
		}
	} else {
		count = gBufSizeW;
		fcur = ftbl;
		while (count-- > 0)
			*dst++ += (unsigned char)vtbl[cur[*fcur++]];
		ch->curPtr = (char *)(cur + *(fcur - 1));
	}
}

void SampleInt8_16(Channel *ch, unsigned char *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	unsigned short *fcur;
	char *vtbl;
	short period, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP)
		return;
	period = ch->periodFreq;
	ftbl = gFreqTable[period];
	vtbl = gVolTable + ((long)ch->vol << 8);
	if (cur + ((long)ftbl[gBufSize - 1] << 1) >= maxP) {
		if (ch->loopSize > 0) {
			fcur = ftbl;
			count = gBufSizeW;
			while (count-- > 0) {
				unsigned char hi;
				if (cur + ((long)*fcur << 1) >= (unsigned char *)ch->maxPtr) {
					cur = (unsigned char *)(ch->begPtr + ch->loopBeg);
					fcur = ftbl;
				}
				hi = (unsigned char)(cur[(long)*fcur++ << 1] + 0x80);
				*dst++ += (unsigned char)vtbl[hi];
			}
			ch->curPtr = (char *)(cur + ((long)*(fcur - 1) << 1));
		} else {
			count = (short)((((long)(maxP - cur) * (long)period) / 0x98L) / 2L) - 1;
			fcur = ftbl;
			while (count-- > 0) {
				unsigned char hi = (unsigned char)(cur[(long)*fcur++ << 1] + 0x80);
				*dst++ += (unsigned char)vtbl[hi];
			}
			ch->curPtr = ch->maxPtr;
		}
	} else {
		count = gBufSizeW;
		fcur = ftbl;
		while (count-- > 0) {
			unsigned char hi = (unsigned char)(cur[(long)*fcur++ << 1] + 0x80);
			*dst++ += (unsigned char)vtbl[hi];
		}
		ch->curPtr = (char *)(cur + ((long)*(fcur - 1) << 1));
	}
}

void SampleInt8(Channel *ch, unsigned char *dst)
{
	if (ch->ampBits == 16)
		SampleInt8_16(ch, dst);
	else
		SampleInt8_8(ch, dst);
}

void Sampler8Mono(void)
{
	long *p;
	short i;

	p = (long *)gIntDataPtr[gCurBuf];
	i = (short)(gBufSize / 4L);
	while (i-- > 0)
		*p++ = (long)0x80808080UL;
	*(short *)p = (short)0x8080;
	for (i = 0; i < gNumTracks; i++)
		SampleInt8(&gChan[i], (unsigned char *)gIntDataPtr[gCurBuf]);
}

void Sampler8Multi(void)
{
	long i, j;
	long *p;

	for (i = 0; i < gNumTracks; i++) {
		p = (long *)(gIntDataPtr[gCurBuf] + i * gBufSize);
		j = gBufSize / 4L;
		while (j-- > 0)
			*p++ = (long)0x80808080UL;
		*(short *)p = (short)0x8080;
		SampleInt8(&gChan[i], (unsigned char *)(gIntDataPtr[gCurBuf] + i * gBufSize));
	}
}

void Sampler8Stereo(void)
{
	long *p;
	long count;
	short i;

	count = (gBufSize * 2L) / 4L;
	p = (long *)gIntDataPtr[gCurBuf];
	for (i = 0; i < count; i++)
		p[i] = (long)0x80808080UL;
	for (i = 0; i < gNumTracks; i++) {
		SampleInt8(&gChan[i], (unsigned char *)gIntDataPtr[gCurBuf]);
		i++;
		SampleInt8(&gChan[i], (unsigned char *)(gIntDataPtr[gCurBuf] + gBufSize));
	}
}
