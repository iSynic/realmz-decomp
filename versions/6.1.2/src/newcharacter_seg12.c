/* Realmz 6.1.2 -- newcharacter_seg12.c */

/****************************** CharacterGen (0xA005EB22, 362B) ******************************/
/* Updated in 6.1.2: Caste(0), Race(0), racial defaulticonset portrait/icon, addinitialitems */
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
	chooseclass(0);
	pickrace(0);
	flag_4010 = 1;
	flag_50e9 = 0;
	characterl.portrait = (*(short *)(race_rec_515 + 0x14E)) * 6 + 251;
#ifdef REALMZ_UNIFIED_BUILD
	pickportrait(1);
	characterl.iconid = characterl.portrait + 8743;
	iconselect(1);
	newcharacter(race);
#else
	pickportrait(1);
	characterl.iconid = characterl.portrait + 8743;
	iconselect(1);
	newcharacter(race);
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
		spelllist(0, 0);
#else
		spelllist(0, 0);
#endif
		gCurrent = gGeneration;
		ShowStats(0);
	}
	equip_start_items_515();
	if (yesno(2)) savechar(-1, 0);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
	return 0;
}
