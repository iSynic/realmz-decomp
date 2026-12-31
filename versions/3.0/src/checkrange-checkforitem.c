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

/****************************** checkforitem (CODE 3 + 0x4A26, 274B) *************************/
/* Search party (or single character `who`) for item `id`, optionally consuming 1 charge. */
short checkforitem(short id, short use, short who)
{
	short start = 0;
	short end = charnum;
	short i, j;

	if (who != -1) start = end = who;
	for (i = start; i <= end; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				if (!use) return i + 1;
				if (c[i].items[j].charge > 0) {
					loaditem(id);
					c[i].items[j].charge--;
					if (item_weight) c[i].load -= item_weight;
					if (c[i].items[j].charge == 0 && item_drop) {
						removeitem(i, id, j, 1);
					}
				}
				return i + 1;
			}
		}
	}
	return 0;
}
