/* Realmz 2.0.4 -- quiet.c */

/****************************** quiet (CODE 12 + 0x2676, 74B) ********************************/
/* Immediately quiets and flushes a Sound Manager channel */
void quiet(short id)
{
	SndCommand cmd;
	short bug;

	if (maxchan > -1);
	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	SndDoImmediate(sndchan[id], &cmd);
	cmd.cmd = flushCmd;
	SndDoImmediate(sndchan[id], &cmd);
}

/****************************** sound (CODE 12 + 0x26C0, 274B) *******************************/
/* Plays 'snd ' resource |id| round-robin across sndchan[] with retry on memory pressure */
void sound(short id)
{
	short retried = 0;

	if (!soundvol || maxchan < 0)
	{
		if (id < 0) delay(30);
		return;
	}
	curchan++;
	if (curchan > maxchan) curchan = 0;
	HUnlock(sndhandle);
	HPurge(sndhandle);
retry:
	sndhandle = 0L;
	sndhandle = GetResource('snd ', abs(id));
	if (sndhandle)
	{
		HLock(sndhandle);
		HNoPurge(sndhandle);
		quiet(curchan);
		if (id > 0) SndPlay(sndchan[curchan], sndhandle, TRUE);
		else SndPlay(sndchan[curchan], sndhandle, FALSE);
	}
	else if (!retried)
	{
		retried = 1;
		CompactMem(0);
		delay(10);
		goto retry;
	}
}
