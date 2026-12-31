/* Realmz 5.1.5 -- sound.c */

/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * Legacy SoundEdit Format 2 'snd ' resources in The Family Jewels (23 SFX,
 * incl. snd 129 & 615) store bufferCmd param2 = 20 (the Format 1 offset) even
 * though their stdSH SoundHeader starts immediately after the 14-byte Format 2
 * command list. Normalize param2 -> 14 in memory (never written to disk) so
 * Classic Mac OS, emulators, and SDL SoundManager all decode them cleanly.
 */
static void fixup_format2_snd(Handle h)
{
	unsigned char *p;
	long sz;
	unsigned short fmt, ncmds, cmd;
	unsigned long p2, samplePtr, sampleLen;

	if (h == 0L) return;
	sz = GetHandleSize(h);
	if (sz < 36L) return;
	p = (unsigned char *)*h;
	fmt = ((unsigned short)p[0] << 8) | p[1];
	ncmds = ((unsigned short)p[4] << 8) | p[5];
	cmd = ((unsigned short)p[6] << 8) | p[7];
	p2 = ((unsigned long)p[10] << 24) | ((unsigned long)p[11] << 16) |
	     ((unsigned long)p[12] << 8)  |  (unsigned long)p[13];
	if (fmt == 2 && ncmds >= 1 && (cmd == 0x8050 || cmd == 0x8051) && p2 == 20UL) {
		samplePtr = ((unsigned long)p[14] << 24) | ((unsigned long)p[15] << 16) |
		            ((unsigned long)p[16] << 8)  |  (unsigned long)p[17];
		sampleLen = ((unsigned long)p[18] << 24) | ((unsigned long)p[19] << 16) |
		            ((unsigned long)p[20] << 8)  |  (unsigned long)p[21];
		if (p[34] == 0 && (samplePtr != 0UL || (36UL + sampleLen <= (unsigned long)sz))) {
			p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 14;
		}
	}
}
/* *** END CHANGES *** */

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
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Normalize legacy SoundEdit Format 2 param2=20 -> 14 before SndPlay.
	 */
	fixup_format2_snd(sndhandle33[curchan]);
	/* *** END CHANGES *** */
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
