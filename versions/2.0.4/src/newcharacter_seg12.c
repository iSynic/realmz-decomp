/* Realmz 2.0.4 -- newcharacter_seg12.c */

/****************************** newcharacter (CODE 12 + 0x1088, 382B) ************************/
/* Drives the full character creation wizard (name, race, caste, stats, spells, save) */
void newcharacter(void)
{
	short race;

	HiliteMenu(0);
	if (!Name(0))
	{
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
		return;
	}
	if (checkdemo())
	{
		race = selectportrait();
	}
	else
	{
		race = 0;
		deletechar(characterl.name, 1);
		addcharlist(characterl.name, 1);
	}
	Gender();
	chooseclass();
	pickrace();
	pickclass();
	flag_2239 = 1;
	characterl.iconid = 9000;
	if (characterl.caste > 5) characterl.iconid = 9050;
#ifdef REALMZ_UNIFIED_BUILD
	iconselect(1);
	characterl.portrait = 257;
	pickportrait(1);
	rollstats(race);
#else
	iconselect();
	characterl.portrait = 257;
	pickportrait();
	rollstats();
#endif
	if (characterl.spellpoints && characterl.caste != 3 && characterl.caste != 7)
	{
		for (t = 0; t < 7; t++)
		{
			for (tt = 0; tt < 12; tt++)
			{
				characterl.spellbook[t][tt] = 0;
			}
		}
#ifdef REALMZ_UNIFIED_BUILD
		spelllist(0);
#else
		spelllist();
#endif
		gCurrent = gGeneration;
		ShowStats();
	}
	if (yesno(2)) savechar(-1, 0);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
}
