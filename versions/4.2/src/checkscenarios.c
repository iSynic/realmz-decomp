/* Realmz 3.3 -- checkscenarios.c */

/****************************** checkscenarios (CODE 9 + 0x285A, 138B) ***********************/
/* Added in 3.3: enables/disables scenario items 5..19 in gGame menu if scenario files exist. */
short checkscenarios(void)
{
	for (t = 5; t < 20; t++) {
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
