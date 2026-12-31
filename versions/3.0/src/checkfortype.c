/* Realmz 3.3 -- checkfortype.c */

/****************************** checkfortype (CODE 3 + 0x400C, 128B) *************************/
/* Check whether character `who` (or any party member if who == -1) has armor/equip slot `type`. */
short checkfortype(who, type, alive)
char who, type, alive;
{
	Boolean found = false;
	char start, end;

	start = end = who;
	if (who == -1) {
		start = 0;
		end = charnum;
	}
	for (t = start; t <= end; t++) {
		if (c[t].armor[type]) {
			if (!alive) found = true;
			else if (c[t].stamina > 0) found = true;
		}
	}
	return found;
}
