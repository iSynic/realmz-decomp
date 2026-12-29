/* Realmz 1.2.2 -- updatepartyselect.c */

/****************************** updatepartyselect (CODE 15 + 0x1566, 104B) *******************/
/* Flushes dirty per-character select[] flags via fast partial updatecharshort() redraws */
void updatepartyselect(void)
{
	for (t = 0; t <= charnum; t++) {
		if (select[t]) {
			if (select[t] > 0) updatecharshort(t, 0);
			else updatecharshort(t, 1);
			select[t] = 0;
		}
	}
}
