/* Realmz 1.2.2 -- savechar_1a44.c */

/****************************** savechar (CODE 15 + 0x1A44, 348B) ****************************/
/* Strips scenario-only items (type 25) and writes a character to :Character Files:<name> */
void savechar_1a44(who)
char who;
{
	FILE *fp;
	short t;
	CharRecord tmp;

	if (!checkdemo() && who != -1) {
		warn(65);
		return;
	}
	if (who < 0) {
		tmp = characterl;
	} else {
		for (t = 0; t < c[who].numitems; t++) {
			loaditem(c[who].items[t].id);
			if (item.type == 25) {
				dropitem(who, c[who].items[t].id, t, 0);
				t--;
			}
		}
		tmp = c[who];
	}
	deletechar(tmp.name, 1);
	addcharlist(tmp.name, tmp.race);
	strcpy(filename, ":Character Files:");
	strcat(filename, tmp.name);
	if ((fp = fopen(filename, "w+b")) == NULL) err_38();
	if (!fwrite(&tmp, sizeof(tmp), 1, fp)) err_38();
	fclose(fp);
	setfilekind(filename, tmp.caste);
}
