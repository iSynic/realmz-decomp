/*
 * effects.c -- PlayerPRO 4 / MADLibrary sequencer & ProTracker/MAD effects
 */

#include "PlayerPRO4.h"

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
	if (p < P4_PERIOD_MIN)
		ch->period = P4_PERIOD_MIN;
	else if (p > P4_PERIOD_MAX)
		ch->period = P4_PERIOD_MAX;
	ch->periodFreq = ch->period;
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
	switch (ch->cmd) {
	case 0:
		if (ch->arp[0]) {
			ch->arpindex++;
			if (ch->arpindex > 2)
				ch->arpindex = 0;
			ch->period = ch->arp[ch->arpindex];
		}
		break;

	case 1:
		if (ch->period > P4_PERIOD_MIN)
			ch->period -= ch->slide;
		break;

	case 2:
		if (ch->period < P4_PERIOD_MAX)
			ch->period += ch->slide;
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
		ch->period = (short)(((long)ch->vibdepth * (long)gVibTab[ch->viboffset]) / 256) + ch->vibPeriod;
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
			if (ch->arg >= gCurMusic->numPointers) {
				gPL = 0;
				gPat = gCurMusic->oPointers[0];
				CleanDriver();
				if (!gRepeatMusic)
					gReading = false;
				gMusicEnd = true;
			}
			gPartitionReader = 0;
			ch->cmd = 0;
			ch->arg = 0;
		}
		break;

	case 13:
		if (tick == gSpeed - 1) {
			if (gPartitionReader != 0) {
				gPL++;
				gPat = gCurMusic->oPointers[gPL];
			}
			gPartitionReader = (ch->arg & 0x0F) + (ch->arg >> 4) * 10;
			if (gPL >= gCurMusic->numPointers) {
				gPL = 0;
				gPat = gCurMusic->oPointers[0];
				CleanDriver();
				if (!gRepeatMusic)
					gReading = false;
				gMusicEnd = true;
			}
			ch->cmd = 0;
			ch->arg = 0;
		}
		break;

	default:
		ch->cmd = 0;
		return;
	}

	if (tick == gSpeed - 1) {
		ch->arg = 0;
		ch->cmd = 0;
	}
}

void SetUpEffect(Channel *ch)
{
	short noteIdx;

	switch (ch->cmd) {
	case 0:
		if (ch->arg == 0) {
			ch->arp[0] = 0;
		} else if (ch->note != 0) {
			noteIdx = ch->note + (ch->arg >> 4);
			if (noteIdx < 84)
				ch->arp[1] = gPeriodTable[noteIdx][0];
			else
				DebugStr("\pTo LOW");
			noteIdx = ch->note + (ch->arg & 0x0F);
			if (noteIdx < 84)
				ch->arp[2] = gPeriodTable[noteIdx][0];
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
		if (ch->arg == 0)
			ch->pitchrate = ch->pitchrateOld;
		else
			ch->pitchrate = ch->arg;
		ch->pitchrateOld = ch->pitchrate;
		ch->arg = (unsigned char)ch->pitchrate;
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = gPeriodTable[ch->noteOld][0];
		}
		break;

	case 4:
		if (ch->arg == 0)
			ch->arg = (unsigned char)ch->vibOld;
		else
			ch->vibOld = ch->arg;
		ch->vibPeriod = ch->period;
		if ((ch->arg >> 4) != 0)
			ch->vibrato = ch->arg >> 4;
		if ((ch->arg & 0x0F) != 0)
			ch->vibdepth = ch->arg & 0x0F;
		break;

	case 5:
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = gPeriodTable[ch->noteOld][0];
		}
		DoVolSlide(ch, ch->arg);
		break;

	case 6:
		ch->vibPeriod = ch->period;
		DoVolSlide(ch, ch->arg);
		break;

	case 9:
		ch->curPtr = gMusic.sample[ch->ins];
		ch->curPtr += (long)gCurMusic->fid[ch->ins].numSamples * (long)ch->arg * 256L;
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
		switch (ch->arg >> 4) {
		case 1:
			ch->period -= (ch->arg & 0x0F);
			break;
		case 2:
			ch->period += (ch->arg & 0x0F);
			break;
		case 5:
			ch->fineTune = ch->arg & 0x0F;
			ch->period = gPeriodTable[ch->note][ch->fineTune];
			break;
		case 10:
			ch->vol += (ch->arg & 0x0F);
			if (ch->vol < 0)
				ch->vol = 0;
			else if (ch->vol > 64)
				ch->vol = 64;
			break;
		case 11:
			ch->vol -= (ch->arg & 0x0F);
			if (ch->vol < 0)
				ch->vol = 0;
			else if (ch->vol > 64)
				ch->vol = 64;
			break;
		}
		break;

	case 15:
		if (ch->arg < 32) {
			if (ch->arg != 0)
				gSpeed = ch->arg;
		} else {
			gTempo = ch->arg;
		}
		break;
	}
}

