/* Realmz 5.1.5 -- getnumspells.c */

/********************************** getnumspells (CODE 05 + 0x2710, 152B) ****/
/* Rewritten in 5.1.5 (NEW_515_seg05_2710): loads caste record via load_race_caste_515(0, caste)
 * and computes total spell picks using caste min-level offsets and characterl.in / characterl.wi. */
short getnumspells(short spelltype, short caste, short level)
{
	short num;
	short t;
	short minlvl;

	num = 0;
	load_race_caste_515(0, caste);
	/* caste_rec_515 offsets: 0x7fff4258 (+0x56), 0x7fff425e (+0x5C), 0x7fff4264 (+0x62) */
	minlvl = *(short *)(caste_rec_515 + 0x5C) +
	         *(short *)(caste_rec_515 + 0x56) +
	         *(short *)(caste_rec_515 + 0x62) - 1;
	level -= minlvl;
	if (level < 1) return 0;

	if (spelltype < 0 || spelltype != 2) {
		if (characterl.in > 15) num += (characterl.in - 15) * level;
	} else {
		if (characterl.wi > 15) num += (characterl.wi - 15) * level;
	}

	num += level * 3;
	for (t = 1; t < level; t++) {
		num += t;
	}
	return num;
}
