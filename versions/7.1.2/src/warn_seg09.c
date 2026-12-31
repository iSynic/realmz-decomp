/* Realmz 5.1.5 -- warn_seg09.c */

/****************************** checkdemo (CODE 15 + 0x3DCC, 70B) *****************************/
/* Changed in 5.1.5: checks in-memory regnum bit 6 (was bit 8 in 3.3/4.1.2). */
short checkdemo(void)
{
	if (BitTst(&regnum, 6) || !regnum) return 0;
	if (!BitTst(&regnum, 6) && regnum) return 1;
	exit(0);
}
