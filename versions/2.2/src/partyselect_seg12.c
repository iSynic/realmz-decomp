/* Realmz 2.0.4 -- partyselect_seg12.c */

/****************************** updatepartyselect (CODE 12 + 0x1B90, 104B) *******************/
/* Flushes dirty per-character select[] flags via fast partial updatecharshort() redraws */
void updatepartyselect(void)
{
	for (t = 0; t <= charnum; t++)
	{
		if (select[t])
		{
			if (select[t] > 0) updatecharshort(t, 0);
			else updatecharshort(t, 1);
			select[t] = 0;
		}
	}
}
