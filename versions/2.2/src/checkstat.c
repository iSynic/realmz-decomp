/* Realmz 2.0.4 -- checkstat.c */

/****************************** checkstat (CODE 12 + 0x1E0A, 240B) ***************************/
/* Rolls a d100 attribute check against 4x the character's effective stat (0..6) */
short checkstat(short stat, short who)
{
	short val;

	switch (stat)
	{
		case 0: val = c[who].st + c[who].magst; break;
		case 1: val = c[who].in; break;
		case 2: val = c[who].wi; break;
		case 3: val = c[who].de; break;
		case 4: val = c[who].co + c[who].magco; break;
		case 5: val = c[who].lu; break;
		case 6: val = c[who].ch + c[who].maglu; break;
	}
	val *= 4;
	if (Rand(100) < val) return 1;
	return 0;
}
