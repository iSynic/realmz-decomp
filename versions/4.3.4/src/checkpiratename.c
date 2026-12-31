/* Realmz 4.3.4 -- checkpiratename.c */

/**************************** checkpiratename (CODE 10 + 0x012C, 1524B) *********************/
/* Updated in 4.3.4: 57-entry piracy blacklist matching STRS 0 */
void checkpiratename(short force)
{
	short t;

	PtoCstr((unsigned char *)gotword_33);
	for (t = 0; t < 40; t++)
		gotword_33[t] = tolower(gotword_33[t]);

	if ((!strcmp(gotword_33, "<Sharing Owner Name>")) ||
		(!strcmp(gotword_33, "<Sharing Machine Name>")) ||
		(!strcmp(gotword_33, "John Bennett")) ||
		(!strcmp(gotword_33, "Nigel Davies")) ||
		(!strcmp(gotword_33, "Stuart Amelio")) ||
		(!strcmp(gotword_33, "Kevin Williams")) ||
		(!strcmp(gotword_33, "Hugh Banks")) ||
		(!strcmp(gotword_33, "Terry Oyston")) ||
		(!strcmp(gotword_33, "Ethel Gibson")) ||
		(!strcmp(gotword_33, "Matthew Thompson")) ||
		(!strcmp(gotword_33, "Cliff Keegan")) ||
		(!strcmp(gotword_33, "Lee Heseltine")) ||
		(!strcmp(gotword_33, "Nuouoldopvwq")) ||
		(!strcmp(gotword_33, "Tomdvrvvuayiynsu Wphvd")) ||
		(!strcmp(gotword_33, "Nf Krq Ptx")) ||
		(!strcmp(gotword_33, "moondark")) ||
		(!strcmp(gotword_33, "moon dark")) ||
		(!strcmp(gotword_33, "anonymouse")) ||
		(!strcmp(gotword_33, "anonymous")) ||
		(!strcmp(gotword_33, "reverse engineering")) ||
		(!strcmp(gotword_33, "doom")) ||
		(!strcmp(gotword_33, "fieldr")) ||
		(!strcmp(gotword_33, "waldmanb")) ||
		(!strcmp(gotword_33, "no one")) ||
		(!strcmp(gotword_33, "everyone")) ||
		(!strcmp(gotword_33, "beta testers")) ||
		(!strcmp(gotword_33, "beta tester")) ||
		(!strcmp(gotword_33, "mac users")) ||
		(!strcmp(gotword_33, "unregistered")) ||
		(!strcmp(gotword_33, "macuser")) ||
		(!strcmp(gotword_33, "macworld")) ||
		(!strcmp(gotword_33, "macweek")) ||
		(!strcmp(gotword_33, "hacker")) ||
		(!strcmp(gotword_33, "pirate")) ||
		(!strcmp(gotword_33, "mactech")) ||
		(!strcmp(gotword_33, "macattic")) ||
		(!strcmp(gotword_33, "copland")) ||
		(!strcmp(gotword_33, "gershwin")) ||
		(!strcmp(gotword_33, "microsoft")) ||
		(!strcmp(gotword_33, "bill gates")) ||
		(!strcmp(gotword_33, "the devil")) ||
		(!strcmp(gotword_33, "rupert murdoch")) ||
		(!strcmp(gotword_33, "the shadows")) ||
		(!strcmp(gotword_33, "fantasoft")) ||
		(!strcmp(gotword_33, "apple")) ||
		(!strcmp(gotword_33, "sean sayrs")) ||
		(!strcmp(gotword_33, "pete hagen")) ||
		(!strcmp(gotword_33, "tim phillips")) ||
		(!strcmp(gotword_33, "jim foley")) ||
		(!strcmp(gotword_33, "realmz")) ||
		(!strcmp(gotword_33, "bratburdr")) ||
		(!strcmp(gotword_33, "heidrichd")) ||
		(!strcmp(gotword_33, "fieldr")) ||
		(!strcmp(gotword_33, "waldmanb")) ||
		(!strcmp(gotword_33, "ragonam")) ||
		(!strcmp(gotword_33, "hillisj")) ||
		(!strcmp(gotword_33, "fodorj")) ||
		(force == 1)) {
		BitSet(&reg_serial_33, 8L);
		BitSet(&reg_serial_33, 6L);
		reg_check_33 = reg_serial_33;
		reg_flag_33 = 0;
		reg_status_33 = 0;
		savepref();
		rename(":Data Files:Data I1", ":Data Files: Data I1");
		rename(":Data Files:Data I2", ":Data Files: Data  I2");
		rename(":Data Files:Data RI", ":Data Files: Data  R1");
		if (force == 0)
			scratch(453);
		else
			scratch(451);
	}
	CtoPstr(gotword_33);
}
