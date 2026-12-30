/*
 * mixer_pan.c -- Deluxe Panned Stereo, MicroDelay, De-Clicking & Post-Filters
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x0C4F4..0x0C6C5, 0x0D55A..0x0F7B7,
 * 0x1119C..0x1156A).
 * 26 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* -------------------------------------------------------------------------
 * Anti-Aliasing & Surround Post-Filters (CODE 1 @ 0x0C4F4..0x0C6C5)
 * ------------------------------------------------------------------------- */

void Interpolate8Mono(unsigned char *buf, MADDriverRec *intDriver)
{
	long n;

	for (n = intDriver->BufSize - 1L; n > 0L; n--) {
		*buf = (unsigned char)(*buf - (signed char)(((short)*buf - (short)buf[1]) >> 1));
		buf++;
	}
}

void Interpolate8Stereo(unsigned char *buf, MADDriverRec *intDriver)
{
	long n;

	for (n = intDriver->BufSize - 1L; n > 0L; n--) {
		*buf = (unsigned char)(*buf - (signed char)(((short)*buf - (short)buf[2]) >> 1));
		buf += 2;
	}
}

void Interpolate16Stereo(short *buf, MADDriverRec *intDriver)
{
	long n;

	for (n = intDriver->BufSize - 1L; n > 0L; n--) {
		*buf = (short)(*buf - ((short)(*buf - buf[2]) >> 1));
		buf += 2;
	}
}

void ApplyAntiAliasing(MADDriverRec *intDriver)
{
	if (intDriver->DriverSettings.outPutBits == 8) {
		if (intDriver->DriverSettings.outPutMode == P5_OUT_MONO) {
			Interpolate8Mono((unsigned char *)intDriver->IntDataPtr, intDriver);
		} else if (intDriver->DriverSettings.outPutMode == P5_OUT_STEREO ||
		           intDriver->DriverSettings.outPutMode == P5_OUT_DELUXE) {
			Interpolate8Stereo((unsigned char *)intDriver->IntDataPtr, intDriver);
			Interpolate8Stereo((unsigned char *)intDriver->IntDataPtr + 1, intDriver);
		}
	} else if (intDriver->DriverSettings.outPutBits == 16) {
		if (intDriver->DriverSettings.outPutMode == P5_OUT_STEREO ||
		    intDriver->DriverSettings.outPutMode == P5_OUT_DELUXE) {
			Interpolate16Stereo((short *)intDriver->IntDataPtr, intDriver);
			Interpolate16Stereo((short *)intDriver->IntDataPtr + 1, intDriver);
		}
	}
}

void ApplySurround(MADDriverRec *intDriver)
{
	long n;

	if (intDriver->DriverSettings.outPutMode != P5_OUT_DELUXE) {
		return;
	}
	if (intDriver->DriverSettings.outPutBits == 8) {
		signed char *p = (signed char *)intDriver->IntDataPtr;
		for (n = intDriver->BufSize; n > 0L; n--) {
			*p = (signed char)(-1 - *p);
			p += 2;
		}
	} else if (intDriver->DriverSettings.outPutBits == 16) {
		short *p = (short *)intDriver->IntDataPtr;
		for (n = intDriver->BufSize; n > 0L; n--) {
			*p = (short)(-1 - *p);
			p += 2;
		}
	}
}

/* -------------------------------------------------------------------------
 * 16-bit Anti-Click / De-Clicking Helpers (CODE 1 @ 0x1119C..0x1156A)
 * ------------------------------------------------------------------------- */

void DeclickTail(Channel *ch, long *left, long *right, long count, short valL, short valR)
{
	long n;

	for (n = count + 1L; n > 0L; n--) {
		*left += (long)valL;
		left += 2;
		*right += (long)valR;
		right += 2;
	}
	ch->lastBegPtr = 0L;
}

void DeclickRamp(long count, Channel *ch, long *left, long *right, MADDriverRec *intDriver)
{
	long pan;
	long gain;
	long smp;

	pan = (long)intDriver->trackPan[ch->ID];
	gain = intDriver->trackVol[ch->ID] * ch->declickVol;
	while (count-- > 0L) {
		if (ch->declickCnt > 0L) {
			ch->declickCnt--;
		}
		smp = (ch->declickCnt * ch->declickVal) >> 10;
		*left += (smp * ((gain * (100L - pan)) / 8000L)) >> 6;
		left += 2;
		*right += (smp * ((gain * pan) / 8000L)) >> 6;
		right += 2;
	}
}

