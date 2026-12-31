/* Realmz 3.3 -- SampleInt16Multi_16.c */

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
