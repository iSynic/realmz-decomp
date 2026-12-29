/* Realmz 3.3 -- SampleInt8Stereo8.c */

/*************** SampleInt8Stereo8 (CODE 16 + 0x2CB4, 374 B) *****************/
void SampleInt8Stereo8(Channel *ch, short *buf)
{
	short pan;
	unsigned char *cur, *maxp;
	short *ntab;
	char *vtabL, *vtabR;
	short i;
	unsigned char v;

	pan = gTrackPan[ch->ID];
	cur = (unsigned char *)ch->curPtr;
	maxp = (unsigned char *)ch->maxPtr;
	if (cur < maxp || ch->loopSize != 0) {
		ntab = *NoteTable[ch->periodOld];
		vtabL = (char *)(gVolTable + (((long)(short)gTrackVol[ch->ID] * (long)ch->vol * (long)pan) / 8000L) * 256L);
		vtabR = (char *)(gVolTable + (((long)(short)gTrackVol[ch->ID] * (long)ch->vol * (long)(100 - pan)) / 8000L) * 256L);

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
