/* Realmz 1.2.2 -- checkrange-checkforitem.c */

/****************************** checkrange (CODE 3 + 0x166A, 356B) ***************************/
/* Compute Euclidean distance from combatant `body` to (targetx, targety) vs `spellrange`. */
Boolean checkrange(body, targetx, targety)
char body, targetx, targety;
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

/****************************** checkforitem (CODE 3 + 0x17CE, 278B) *************************/
/* Search party (or single character `who`) for item `id`, optionally consuming 1 charge. */
Boolean checkforitem(id, use, who)
short id;
char use, who;
{
	char start = 0;
	char end = charnum;
	Boolean found = false;
	short i, j;

	if (who != -1) start = end = who;
	for (i = start; i <= end; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				found = true;
				if (!use) return found;
				/********** consume one charge and drop if depleted **********/
				if (c[i].items[j].charge > 0) {
					loaditem(id);
					c[i].items[j].charge--;
					if (item.pad60[0]) c[i].load -= item.pad60[0];
					if (c[i].items[j].charge == 0 && item.pad60[1]) {
						removeitem(i, id, j, 1);
					}
				}
				return found;
			}
		}
	}
	return found;
}
