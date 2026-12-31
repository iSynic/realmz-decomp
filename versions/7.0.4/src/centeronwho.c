/* Realmz 3.3 -- centeronwho.c */

/****************************** centeronwho (CODE 11 + 0x27CC, 222B) *************************/
/* Centers the 9x9 combat viewport on party member (<10) or monster (>=10) if near edge */
void centeronwho(who)
char who;
{
	if (who > 9)
	{
		who -= 10;
		if (!inview(monpos[who][0], 1, 8) || !inview(monpos[who][1], 1, 8))
		{
			centermap(monpos[who][0], monpos[who][1]);
		}
	}
	else
	{
		if (!inview(pos[who][0], 1, 8) || !inview(pos[who][1], 1, 8))
		{
			centermap(pos[who][0], pos[who][1]);
		}
	}
}
