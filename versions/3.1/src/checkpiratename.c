/* Realmz 3.1 -- checkpiratename.c */

/**************************** checkpiratename (CODE 10 + 0x004A, 842B) *********************/
/* Realmz 3.1: checks registration name against 30-entry piracy blacklist */
void checkpiratename(void)
{
	short t;

	PtoCstr((unsigned char *)gotword_33);
	for (t = 0; t < 40; t++)
		gotword_33[t] = tolower(gotword_33[t]);

	if ((!strcmp(gotword_33, "anonymouse")) ||
		(!strcmp(gotword_33, "reverse engineering")) ||
		(!strcmp(gotword_33, "doom")) ||
		(!strcmp(gotword_33, "fieldr")) ||
		(!strcmp(gotword_33, "waldmanb")) ||
		(!strcmp(gotword_33, "no one")) ||
		(!strcmp(gotword_33, "everyone")) ||
		(!strcmp(gotword_33, "beta testers")) ||
		(!strcmp(gotword_33, "mac users")) ||
		(!strcmp(gotword_33, "unregistered")) ||
		(!strcmp(gotword_33, "macuser")) ||
		(!strcmp(gotword_33, "macworld")) ||
		(!strcmp(gotword_33, "macweek")) ||
		(!strcmp(gotword_33, "mactech")) ||
		(!strcmp(gotword_33, "copland")) ||
		(!strcmp(gotword_33, "gershwin")) ||
		(!strcmp(gotword_33, "microsoft")) ||
		(!strcmp(gotword_33, "bill gates")) ||
		(!strcmp(gotword_33, "the devil")) ||
		(!strcmp(gotword_33, "rupert murdoch")) ||
		(!strcmp(gotword_33, "the shadows")) ||
		(!strcmp(gotword_33, "fantasoft")) ||
		(!strcmp(gotword_33, "tim phillips")) ||
		(!strcmp(gotword_33, "jim foley")) ||
		(!strcmp(gotword_33, "realmz")) ||
		(!strcmp(gotword_33, "bratburdr")) ||
		(!strcmp(gotword_33, "heidrichd")) ||
		(!strcmp(gotword_33, "fieldr")) ||
		(!strcmp(gotword_33, "waldmanb")) ||
		(!strcmp(gotword_33, "ragonam"))) {
		rename(":Data Files:Data I1", ":Data Files: Data I1");
		rename(":Data Files:CL", ":Data Files:CU");
		BitSet(&reg_serial_33, 8L);
		reg_check_33 = reg_serial_33;
		reg_flag_33 = 0;
		reg_status_33 = 0;
		savepref();
		scratch2(999);
	}
	CtoPstr(gotword_33);
}
