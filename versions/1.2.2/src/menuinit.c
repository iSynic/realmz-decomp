/* Realmz 1.2.2 -- menuinit.c */

/****************************** MenuInit (0xA0070004, 656B) ****************************/
/* Initializes menu bars, scenario list, speed/sound marks, and preference checkmarks. */
void MenuInit(void)
{
	short t;
	long unused;

	t = 0;
	copywright = GetNewMBar(129);
	myMenuBar = GetNewMBar(128);
	SetMenuBar(myMenuBar);
	gSpellMenu = GetMHandle(200);
	gApple = GetMHandle(128);
	gFile = GetMHandle(129);
	gGame = GetMHandle(130);
	gOptions = GetMHandle(139);
	gParty = GetMHandle(136);
	gBeast = GetMHandle(132);
	prefer = GetMHandle(137);
	currentscenario = 5;
	CheckItem(gGame, 5, 1);
	gSound = GetMenu(135);
	InsertMenu(gSound, -1);
	gSpeed = GetMenu(134);
	InsertMenu(gSpeed, -1);
	AddResMenu(gApple, 'DRVR');

	for (t = 1; t < 20; t++) {
		AppendMenu(gSpellMenu, "\p------------");
		DisableItem(gSpellMenu, t + 2);
	}

	for (t = 6; t < 20; t++) {
		GetIndString(tempstr, 3, 1);
		GetIndString(tempstr, 6000, t - 5);
		if (StringWidth(tempstr)) {
			AppendMenu(gGame, tempstr);
			PtoCstr(tempstr);
			if (checkscen((char *)tempstr, 0))
				EnableItem(gGame, t);
			else
				DisableItem(gGame, t);
		}
	}

	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, soundvol + 1, 19);
	if (!pref_a2) CheckItem(prefer, 9, 0);
	if (!pref_a3) CheckItem(prefer, 10, 0);
	if (!pref_a4) CheckItem(prefer, 11, 0);
	if (!pref_a5) CheckItem(prefer, 12, 0);
	if (!pref_9a) CheckItem(prefer, 3, 0);
	if (!pref_9b) CheckItem(prefer, 4, 0);
	if (!pref_9c) CheckItem(prefer, 5, 0);
	if (!pref_9f) CheckItem(prefer, 6, 0);
	if (!pref_a0) CheckItem(prefer, 7, 0);
	if (!pref_a1) CheckItem(prefer, 8, 0);
}
