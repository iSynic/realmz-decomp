/*
 * effects.c -- ProTracker/MADH Effects, Envelopes, Note Sequencer & Tick Driver
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x084A6..0x08C7B, 0x0B3CC..0x0C4F3,
 * 0x0C6C6..0x0C8B5).
 * 18 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* -------------------------------------------------------------------------
 * Effect Setup & Per-Tick Processing (CODE 1 @ 0x084A6..0x08C7B)
 * ------------------------------------------------------------------------- */

void DoVolCmd(Channel *ch, unsigned char arg)
{
	if ((arg & 0xF0) == 0) {
		ch->volSlide = -(long)(arg & 0x0F);
	} else {
		ch->volSlide = (long)(arg >> 4);
	}
}

void DoEffect(Channel *ch, short call, MADDriverRec *intDriver)
{
	unsigned char sub;
	unsigned char val;

	switch (ch->cmd) {
	case 0: /* Arpeggio */
		if (ch->arg != 0) {
			ch->arpindex++;
			if (ch->arpindex >= 3) {
				ch->arpindex = 0;
			}
			if (ch->arp[ch->arpindex] != 0L) {
				ch->period = ch->arp[ch->arpindex];
			}
		}
		break;

	case 1: /* Portamento Up */
		ch->period -= (ch->slide << 2);
		if (ch->period < intDriver->minPeriod) {
			ch->period = intDriver->minPeriod;
		}
		break;

	case 2: /* Portamento Down */
		ch->period += (ch->slide << 2);
		if (ch->period > intDriver->maxPeriod) {
			ch->period = intDriver->maxPeriod;
		}
		break;

	case 3: /* Tone Portamento */
		if (ch->period < ch->pitchgoal) {
			ch->period += (ch->pitchrate << 2);
			if (ch->period > ch->pitchgoal) {
				ch->period = ch->pitchgoal;
			}
		} else if (ch->period > ch->pitchgoal) {
			ch->period -= (ch->pitchrate << 2);
			if (ch->period < ch->pitchgoal) {
				ch->period = ch->pitchgoal;
			}
		}
		break;

	case 4: /* Vibrato */
		ch->viboffset = (ch->viboffset + ch->vibrato) & 63L;
		ch->period = ch->periodOld +
			((long)intDriver->vibTab[ch->viboffset] * ch->vibdepth >> 5);
		if (ch->period < intDriver->minPeriod) {
			ch->period = intDriver->minPeriod;
		}
		break;

	case 5: /* Tone Portamento + Volume Slide */
		if (ch->period < ch->pitchgoal) {
			ch->period += (ch->pitchrate << 2);
			if (ch->period > ch->pitchgoal) {
				ch->period = ch->pitchgoal;
			}
		} else if (ch->period > ch->pitchgoal) {
			ch->period -= (ch->pitchrate << 2);
			if (ch->period < ch->pitchgoal) {
				ch->period = ch->pitchgoal;
			}
		}
		ch->vol += ch->volSlide;
		if (ch->vol < 0L) {
			ch->vol = 0L;
		} else if (ch->vol > 64L) {
			ch->vol = 64L;
		}
		break;

	case 6: /* Vibrato + Volume Slide */
		ch->viboffset = (ch->viboffset + ch->vibrato) & 63L;
		ch->period = ch->periodOld +
			((long)intDriver->vibTab[ch->viboffset] * ch->vibdepth >> 5);
		ch->vol += ch->volSlide;
		if (ch->vol < 0L) {
			ch->vol = 0L;
		} else if (ch->vol > 64L) {
			ch->vol = 64L;
		}
		break;

	case 10: /* Volume Slide */
		ch->vol += ch->volSlide;
		if (ch->vol < 0L) {
			ch->vol = 0L;
		} else if (ch->vol > 64L) {
			ch->vol = 64L;
		}
		break;

	case 11: /* Position Jump */
		if (call == (short)(intDriver->speed - 1)) {
			intDriver->PL = (short)ch->arg;
			intDriver->PartitionReader = 0;
			if (intDriver->curMusic != 0L && intDriver->curMusic->header != 0L) {
				if (intDriver->PL >= (short)intDriver->curMusic->header->numPointers) {
					intDriver->PL = 0;
				}
				intDriver->Pat = (short)P5_OPOINTER(intDriver->curMusic->header, intDriver->PL);
			}
		}
		break;

	case 13: /* Pattern Break */
		if (call == (short)(intDriver->speed - 1)) {
			intDriver->PartitionReader = (short)(((ch->arg >> 4) * 10) + (ch->arg & 0x0F));
			intDriver->PL++;
			if (intDriver->curMusic != 0L && intDriver->curMusic->header != 0L) {
				if (intDriver->PL >= (short)intDriver->curMusic->header->numPointers) {
					intDriver->PL = 0;
				}
				intDriver->Pat = (short)P5_OPOINTER(intDriver->curMusic->header, intDriver->PL);
			}
		}
		break;

	case 14: /* Extended Effects */
		sub = (unsigned char)(ch->arg >> 4);
		val = (unsigned char)(ch->arg & 0x0F);
		if (sub == 9 && val != 0) {
			if ((call % (short)val) == 0) {
				ch->curPtr = ch->begPtr;
			}
		} else if (sub == 12) {
			if (call == (short)val) {
				ch->vol = 0L;
			}
		}
		break;

	default:
		ch->cmd = 0L;
		ch->arg = 0;
		break;
	}
}

