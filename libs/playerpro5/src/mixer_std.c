/*
 * mixer_std.c -- Standard 8-bit & 16-bit Mono/Stereo/Multi-Channel Mixers
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x0F7B8..0x1119B).
 * 18 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* -------------------------------------------------------------------------
 * 8-bit Output Mixers (CODE 1 @ 0x0F7B8..0x103AF)
 * ------------------------------------------------------------------------- */

void SampleInt8Stereo(Channel *ch, unsigned char *dst, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	signed char *vtab;
	long vol;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize <= 0L) {
		return;
	}

	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;
	vtab = (signed char *)intDriver->volTable + vol * 256L;

	if (cur + ((acc + (unsigned long)count * inc) >> 8) + 1 < maxP) {
		if (!intDriver->DriverSettings.Interpolation) {
			while (count-- > 0L) {
				*dst = (unsigned char)((signed char)*dst + vtab[cur[acc >> 8]]);
				acc += inc;
				dst += 2;
			}
		} else {
			while (count-- > 0L) {
				idx = (long)(acc >> 8);
				smp = ((long)(acc & 0xFFUL) * (long)(signed char)cur[idx + 1] +
				       (long)(256UL - (acc & 0xFFUL)) * (long)(signed char)cur[idx]) >> 8;
				*dst = (unsigned char)((signed char)*dst + vtab[smp & 0xFF]);
				acc += inc;
				dst += 2;
			}
		}
		ch->curPtr = (Ptr)(cur + (acc >> 8));
	} else {
		while (count-- > 0L) {
			idx = (long)(acc >> 8);
			if (cur + idx + (intDriver->DriverSettings.Interpolation ? 1 : 0) >= maxP) {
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
			*dst = (unsigned char)((signed char)*dst + vtab[smp]);
			acc += inc;
			dst += 2;
		}
		if (ch->loopSize < 1L) {
			ch->samplePtr = 0L;
			ch->curPtr = ch->maxPtr;
		} else {
			ch->curPtr = (Ptr)(cur + (acc >> 8));
		}
	}
	ch->lAC = acc & 0xFFUL;
}

void SampleInt16Stereo8(Channel *ch, unsigned char *dst, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	signed char *vtab;
	long vol;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;
	vtab = (signed char *)intDriver->volTable + vol * 256L;

	while (count-- > 0L) {
		idx = (long)(acc >> 8);
		if (cur + idx * 2L + 2L >= maxP) {
			if (ch->loopSize < 1L) {
				break;
			}
			cur -= ch->loopSize;
			if (cur + idx * 2L < begP) {
				cur = begP - idx * 2L;
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)cur[idx * 2L];
		} else {
			smp = ((long)(acc & 0xFFUL) * (long)(signed char)cur[idx * 2L + 2L] +
			       (long)(256UL - (acc & 0xFFUL)) * (long)(signed char)cur[idx * 2L]) >> 8;
			smp &= 0xFF;
		}
		*dst = (unsigned char)((signed char)*dst + vtab[smp]);
		acc += inc;
		dst += 2;
	}
	if (ch->loopSize < 1L && cur + ((acc >> 8) * 2L) + 2L >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + ((acc >> 8) * 2L));
	}
	ch->lAC = acc & 0xFFUL;
}

void SampleInt8Multi(Channel *ch, unsigned char *dst, long stride, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	signed char *vtab;
	long vol;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize <= 0L) {
		return;
	}

	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;
	vtab = (signed char *)intDriver->volTable + vol * 256L;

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
		*dst = (unsigned char)((signed char)*dst + vtab[smp]);
		acc += inc;
		dst += stride;
	}
	if (ch->loopSize < 1L && cur + (acc >> 8) + 1 >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + (acc >> 8));
	}
	ch->lAC = acc & 0xFFUL;
}

void SampleInt16Multi8(Channel *ch, unsigned char *dst, long stride, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	signed char *vtab;
	long vol;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;
	vtab = (signed char *)intDriver->volTable + vol * 256L;

	while (count-- > 0L) {
		idx = (long)(acc >> 8);
		if (cur + idx * 2L + 2L >= maxP) {
			if (ch->loopSize < 1L) {
				break;
			}
			cur -= ch->loopSize;
			if (cur + idx * 2L < begP) {
				cur = begP - idx * 2L;
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)cur[idx * 2L];
		} else {
			smp = ((long)(acc & 0xFFUL) * (long)(signed char)cur[idx * 2L + 2L] +
			       (long)(256UL - (acc & 0xFFUL)) * (long)(signed char)cur[idx * 2L]) >> 8;
			smp &= 0xFF;
		}
		*dst = (unsigned char)((signed char)*dst + vtab[smp]);
		acc += inc;
		dst += stride;
	}
	if (ch->loopSize < 1L && cur + ((acc >> 8) * 2L) + 2L >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + ((acc >> 8) * 2L));
	}
	ch->lAC = acc & 0xFFUL;
}

