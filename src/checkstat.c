/* Realmz 4.1.2 -- checkstat.c */

/****************************** checkstat (CODE 11 + 0x2A10, 220B) ***************************/
/* Rolls a d100 attribute check against 4x the character's effective stat (case 5 removed in 4.1.2) */
short checkstat(short stat, short who)
{
	short val = 0;

	switch (stat)
	{
		case 0: val = c[who].st + c[who].magst; break;
		case 1: val = c[who].in; break;
		case 2: val = c[who].wi; break;
		case 3: val = c[who].de; break;
		case 4: val = c[who].co + c[who].magco; break;
		case 6: val = c[who].ch + c[who].maglu; break;
	}
	val *= 4;
	if (Rand(100) < val) return 1;
	return 0;
}