void MADReadNote(Channel *ch, Cmd *cmd)
{
	short insIdx;
	InstrData *ins;
	unsigned char b;

	insIdx = ch->ins;
	if (gDriverMode == P4_MODE_MIDI) {
		if (gMIDINote[ch->ID] != -1)
			MIDINoteOff(gMIDIIns[ch->ID], gMIDINote[ch->ID], gMIDIVel[ch->ID]);
		gMIDINote[ch->ID] = -1;
	}
	if (ch->samplePtr)
		return;
	b = cmd->ins;
	if (b != 0 || cmd->note != 0) {
		if (b == 0)
			cmd->ins = (unsigned char)ch->insOld;
		else
			ch->insOld = cmd->ins;
		b = cmd->ins;
		if (b != 0 && cmd->note != 0) {
			insIdx = (short)b - 1;
			ch->ins = insIdx;
			ins = &gCurMusic->fid[insIdx];
			ch->ampBits = ins->bits;
			if (cmd->cmd != 3 && cmd->cmd != 5) {
				ch->begPtr = gMusic.sample[insIdx];
				ch->curPtr = ch->begPtr;
				ch->maxPtr = ch->begPtr + ins->size;
				if (ins->loopSize > 2) {
					ch->loopBeg = ins->loopBeg;
					ch->loopSize = ins->loopSize;
					ch->maxPtr = gMusic.sample[insIdx] + ins->loopBeg + ins->loopSize;
				} else {
					ch->loopBeg = 0;
					ch->loopSize = 0;
				}
				ch->viboffset = 0;
				ch->vol = ins->vol;
				if (ch->vol > 64)
					ch->vol = 64;
			}
			gInsVol[insIdx] = 64;
			gInsChan[insIdx] = ch->ID;
		}
		if (cmd->note != 0) {
			if (ch->note != 0)
				ch->noteOld = ch->note;
			ch->note = cmd->note;
			ins = &gCurMusic->fid[insIdx];
			if (ins->numSamples > 0) {
				ch->fineTune = ins->fineTune;
				ch->period = (short)(((long)gPeriodTable[ch->note][ch->fineTune] * (long)gTempoDiv) / (80L * (long)ins->numSamples));
				ch->loopFlag = false;
			}
		} else {
			if (ch->note != 0)
				ch->noteOld = ch->note;
			ch->note = 0;
			ch->loopBeg = 0;
			ch->loopSize = 0;
		}
		if (gDriverMode == P4_MODE_MIDI) {
			MIDINoteOn(ch, ch->ID, cmd->note);
			gMIDIIns[ch->ID] = ch->ins;
			gMIDINote[ch->ID] = cmd->note;
			gMIDIVel[ch->ID] = 120;
		}
	} else {
		if (ch->note != 0)
			ch->noteOld = ch->note;
		ch->note = 0;
	}
	ch->cmd = cmd->cmd;
	ch->arg = cmd->arg;
	CheckPeriod(ch, true);
	SetUpEffect(ch);
	if (cmd->ins != 0 && cmd->note != 0)
		gTrackVol[ch->ID] = ch->vol;
}

void NoteTickUpdate(void)
{
	short i;

	while (gBufCounter + gBufSize / 2 > gTickCounter) {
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
		gTickCounter += ((gTickDiv / gTempo) * 80L) / gTempoDiv;
	}
	gBufCounter += gBufSize;
}

Boolean MADDirectSave(Ptr buf, short mode, short bits)
{
	short i;
	Ptr savedPtr;

	while (gBufCounter + gBufSize / 2 > gTickCounter) {
		gSpeedCounter++;
		if (gSpeedCounter >= gSpeed) {
			gSpeedCounter = 0;
			for (i = 0; i < gCurMusic->numChn; i++)
				MADReadNote(&gChan[i], GetMADCommand(gPartitionReader, i, gMusic.partition[gPat]));
			gPartitionReader++;
			if (gPartitionReader >= gMusic.partition[gPat]->size) {
				gPartitionReader = 0;
				gPL++;
				gPat = gCurMusic->oPointers[gPL];
				if (gPL >= gCurMusic->numPointers)
					return false;
			}
		} else {
			for (i = 0; i < gNumTracks; i++) {
				DoEffect(&gChan[i], gSpeedCounter);
				CheckPeriod(&gChan[i], true);
			}
			if (gMusicEnd == true)
				return false;
		}
		gTickCounter += ((gTickDiv / gTempo) * 80L) / gTempoDiv;
	}
	gBufCounter += gBufSize;
	savedPtr = gIntDataPtr;
	gIntDataPtr = buf;
	switch (mode) {
	case P4_MODE_MULTI:
		if (bits == 8)
			Sampler8Multi();
		else
			Sampler16Multi();
		break;
	case P4_MODE_ASC_STEREO:
	case P4_MODE_SM_8STEREO:
		if (bits == 8)
			Sampler8Stereo();
		else
			Sampler16Stereo();
		break;
	case P4_MODE_ASC_MONO:
	case P4_MODE_SM_8MONO:
		if (bits == 8)
			Sampler8Mono();
		else
			Sampler16Mono();
		break;
	case P4_MODE_SM_16STEREO_PAN:
	case P4_MODE_SM_8STEREO_PAN:
		if (bits == 8)
			DirectSaveStereo8();
		else
			DirectSaveStereo16();
		break;
	case P4_MODE_SM_16STEREO:
		Sampler16Stereo();
		break;
	}
	gIntDataPtr = savedPtr;
	return true;
}
