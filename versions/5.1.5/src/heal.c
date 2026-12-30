/* Realmz 3.3 -- heal.c */

/********************************** heal (CODE 05 + 0x4BEE, 372B) ************/
/* Adjust party member stamina, handling revival, unconsciousness, and death. */
void heal(who, howmuch, show)
char who;
short howmuch;
char show;
{
	Boolean canrevive;
	Boolean dead;
	Boolean ok;

	canrevive = FALSE;
	dead = FALSE;
	ok = TRUE;
	if (show) {
		spellinfo[20] = 15;
		spelleffect(who, 0);
	}

	if (c[who].stamina < 1) ok = FALSE;
	if (c[who].stamina < -9) dead = TRUE;
	if (c[who].stamina < 1 && !dead) canrevive = TRUE;

	if (!dead) c[who].stamina += howmuch;
	if (c[who].stamina < -10) c[who].stamina = -10;
	if (c[who].stamina > 0 && canrevive) killparty--;
	if (c[who].stamina > c[who].staminamax) c[who].stamina = c[who].staminamax;

	if (c[who].stamina < -9 && !dead && !ok) {
		updatecharshort(who, TRUE);
		sound(132);
	}

	if (c[who].stamina < 1 && ok) {
		show = FALSE;
		killbody(who, 0);
		if (!incombat204 && !inshop) centerpict();
	} else if (c[who].stamina > 0 && !ok) {
		updatecharshort(who, TRUE);
	} else {
		updatecharshort(who, FALSE);
	}

	if (killparty > charnum) partyloss(0);
	if (initems) select[who] = -1;
}
