/* Realmz 5.1.5 -- checkscenarios.c */

/****************************** checkscenarios (CODE 13 + 0x064A, 138B) ***********************/
/* Updated in 5.1.5: enables/disables scenario items 5..119 in gGame menu if scenario files exist. */
short checkscenarios(void)
{
	for (t = 5; t < 120; t++) {
		GetIndString(tempstr, 3, 1);
		GetItem(gGame, t, tempstr);
		if (StringWidth(tempstr)) {
			PtoCstr(tempstr);
			if (checkscenario_file((char *)tempstr, 0)) EnableItem(gGame, t);
			else DisableItem(gGame, t);
		}
	}
	return 0;
}
