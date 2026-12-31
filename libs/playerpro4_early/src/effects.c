/*
 * effects.c -- Early PlayerPRO 4 / MADLibrary sequencer & ProTracker/MAD effects
 */

#include "PlayerPRO4Early.h"

Cmd *GetMADCommand(short row, short track, PatHeader *pat)
{
	Cmd *base;

	if (row < 0)
		row = 0;
	else if (row >= pat->size)
		row = (short)pat->size - 1;
	base = (Cmd *)((char *)pat + sizeof(PatHeader));
	return &base[pat->size * track + row];
}

void DoVolSlide(Channel *ch, unsigned char arg)
{
	short lo, hi;

	lo = arg & 0x0F;
	hi = arg;
	if (lo != 0)
		ch->volcmd = -lo;
	else
		ch->volcmd = hi >> 4;
}

void CheckPeriod(Channel *ch, Boolean dir)
{
	short p;

	p = ch->period;
	if (p < P4E_PERIOD_MIN)
		ch->period = P4E_PERIOD_MIN;
	else if (p > P4E_PERIOD_MAX)
		ch->period = P4E_PERIOD_MAX;
	ch->periodFreq = (short)(ch->period / 10);
	if (dir) {
		while (!gFreqTable[ch->periodFreq])
			ch->periodFreq++;
	} else {
		while (!gFreqTable[ch->periodFreq])
			ch->periodFreq--;
	}
}

void DoEffect(Channel *ch, short tick)
{
	short delta;

	switch (ch->cmd) {
	case 0:
		if (ch->arp[0]) {
			ch->arpindex++;
			if (ch->arpindex >= 3)
				ch->arpindex = 0;
			ch->period = ch->arp[ch->arpindex];
		}
		break;

	case 1:
		ch->period -= (short)(ch->slide * 10);
		break;

	case 2:
		ch->period += (short)(ch->slide * 10);
		break;

	case 3:
		if (ch->period != ch->pitchgoal) {
			if (ch->period < ch->pitchgoal) {
				ch->period += (short)(ch->pitchrate * 10);
				if (ch->period > ch->pitchgoal)
					ch->period = ch->pitchgoal;
			} else if (ch->period > ch->pitchgoal) {
				ch->period -= (short)(ch->pitchrate * 10);
				if (ch->period < ch->pitchgoal)
					ch->period = ch->pitchgoal;
			}
		}
		break;

	case 4:
		ch->viboffset += ch->vibrato;
		ch->viboffset &= 0x3F;
		delta = (short)(((long)ch->vibdepth * (long)gVibTab[ch->viboffset]) / 256);
		ch->period += (short)(delta * 10);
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
		if (ch->vol < 0)
			ch->vol = 0;
		else if (ch->vol > 64)
			ch->vol = 64;
		break;

	case 11:
		if (tick == gSpeed - 1) {
			gPL = ch->arg;
			gPat = gCurMusic->oPointers[gPL];
			ch->cmd = 0;
		}
		break;

	case 13:
		if (tick == gSpeed - 1) {
			gPL++;
			gPat = gCurMusic->oPointers[gPL];
			gPartitionReader = (short)(((ch->arg >> 4) * 10) + (ch->arg & 0x0F));
			ch->cmd = 0;
		}
		break;

	default:
		ch->cmd = 0;
		break;
	}
}