void DeclickStart(Channel *ch, long *left, long *right, MADDriverRec *intDriver)
{
	long curVol;
	long oldVol;
	long diff;
	Boolean volStep;

	curVol = MADCalcChanVol(ch);
	if (ch->lastBegPtr != ch->begPtr ||
	    (ch->curPtr >= ch->maxPtr && ch->loopSize == 0L) ||
	    curVol != ch->lastVol) {
		volStep = false;
		oldVol = ch->lastVol;
		if (oldVol != curVol && ch->lastBegPtr == ch->begPtr) {
			diff = oldVol - curVol;
			if (diff < 0L) {
				ch->declickVol = curVol;
				ch->lastVal = (curVol == 0L) ? 0L : (diff * ch->lastVal) / curVol;
			} else {
				ch->declickVol = oldVol;
				ch->lastVal = (oldVol == 0L) ? 0L : (diff * ch->lastVal) / oldVol;
			}
			volStep = true;
		}
		if (ch->lastVal != 0L) {
			ch->declickCnt = 1024L;
			ch->declickVal = ch->lastVal;
			if (!volStep) {
				ch->declickVol = ch->lastVol;
			}
			ch->lastVal = 0L;
		}
		ch->lastBegPtr = ch->begPtr;
		ch->lastVol = curVol;
	}
	if (ch->declickCnt > 0L) {
		DeclickRamp(intDriver->BufSize, ch, left, right, intDriver);
	}
}

void DeclickLoop16(long count, Channel *ch, long *left, long *right,
                   MADDriverRec *intDriver, long delta)
{
	if (intDriver->BufSize < ch->loopSize) {
		ch->declickCnt = 1024L;
		ch->declickVal = delta;
		ch->declickVol = ch->lastVol;
		ch->lastBegPtr = ch->begPtr;
		ch->lastVol = MADCalcChanVol(ch);
		DeclickRamp(count + 1L, ch, left, right, intDriver);
	}
}

void DeclickLoop8(long count, Channel *ch, long *left, long *right,
                  MADDriverRec *intDriver, long delta)
{
	DeclickLoop16(count, ch, left, right, intDriver, delta << 8);
}

/* -------------------------------------------------------------------------
 * Shared Deluxe / MicroDelay 16-bit & 8-bit Core Mixers
 * ------------------------------------------------------------------------- */

static void p5_mix_deluxe_8to16(Channel *ch, long *left, long *right,
                                MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	long pan;
	long cvol;
	short *tabL;
	short *tabR;
	long idx;
	long smp;
	long prevSmp;

	count = intDriver->BufSize;
	pan = (long)intDriver->trackPan[ch->ID];
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));

	if (intDriver->DriverSettings.Oversampling) {
		DeclickStart(ch, left, right, intDriver);
	}

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	cvol = MADCalcChanVol(ch);
	tabR = (short *)intDriver->volTable + ((pan * intDriver->trackVol[ch->ID] * cvol) / 8000L) * 256L;
	tabL = (short *)intDriver->volTable + (((100L - pan) * intDriver->trackVol[ch->ID] * cvol) / 8000L) * 256L;
	smp = 0L;

	while (count > 0L) {
		count--;
		idx = (long)(acc >> 8);
		if (cur + idx + (intDriver->DriverSettings.Interpolation ? 1 : 0) >= maxP) {
			if (ch->loopSize < 1L) {
				if (intDriver->DriverSettings.Oversampling) {
					DeclickTail(ch, left, right, count, tabL[smp & 0xFF], tabR[smp & 0xFF]);
				}
				break;
			}
			prevSmp = (count < intDriver->BufSize - 1L)
				? (long)(signed char)cur[(acc - inc) >> 8]
				: (ch->lastVal >> 8);
			cur -= ch->loopSize;
			if (cur + idx < begP) {
				cur = begP - idx;
			}
			if (intDriver->DriverSettings.Oversampling) {
				DeclickLoop8(count, ch, left, right, intDriver,
				             prevSmp - (long)(signed char)cur[idx]);
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)cur[idx];
		} else {
			smp = ((long)(acc & 0xFFUL) * (long)(signed char)cur[idx + 1] +
			       (long)(256UL - (acc & 0xFFUL)) * (long)(signed char)cur[idx]) >> 8;
			smp &= 0xFF;
		}
		acc += inc;
		*left += (long)tabL[smp];
		left += 2;
		*right += (long)tabR[smp];
		right += 2;
	}

	if (ch->loopSize < 1L && cur + (acc >> 8) + 1 >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + (acc >> 8));
	}
	ch->lAC = acc & 0xFFUL;
	ch->lastVal = ((long)(signed char)cur[(acc - inc) >> 8]) << 8;
}

