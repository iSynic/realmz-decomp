/*
 * mixer_16.c -- Early PlayerPRO 4 / MADLibrary 16-bit planar mixers
 */

#include "PlayerPRO4Early.h"

void SampleInt16_8(Channel *ch, short *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	unsigned short *fcur;
	short *vtbl;
	short period, count;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP)
		return;
	period = ch->periodFreq;
	ftbl = gFreqTable[period];
	vtbl = (short *)gVolTable + ((long)ch->vol << 8);
	if (cur + ftbl[gBufSize - 1] >= maxP) {
		if (ch->loopSize > 0) {
			fcur = ftbl;
			count = gBufSizeW;
			while (count-- > 0) {
				if (cur + *fcur >= (unsigned char *)ch->maxPtr) {
					cur = (unsigned char *)(ch->begPtr + ch->loopBeg);
					fcur = ftbl;
				}
				*dst++ += vtbl[cur[*fcur++]];
			}
			ch->curPtr = (char *)(cur + *(fcur - 1));
		} else {
			count = (short)(((long)(maxP - cur) * (long)period) / 0x4CL) - 1;
			fcur = ftbl;
			while (count-- > 0)
				*dst++ += vtbl[cur[*fcur++]];
			ch->curPtr = ch->maxPtr;
		}
	} else {
		count = gBufSizeW;
		fcur = ftbl;
		while (count-- > 0)
			*dst++ += vtbl[cur[*fcur++]];
		ch->curPtr = (char *)(cur + *(fcur - 1));
	}
}

void SampleInt16_16(Channel *ch, short *dst)
{
	unsigned char *cur;
	unsigned char *maxP;
	unsigned short *ftbl;
	unsigned short *fcur;
	short period, divVal, count;
	unsigned short bias;

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	if (cur >= maxP)
		return;
	period = ch->periodFreq;
	ftbl = gFreqTable[period];
	divVal = (short)(gMixTracks << 6);
	bias = (unsigned short)(0x8000U / (unsigned short)gMixTracks);
	if (cur + ((long)ftbl[gBufSize - 1] << 1) >= maxP) {
		if (ch->loopSize > 0) {
			fcur = ftbl;
			count = gBufSizeW;
			while (count-- > 0) {
				unsigned short samp;
				if (cur + ((long)*fcur << 1) >= (unsigned char *)ch->maxPtr) {
					cur = (unsigned char *)(ch->begPtr + ch->loopBeg);
					fcur = ftbl;
				}
				samp = *(unsigned short *)(cur + ((long)*fcur++ << 1));
				*dst++ += (short)(((unsigned long)samp * (unsigned short)ch->vol) / (unsigned short)divVal + bias);
			}
			ch->curPtr = (char *)(cur + ((long)*(fcur - 1) << 1));
		} else {
			count = (short)((((long)(maxP - cur) * (long)period) / 0x4CL) / 2L) - 1;
			fcur = ftbl;
			while (count-- > 0) {
				unsigned short samp = *(unsigned short *)(cur + ((long)*fcur++ << 1));
				*dst++ += (short)(((unsigned long)samp * (unsigned short)ch->vol) / (unsigned short)divVal + bias);
			}
			ch->curPtr = ch->maxPtr;
		}
	} else {
		count = gBufSizeW;
		fcur = ftbl;
		while (count-- > 0) {
			unsigned short samp = *(unsigned short *)(cur + ((long)*fcur++ << 1));
			*dst++ += (short)(((unsigned long)samp * (unsigned short)ch->vol) / (unsigned short)divVal + bias);
		}
		ch->curPtr = (char *)(cur + ((long)*(fcur - 1) << 1));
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

	p = (long *)gIntDataPtr[gCurBuf];
	for (i = 0; i < gBufSize; i++)
		p[i] = 0L;
	for (i = 0; i < gNumTracks; i++) {
		SampleInt16(&gChan[i], (short *)gIntDataPtr[gCurBuf]);
		i++;
		SampleInt16(&gChan[i], (short *)(gIntDataPtr[gCurBuf] + gBufSize * 2L));
	}
}

void Sampler16Multi(void)
{
	long i, j;
	long *p;

	p = (long *)gIntDataPtr[0];
	for (i = 0; i < gNumTracks; i++) {
		for (j = 0; j < gBufSize; j++)
			p[j] = (long)0x80008000UL;
		SampleInt16(&gChan[i], (short *)(gIntDataPtr[gCurBuf] + i * gBufSize * 2L));
	}
}

void Sampler16Mono(void)
{
	long *p;
	long count;
	short i;

	count = gBufSize / 2L;
	p = (long *)gIntDataPtr[gCurBuf];
	for (i = 0; i < count; i++)
		p[i] = 0L;
	for (i = 0; i < gNumTracks; i++)
		SampleInt16(&gChan[i], (short *)gIntDataPtr[gCurBuf]);
}