void SetUpEffect(Channel *ch)
{
	short noteIdx;
	unsigned char arg;

	switch (ch->cmd) {
	case 0:
		if (ch->arg == 0) {
			ch->arp[0] = 0;
		} else {
			noteIdx = (short)(ch->note + (ch->arg >> 4));
			if (noteIdx < P4E_NUM_NOTES)
				ch->arp[1] = gPeriodTable[noteIdx];
			else
				DebugStr("\pTo HI");
			noteIdx = (short)(ch->note + (ch->arg & 0x0F));
			if (noteIdx < P4E_NUM_NOTES)
				ch->arp[2] = gPeriodTable[noteIdx];
			else
				DebugStr("\pTo LOW");
			ch->arpindex = 0;
			ch->arp[0] = ch->period;
		}
		break;

	case 1:
		if (ch->arg != 0)
			ch->slide = ch->arg;
		break;

	case 2:
		if (ch->arg != 0)
			ch->slide = ch->arg;
		break;

	case 3:
		if (ch->arg != 0)
			ch->pitchrate = ch->arg;
		else
			ch->pitchrate = ch->pitchrateOld;
		ch->pitchrateOld = ch->pitchrate;
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = gPeriodTable[ch->noteOld];
		}
		break;

	case 4:
		if (ch->arg == 0)
			ch->arg = (unsigned char)ch->vibOld;
		else
			ch->vibOld = ch->arg;
		ch->vibrato = ch->arg >> 4;
		ch->vibdepth = ch->arg & 0x0F;
		break;

	case 5:
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = gPeriodTable[ch->noteOld];
		}
		DoVolSlide(ch, ch->arg);
		break;

	case 6:
		DoVolSlide(ch, ch->arg);
		break;

	case 9:
		ch->curPtr = gMusic.sample[ch->ins] + ((long)ch->arg << 8);
		break;

	case 10:
		DoVolSlide(ch, ch->arg);
		break;

	case 12:
		ch->vol = ch->arg;
		if (ch->vol < 0)
			ch->vol = 0;
		else if (ch->vol > 64)
			ch->vol = 64;
		break;

	case 14:
		ch->cmd = 0;
		arg = ch->arg;
		switch (arg >> 4) {
		case 1:
			ch->period -= (short)((arg & 0x0F) * 10);
			break;
		case 2:
			ch->period += (short)((arg & 0x0F) * 10);
			break;
		case 10:
			ch->vol += (short)(arg & 0x0F);
			if (ch->vol < 0)
				ch->vol = 0;
			else if (ch->vol > 64)
				ch->vol = 64;
			break;
		case 11:
			ch->vol -= (short)(arg & 0x0F);
			if (ch->vol < 0)
				ch->vol = 0;
			else if (ch->vol > 64)
				ch->vol = 64;
			break;
		}
		break;

	case 15:
		arg = ch->arg;
		if (arg < 32) {
			if (arg != 0)
				gSpeed = arg;
			gTempo = 125;
		} else {
			gTempo = arg;
		}
		gTickRate = (long)(6 * gTempo);
		UpdateTickRate();
		break;
	}
}

void MADReadNote(Channel *ch, Cmd *cmd)
{
	short insIdx;
	InstrData *ins;

	if (gDriverMode == P4E_MODE_MIDI) {
		if (gMIDINote[ch->ID] != -1)
			MIDINoteOff(gMIDIIns[ch->ID], gMIDINote[ch->ID], gMIDIVel[ch->ID]);
		gMIDINote[ch->ID] = -1;
	}

	if (cmd->ins != 0 || cmd->note != 0) {
		if (cmd->ins == 0)
			cmd->ins = (unsigned char)ch->insOld;
		else
			ch->insOld = cmd->ins;

		if (cmd->note == 0)
			cmd->note = (unsigned char)ch->noteOld;
		else
			ch->noteOld = ch->note;

		if (cmd->ins != 0 && cmd->note != 0) {
			insIdx = (short)cmd->ins - 1;
			ch->note = cmd->note;
			ch->ins = insIdx;
			ch->viboffset = 0;
			ins = &gCurMusic->fid[insIdx];
			ch->ampBits = ins->bits;
			ch->period = (short)(((long)gPeriodTable[cmd->note] * (long)gPitchDiv) / 80L);

			if (ch->cmd != 3) {
				ch->begPtr = gMusic.sample[insIdx];
				ch->curPtr = ch->begPtr;
				ch->maxPtr = ch->begPtr + ins->size;
				if (ins->loopSize > 50) {
					ch->loopBeg = ins->loopBeg;
					ch->loopSize = ins->loopSize;
					ch->maxPtr = gMusic.sample[insIdx] + ins->loopBeg + ins->loopSize;
				} else {
					ch->loopBeg = 0;
					ch->loopSize = 0;
				}
			}

			ch->vol = ins->vol;
			if (ch->vol > 64)
				ch->vol = 64;
			gInsVol[insIdx] = 64;
			gInsChan[insIdx] = ch->ID;

			if (gDriverMode == P4E_MODE_MIDI) {
				MIDINoteOn(ch, ch->ID, cmd->note);
				gMIDIIns[ch->ID] = ch->ins;
				gMIDINote[ch->ID] = cmd->note;
				gMIDIVel[ch->ID] = 120;
			}
		}
	}

	ch->cmd = cmd->cmd;
	ch->arg = cmd->arg;
	SetUpEffect(ch);
	ch->vol = (short)(((long)gChanVol[ch->ID] * (long)ch->vol) / 64L);
	if (cmd->ins != 0 && cmd->note != 0)
		gTrackVol[ch->ID] = ch->vol;
}

