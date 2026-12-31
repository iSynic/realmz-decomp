/* Realmz 3.3 -- warn_seg09.c */

/****************************** checkdemo (CODE 9 + 0x220A, 70B) *****************************/
/* Changed in 3.3: checks in-memory regnum bit 8 directly instead of reading Data D. */
short checkdemo(void)
{
	if (BitTst(&regnum, 8) || !regnum) return 0;
	if (!BitTst(&regnum, 8) && regnum) return 1;
	exit(0);
}
