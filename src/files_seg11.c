/* Realmz 3.3 -- files_seg11.c */

/****************************** checksave (CODE 11 + 0x28AA, 274B) ***************************/
/* Changed in 3.3: gates on inspell, adds +50 save bonus for kind==0 when save_bonus_flag set */
short checksave(short kind, short who)
{
	short avg = 0;
	short mod = 0;
	short roll;

	roll = Rand(100);
	if (inspell_33)
	{
		if (spell_e1c > 1) return 0;
		mod = caster_d58 * spell_e1b + spell_e18;
	}
	if (who > -1 && who <= charnum)
	{
		if (kind == 0 && save_bonus_flag) mod += 50;
		if (c[who].save[kind] + mod >= roll) return 1;
	}
	else if (who > 9)
	{
		if (kind == 7)
		{
			char *p;
			kind = 0;
			p = mon33[who - 10].save;
			for (; kind < 6; kind++) avg += p[kind];
			avg /= 6;
			if (avg + mod >= roll) return 1;
		}
		else
		{
			/* Realmz Castle Tier 3: immune[0..5] matches kind 0..5; monster save[0..5] matches kind 1..6 */
			if (kind < 6 && mon33[who - 10].immune[kind]) return 1;
			if (kind > 0 && kind <= 6 && (mon33[who - 10].save[kind - 1] + mod >= roll)) return 1;
			if (mon33[who - 10].undead_flag && (kind == 5 || kind == 4 || kind == 0)) return 1;
		}
	}
	return 0;
}
