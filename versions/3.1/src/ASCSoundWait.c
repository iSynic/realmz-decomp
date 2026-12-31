/* Realmz 3.3 -- ASCSoundWait.c */

/* [38c] 0x4192 (16B) */
void ASCSoundWait(void)
{
	unsigned char *via;

	via = *(unsigned char **)0x01D4L;
	*via |= 0x80;
	*(unsigned char *)0x027EL = 5;
}
