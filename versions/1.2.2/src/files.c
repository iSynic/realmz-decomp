/* Realmz 1.2.2 -- files.c */

/****************************** err_2e (CODE 15 + 0x16AC, 16B) *******************************/
/* Fatal data-file error handler: shows warn(46) and exits via quitgame() */
void err_2e(void)
{
	warn(46);
	quitgame();
}

/****************************** err_38 (CODE 15 + 0x16BC, 18B) *******************************/
/* Fatal memory/IO error handler: shows warn(56) and terminates immediately */
void err_38(void)
{
	warn(56);
	exit(0);
}

/****************************** checksave (CODE 15 + 0x16CE, 234B) ***************************/
/* Rolls a d100 saving throw (kind 0..5, or 6 = average of all 6 for monsters) */
#ifdef REALMZ_UNIFIED_BUILD
short checksave(kind, who)
short kind, who;
#else
short checksave(short kind, short who)
#endif
{
	short avg = 0;
	short mod;

	temp = Rand(100);
	if (spell_e1c > 1) return 0;
	mod = caster_d58 * spell_e1b + spell_e18;
	if (who < 9) {
		if (c[who].save[kind] + mod >= temp) return 1;
	} else if (kind == 6) {
		char *p;
		kind = 0;
		p = monster[who - 10].save;
		for (; kind < 6; kind++) avg += p[kind];
		avg /= 6;
		if (avg + mod >= temp) return 1;
	} else {
		if ((monster[who - 10].save[kind] + mod >= temp) || (monster[who - 10].immune[kind])) return 1;
	}
	return 0;
}
