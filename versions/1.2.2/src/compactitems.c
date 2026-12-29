/* Realmz 1.2.2 -- compactitems.c */

/**************** compactitems *****************/
void compactitems(who)
char who;
{
	ItemSlot tempitem;

	for (tt = 1; tt < c[who].numitems; tt++)
	{
		for (t = 1; t < c[who].numitems; t++)
		{
			if ((c[who].items[t].equip) && (!c[who].items[t - 1].equip))
			{
				tempitem = c[who].items[t - 1];
				c[who].items[t - 1] = c[who].items[t];
				c[who].items[t] = tempitem;
			}
		}
	}
}