void Sample8Stereo(Channel *ch, unsigned char *dst, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Stereo8(ch, dst, intDriver);
	} else {
		SampleInt8Stereo(ch, dst, intDriver);
	}
}

void Sample8Multi(Channel *ch, unsigned char *dst, long stride, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Multi8(ch, dst, stride, intDriver);
	} else {
		SampleInt8Multi(ch, dst, stride, intDriver);
	}
}

void Sampler8Mono(MADDriverRec *intDriver)
{
	long n;
	unsigned char *p;
	short i;

	p = (unsigned char *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize; n > 0L; n--) {
		*p++ = 0x80;
	}
	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		Sample8Multi(&intDriver->chan[i], (unsigned char *)intDriver->IntDataPtr,
		             1L, intDriver);
	}
}

void Sampler8Stereo(MADDriverRec *intDriver)
{
	long n;
	unsigned char *p;
	short i;

	p = (unsigned char *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize * 2L; n > 0L; n--) {
		*p++ = 0x80;
	}
	for (i = 0; i < intDriver->DriverSettings.numChn; i += 2) {
		Sample8Stereo(&intDriver->chan[i],
		              (unsigned char *)intDriver->IntDataPtr, intDriver);
		Sample8Stereo(&intDriver->chan[i + 1],
		              (unsigned char *)intDriver->IntDataPtr + 1, intDriver);
	}
}

void Sampler8Multi(MADDriverRec *intDriver)
{
	long n;
	unsigned char *p;
	short i;
	long stride;

	stride = (long)intDriver->DriverSettings.numChn;
	p = (unsigned char *)intDriver->IntDataPtr;
	for (n = stride * intDriver->BufSize; n > 0L; n--) {
		*p++ = 0x80;
	}
	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		Sample8Multi(&intDriver->chan[i],
		             (unsigned char *)intDriver->IntDataPtr + i, stride, intDriver);
	}
}

/* -------------------------------------------------------------------------
 * 16-bit Output Mixers (CODE 1 @ 0x103B0..0x1119B)
 * ------------------------------------------------------------------------- */

void SampleInt8Stereo16(Channel *ch, short *dst, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	short *vtab;
	short *p;
	long vol;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));

	if (ch->lastBegPtr != ch->begPtr && ch->lastVal != 0L) {
		ch->declickCnt = 500L;
		ch->declickVal = ch->lastVal;
		ch->lastVal = 0L;
		ch->lastBegPtr = ch->begPtr;
	}
	if (ch->declickCnt > 0L) {
		p = dst;
		for (idx = count; idx > 0L; idx--) {
			*p = (short)(*p + (short)((ch->declickCnt * ch->declickVal) / 500L));
			if (ch->declickCnt > 0L) {
				ch->declickCnt--;
			}
			p += 2;
		}
	}

	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;
	vtab = (short *)intDriver->volTable + vol * 256L;
	smp = 0L;

	while (count > 0L) {
		idx = (long)(acc >> 8);
		if (cur + idx + 1 >= maxP) {
			if (ch->loopSize < 1L) {
				ch->lastVal = (long)vtab[smp & 0xFF];
				while (count-- > 0L) {
					*dst = (short)(*dst + (short)ch->lastVal);
					dst += 2;
				}
				ch->lastBegPtr = 0L;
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
		*dst = (short)(*dst + vtab[smp]);
		acc += inc;
		dst += 2;
		count--;
	}

	ch->lastVal = (long)vtab[smp & 0xFF];
	if (ch->loopSize < 1L && cur + (acc >> 8) + 1 >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + (acc >> 8));
	}
	ch->lAC = acc & 0xFFUL;
}

void SampleInt16Stereo16(Channel *ch, short *dst, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	long vol;
	long div;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	div = (long)intDriver->mixTracks << 6;
	if (div < 1L) {
		div = 64L;
	}
	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;

	while (count-- > 0L) {
		idx = (long)(acc >> 8) * 2L;
		if (cur + idx + 2L >= maxP) {
			if (ch->loopSize < 1L) {
				break;
			}
			cur -= (ch->loopSize / 2L) * 2L;
			if (cur + idx < begP) {
				cur = begP - idx;
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)(*(short *)(cur + idx));
		} else {
			smp = ((long)(*(short *)(cur + idx + 2L)) * (long)(acc & 0xFFUL) +
			       (long)(*(short *)(cur + idx)) * (long)(256UL - (acc & 0xFFUL))) >> 8;
		}
		*dst = (short)(*dst + (short)((smp * vol) / div));
		acc += inc;
		dst += 2;
	}

	if (ch->loopSize < 1L && cur + ((acc >> 8) * 2L) + 2L >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + ((acc >> 8) * 2L));
	}
	ch->lAC = acc & 0xFFUL;
}

