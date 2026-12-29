/* Realmz 3.3 -- SampleInt16Stereo16.c */

/************* SampleInt16Stereo16 (CODE 16 + 0x2A96, 390 B) *****************/
void SampleInt16Stereo16(Channel *ch, long *buf)
{
	long pan, vL, vR;
	short *cur, *maxp;
	short *ntab;
	short i, s;

	pan = gTrackPan[ch->ID];
	cur = (short *)ch->curPtr;
	maxp = (short *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vL = (pan * (long)(short)gTrackVol[ch->ID] * (long)ch->vol) / 8000L;
		vR = ((100L - pan) * (long)(short)gTrackVol[ch->ID] * (long)ch->vol) / 8000L;

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
				i--;
			}
			ch->curPtr = (unsigned char *)(cur + *ntab);
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)((unsigned char *)maxp - (unsigned char *)cur) * (long)ch->periodOld) / gSampleRateDiv) / 2;
			while (--i > 0) {
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->curSample = 0;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= (short *)ch->maxPtr) cur -= ch->loopSize / 2;
				s = cur[*ntab];
				*buf++ += (vL * s) >> 6;
				*buf++ += (vR * s) >> 6;
				ntab++;
				i--;
			}
			ch->curPtr = (unsigned char *)(cur + *ntab);
		}
	}
}
