/*
 * mixer_pan.c -- PlayerPRO 4 / MADLibrary panned stereo mixers & filters
 */

#include "PlayerPRO4.h"

void SampleInt8Stereo16(Channel *ch, long *buf)
{
	long pan;
	unsigned char *cur, *maxp;
	unsigned short *ntab;
	short *vtabL, *vtabR;
	short i;
	short v;

	pan = gTrackPan[ch->ID];
	cur = (unsigned char *)ch->curPtr;
	maxp = (unsigned char *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = gFreqTable[ch->periodFreq];
		vtabL = (short *)(gVolTable + ((pan * (long)(gChanVol[ch->ID] * ch->vol)) / 8000L) * 512L);
		vtabR = (short *)(gVolTable + (((100L - pan) * (long)(gChanVol[ch->ID] * ch->vol)) / 8000L) * 512L);

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + *ntab);
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodFreq) / gFreqBase);
			while (--i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + *ntab);
		}
	}
}

void SampleInt16Stereo16(Channel *ch, long *buf)
{
	long pan, vL, vR;
	short *cur, *maxp;
	unsigned short *ntab;
	short i, s;

	pan = gTrackPan[ch->ID];
	cur = (short *)ch->curPtr;
	maxp = (short *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = gFreqTable[ch->periodFreq];
		vL = (pan * (long)gChanVol[ch->ID] * (long)ch->vol) / 8000L;
		vR = ((100L - pan) * (long)gChanVol[ch->ID] * (long)ch->vol) / 8000L;

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + *ntab);
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)((unsigned char *)maxp - (unsigned char *)cur) * (long)ch->periodFreq) / gFreqBase) / 2;
			while (--i > 0) {
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= (short *)ch->maxPtr)
					cur -= ch->loopSize / 2;
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + *ntab);
		}
	}
}

void SampleStereo16(Channel *ch, long *buf)
{
	if (ch->ampBits == 16)
		SampleInt16Stereo16(ch, buf);
	else
		SampleInt8Stereo16(ch, buf);
}

void DirectSaveStereo16(void)
{
	short i;
	short *dst;
	long *src;

	for (i = 0; i < gNumTracks; i++)
		SampleStereo16(&gChan[i], gMixBuf16);
	dst = (short *)gIntDataPtr;
	src = gMixBuf16;
	i = (short)gBufSize * 2;
	while (i > 0) {
		if (*src >= 0x8000L)
			*dst = 0x7FFF;
		else if (*src < -0x7FFFL)
			*dst = -0x7FFF;
		else
			*dst = (short)*src;
		dst++;
		*src++ = 0;
		i--;
	}
}

void SampleInt8Stereo8(Channel *ch, short *buf)
{
	short pan;
	unsigned char *cur, *maxp;
	unsigned short *ntab;
	char *vtabL, *vtabR;
	short i;
	unsigned char v;

	pan = gTrackPan[ch->ID];
	cur = (unsigned char *)ch->curPtr;
	maxp = (unsigned char *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = gFreqTable[ch->periodFreq];
		vtabL = (char *)(gVolTable + (((long)gChanVol[ch->ID] * (long)ch->vol * (long)pan) / 8000L) * 256L);
		vtabR = (char *)(gVolTable + (((long)gChanVol[ch->ID] * (long)ch->vol * (long)(100 - pan)) / 8000L) * 256L);

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + *ntab);
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodFreq) / gFreqBase);
			while (--i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + *ntab);
		}
	}
}

void SampleInt16Stereo8(Channel *ch, short *buf)
{
	short pan;
	unsigned char *cur, *maxp;
	unsigned short *ntab;
	char *vtabL, *vtabR;
	short i;
	unsigned char v;

	pan = gTrackPan[ch->ID];
	cur = (unsigned char *)ch->curPtr;
	maxp = (unsigned char *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = gFreqTable[ch->periodFreq];
		vtabL = (char *)(gVolTable + (((long)gChanVol[ch->ID] * (long)ch->vol * (long)pan) / 8000L) * 256L);
		vtabR = (char *)(gVolTable + (((long)gChanVol[ch->ID] * (long)ch->vol * (long)(100 - pan)) / 8000L) * 256L);

		if (cur + ((long)ntab[gBufSize - 1] * 2L) < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[(long)*ntab * 2L];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + ((long)*ntab * 2L));
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodFreq) / gFreqBase) / 2;
			while (--i > 0) {
				v = cur[(long)*ntab * 2L];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->samplePtr = 0L;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + ((long)*ntab * 2L) >= (unsigned char *)ch->maxPtr)
					cur -= ch->loopSize;
				v = cur[(long)*ntab * 2L];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (char *)(cur + ((long)*ntab * 2L));
		}
	}
}

void SampleStereo8(Channel *ch, short *buf)
{
	if (ch->ampBits == 16)
		SampleInt16Stereo8(ch, buf);
	else
		SampleInt8Stereo8(ch, buf);
}

void DirectSaveStereo8(void)
{
	short i;
	unsigned char *dst;
	short *src;

	for (i = 0; i < gNumTracks; i++)
		SampleStereo8(&gChan[i], gMixBuf8);
	dst = (unsigned char *)gIntDataPtr;
	src = gMixBuf8;
	i = (short)gBufSize * 2;
	while (i > 0) {
		*dst++ = gClipTab[*src];
		*src++ = 0;
		i--;
	}
}

void Interpolate8Mono(unsigned char *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (unsigned char)(((short)*buf - (short)buf[1]) >> 1);
		buf++;
	}
}

void Interpolate8Stereo(unsigned char *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (unsigned char)(((short)*buf - (short)buf[2]) >> 1);
		buf += 2;
	}
}

void Interpolate16Stereo(short *buf)
{
	short count;

	count = gBufSizeW - 1;
	while (count-- > 0) {
		*buf -= (*buf - buf[2]) >> 1;
		buf += 2;
	}
}
