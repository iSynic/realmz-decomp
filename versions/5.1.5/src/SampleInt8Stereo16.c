/* Realmz 3.3 -- SampleInt8Stereo16.c */
/************* SampleInt8Stereo16 (CODE 16 + 0x2914, 386 B) ******************/
void SampleInt8Stereo16(Channel *ch, long *buf)
{
	long pan;
	unsigned char *cur, *maxp;
	short *ntab;
	short *vtabL, *vtabR;
	short i;
	short v;

	pan = gTrackPan[ch->ID];
	cur = (unsigned char *)ch->curPtr;
	maxp = (unsigned char *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vtabL = (short *)(gVolTable + ((pan * (short)(gTrackVol[ch->ID] * ch->vol)) / 8000L) * 512L);
		vtabR = (short *)(gVolTable + (((100L - pan) * (short)(gTrackVol[ch->ID] * ch->vol)) / 8000L) * 512L);

		if (cur + ntab[gBufSize - 1] < maxp) {
			i = (short)gBufSize;
			while (i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (void *)(cur + *ntab);
		} else if (ch->loopSize <= 0) {
			i = (short)(((long)(maxp - cur) * (long)ch->periodOld) / gSampleRateDiv);
			while (--i > 0) {
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
			}
			ch->curPtr = ch->maxPtr;
			ch->curSample = 0;
		} else {
			i = (short)gBufSize;
			while (i > 0) {
				if (cur + *ntab >= (unsigned char *)ch->maxPtr) cur -= ch->loopSize;
				v = cur[*ntab];
				*buf++ += vtabL[v];
				*buf++ += vtabR[v];
				ntab++;
				i--;
			}
			ch->curPtr = (void *)(cur + *ntab);
		}
	}
}
