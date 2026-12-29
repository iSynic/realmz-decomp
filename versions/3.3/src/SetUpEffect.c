/* Realmz 3.3 -- SetUpEffect.c */

/******************* SetUpEffect (CODE 16 + 0x2500, 816 B) *******************/
void SetUpEffect(Channel *ch)
{
	short noteIdx;

	switch (ch->cmd) {
	case 0:
		if (ch->arg == 0) {
			ch->arp[0] = 0;
		} else if (ch->note != 0) {
			noteIdx = ch->note + (ch->arg >> 4);
			if (noteIdx < 84) ch->arp[1] = PeriodTable[noteIdx][0];
			else DebugStr("\pTo LOW");
			noteIdx = ch->note + (ch->arg & 0x0F);
			if (noteIdx < 84) ch->arp[2] = PeriodTable[noteIdx][0];
			else DebugStr("\pTo LOW");
			ch->arpindex = 0;
			ch->arp[0] = ch->period;
		}
		break;

	case 1:
		if (ch->arg != 0) ch->slide = ch->arg;
		break;

	case 2:
		if (ch->arg != 0) ch->slide = ch->arg;
		break;

	case 3:
		if (ch->arg == 0) ch->pitchrate = ch->pitchrateOld;
		else ch->pitchrate = ch->arg;
		ch->pitchrateOld = ch->pitchrate;
		ch->arg = (unsigned char)ch->pitchrate;
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = PeriodTable[ch->noteOld][0];
		}
		break;

	case 4:
		if (ch->arg == 0) ch->arg = (unsigned char)ch->vibOld;
		else ch->vibOld = ch->arg;
		ch->vibPeriod = ch->period;
		if ((ch->arg >> 4) != 0) ch->vibrato = ch->arg >> 4;
		if ((ch->arg & 0x0F) != 0) ch->vibdepth = ch->arg & 0x0F;
		break;

	case 5:
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = PeriodTable[ch->noteOld][0];
		}
		DoVolSlide(ch, ch->arg);
		break;

	case 6:
		ch->vibPeriod = ch->period;
		DoVolSlide(ch, ch->arg);
		break;

	case 9:
		ch->curPtr = (void *)SamplePtr[ch->ins];
		ch->curPtr += (long)(*(short *)((char *)CurHeader + 0x4C + ch->ins * 0x34)) * (long)ch->arg * 256L;
		break;

	case 10:
		DoVolSlide(ch, ch->arg);
		break;

	case 12:
		ch->vol = ch->arg;
		if (ch->vol < 0) ch->vol = 0;
		else if (ch->vol > 64) ch->vol = 64;
		break;

	case 14:
		ch->cmd = 0;
		switch (ch->arg >> 4) {
		case 1:
			ch->period -= (ch->arg & 0x0F);
			break;
		case 2:
			ch->period += (ch->arg & 0x0F);
			break;
		case 5:
			ch->fineTune = ch->arg & 0x0F;
			ch->period = PeriodTable[ch->note][ch->fineTune];
			break;
		case 10:
			ch->vol += (ch->arg & 0x0F);
			if (ch->vol < 0) ch->vol = 0;
			else if (ch->vol > 64) ch->vol = 64;
			break;
		case 11:
			ch->vol -= (ch->arg & 0x0F);
			if (ch->vol < 0) ch->vol = 0;
			else if (ch->vol > 64) ch->vol = 64;
			break;
		}
		break;

	case 15:
		if (ch->arg < 32) {
			if (ch->arg != 0) gMadSpeed = ch->arg;
		} else {
			gTempo = ch->arg;
		}
		break;
	}
}
