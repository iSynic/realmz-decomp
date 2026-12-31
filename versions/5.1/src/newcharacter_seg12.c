/* Realmz 4.1.2 -- newcharacter_seg12.c */

/****************************** newcharacter (CODE 12 + 0x169C, 322B) ************************/
/* Changed in 4.1.2: removed pickclass() call and caste != 3/7 filter on spelllist */
short CharacterGen(void)
{
	register short race;

	HiliteMenu(0);
	if (!Name(0))
	{
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
		return 0;
	}
	music(-2, 5);
	race = selectportrait();
	Gender();
	chooseclass();
	pickrace();
	flag_4010 = 1;
	flag_50e9 = 0;
	characterl.iconid = 9000;
	if (characterl.caste > 5) characterl.iconid = 9050;
#ifdef REALMZ_UNIFIED_BUILD
	iconselect(1);
	characterl.portrait = 257;
	pickportrait(1);
	newcharacter(race);
#else
	iconselect();
	characterl.portrait = 257;
	pickportrait();
	newcharacter();
#endif
	if (characterl.spellpoints)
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
		ShowStats(0);
	}
	if (yesno(2)) savechar(-1, 0);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
}
