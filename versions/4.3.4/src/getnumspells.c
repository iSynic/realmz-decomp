/* Realmz 4.1.2 -- getnumspells.c */

/********************************** getnumspells (CODE 05 + 0x2C42, 230B) ****/
/* Rewritten in 4.1.2: compute total spell picks for (caste, level) and return short. */
short getnumspells(short caste, short level)
{
	short num;
	short t;

	num = 0;
	switch (caste) {
	case 3:
		if ((unsigned char)characterl.level < 7) return num;
		level -= 6;
		if (characterl.wi > 15) num += (characterl.wi - 15) * level;
		num += level * 2;
		break;
	case 6:
		if (characterl.in > 15) num += (characterl.in - 15) * level;
		num += level * 3;
		break;
	case 7:
		if (characterl.wi > 15) num += (characterl.wi - 15) * level;
		num += level * 3;
		break;
	case 8:
		if (characterl.in > 15) num += (characterl.in - 15) * level;
		num += level * 3;
		break;
	}

	if (caste == 3 || caste > 5) {
		for (t = 1; t < level; t++) {
			num += t;
		}
	}
	return num;
}