static void p5_mix_deluxe_16to16(Channel *ch, long *left, long *right,
                                 MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	long pan;
	long cvol;
	long gainL;
	long gainR;
	long idx;
	long smp;
	long prevSmp;

	count = intDriver->BufSize;
	pan = (long)intDriver->trackPan[ch->ID];
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));

	if (intDriver->DriverSettings.Oversampling) {
		DeclickStart(ch, left, right, intDriver);
	}

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	cvol = MADCalcChanVol(ch);
	gainR = (pan * intDriver->trackVol[ch->ID] * cvol) / 8000L;
	gainL = ((100L - pan) * intDriver->trackVol[ch->ID] * cvol) / 8000L;
	smp = 0L;

	while (count > 0L) {
		count--;
		idx = (long)(acc >> 8) * 2L;
		if (cur + idx + 2L >= maxP) {
			if (ch->loopSize < 1L) {
				if (intDriver->DriverSettings.Oversampling) {
					DeclickTail(ch, left, right, count,
					            (short)((gainL * smp) >> 6),
					            (short)((gainR * smp) >> 6));
				}
				break;
			}
			prevSmp = (count < intDriver->BufSize - 1L)
				? (long)(*(short *)(cur + ((acc - inc) >> 8) * 2L))
				: ch->lastVal;
			cur -= (ch->loopSize / 2L) * 2L;
			if (cur + idx < begP) {
				cur = begP - idx;
			}
			if (intDriver->DriverSettings.Oversampling) {
				DeclickLoop16(count, ch, left, right, intDriver,
				              prevSmp - (long)(*(short *)(cur + idx)));
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)(*(short *)(cur + idx));
		} else {
			smp = ((long)(*(short *)(cur + idx + 2L)) * (long)(acc & 0xFFUL) +
			       (long)(*(short *)(cur + idx)) * (long)(256UL - (acc & 0xFFUL))) >> 8;
		}
		acc += inc;
		*left += (gainL * smp) >> 6;
		left += 2;
		*right += (gainR * smp) >> 6;
		right += 2;
	}

	if (ch->loopSize < 1L && cur + ((acc >> 8) * 2L) + 2L >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + ((acc >> 8) * 2L));
	}
	ch->lAC = acc & 0xFFUL;
	ch->lastVal = (long)(*(short *)(cur + ((acc - inc) >> 8) * 2L));
}

static void p5_mix_deluxe_8to8(Channel *ch, short *left, short *right,
                               MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	long pan;
	long cvol;
	signed char *tabL;
	signed char *tabR;
	long idx;
	long smp;

	count = intDriver->BufSize;
	pan = (long)intDriver->trackPan[ch->ID];
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	cvol = MADCalcChanVol(ch);
	tabR = (signed char *)intDriver->volTable + ((pan * intDriver->trackVol[ch->ID] * cvol) / 8000L) * 256L;
	tabL = (signed char *)intDriver->volTable + (((100L - pan) * intDriver->trackVol[ch->ID] * cvol) / 8000L) * 256L;

	while (count-- > 0L) {
		idx = (long)(acc >> 8);
		if (cur + idx + 1 >= maxP) {
			if (ch->loopSize < 1L) {
				break;
			}
			cur -= ch->loopSize;
			if (cur + idx < begP) {
				cur = begP - idx;
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)cur[idx];
		} else {
			smp = ((long)(acc & 0xFFUL) * (long)(signed char)cur[idx + 1] +
			       (long)(256UL - (acc & 0xFFUL)) * (long)(signed char)cur[idx]) >> 8;
			smp &= 0xFF;
		}
		acc += inc;
		*left = (short)(*left + (short)tabL[smp]);
		left += 2;
		*right = (short)(*right + (short)tabR[smp]);
		right += 2;
	}

	if (ch->loopSize < 1L && cur + (acc >> 8) + 1 >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + (acc >> 8));
	}
	ch->lAC = acc & 0xFFUL;
}