void Sample16Stereo(Channel *ch, short *dst, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Stereo16(ch, dst, intDriver);
	} else {
		SampleInt8Stereo16(ch, dst, intDriver);
	}
}

void Sampler16Stereo(MADDriverRec *intDriver)
{
	long n;
	short *p;
	short i;

	p = (short *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize * 2L; n > 0L; n--) {
		*p++ = 0;
	}
	for (i = 0; i < intDriver->DriverSettings.numChn; i += 2) {
		Sample16Stereo(&intDriver->chan[i],
		               (short *)intDriver->IntDataPtr, intDriver);
		Sample16Stereo(&intDriver->chan[i + 1],
		               (short *)intDriver->IntDataPtr + 1, intDriver);
	}
}

void SampleInt8Multi16(Channel *ch, short *dst, long stride, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	short *vtab;
	long vol;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;
	vtab = (short *)intDriver->volTable + vol * 256L;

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
		*dst = (short)(*dst + vtab[smp]);
		acc += inc;
		dst += stride;
	}

	if (ch->loopSize < 1L && cur + (acc >> 8) + 1 >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + (acc >> 8));
	}
	ch->lAC = acc & 0xFFUL;
}

void SampleInt16Multi16(Channel *ch, short *dst, long stride, MADDriverRec *intDriver)
{
	long count;
	unsigned long acc;
	unsigned long inc;
	unsigned char *cur;
	unsigned char *maxP;
	unsigned char *begP;
	long vol;
	long div;
	long idx;
	long smp;

	count = intDriver->BufSize;
	acc = ch->lAC;
	inc = 0xDA779000UL / ((unsigned long)ch->period * (intDriver->DriverSettings.outPutRate >> 16));
	cur = (unsigned char *)ch->curPtr;
	maxP = (unsigned char *)ch->maxPtr;
	begP = (unsigned char *)ch->begPtr;
	if (cur >= maxP && ch->loopSize == 0L) {
		return;
	}

	div = (long)intDriver->mixTracks << 6;
	if (div < 1L) {
		div = 64L;
	}
	vol = (intDriver->trackVol[ch->ID] * MADCalcChanVol(ch)) / 64L;

	while (count-- > 0L) {
		idx = (long)(acc >> 8) * 2L;
		if (cur + idx + 2L >= maxP) {
			if (ch->loopSize < 1L) {
				break;
			}
			cur -= (ch->loopSize / 2L) * 2L;
			if (cur + idx < begP) {
				cur = begP - idx;
			}
		}
		if (!intDriver->DriverSettings.Interpolation) {
			smp = (long)(*(short *)(cur + idx));
		} else {
			smp = ((long)(*(short *)(cur + idx + 2L)) * (long)(acc & 0xFFUL) +
			       (long)(*(short *)(cur + idx)) * (long)(256UL - (acc & 0xFFUL))) >> 8;
		}
		*dst = (short)(*dst + (short)((smp * vol) / div));
		acc += inc;
		dst += stride;
	}

	if (ch->loopSize < 1L && cur + ((acc >> 8) * 2L) + 2L >= maxP) {
		ch->samplePtr = 0L;
		ch->curPtr = ch->maxPtr;
	} else {
		ch->curPtr = (Ptr)(cur + ((acc >> 8) * 2L));
	}
	ch->lAC = acc & 0xFFUL;
}

void Sample16Multi(Channel *ch, short *dst, long stride, MADDriverRec *intDriver)
{
	if (ch->amp == 16L) {
		SampleInt16Multi16(ch, dst, stride, intDriver);
	} else {
		SampleInt8Multi16(ch, dst, stride, intDriver);
	}
}

void Sampler16Multi(MADDriverRec *intDriver)
{
	long n;
	short *p;
	short i;
	long stride;

	stride = (long)intDriver->DriverSettings.numChn;
	p = (short *)intDriver->IntDataPtr;
	for (n = stride * intDriver->BufSize; n > 0L; n--) {
		*p++ = 0;
	}
	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		Sample16Multi(&intDriver->chan[i],
		              (short *)intDriver->IntDataPtr + i, stride, intDriver);
	}
}

void Sampler16Mono(MADDriverRec *intDriver)
{
	long n;
	short *p;
	short i;

	p = (short *)intDriver->IntDataPtr;
	for (n = intDriver->BufSize; n > 0L; n--) {
		*p++ = 0;
	}
	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		Sample16Multi(&intDriver->chan[i],
		              (short *)intDriver->IntDataPtr, 1L, intDriver);
	}
}
