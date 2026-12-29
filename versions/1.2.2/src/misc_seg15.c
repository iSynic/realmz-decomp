/* Realmz 1.2.2 -- misc_seg15.c */

/****************************** sound (CODE 15 + 0x3796, 136B) *******************************/
/* Plays 'snd ' resource |id| round-robin across sndchan[] (async if id > 0, sync if id < 0) */
void sound(short id)
{
	Handle h = 0L;

	if (!soundvol) return;
	h = GetResource('snd ', abs(id));
	curchan++;
	if (curchan > maxchan) curchan = 0;
	if (h) {
		if (id > 0) SndPlay(sndchan[curchan], h, true);
		else SndPlay(sndchan[curchan], h, false);
	}
}
