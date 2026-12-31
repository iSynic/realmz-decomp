/* Realmz 5.1.5 -- sound.c */

/****************************** sound (CODE 02 + 0x3FC0, 298B) *******************************/
/* Moved to CODE 02 in 5.1.5: per-channel sndhandle33[curchan] array with inline quiet/flush */
short sound(short id)
{
	SndCommand cmd;

	if (!soundvol || maxchan < 0)
	{
		if (id < 0) delay(20);
		return 0;
	}
	curchan++;
	if (curchan > maxchan) curchan = 0;
	HUnlock(sndhandle33[curchan]);
	sndhandle33[curchan] = GetResource('snd ', abs(id));
	HLock(sndhandle33[curchan]);
	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	snderr33 = SndDoImmediate(sndchan[curchan], &cmd);
	cmd.cmd = flushCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	snderr33 = SndDoImmediate(sndchan[curchan], &cmd);
	if (id > 0)
		SndPlay(sndchan[curchan], sndhandle33[curchan], TRUE);
	else
		SndPlay(sndchan[curchan], sndhandle33[curchan], FALSE);
	return 0;
}
