/* Realmz 1.2.2 -- loadmonstermenu.c */

/****************************** loadmonstermenu (CODE 15 + 0x1D3C, 232B) *********************/
/* Populates gMonMenu with monster names (STR# 5000) from scenario Data M */
void loadmonstermenu(short id)
{
	short nitems;
	FILE *fp;

	moncount = 0;
	nitems = CountMItems(gMonMenu);
	if (id == lastmonmenu) return;
#ifdef REALMZ_UNIFIED_BUILD
	makepath("Data MD");
#else
	makepath("Data M");
#endif
	fp = fopen(filename, "rb");
	if (!fp) err_2e();
	while (fread(monrec, 0xAA, 1, fp)) {
		if (monrec[3] > 250) {
			fclose(fp);
			lastmonmenu = id;
			return;
		}
		moncount++;
		GetIndString(tempstr, 5000, monrec[3] + 1);
		if (moncount > nitems) AppendMenu(gMonMenu, tempstr);
		else SetItem(gMonMenu, moncount, tempstr);
	}
	fclose(fp);
	lastmonmenu = id;
}

/****************************** quitgame (CODE 15 + 0x1E24, 222B) ****************************/
/* Saves party characters (if registered), deletes Temp 1..9, restores sound vol, and exits */
void quitgame(void)
{
#ifdef REALMZ_UNIFIED_BUILD
	flashmessage("\pExiting...", 190, 200, -1, 0);
#else
	drawtext("Exiting...", 190, 200, quitbuf);
#endif
	delay(120);
	if (checkdemo() && charnum > -1) {
		for (t = 0; t <= charnum; t++) savechar(t);
	}
	remove("Temp 1");
	remove("Temp 2");
	remove("Temp 3");
	remove("Temp 4");
	remove("Temp 5");
	remove("Temp 6");
	remove("Temp 7");
	remove("Temp 8");
	remove("Temp 9");
	temp = origvol;
	SetSoundVol(temp);
	delay(60);
	exit(0);
}
