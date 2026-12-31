/* Realmz 3.3 -- checkserial.c */

/************************* checkserial (CODE 14 + 0x395C, 274B) **************************/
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
	} else {
		if (openpref(1)) {
			appnum = showserial;
		} else if (appnum < 1) {
			goto writeit;
		}
		same = FALSE;
		serial = appnum;
		BitSet(&serial, 8);
		regflag = 0;
		appnum = serial;
		showserial = serial;
	}

writeit:
	appnum = showserial;
	getappname();
	if ((gfp = fopen((char *)tempstr, "r+b")) != NULL) {
		fwrite(&appnum, sizeof(appnum), 1, gfp);
		fclose(gfp);
	}
	if (!same) savepref();
}