void SetUpEffect(Channel *ch, MADDriverRec *intDriver)
{
	unsigned char sub;
	unsigned char val;

	if (ch->arg == 0) {
		if (ch->cmd != 0 && !(ch->cmd >= 7 && ch->cmd <= 11)) {
			ch->arg = (unsigned char)ch->oldArg[ch->cmd & 15];
		}
	} else {
		ch->oldArg[ch->cmd & 15] = (long)ch->arg;
	}

	switch (ch->cmd) {
	case 0: /* Arpeggio */
		if (ch->arg == 0) {
			ch->arp[0] = 0L;
		} else if (ch->note != P5_NOTE_NONE) {
			if ((short)(ch->note + (ch->arg >> 4)) < 96) {
				ch->arp[1] = GetPeriod((short)(ch->note + (ch->arg >> 4)),
				                       ch->fineTune, intDriver);
			}
			if ((short)(ch->note + (ch->arg & 0x0F)) < 96) {
				ch->arp[2] = GetPeriod((short)(ch->note + (ch->arg & 0x0F)),
				                       ch->fineTune, intDriver);
			}
			ch->arpindex = 0L;
			ch->arp[0] = ch->period;
		}
		break;

	case 1:
	case 2:
		if (ch->arg != 0) {
			ch->slide = (long)ch->arg;
		}
		break;

	case 3:
		ch->pitchrate = (long)ch->arg;
		if (ch->note == P5_NOTE_NONE) {
			if (ch->pitchgoal == 0L) {
				ch->pitchgoal = ch->period;
			}
		} else {
			ch->pitchgoal = GetPeriod((short)ch->note, ch->fineTune, intDriver);
		}
		break;

	case 4:
		if ((ch->arg >> 4) != 0) {
			ch->vibrato = (long)(ch->arg >> 4);
		}
		if ((ch->arg & 0x0F) != 0) {
			ch->vibdepth = (long)(ch->arg & 0x0F);
		}
		ch->periodOld = ch->period;
		break;

	case 5:
		if (ch->note == P5_NOTE_NONE) {
			if (ch->pitchgoal == 0L) {
				ch->pitchgoal = ch->period;
			}
		} else {
			ch->pitchgoal = GetPeriod((short)ch->note, ch->fineTune, intDriver);
		}
		DoVolCmd(ch, ch->arg);
		break;

	case 6:
		ch->periodOld = ch->period;
		DoVolCmd(ch, ch->arg);
		break;

	case 9:
		ch->curPtr = ch->begPtr + ((long)ch->arg << 8);
		break;

	case 10:
		DoVolCmd(ch, ch->arg);
		break;

	case 12:
		ch->vol = (long)ch->arg;
		if (ch->vol < 0L) {
			ch->vol = 0L;
		} else if (ch->vol > 64L) {
			ch->vol = 64L;
		}
		break;

	case 14:
		sub = (unsigned char)(ch->arg >> 4);
		val = (unsigned char)(ch->arg & 0x0F);
		if (sub == 1) {
			ch->period -= ((long)val << 2);
		} else if (sub == 2) {
			ch->period += ((long)val << 2);
		} else if (sub == 10) {
			ch->vol += (long)val;
			if (ch->vol > 64L) {
				ch->vol = 64L;
			}
		} else if (sub == 11) {
			ch->vol -= (long)val;
			if (ch->vol < 0L) {
				ch->vol = 0L;
			}
		}
		break;

	case 15:
		if (ch->arg < 0x20) {
			if (ch->arg != 0) {
				intDriver->speed = (short)ch->arg;
			}
		} else {
			intDriver->tempo = (short)ch->arg;
		}
		break;

	default:
		break;
	}
}