static void p5_mix_deluxe_16to8(Channel *ch, short *left, short *right,
                                MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	long pan;
	long cvol;
	signed char *tabL;
	signed char *tabR;
	long idx;
	long smp;

	count = intDriver->BufSize;
	pan = (long)intDriver->trackPan[ch->ID];
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	cvol = MADCalcChanVol(ch);
	tabR = (signed char *)intDriver->volTable + ((pan * intDriver->trackVol[ch->ID] * cvol) / 8000L) * 256L;
	tabL = (signed char *)intDriver->volTable + (((100L - pan) * intDriver->trackVol[ch->ID] * cvol) / 8000L) * 256L;

	while (count-- > 0L) {
		idx = (long)(acc >> 8) * 2L;
		if (cur + idx + 2L >= maxP) {
			if (ch->loopSize < 1L) {
				break;
			}
			cur -= ch->loopSize;
			if (cur + idx < begP) {
				cur = begP - idx;
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)cur[idx];
		} else {
			smp = ((long)(acc & 0xFFUL) * (long)(signed char)cur[idx + 2L] +
			       (long)(256UL - (acc & 0xFFUL)) * (long)(signed char)cur[idx]) >> 8;
			smp &= 0xFF;
		}
		acc += inc;
		*left = (short)(*left + (short)tabL[smp]);
		left += 2;
		*right = (short)(*right + (short)tabR[smp]);
		right += 2;
	}

	if (ch->loopSize < 1L && cur + ((acc >> 8) * 2L) + 2L >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + ((acc >> 8) * 2L));
	}
	ch->lAC = acc & 0xFFUL;
}

/* -------------------------------------------------------------------------
 * Deluxe Panned Stereo Mixers (CODE 1 @ 0x0D55A..0x0E5DD)
 * ------------------------------------------------------------------------- */

void SampleInt8Deluxe16(Channel *ch, long *buf, MADDriverRec *intDriver)
{
	p5_mix_deluxe_8to16(ch, buf, buf + 1, intDriver);
}

void SampleInt16Deluxe16(Channel *ch, long *buf, MADDriverRec *intDriver)
{
	p5_mix_deluxe_16to16(ch, buf, buf + 1, intDriver);
}

void SampleDeluxe16(Channel *ch, long *buf, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Deluxe16(ch, buf, intDriver);
	} else if (ch->amp == 8L) {
		SampleInt8Deluxe16(ch, buf, intDriver);
	}
}

void DirectSaveDeluxe16(MADDriverRec *intDriver)
{
	short i;
	long n;
	long *src;
	short *dst;
	long v;

	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		SampleDeluxe16(&intDriver->chan[i], intDriver->mixBuf16, intDriver);
	}
	src = intDriver->mixBuf16;
	dst = (short *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize * 2L; n > 0L; n--) {
		v = *src;
		if (v > 32767L) {
			*dst = 32767;
		} else if (v < -32767L) {
			*dst = -32767;
		} else {
			*dst = (short)v;
		}
		*src++ = 0L;
		dst++;
	}
}

void SampleInt8Deluxe8(Channel *ch, short *buf, MADDriverRec *intDriver)
{
	p5_mix_deluxe_8to8(ch, buf, buf + 1, intDriver);
}

void SampleInt16Deluxe8(Channel *ch, short *buf, MADDriverRec *intDriver)
{
	p5_mix_deluxe_16to8(ch, buf, buf + 1, intDriver);
}

void SampleDeluxe8(Channel *ch, short *buf, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Deluxe8(ch, buf, intDriver);
	} else {
		SampleInt8Deluxe8(ch, buf, intDriver);
	}
}

