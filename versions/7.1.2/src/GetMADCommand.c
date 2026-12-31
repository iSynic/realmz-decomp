/* Realmz 3.3 -- GetMADCommand.c */

/*************** GetMADCommand (CODE 16 + 0x302E, 64 B) **********************/
long *GetMADCommand(short row, short track, PatData *pat)
{
	if (row < 0) row = 0;
	else if (row >= pat->size) row = (short)pat->size - 1;
	return &pat->Cmds[pat->size * track + row];
}
