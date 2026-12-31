/* Realmz 3.3 -- StopDoubleBuffer.c */

/* [79] 0x5974 (60B) */
void StopDoubleBuffer(void)
{
	SndCommand cmd;

	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0;
	SndDoImmediate(gSndChanDB, &cmd);
	cmd.cmd = flushCmd;
	cmd.param1 = 0;
	cmd.param2 = 0;
	SndDoImmediate(gSndChanDB, &cmd);
}
