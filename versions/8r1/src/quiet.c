/* Realmz 3.3 -- quiet.c */

/****************************** quiet (CODE 12 + 0x25D2, 74B) ********************************/
/* Immediately quiets and flushes a Sound Manager channel */
void quiet(short id)
{
	SndCommand cmd;

	if (maxchan > -1) {
		cmd.cmd = quietCmd;
		cmd.param1 = 0;
		cmd.param2 = 0L;
		SndDoImmediate(sndchan[id], &cmd);
		cmd.cmd = flushCmd;
		SndDoImmediate(sndchan[id], &cmd);
	}
}
