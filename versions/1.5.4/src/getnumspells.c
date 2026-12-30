/* Realmz 2.0.4 -- getnumspells.c */

/********************************** getnumspells (CODE 05 + 0x13D6, 744B) ****/
/* Populate nspells[0..6] from class spell tables minus already-known spells. */
void getnumspells(short caste, short level)
{
	char sorc[30][7] = {
		{1,0,0,0,0,0,0}, {2,0,0,0,0,0,0}, {3,1,0,0,0,0,0}, {4,2,0,0,0,0,0},
		{5,3,1,0,0,0,0}, {6,4,2,0,0,0,0}, {7,5,3,1,0,0,0}, {8,6,4,1,0,0,0},
		{9,7,5,2,1,0,0}, {10,8,6,3,1,0,0}, {11,9,7,3,2,1,0}, {12,9,8,4,3,2,0},
		{12,10,8,4,3,2,1}, {12,10,9,5,4,3,1}, {12,11,9,5,4,3,2}, {12,11,9,6,5,4,2},
		{12,11,10,6,5,4,3}, {12,12,10,7,6,5,3}, {12,12,11,7,6,5,4}, {12,12,11,8,6,6,4},
		{12,12,11,8,7,6,5}, {12,12,11,9,7,7,5}, {12,12,11,9,8,7,6}, {12,12,12,10,8,8,6},
		{12,12,12,10,9,9,7}, {12,12,12,11,9,9,8}, {12,12,12,11,10,10,9}, {12,12,12,12,10,10,10},
		{12,12,12,12,11,11,11}, {12,12,12,12,12,12,12}
	};
	char priest[19][7] = {
		{12,0,0,0,0,0,0}, {12,0,0,0,0,0,0}, {12,0,0,0,0,0,0},
		{12,12,0,0,0,0,0}, {12,12,0,0,0,0,0}, {12,12,0,0,0,0,0},
		{12,12,12,0,0,0,0}, {12,12,12,0,0,0,0}, {12,12,12,0,0,0,0},
		{12,12,12,12,0,0,0}, {12,12,12,12,0,0,0}, {12,12,12,12,0,0,0},
		{12,12,12,12,12,0,0}, {12,12,12,12,12,0,0}, {12,12,12,12,12,0,0},
		{12,12,12,12,12,12,0}, {12,12,12,12,12,12,0}, {12,12,12,12,12,12,0},
		{12,12,12,12,12,12,12}
	};
	char paladin[10][7] = {
		{12,0,0,0,0,0,0}, {12,0,0,0,0,0,0}, {12,0,0,0,0,0,0},
		{12,12,0,0,0,0,0}, {12,12,0,0,0,0,0}, {12,12,0,0,0,0,0},
		{12,12,12,0,0,0,0}, {12,12,12,0,0,0,0}, {12,12,12,0,0,0,0},
		{12,12,12,12,0,0,0}
	};

	level--;
	switch (caste) {
	case 3:
		if (characterl.wi > 16) level += (characterl.wi - 16);
		if (level < 7) return;
		if (level > 16) level = 16;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = paladin[level - 7][t];
		for (t = 0; t < 7; t++)
			if (characterl.pad3b[t])
				for (tt = 0; tt < 12; tt++) characterl.spellbook[t][tt] = 1;
		break;
	case 6:
		if (characterl.in > 16) level += (characterl.in - 16);
		if (level > 29) level = 29;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = sorc[level][t];
		break;
	case 7:
		if (characterl.wi > 16) level += (characterl.wi - 16);
		if (level > 18) level = 18;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = priest[level][t];
		for (t = 0; t < 7; t++)
			if (characterl.pad3b[t])
				for (tt = 0; tt < 12; tt++) characterl.spellbook[t][tt] = 1;
		break;
	case 8:
		if (characterl.in > 16) level += (characterl.in - 16);
		if (level > 29) level = 29;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = sorc[level][t];
		break;
	}

	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < 12; tt++) {
			if (characterl.spellbook[t][tt]) characterl.pad3b[t]--;
		}
		if (characterl.pad3b[t] < 0) characterl.pad3b[t] = 0;
	}
}
