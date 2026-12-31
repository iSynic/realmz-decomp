/* Realmz 3.3 -- ASCSoundEnable.c */

/* [38b] 0x416C (38B) */
void ASCSoundEnable(void)
{
	unsigned char *via;
	unsigned char *asc;

	via = *(unsigned char **)0x01D4L;
	*via |= 0x80;
	asc = *(unsigned char **)0x0CC0L;
	if (asc[0x801] == 0) {
		asc[0x801] = 1;
		asc[0x806] = 0xFF;
	}
	asc[0x802] |= 2;
}
