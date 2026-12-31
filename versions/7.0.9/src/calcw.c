/* Realmz 5.1.5 -- calcw.c */

/****************************** calcw (0xA00221E2, 142B) *******************************/
/* Recomputes c[who].load from coins, gems, and all carried items/charges. */
void calcw(short who)
{
	short oldload = c[who].load;
	short i;

	c[who].load = 0;
	c[who].load += c[who].money[0];
	c[who].load += c[who].money[1];
	c[who].load += c[who].money[2] * 15;
	for (i = 0; i < c[who].numitems; i++) {
		loaditem_515(c[who].items[i].id);
		c[who].load += item.pad1a[0] + c[who].items[i].charge * item.pad60[0];
	}
}
