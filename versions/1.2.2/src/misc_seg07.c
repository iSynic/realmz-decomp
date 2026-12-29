/* Realmz 1.2.2 -- misc_seg07.c */

/****************************** movecalc (0xA0070882, 742B) ****************************/
/* Recomputes loadmax and movementmax for characterl (-1), characterr (-2), or c[who]. */
void movecalc(charselect)
char charselect;
{
	float ftemp, top, bottom;
	CharRecord ch;
	short movement;

	switch (charselect) {
		case -1: ch = characterl; break;
		case -2: ch = characterr; break;
		default: ch = c[charselect]; break;
	}

	switch (ch.race) {
		case 2: movement = 13; break;
		case 3: movement = 13; break;
		case 4: movement = 13; break;
		case 5: movement = 14; break;
		case 7: movement = 11; break;
		case 8: movement = 10; break;
		default: movement = 12; break;
	}

	ch.loadmax = (ch.st + ch.magst) * (ch.st + ch.magst) * 20;
	top = ch.load;
	bottom = ch.loadmax;
	ftemp = ((bottom - top) / bottom) * movement;
	if (ch.condition[2]) ftemp -= ch.condition[2];
	if (ch.condition[6]) ftemp /= 2;
	if (ch.condition[23]) ftemp *= 2;
	if (ftemp < 1) ftemp = 1;
	ftemp += ch.movebonus;
	ch.movementmax = ftemp;

	switch (charselect) {
		case -1: characterl = ch; break;
		case -2: characterr = ch; break;
		default: c[charselect] = ch; break;
	}
}