void DirectSaveDeluxe8(MADDriverRec *intDriver)
{
	short i;
	long n;
	short *src;
	unsigned char *dst;

	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		SampleDeluxe8(&intDriver->chan[i], intDriver->mixBuf8, intDriver);
	}
	src = intDriver->mixBuf8;
	dst = (unsigned char *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize * 2L; n > 0L; n--) {
		*dst++ = intDriver->clipTab[*src];
		*src++ = 0;
	}
}

/* -------------------------------------------------------------------------
 * Deluxe MicroDelay Stereo Mixers (CODE 1 @ 0x0E5DE..0x0F7B7)
 * ------------------------------------------------------------------------- */

void SampleInt8Delay16(Channel *ch, long *buf, MADDriverRec *intDriver)
{
	long *left;
	long *right;
	long panL;

	panL = 100L - (long)intDriver->trackPan[ch->ID];
	if (panL < 51L) {
		left = buf + intDriver->microDelaySamples * 2L;
		right = buf + 1;
	} else {
		left = buf;
		right = buf + intDriver->microDelaySamples * 2L + 1;
	}
	p5_mix_deluxe_8to16(ch, left, right, intDriver);
}

void SampleInt16Delay16(Channel *ch, long *buf, MADDriverRec *intDriver)
{
	long *left;
	long *right;
	long panL;

	panL = 100L - (long)intDriver->trackPan[ch->ID];
	if (panL < 51L) {
		left = buf + intDriver->microDelaySamples * 2L;
		right = buf + 1;
	} else {
		left = buf;
		right = buf + intDriver->microDelaySamples * 2L + 1;
	}
	p5_mix_deluxe_16to16(ch, left, right, intDriver);
}

void SampleDelay16(Channel *ch, long *buf, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Delay16(ch, buf, intDriver);
	} else if (ch->amp == 8L) {
		SampleInt8Delay16(ch, buf, intDriver);
	}
}

void DirectSaveDelay16(MADDriverRec *intDriver)
{
	short i;
	long n;
	long *src;
	short *dst;
	long v;

	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		SampleDelay16(&intDriver->chan[i], intDriver->mixBuf16, intDriver);
	}
	src = intDriver->mixBuf16;
	dst = (short *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize * 2L; n > 0L; n--) {
		v = *src;
		if (v > 32767L) {
			*dst = 32767;
		} else if (v < -32767L) {
			*dst = -32767;
		} else {
			*dst = (short)v;
		}
		*src++ = 0L;
		dst++;
	}
}

void SampleInt8Delay8(Channel *ch, short *buf, MADDriverRec *intDriver)
{
	short *left;
	short *right;
	long panL;

	panL = 100L - (long)intDriver->trackPan[ch->ID];
	if (panL < 51L) {
		left = buf + intDriver->microDelaySamples * 2L;
		right = buf + 1;
	} else {
		left = buf;
		right = buf + intDriver->microDelaySamples * 2L + 1;
	}
	p5_mix_deluxe_8to8(ch, left, right, intDriver);
}

void SampleInt16Delay8(Channel *ch, short *buf, MADDriverRec *intDriver)
{
	short *left;
	short *right;
	long panL;

	panL = 100L - (long)intDriver->trackPan[ch->ID];
	if (panL < 51L) {
		left = buf + intDriver->microDelaySamples * 2L;
		right = buf + 1;
	} else {
		left = buf;
		right = buf + intDriver->microDelaySamples * 2L + 1;
	}
	p5_mix_deluxe_16to8(ch, left, right, intDriver);
}

void SampleDelay8(Channel *ch, short *buf, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Delay8(ch, buf, intDriver);
	} else {
		SampleInt8Delay8(ch, buf, intDriver);
	}
}

void DirectSaveDelay8(MADDriverRec *intDriver)
{
	short i;
	long n;
	short *src;
	unsigned char *dst;

	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		SampleDelay8(&intDriver->chan[i], intDriver->mixBuf8, intDriver);
	}
	src = intDriver->mixBuf8;
	dst = (unsigned char *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize * 2L; n > 0L; n--) {
		*dst++ = intDriver->clipTab[*src];
		*src++ = 0;
	}
}
