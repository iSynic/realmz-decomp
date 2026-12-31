/* Realmz 4.3.4 -- checkserial.c */

/************************* checkserial (CODE 14 + 0x3AC8, 248B) **************************/
void checkserial(void)
{
	Boolean same = FALSE;

	getappname();
	if ((gfp = fopen((char *)tempstr, "rb")) != NULL) {
		fread(&appnum, sizeof(appnum), 1, gfp);
		fclose(gfp);
	} else {
		fatalerr(7);
	}

	if (showserial == appnum) {
		same = TRUE;
	} else if (appnum > 0) {
		same = FALSE;
		serial = appnum;
		BitSet(&serial, 8);
		BitSet(&serial, 6);
		regflag = 0;
		showserial = appnum;
	}

	appnum = showserial;
	getappname();
	if ((gfp = fopen((char *)tempstr, "r+b")) != NULL) {
		fwrite(&appnum, sizeof(appnum), 1, gfp);
		fclose(gfp);
	}
	if (!same) savepref();
}
