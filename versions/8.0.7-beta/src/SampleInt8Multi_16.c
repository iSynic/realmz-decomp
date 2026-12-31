/* Realmz 3.3 -- SampleInt8Multi_16.c */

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
