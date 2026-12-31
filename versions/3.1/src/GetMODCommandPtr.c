/* Realmz 3.3 -- GetMODCommandPtr.c */

/* [88] 0x613C (68B) */
MODCmd *GetMODCommandPtr(short row, short track, short pat, short numChn, Ptr patBase)
{
	Ptr p;

	p = patBase + (long)pat * 64L * (long)numChn * 4L + (long)row * (long)numChn * 4L;
	return (MODCmd *)(p + (long)track * 4L);
}