void DoVolEffect(Channel *ch, short call)
{
	unsigned char val;

	val = (unsigned char)(ch->volcmd & 0x0F);
	switch (ch->volcmd >> 4) {
	case 6: /* Volume slide down */
		ch->vol -= (long)val;
		if (ch->vol < 0L) {
			ch->vol = 0L;
		}
		break;
	case 7: /* Volume slide up */
		ch->vol += (long)val;
		if (ch->vol > 64L) {
			ch->vol = 64L;
		}
		break;
	case 8: /* Fine volume slide down */
		if (call == 1) {
			ch->vol -= (long)val;
			if (ch->vol < 0L) {
				ch->vol = 0L;
			}
		}
		break;
	case 9: /* Fine volume slide up */
		if (call == 1) {
			ch->vol += (long)val;
			if (ch->vol > 64L) {
				ch->vol = 64L;
			}
		}
		break;
	default:
		break;
	}
}

/* -------------------------------------------------------------------------
 * Channel Volume, Envelopes & Period Calculation (CODE 1 @ 0x0B3CC..0x0B927)
 * ------------------------------------------------------------------------- */

long MADCalcChanVol(Channel *ch)
{
	return (ch->volFade * ch->volEnv * ch->vol) / 0x1FFFC0L;
}

void MADResetChannels(MADDriverRec *intDriver)
{
	short i;
	short j;
	Channel *ch;

	for (i = 0; i < P5_MAX_TRACKS; i++) {
		ch = &intDriver->chan[i];
		ch->ID = (long)i;
		ch->begPtr = 0L;
		ch->maxPtr = 0L;
		ch->curPtr = 0L;
		ch->sizePtr = 0L;
		ch->amp = 8L;
		ch->loopBeg = 0L;
		ch->loopSize = 0L;
		ch->ins = 0L;
		ch->insOld = 0L;
		ch->fineTune = P5_DEFAULT_C2SPD;
		ch->note = P5_NOTE_NONE;
		ch->noteOld = P5_NOTE_NONE;
		ch->period = GetPeriod(P5_NOTE_NONE, P5_DEFAULT_C2SPD, intDriver);
		ch->periodOld = ch->period;
		ch->vol = 64L;
		ch->cmd = 0L;
		ch->arg = 0;
		ch->volcmd = 0;
		for (j = 0; j < 3; j++) {
			ch->arp[j] = 0L;
		}
		ch->arpindex = 0L;
		ch->viboffset = 0L;
		ch->vibdepth = 0L;
		ch->vibrato = 0L;
		ch->slide = 0L;
		ch->pitchgoal = 0L;
		ch->pitchrate = 0L;
		ch->volSlide = 0L;
		ch->samplePtr = 0L;
		for (j = 0; j < 16; j++) {
			ch->oldArg[j] = 0L;
		}
		ch->KeyOn = false;
		ch->a = 0;
		ch->b = 1;
		ch->p = 0;
		ch->volEnv = 64L;
		ch->volFade = 32767L;
		ch->lAC = 0UL;
		ch->lastBegPtr = 0L;
		ch->lastVal = 0L;
		ch->declickVal = 0L;
		ch->declickCnt = 0L;
		ch->lastVol = 0L;
		ch->declickVol = 0L;
		ch->trig = false;
	}

	intDriver->BufCounter = 0L;
	intDriver->TickCounter = 0L;
	for (i = 0; i < P5_MAX_TRACKS; i++) {
		intDriver->trackActive[i] = true;
	}
}

long MADInterpolateEnv(long p, long p1, long p2, long v1, long v2)
{
	if (p1 != p2) {
		return v1 + ((v2 - v1) * (p - p1)) / (p2 - p1);
	}
	return v1;
}

