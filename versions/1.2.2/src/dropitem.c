/* Realmz 1.2.2 -- dropitem.c */

/************************* dropitem **********************/
void dropitem(who, itemid, itemnum, dropsound)
char who;
short itemid;
char itemnum;
Boolean dropsound;
{
	short t;

	loaditem(itemid);
	if (dropsound) sound(655);

	if (c[who].items[itemnum].equip)
		removeitem(who, itemnum, FALSE, FALSE);

	c[who].load -= (item.pad1a[0] + c[who].items[itemnum].charge * item.pad60[0]);
	for (t = itemnum; t < 29; t++) c[who].items[t] = c[who].items[t + 1];
	c[who].numitems--;
	c[who].items[29].id = c[who].items[29].ident = c[who].items[29].equip = c[who].items[29].charge = 0;
	movecalc(who);
}
