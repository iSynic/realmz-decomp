/* Realmz 3.3 -- SampleInt16Multi_8.c */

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
