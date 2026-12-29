/* Realmz 3.3 -- MADPlaySoundData.c */

/* [37] 0x3E00 (244B) */
short MADPlaySoundData(Ptr soundPtr, long size, long ch, long note, long ampBits, long loopBeg, long loopSize)
{
	Channel *c;

	if (ch < 0)
		return -1;
	if (ch >= gNumTracks)
		return -1;
	c = &gChan[ch];
	c->begPtr = soundPtr;
	c->curPtr = soundPtr;
	c->maxPtr = soundPtr + (size - 1);
	if (note == 0)
		c->note = 42;
	else
		c->note = (short)note;
	c->ins = 0;
	c->amp = 0;
	c->ampBits = (short)ampBits;
	c->fineTune = 0;
	c->periodOld = gPeriodTable[c->note][0];
	MADSetPeriod(c, true);
	if (size < loopBeg) {
		loopBeg = 0;
		loopSize = 0;
	}
	if (size < loopBeg + loopSize) {
		loopBeg = 0;
		loopSize = 0;
	}
	c->loopBeg = loopBeg;
	c->loopSize = loopSize;
	if (loopSize > 0)
		c->maxPtr = c->curPtr + loopBeg + loopSize;
	c->vol = 64;
	c->samplePtr = soundPtr;
	return 0;
}

/* [38a] 0x3EF4 (632B) */
void MADReadNote(Channel *ch, Cmd *cmd)
{
	short insIdx;
	InstrData *ins;
	unsigned char b;

	if (gDriverMode == 7) {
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
				ch->begPtr = gMadMusic.sample[insIdx];
				ch->curPtr = ch->begPtr;
				ch->maxPtr = ch->begPtr + ins->size;
				if (ins->loopSize > 2) {
					ch->loopBeg = ins->loopBeg;
					ch->loopSize = ins->loopSize;
					ch->maxPtr = gMadMusic.sample[insIdx] + ins->loopBeg + ins->loopSize;
				} else {
					ch->loopBeg = 0;
					ch->loopSize = 0;
				}
				ch->amp = 0;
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
				ch->periodOld = (short)(((long)gPeriodTable[ch->note][ch->fineTune] * (long)gTempoDiv) / (80L * (long)ins->numSamples));
				ch->loopFlag = false;
			}
		} else {
			if (ch->note != 0)
				ch->noteOld = ch->note;
			ch->note = 0;
			ch->loopBeg = 0;
			ch->loopSize = 0;
		}
		if (gDriverMode == 7) {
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
	MADSetPeriod(ch, true);
	MADDoEffect(ch);
	if (cmd->ins != 0 && cmd->note != 0)
		gTrackVol[ch->ID] = ch->vol;
}
