/* Realmz 6.1.2 -- setfree.c */
/* <ctype.h> already included by variables.h / unified preamble */

/****************************** setfree (0xA007075C, 178B) **********************************/
/* Checks serial number against blacklisted pirated serials and resets prefs if matched. */
void setfree(long ser)
{
	Boolean bad = FALSE;
	short t;
	long badnum[150] = {
		11268864L, 9242266L, 9286002L, 29705176L, 13303883L, 31418092L, 1369115096L, 616398176L, 597431732L,
		13579246L, 13987296L, 11388232L, 274146500L, 13707748L, 14663721L, 10207790L, 12314976L, 16305547L,
		2098622237L, 9093615L, 31143576L, 78901234L, -1285303689L, 1859939640L, 8633048L, 14663721L, 11405349L,
		9969539L, 8467396L, 26059396L, 8850411L, 11194050L, 1717142171L, -988475062L, -431334868L, 7716135L,
		27920139L, 1749344L, 4009640L, 1805236L, 12345678L, 13987297L, 30951344L, 13392474L, 28743159L,
		25552665L, 18640472L, 13039308L, 45678901L, 11603111L, 7252048L, 7252020L, 40928L, 17564L, 139028L,
		319316L, 14427945L, 9922849L, 26542635L, 1563960L, 10010630L, 11113461L, 740408L, 14982945L, 164372L,
		1697495L, 11403250L, 7376L, 17663L, 25524992L, 307806044L, 8740286L, 14058072L, 10589232L, 26542635L,
		1238331947L, 11201520L, 28596362L, 27040295L, 13612749L, 13063202L, 1888300270L, 14067615L, 15101166L,
		11161613L, 1778147749L, 26738246L, 1859106100L, 350263228L, 1658791322L, 8558380L, 11562676L, 15388924L,
		999999999L, 10563993L, 25503980L, 11094306L, 28384679L, 9722181L, 10315382L, 11635675L, 9576823L, 11115049L,
		0L
	};

	for (t = 0; t < 150; t++) {
		if ((ser == badnum[t]) && (ser != 0L) && (badnum[t] != 0L)) {
			openpref(10);
			bad = TRUE;
		}
	}

	if (bad) {
		openpref(10);
		BitSet(&reg_serial_33, 8L);
		BitSet(&reg_serial_33, 6L);
		reg_serial_33 += (32000 + Rand(32000));
		reg_check_33 = reg_serial_33;
		Name_String[0] = 0;
		savepref();
	}
}

/****************************** setfree2 (0xA0070818, 1624B) ********************************/
/* Checks gotword against blacklisted pirate names and resets registration if matched. */
void setfree2(short force)
{
	short t, bad = 0;

	PtoCstr((unsigned char *)gotword);
	for (t = 0; t < 40; t++)
		gotword[t] = (char)tolower((unsigned char)gotword[t]);

	if (!strcmp(gotword, "<Sharing Owner Name>")) bad = TRUE;
	if (!strcmp(gotword, "<Sharing Machine Name>")) bad = TRUE;
	if (!strcmp(gotword, "Jonathan Bryce")) bad = TRUE;
	if (!strcmp(gotword, "John Bennett")) bad = TRUE;
	if (!strcmp(gotword, "Nigel Davies")) bad = TRUE;
	if (!strcmp(gotword, "Stuart Amelio")) bad = TRUE;
	if (!strcmp(gotword, "Kevin Williams")) bad = TRUE;
	if (!strcmp(gotword, "Hugh Banks")) bad = TRUE;
	if (!strcmp(gotword, "Terry Oyston")) bad = TRUE;
	if (!strcmp(gotword, "Ethel Gibson")) bad = TRUE;
	if (!strcmp(gotword, "Matthew Thompson")) bad = TRUE;
	if (!strcmp(gotword, "Cliff Keegan")) bad = TRUE;
	if (!strcmp(gotword, "Lee Heseltine")) bad = TRUE;
	if (!strcmp(gotword, "Nuouoldopvwq")) bad = TRUE;
	if (!strcmp(gotword, "Tomdvrvvuayiynsu Wphvd")) bad = TRUE;
	if (!strcmp(gotword, "Nf Krq Ptx")) bad = TRUE;
	if (!strcmp(gotword, "mihailescuv")) bad = TRUE;
	if (!strcmp(gotword, "victor mihailescu")) bad = TRUE;
	if (!strcmp(gotword, "moondark")) bad = TRUE;
	if (!strcmp(gotword, "moon dark")) bad = TRUE;
	if (!strcmp(gotword, "anonymouse")) bad = TRUE;
	if (!strcmp(gotword, "anonymous")) bad = TRUE;
	if (!strcmp(gotword, "reverse engineering")) bad = TRUE;
	if (!strcmp(gotword, "doom")) bad = TRUE;
	if (!strcmp(gotword, "fieldr")) bad = TRUE;
	if (!strcmp(gotword, "waldmanb")) bad = TRUE;
	if (!strcmp(gotword, "no one")) bad = TRUE;
	if (!strcmp(gotword, "everyone")) bad = TRUE;
	if (!strcmp(gotword, "beta testers")) bad = TRUE;
	if (!strcmp(gotword, "beta tester")) bad = TRUE;
	if (!strcmp(gotword, "mac users")) bad = TRUE;
	if (!strcmp(gotword, "unregistered")) bad = TRUE;
	if (!strcmp(gotword, "macattic")) bad = TRUE;
	if (!strcmp(gotword, "macuser")) bad = TRUE;
	if (!strcmp(gotword, "macworld")) bad = TRUE;
	if (!strcmp(gotword, "macweek")) bad = TRUE;
	if (!strcmp(gotword, "hacker")) bad = TRUE;
	if (!strcmp(gotword, "pirate")) bad = TRUE;
	if (!strcmp(gotword, "mactech")) bad = TRUE;
	if (!strcmp(gotword, "copland")) bad = TRUE;
	if (!strcmp(gotword, "gershwin")) bad = TRUE;
	if (!strcmp(gotword, "microsoft")) bad = TRUE;
	if (!strcmp(gotword, "bill gates")) bad = TRUE;
	if (!strcmp(gotword, "the devil")) bad = TRUE;
	if (!strcmp(gotword, "rupert murdoch")) bad = TRUE;
	if (!strcmp(gotword, "the shadows")) bad = TRUE;
	if (!strcmp(gotword, "fantasoft")) bad = TRUE;
	if (!strcmp(gotword, "apple")) bad = TRUE;
	if (!strcmp(gotword, "sean sayrs")) bad = TRUE;
	if (!strcmp(gotword, "tim phillips")) bad = TRUE;
	if (!strcmp(gotword, "jim foley")) bad = TRUE;
	if (!strcmp(gotword, "realmz")) bad = TRUE;
	if (!strcmp(gotword, "bratburdr")) bad = TRUE;

	if ((bad == TRUE) || (force == TRUE)) {
		openpref(10);
		BitSet(&reg_serial_33, 8L);
		BitSet(&reg_serial_33, 6L);
		reg_check_33 = reg_serial_33;
		Name_String[0] = 0;
		quest[127] = 0;
		savepref();
		rename(":Data Files:Data S", ":Data Files:Data Spell");
		if (force) scratch(451);
		else scratch(453);
	}

	CtoPstr(gotword);
}