long MADEvalEnvPoint(long p, EnvRec *e1, EnvRec *e2)
{
	if (p < (long)e1->pos) {
		return (long)e1->val;
	}
	return MADInterpolateEnv(p, (long)e1->pos, (long)e2->pos,
	                         (long)e1->val, (long)e2->val);
}

void MADProcessFadeOut(Channel *ch, MADDriverRec *intDriver)
{
	InstrData *id;

	if (!ch->KeyOn && intDriver->curMusic != 0L && intDriver->curMusic->header != 0L) {
		id = &intDriver->curMusic->header->fid[ch->ins];
		ch->volFade -= (long)id->volFade;
		if (ch->volFade < 0L) {
			ch->volFade = 0L;
			ch->loopBeg = 0L;
			ch->loopSize = 0L;
		}
	}
}

void MADProcessVolEnv(Channel *ch, MADDriverRec *intDriver)
{
	InstrData *id;
	short a;
	short b;
	short p;
	long val;

	ch->volEnv = 64L;
	if (ch->ins < 0L || ch->samplePtr != 0L ||
	    intDriver->curMusic == 0L || intDriver->curMusic->header == 0L) {
		return;
	}

	id = &intDriver->curMusic->header->fid[ch->ins];
	if (id->volSize == 0 || (id->volType & P5_ENV_ON) == 0) {
		return;
	}

	a = ch->a;
	b = ch->b;
	p = ch->p;
	val = MADEvalEnvPoint((long)p, &id->volEnv[a], &id->volEnv[b]);

	if (!((id->volType & P5_ENV_SUSTAIN) != 0 && ch->KeyOn &&
	      a == (short)id->volSus && p == id->volEnv[a].pos)) {
		p++;
		if (p >= id->volEnv[b].pos) {
			a = b;
			b++;
			if ((id->volType & P5_ENV_LOOP) != 0) {
				if (b > (short)id->volEnd) {
					a = (short)id->volBeg;
					b = (short)(a + 1);
					p = id->volEnv[a].pos;
				}
			} else if (b >= (short)id->volSize) {
				b = a;
				p = ch->p;
			}
		}
	}

	ch->a = a;
	ch->b = b;
	ch->p = p;
	ch->volEnv = val;
}

void MADResetEnvelope(Channel *ch)
{
	ch->p = 0;
	ch->a = 0;
	ch->b = 1;
}

long GetPeriod(short note, long c2spd, MADDriverRec *intDriver)
{
	unsigned long period;

	if (note == P5_NOTE_NONE || note == P5_NOTE_OFF || c2spd == 0L) {
		return P5_DEFAULT_PERIOD;
	}
	period = (intDriver->lib->mytab[note % 12] * (unsigned long)P5_DEFAULT_C2SPD) >> (note / 12);
	period /= (unsigned long)c2spd;
	if (period == 0UL) {
		period = 1UL;
	}
	return (long)period;
}

/* -------------------------------------------------------------------------
 * Pattern Note Reader (CODE 1 @ 0x0B928)
 * ------------------------------------------------------------------------- */

