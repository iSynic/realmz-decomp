/* Realmz 1.2.2 -- newcharacter_seg15.c */

/****************************** newcharacter (CODE 15 + 0x0BEC, 384B) ************************/
/* Drives the full character creation wizard (name, race, caste, stats, spells, save) */
void newcharacter(void)
{
	short race;

	HiliteMenu(0);
	if (!Name(0)) {
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
		return;
	}
	/* Non-registered demo builds restrict new characters to race 0 (Human) */
	if (checkdemo()) {
		race = selectportrait();
	} else {
		race = 0;
		deletechar(characterl.name, 1);
		addcharlist(characterl.name, 1);
	}
	Gender();
	chooseclass();
	pickrace();
	pickclass();
	flag_2239 = 1;
	characterl.portrait = 263;
	if (characterl.gender == 2) characterl.portrait = 257;
	pickportrait();
	characterl.iconid = 9000;
	if (characterl.caste > 5) characterl.iconid = 9050;
	iconselect();
	rollstats(race);
	if (characterl.spellpoints && characterl.caste != 3 && characterl.caste != 7) {
		for (t = 0; t < 7; t++) {
			for (tt = 0; tt < 12; tt++) {
				characterl.spellbook[t][tt] = 0;
			}
		}
		spelllist(0);
		gCurrent = gGeneration;
		ShowStats();
	}
	if (yesno(2)) savechar_1a44(-1);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
}
