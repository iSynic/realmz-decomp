/* Realmz 5.1.5 -- new_515_seg14.c */

/****************************** NEW_515_seg14_28A6 (CODE 14 + 0x28A6, 70B) *******************/
/* Serial registration check helper (tests bit 6 of serial). */
short NEW_515_seg14_28A6(void)
{
	if (BitTst(&serial, 6L) || !serial)
		return 0;
	if (!BitTst(&serial, 6L) && serial)
		return 1;
	exit(0);
	return 0;
}