void MADReadNote(Channel *ch, Cmd *cmd, MADDriverRec *intDriver)
{
	unsigned char ins;
	unsigned char note;
	unsigned char fx;
	unsigned char arg;
	unsigned char vol;
	short insIdx;
	unsigned char sampIdx;
	MADMusic *m;
	MADSpec *hdr;
	sData *sd;

	ins = cmd->ins;
	note = cmd->note;
	fx = cmd->cmd;
	arg = cmd->arg;
	vol = cmd->vol;

	/* Note-delay (EDx) */
	if (fx == 0x0E && (arg >> 4) == 0x0D) {
		if (intDriver->speedCounter == 0 && !ch->trig) {
			ch->trig = true;
			ch->trigPat = intDriver->Pat;
			ch->trigRow = intDriver->PartitionReader;
		}
		if (intDriver->speedCounter < (short)(arg & 0x0F)) {
			return;
		}
		ch->trig = false;
	} else {
		ch->trig = false;
	}

	if (ch->samplePtr != 0L || intDriver->curMusic == 0L || intDriver->curMusic->header == 0L) {
		return;
	}

	m = intDriver->curMusic;
	hdr = m->header;

	if (ins == 0 && (note == P5_NOTE_NONE || note == P5_NOTE_OFF)) {
		ch->note = P5_NOTE_NONE;
	} else {
		if (ins == 0) {
			ins = (unsigned char)ch->insOld;
		} else {
			ch->insOld = (long)ins;
		}

		if (ins != 0 && note == P5_NOTE_NONE) {
			if (ch->samp < (long)hdr->fid[ch->ins].numSamples) {
				sd = m->sample[ch->ins][ch->samp];
				if (sd != 0L && fx != 0x0A && fx != 0x0C) {
					ch->vol = (long)sd->vol;
					if (ch->vol > 64L) {
						ch->vol = 64L;
					}
					ch->volFade = 32767L;
				}
			}
		} else if (ins != 0 && note != P5_NOTE_NONE && note != P5_NOTE_OFF) {
			insIdx = (short)(ins - 1);
			if (insIdx >= P5_MAX_INSTRUMENTS) {
				insIdx = P5_MAX_INSTRUMENTS - 1;
			}
			sampIdx = hdr->fid[insIdx].what[note];
			if (intDriver->DriverSettings.driverMode == P5_DRV_MIDI) {
				ch->ins = (long)insIdx;
			}
			if ((short)sampIdx < hdr->fid[insIdx].numSamples) {
				sd = m->sample[insIdx][sampIdx];
				ch->ins = (long)insIdx;
				ch->amp = (long)sd->amp;
				ch->samp = (long)sampIdx;
				if (fx != 0x03 && fx != 0x05) {
					ch->lastBegPtr = 0L;
					ch->begPtr = sd->data;
					ch->curPtr = sd->data;
					ch->maxPtr = sd->data + sd->size;
					ch->sizePtr = sd->size;
					ch->lAC = 0UL;
					if (sd->loopSize < 3L) {
						ch->loopBeg = 0L;
						ch->loopSize = 0L;
					} else {
						ch->loopBeg = sd->loopBeg;
						ch->loopSize = sd->loopSize;
						ch->maxPtr = sd->data + sd->loopBeg + sd->loopSize;
					}
					ch->viboffset = 0L;
					if (fx != 0x0C) {
						ch->vol = (long)sd->vol;
						if (ch->vol > 64L) {
							ch->vol = 64L;
						}
					}
					ch->volFade = 32767L;
					MADResetEnvelope(ch);
				}
				intDriver->insVu[insIdx] = 64;
				intDriver->insChan[insIdx] = (short)ch->ID;
			}
		}

		if (note != P5_NOTE_NONE && note != P5_NOTE_OFF) {
			sampIdx = hdr->fid[ch->ins].what[note];
			if ((short)sampIdx < hdr->fid[ch->ins].numSamples) {
				sd = m->sample[ch->ins][sampIdx];
				ch->note = (long)((short)sd->relNote + (short)note);
				ch->fineTune = (long)sd->c2spd;
				ch->KeyOn = true;
				if (fx != 0x03 && fx != 0x05) {
					ch->period = GetPeriod((short)ch->note, ch->fineTune, intDriver);
					ch->period = ((long)intDriver->pitchFactor * ch->period) / 80L;
					ch->periodOld = ch->period;
				}
			}
			if (intDriver->DriverSettings.driverMode == P5_DRV_MIDI) {
				if (intDriver->midiNote[ch->ID] != -1) {
					MIDINoteOff(intDriver->midiIns[ch->ID],
					            intDriver->midiNote[ch->ID],
					            intDriver->midiVel[ch->ID], intDriver);
					intDriver->midiNote[ch->ID] = -1;
				}
				MIDINoteOn(ch, (short)ch->ins, (short)note, intDriver);
				intDriver->midiIns[ch->ID] = (short)ch->ins;
				intDriver->midiNote[ch->ID] = (short)note;
				intDriver->midiVel[ch->ID] = (short)ch->vol;
			}
		}
	}

	if (vol == P5_NOTE_NONE) {
		ch->volcmd = 0;
	} else if (vol >= 0x10 && vol <= 0x50) {
		ch->vol = (long)(vol - 0x10);
		if (ch->vol > 64L) {
			ch->vol = 64L;
		}
		ch->volcmd = 0;
	} else {
		ch->volcmd = vol;
	}

	ch->cmd = (long)fx;
	ch->arg = arg;
	SetUpEffect(ch, intDriver);

	if (ins != 0 && note != P5_NOTE_NONE) {
		intDriver->trackVu[ch->ID] = (short)ch->vol;
	}

	if (note == P5_NOTE_OFF) {
		ch->KeyOn = false;
		if (intDriver->DriverSettings.driverMode == P5_DRV_MIDI) {
			if (intDriver->midiNote[ch->ID] != -1) {
				MIDINoteOff(intDriver->midiIns[ch->ID],
				            intDriver->midiNote[ch->ID],
				            intDriver->midiVel[ch->ID], intDriver);
			}
			intDriver->midiNote[ch->ID] = -1;
		}
	}
}

