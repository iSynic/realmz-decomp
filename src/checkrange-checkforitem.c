/* Realmz 3.3 -- checkrange-checkforitem.c */

/****************************** checkrange (CODE 3 + 0x48D0, 342B) ***************************/
/* Compute Euclidean distance from combatant `body` to (targetx, targety) vs `spellrange`. */
Boolean checkrange(short body, short targetx, short targety)
{
	char origx, origy;
	float changex, changey;

	if (body > 9) {
		origx = monpos[body - 10][0];
		origy = monpos[body - 10][1];
	} else {
		origx = pos[body][0];
		origy = pos[body][1];
	}
	changex = targetx - origx;
	changey = targety - origy;
	currange = (changex * changex) + (changey * changey);
	currange = sqrt(currange);
	temp = currange;
	if (temp > spellrange) return false;
	else return true;
}

/****************************** checkforitem (CODE 3 + 0x3352, 288B) *************************/
/* Search party (or single character `who`) for item `id`, optionally consuming 1 charge. */
/* Changed in 5.1.5: records found_item_slot_515, returns 0 if use && charge < 1, uses loaditem_515/dropitem. */
short checkforitem(short id, short use, short who)
{
	short start = 0;
	short end = charnum;
	short i, j;

	if (who != -1) start = end = who;
	for (i = start; i <= end; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				found_item_slot_515 = j;
				if (!use) return i + 1;
				if (c[i].items[j].charge < 1) return 0;
				loaditem_515(id);
				c[i].items[j].charge--;
				if (item_weight) c[i].load -= item_weight;
				if (c[i].items[j].charge == 0 && item_drop) {
					dropitem(i, id, j, 1, FALSE);
				}
				return i + 1;
			}
		}
	}
	return 0;
}

/****************************** checkforcharge (0xA00322A4, 116B) ***************************/
/* Added in 6.1.2: sum total remaining charges of item `id` across all party members. */
short checkforcharge(short id)
{
	short total = 0;
	short i, j;

	for (i = 0; i <= charnum; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				total += c[i].items[j].charge;
			}
		}
	}
	return total;
}
