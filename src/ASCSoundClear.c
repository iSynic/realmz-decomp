/* Realmz 3.3 -- ASCSoundClear.c */

/* [38d] 0x41A2 (22B) */
void ASCSoundClear(void)
{
	unsigned char *via;

	via = *(unsigned char **)0x01D4L;
	if (*via & 0x80) {
		*via &= ~0x80;
		*(unsigned char *)0x027EL = 5;
	}
}
