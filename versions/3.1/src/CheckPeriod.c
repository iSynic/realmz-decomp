/* Realmz 3.3 -- CheckPeriod.c */

/******************* CheckPeriod (CODE 16 + 0x21E4, 106 B) *******************/
void CheckPeriod(Channel *ch, Boolean dir)
{
	short p;

	p = ch->period;
	if (p < 13) ch->period = 13;
	else if (p > 1918) ch->period = 1918;
	ch->periodOld = ch->period;
	if (dir) {
		while (!*NoteTable[ch->periodOld]) ch->periodOld++;
	} else {
		while (!*NoteTable[ch->periodOld]) ch->periodOld--;
	}
}
