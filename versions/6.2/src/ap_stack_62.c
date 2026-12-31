/* Realmz 6.2 -- ap_stack_62.c */
/* New 6.2 functions: updatecanlist (0xA0083EDC, 332B),
 * pushonstack (0xA0084038, 60B), pulloffstack (0xA0084082, 78B). */

/****************************** updatecanlist (0xA0083EDC, 332B) ***********************/
/* Scans each PC's spellbook and refreshes canheal (57), canidentify (48), candetect (63). */
void updatecanlist(void)
{
	register short who;
	short ti, tj;

	for (who = 0; who <= charnum; who++) {
		c[who].candetect = 0;
		c[who].canidentify = 0;
		c[who].canheal = 0;
		for (ti = 0; ti < 7; ti++) {
			for (tj = 0; tj < 12; tj++) {
				if (c[who].spellbook[ti][tj] && c[who].spellcaste) {
					loadspell(c[who].spellcaste - 1, ti, tj);
					if (spellinfo[25] == 57) c[who].canheal = 1;
					if (spellinfo[25] == 48) c[who].canidentify = 1;
					if (spellinfo[25] == 63) c[who].candetect = 1;
				}
			}
		}
	}
}

/****************************** pushonstack (0xA0084038, 60B) **************************/
/* Pushes the current AP (DoorRec) and step index onto the 20-deep AP call stack. */
void pushonstack(DoorRec door, short step)
{
	ap_stack[ap_stack_pos] = door;
	ap_step_stack[ap_stack_pos++] = step;
}

/****************************** pulloffstack (0xA0084082, 78B) *************************/
/* Pops the caller AP (DoorRec) into curdoor and returns its saved step index (or 8). */
short pulloffstack(void)
{
	short step;

	if (!ap_stack_pos) return 8;
	ap_stack_pos--;
	curdoor = ap_stack[ap_stack_pos];
	step = ap_step_stack[ap_stack_pos];
	return step;
}
