/* Realmz 3.3 -- CopyASCStereo.c */

/* [55] 0x4B20 (48B) */
void CopyASCStereo(void)
{
	unsigned char *src;
	unsigned char *ascL;
	unsigned char *ascR;
	short i;

	src = (unsigned char *)gIntDataPtr;
	ascL = *(unsigned char **)0x0CC0L;
	ascR = ascL + 0x400;
	i = 0x172;
	while (i-- > 0) {
		*ascL++ = *src++;
		*ascR++ = *src++;
	}
}
