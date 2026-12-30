/* Realmz 2.0.4 -- items_seg07.c */

/****************************** itemcost (0xA0071E72, 338B) ****************************/
/* Scales item.cost by shop inflation (mode 0 = buy, 1 = sell capped at 100%). */
void itemcost(short mode)
{
	float newcost;

	newcost = abs(item.pad1a[1]);
	if (!mode) newcost *= shop_inflation;
	else {
		if (shop_inflation > 100) newcost *= 100;
		else newcost *= shop_inflation;
	}
	newcost /= 100;
	if (newcost > 32000) newcost = 32000;
	item.pad1a[1] = newcost;
}