/* -------------------------------------------------------------------------
 * Buffer Clear, Reverb Mix & Main Sequencer Tick Driver (CODE 1 @ 0x0BE0C..0x0C8B5)
 * ------------------------------------------------------------------------- */

void MADZeroBuf32(long *buf, long pairs)
{
	long n;

	n = pairs * 2L;
	while (n > 0L) {
		*buf++ = 0L;
		n--;
	}
}

void MADReverbMix8(unsigned char *src, unsigned char *dst, long count, long strength)
{
	long v;

	while (count > 0L) {
		v = (strength * ((long)*src - 128L)) / 100L + (long)*dst;
		if (v > 255L) {
			v = 255L;
		} else if (v < 0L) {
			v = 0L;
		}
		*dst++ = (unsigned char)v;
		src++;
		count--;
	}
}

void MADReverbMix16(short *src, short *dst, long count, long strength)
{
	long v;

	while (count > 0L) {
		v = (long)*dst + ((long)*src * strength) / 100L;
		if (v > 32767L) {
			v = 32767L;
		} else if (v < -32767L) {
			v = -32767L;
		}
		*dst++ = (short)v;
		src++;
		count--;
	}
}

void MADDirectSave(MADDriverRec *intDriver)
{
	long savedVol[P5_MAX_TRACKS];
	short i;

	for (i = 0; i < P5_MAX_TRACKS; i++) {
		savedVol[i] = intDriver->trackVol[i];
		intDriver->trackVol[i] = (intDriver->VolGlobal * intDriver->trackVol[i]) / 64L;
	}

	if (intDriver->DriverSettings.outPutBits == 8) {
		switch (intDriver->DriverSettings.outPutMode) {
		case P5_OUT_MONO:
			Sampler8Mono(intDriver);
			intDriver->IntDataPtr += intDriver->BufSize;
			break;
		case P5_OUT_STEREO:
			Sampler8Stereo(intDriver);
			intDriver->IntDataPtr += intDriver->BufSize * 2L;
			break;
		case P5_OUT_DELUXE:
			if (intDriver->DriverSettings.MicroDelay) {
				DirectSaveDelay8(intDriver);
			} else {
				DirectSaveDeluxe8(intDriver);
			}
			intDriver->IntDataPtr += intDriver->BufSize * 2L;
			intDriver->mixBuf8 += intDriver->BufSize * 2L;
			break;
		case P5_OUT_POLY:
		case P5_OUT_MULTI:
			Sampler8Multi(intDriver);
			intDriver->IntDataPtr += (long)intDriver->DriverSettings.numChn * intDriver->BufSize;
			break;
		default:
			break;
		}
	} else if (intDriver->DriverSettings.outPutBits == 16) {
		switch (intDriver->DriverSettings.outPutMode) {
		case P5_OUT_MONO:
			Sampler16Mono(intDriver);
			intDriver->IntDataPtr += intDriver->BufSize * 2L;
			break;
		case P5_OUT_STEREO:
			Sampler16Stereo(intDriver);
			intDriver->IntDataPtr += intDriver->BufSize * 4L;
			break;
		case P5_OUT_DELUXE:
			if (intDriver->DriverSettings.MicroDelay) {
				DirectSaveDelay16(intDriver);
			} else {
				DirectSaveDeluxe16(intDriver);
			}
			intDriver->IntDataPtr += intDriver->BufSize * 4L;
			intDriver->mixBuf16 += intDriver->BufSize * 2L;
			break;
		case P5_OUT_POLY:
		case P5_OUT_MULTI:
			Sampler16Multi(intDriver);
			intDriver->IntDataPtr += (long)intDriver->DriverSettings.numChn * intDriver->BufSize * 2L;
			break;
		default:
			break;
		}
	}

	for (i = 0; i < P5_MAX_TRACKS; i++) {
		intDriver->trackVol[i] = savedVol[i];
	}
}

