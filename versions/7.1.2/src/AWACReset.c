/* Realmz 3.3 -- AWACReset.c */

/* [44b] 0x470C (10B) */
void AWACReset(void)
{
	*(unsigned char *)0x50F14010L |= 1;
}
