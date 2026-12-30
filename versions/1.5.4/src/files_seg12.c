/* Realmz 2.0.4 -- files_seg12.c */

/****************************** checksave (CODE 12 + 0x1D08, 258B) ***************************/
/* Rolls a d100 saving throw (kind 0..5, or 7 = average of all 6; undead immunity in 2.0.4) */
#ifdef REALMZ_UNIFIED_BUILD
short checksave(kind, who)
short kind;
short who;
#else
short checksave(short kind, short who)
#endif
{
	short avg = 0;
	short mod = 0;
	short roll;

	roll = Rand(100);
	if (incombat204)
	{
		if (spell_e1c > 1) return 0;
		mod = caster_d58 * spell_e1b + spell_e18;
	}
	if (who < 9)
	{
		if (c[who].save[kind] + mod >= roll) return 1;
	}
	else if (kind == 7)
	{
		char *p;
		kind = 0;
		p = mon204[who - 10].save;
		for (; kind < 6; kind++) avg += p[kind];
		avg /= 6;
		if (avg + mod >= roll) return 1;
	}
	else
	{
		if ((mon204[who - 10].save[kind] + mod >= roll) || (mon204[who - 10].immune[kind])) return 1;
		if (mon204[who - 10].undead_flag && (kind == 5 || kind == 4 || kind == 0)) return 1;
	}
	return 0;
}
