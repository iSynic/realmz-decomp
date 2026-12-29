/* Realmz 1.2.2 -- items_seg07.c */

/****************************** itemcost (0xA00710A8, 216B) ****************************/
/* Scales item.cost by shop_inflation / 100, clamped at 32000. */
void itemcost(void)
{
	float newcost;

	newcost = item.pad1a[1];
	newcost *= shop_inflation;
	newcost /= 100;
	if (newcost > 32000) newcost = 32000;
	item.pad1a[1] = newcost;
}