void NoteTickUpdate(void)
{
	short i;
	long acc;

	gBufCounter++;
	acc = 0x384L * gTickStep;
	while (gBufCounter > gTickTarget) {
		gTickTarget = ((acc / gTickRate) * 80L) / (long)gTempoDiv;
		gTickStep++;
		acc += 0x384L;
		gSpeedCounter++;
		if (gSpeedCounter >= gSpeed) {
			gSpeedCounter = 0;
			if (gReading) {
				for (i = 0; i < gCurMusic->numChn; i++) {
					MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMusic.partition[gPat]));
					CheckPeriod(&gChan[i], true);
				}
				gPartitionReader++;
				if (gPartitionReader >= gMusic.partition[gPat]->size) {
					gPartitionReader = 0;
					if (gPlayMode) {
						gPL++;
						gPat = gCurMusic->oPointers[gPL];
						if (gPL >= gCurMusic->numPointers) {
							gPL = 0;
							gPat = gCurMusic->oPointers[gPL];
							CleanDriver();
							if (!gRepeatMusic)
								gReading = false;
							gMusicEnd = true;
						}
					}
				}
			}
		} else {
			for (i = 0; i < gNumTracks; i++) {
				DoEffect(&gChan[i], gSpeedCounter);
				CheckPeriod(&gChan[i], true);
			}
		}
	}
}

Boolean MADDirectSave(Ptr buf, unsigned char mode, short bits)
{
	short i;
	Ptr savedPtr;

	gCurBuf = 0;
	savedPtr = gIntDataPtr[0];
	gIntDataPtr[0] = buf;

	switch (mode) {
	case P4E_MODE_MULTI:
		if (bits == 8)
			Sampler8Multi();
		else
			Sampler16Multi();
		break;
	case P4E_MODE_ASC_STEREO:
	case P4E_MODE_SM_8STEREO:
		if (bits == 8)
			Sampler8Stereo();
		else
			Sampler16Stereo();
		break;
	case P4E_MODE_ASC_MONO:
	case P4E_MODE_SM_8MONO:
		if (bits == 8)
			Sampler8Mono();
		else
			Sampler16Mono();
		break;
	case P4E_MODE_SM_16STEREO:
		Sampler16Stereo();
		break;
	default:
		gIntDataPtr[0] = savedPtr;
		return (Boolean)(-1);
	}

	gIntDataPtr[0] = savedPtr;
	gBufCounter++;
	while (gBufCounter > gTickTarget) {
		gTickTarget = (((0x384L * gTickStep) / gTickRate) * 80L) / (long)gTempoDiv;
		gTickStep++;
		gSpeedCounter++;
		if (gSpeedCounter >= gSpeed) {
			gSpeedCounter = 0;
			for (i = 0; i < gCurMusic->numChn; i++) {
				MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMusic.partition[gPat]));
				CheckPeriod(&gChan[i], true);
			}
			gPartitionReader++;
			if (gPartitionReader >= gMusic.partition[gPat]->size) {
				gPartitionReader = 0;
				if (gPlayMode) {
					gPL++;
					gPat = gCurMusic->oPointers[gPL];
					if (gPL >= gCurMusic->numPointers) {
						gPL = 0;
						gPat = gCurMusic->oPointers[gPL];
						CleanDriver();
						if (!gRepeatMusic)
							gReading = false;
						gMusicEnd = true;
					}
				}
			}
		} else {
			for (i = 0; i < gNumTracks; i++) {
				DoEffect(&gChan[i], gSpeedCounter);
				CheckPeriod(&gChan[i], true);
			}
		}
	}
	return true;
}
