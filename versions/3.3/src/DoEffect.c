/* Realmz 3.3 -- DoEffect.c */

/******************* DoEffect (CODE 16 + 0x224E, 690 B) **********************/
void DoEffect(Channel *ch, short tick)
{
	switch (ch->cmd) {
	case 0:
		if (ch->arp[0]) {
			ch->arpindex++;
			if (ch->arpindex > 2) ch->arpindex = 0;
			ch->period = ch->arp[ch->arpindex];
		}
		break;

	case 1:
		if (ch->period > 13) {
			ch->period -= ch->slide;
		}
		break;

	case 2:
		if (ch->period < 1918) {
			ch->period += ch->slide;
		}
		break;

	case 3:
		if (ch->period != ch->pitchgoal) {
			if (ch->period < ch->pitchgoal) {
				ch->period += ch->pitchrate;
				if (ch->period > ch->pitchgoal) {
					ch->cmd = 0;
					ch->period = ch->pitchgoal;
				}
			} else if (ch->period > ch->pitchgoal) {
				ch->period -= ch->pitchrate;
				if (ch->period < ch->pitchgoal) {
					ch->cmd = 0;
					ch->period = ch->pitchgoal;
				}
			}
		}
		break;

	case 4:
		ch->viboffset += ch->vibrato;
		ch->viboffset &= 0x3F;
		ch->period = (short)(((long)ch->vibdepth * (long)vibtab[ch->viboffset]) / 256) + ch->vibPeriod;
		break;

	case 5:
		ch->cmd = 3;
		DoEffect(ch, tick);
		ch->cmd = 10;
		DoEffect(ch, tick);
		ch->cmd = 5;
		break;

	case 6:
		ch->cmd = 4;
		DoEffect(ch, tick);
		ch->cmd = 10;
		DoEffect(ch, tick);
		ch->cmd = 6;
		break;

	case 10:
		ch->vol += ch->volcmd;
		if (ch->vol < 0) ch->vol = 0;
		else if (ch->vol > 64) ch->vol = 64;
		break;

	case 11:
		if (tick == gMadSpeed - 1) {
			gOrderPos = ch->arg;
			gPatIdx = CurHeader->oPointers[gOrderPos];
			if (ch->arg >= CurHeader->numPointers) {
				gOrderPos = 0;
				gPatIdx = CurHeader->oPointers[0];
				CleanDriver();
				if (!gLoopMusic) gPlaying = FALSE;
				gEndReached = TRUE;
			}
			gPatPos = 0;
			ch->cmd = 0;
			ch->arg = 0;
		}
		break;

	case 13:
		if (tick == gMadSpeed - 1) {
			if (gPatPos != 0) {
				gOrderPos++;
				gPatIdx = CurHeader->oPointers[gOrderPos];
			}
			gPatPos = (ch->arg & 0x0F) + (ch->arg >> 4) * 10;
			if (gOrderPos >= CurHeader->numPointers) {
				gOrderPos = 0;
				gPatIdx = CurHeader->oPointers[0];
				CleanDriver();
				if (!gLoopMusic) gPlaying = FALSE;
				gEndReached = TRUE;
			}
			ch->cmd = 0;
			ch->arg = 0;
		}
		break;

	default:
		ch->cmd = 0;
		return;
	}

	if (tick == gMadSpeed - 1) {
		ch->arg = 0;
		ch->cmd = 0;
	}
}
