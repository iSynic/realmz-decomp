/* Realmz 3.3 -- GetSoundHeaderLen.c */

/* [77] 0x5848 (34B) */
short GetSoundHeaderLen(void)
{
	short status[3];
	OSErr err;

	err = SndManagerStatusTrap(6, (Ptr)status);
	(void)err;
	return status[2];
}
