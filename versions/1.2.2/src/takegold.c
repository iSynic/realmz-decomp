/* Realmz 1.2.2 -- takegold.c */

/****************************** takegold (CODE 10 + 0x2CC4, 202B) ****************************/
#ifdef REALMZ_UNIFIED_BUILD
short takegold(gold)
unsigned short gold;
#else
short takegold(unsigned short gold)
#endif
{
	char charindex = 0;
	unsigned short maxgold = 0;
	unsigned short tempgold = gold;
	short t;

	if (gold < moneypool[0]) {
		moneypool[0] -= gold;
		return (TRUE);
	} else {
		maxgold = 0;
		for (t = 0; t <= charnum; t++)
			maxgold += c[t].money[0];

		if (gold > maxgold + moneypool[0]) {
			warn(50);
			return (FALSE);
		}

		tempgold -= moneypool[0];
		moneypool[0] = 0;
		do {
			if (c[charindex].money[0]) {
				tempgold--;
				c[charindex].money[0]--;
				c[charindex].load--;
			}
			charindex++;
			if (charindex > charnum)
				charindex = 0;
		} while (tempgold);
	}
}