void MADNoteTickUpdate(MADDriverRec *intDriver)
{
	Ptr savedIntPtr;
	long *savedMix16;
	short *savedMix8;
	long savedBufSize;
	long remaining;
	Boolean hitTick;
	short i;
	MADMusic *m;
	PatHeader *pat;

	m = intDriver->curMusic;
	if (m != 0L && m->musicUnderModification) {
		if (intDriver->DriverSettings.outPutBits == 8) {
			for (remaining = 0; remaining < intDriver->BufSize; remaining++) {
				intDriver->IntDataPtr[remaining] = (char)0x80;
			}
		} else if (intDriver->DriverSettings.outPutBits == 16) {
			short *p16 = (short *)intDriver->IntDataPtr;
			for (remaining = 0; remaining < intDriver->BufSize * 2L; remaining++) {
				p16[remaining] = 0;
			}
		}
		return;
	}

	savedIntPtr = intDriver->IntDataPtr;
	savedMix16 = intDriver->mixBuf16;
	savedMix8 = intDriver->mixBuf8;
	savedBufSize = intDriver->BufSize;
	remaining = savedBufSize;

	while (remaining > 0L) {
		intDriver->BufSize = intDriver->TickCounter - intDriver->BufCounter;
		if (intDriver->BufSize < 0L) {
			intDriver->BufSize = 0L;
		}
		hitTick = (intDriver->BufSize <= remaining);
		if (!hitTick) {
			intDriver->BufSize = remaining;
		}
		if (intDriver->BufSize > 0L) {
			MADDirectSave(intDriver);
			intDriver->BufCounter += intDriver->BufSize;
			remaining -= intDriver->BufSize;
		}
		if (!hitTick) {
			break;
		}

		/* Delayed notes (EDx) */
		if (m != 0L && intDriver->Reading) {
			for (i = 0; i < (short)m->header->numChn; i++) {
				if (intDriver->chan[i].trig) {
					pat = m->partition[intDriver->chan[i].trigPat];
					if (pat != 0L) {
						MADReadNote(&intDriver->chan[i],
						            GetMADCommand(intDriver->chan[i].trigRow, i, pat),
						            intDriver);
					}
				}
			}
		}

		intDriver->speedCounter++;
		if (intDriver->speedCounter < intDriver->speed) {
			if (m != 0L) {
				for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
					DoVolEffect(&intDriver->chan[i], intDriver->speedCounter);
					DoEffect(&intDriver->chan[i], intDriver->speedCounter, intDriver);
					MADProcessVolEnv(&intDriver->chan[i], intDriver);
					MADProcessFadeOut(&intDriver->chan[i], intDriver);
				}
				if (intDriver->Reading &&
				    intDriver->speedCounter == (short)(intDriver->speed - 1) &&
				    intDriver->PL >= (short)m->header->numPointers) {
					intDriver->PL = 0;
					intDriver->Pat = (short)P5_OPOINTER(m->header, 0);
					MADResetChannels(intDriver);
					if (!intDriver->DriverSettings.repeatMusic) {
						intDriver->Reading = false;
					}
					intDriver->musicEnd = true;
				}
			}
		} else {
			intDriver->speedCounter = 0;
			if (m != 0L) {
				pat = m->partition[intDriver->Pat];
				for (i = 0; i < (short)m->header->numChn; i++) {
					if (intDriver->Reading && intDriver->trackActive[i] && pat != 0L) {
						MADReadNote(&intDriver->chan[i],
						            GetMADCommand(intDriver->PartitionReader, i, pat),
						            intDriver);
					}
					MADProcessVolEnv(&intDriver->chan[i], intDriver);
					MADProcessFadeOut(&intDriver->chan[i], intDriver);
				}
				if (intDriver->Reading) {
					for (i = 0; i < P5_MAX_TRACKS; i++) {
						intDriver->trackActive[i] = true;
					}
					intDriver->PartitionReader++;
					if (pat != 0L && (long)intDriver->PartitionReader >= pat->size) {
						intDriver->PartitionReader = 0;
						intDriver->patChanged = true;
						if (intDriver->oneMoreByPass) {
							intDriver->PL++;
							intDriver->Pat = (short)P5_OPOINTER(m->header, intDriver->PL);
							if (intDriver->speed == 1 &&
							    intDriver->PL >= (short)m->header->numPointers) {
								intDriver->PL = 0;
								intDriver->Pat = (short)P5_OPOINTER(m->header, 0);
								MADResetChannels(intDriver);
								if (!intDriver->DriverSettings.repeatMusic) {
									intDriver->Reading = false;
								}
								intDriver->musicEnd = true;
							}
						}
					}
				}
			}
		}

		intDriver->TickCounter +=
			((intDriver->FreqBase / (long)intDriver->tempo) * 80L) /
			(long)intDriver->speedFactor;
	}

	intDriver->BufSize = savedBufSize;
	intDriver->IntDataPtr = savedIntPtr;
	intDriver->mixBuf16 = savedMix16;
	intDriver->mixBuf8 = savedMix8;

	/* MicroDelay tail shift */
	if (intDriver->DriverSettings.MicroDelay &&
	    intDriver->DriverSettings.outPutMode == P5_OUT_DELUXE) {
		if (intDriver->DriverSettings.outPutBits == 8) {
			BlockMove((Ptr)(intDriver->mixBuf8 + intDriver->BufSize * 2L),
			          (Ptr)intDriver->mixBuf8,
			          intDriver->microDelaySamples * 4L);
			MADZeroBuf32((long *)(intDriver->mixBuf8 + intDriver->microDelaySamples * 2L),
			             (intDriver->BufSize + 1L) / 2L);
		} else if (intDriver->DriverSettings.outPutBits == 16) {
			BlockMove((Ptr)(intDriver->mixBuf16 + intDriver->BufSize * 2L),
			          (Ptr)intDriver->mixBuf16,
			          intDriver->microDelaySamples * 8L);
			MADZeroBuf32(intDriver->mixBuf16 + intDriver->microDelaySamples * 2L,
			             intDriver->BufSize);
		}
	}

	if (intDriver->DriverSettings.antiAliasing) {
		ApplyAntiAliasing(intDriver);
	}
	if (intDriver->DriverSettings.surround) {
		ApplySurround(intDriver);
	}
	if (intDriver->DriverSettings.Reverb &&
	    intDriver->BufSize < intDriver->reverbSamples &&
	    (intDriver->DriverSettings.outPutMode == P5_OUT_STEREO ||
	     intDriver->DriverSettings.outPutMode == P5_OUT_DELUXE)) {
		if (intDriver->DriverSettings.outPutBits == 8) {
			MADReverbMix8((unsigned char *)intDriver->reverbBuf,
			              (unsigned char *)intDriver->IntDataPtr,
			              intDriver->BufSize * 2L,
			              intDriver->DriverSettings.ReverbStrength);
			BlockMove(intDriver->reverbBuf + intDriver->BufSize * 2L,
			          intDriver->reverbBuf,
			          (intDriver->reverbSamples - intDriver->BufSize) * 2L);
			BlockMove(intDriver->IntDataPtr,
			          intDriver->reverbBuf + (intDriver->reverbSamples - intDriver->BufSize) * 2L,
			          intDriver->BufSize * 2L);
		} else if (intDriver->DriverSettings.outPutBits == 16) {
			MADReverbMix16((short *)intDriver->reverbBuf,
			               (short *)intDriver->IntDataPtr,
			               intDriver->BufSize * 2L,
			               intDriver->DriverSettings.ReverbStrength);
			BlockMove(intDriver->reverbBuf + intDriver->BufSize * 4L,
			          intDriver->reverbBuf,
			          (intDriver->reverbSamples - intDriver->BufSize) * 4L);
			BlockMove(intDriver->IntDataPtr,
			          intDriver->reverbBuf + (intDriver->reverbSamples - intDriver->BufSize) * 4L,
			          intDriver->BufSize * 4L);
		}
	}
}
