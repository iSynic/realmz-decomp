/* Realmz 3.3 -- dropitem.c */

/************************* dropitem **********************/
void dropitem(who, itemid, itemnum, dropsound, force)
char who;
short itemid;
char itemnum;
Boolean dropsound;
Boolean force;
{
	short t;
	Boolean ok = TRUE;

	if ((who < 0) || (who > charnum)) return;

	loaditem_515(itemid);
	if (dropsound) sound(655);

	/* Changed in 3.3: abort drop if removeitem fails (e.g. cursed item) */
	if (c[who].items[itemnum].equip)
	{
		if (!removeitem(who, itemnum, FALSE, force))
			ok = FALSE;
	}

	if (ok)
	{
		c[who].load -= (item.pad1a[0] + c[who].items[itemnum].charge * item.pad60[0]);
		for (t = itemnum; t < 29; t++) c[who].items[t] = c[who].items[t + 1];
		c[who].numitems--;
		c[who].items[29].id = c[who].items[29].ident = c[who].items[29].equip = c[who].items[29].charge = 0;
		movecalc(who);
	}
}
