/* Realmz 3.3 -- PtoCstr_glue.c */

/************************* PtoCstr_glue (CODE 15 + 0x3BAC, 26B) **************************/
char *PtoCstr_glue(unsigned char *s)
{
	unsigned short len = *s;
	unsigned char *p = s;

	while (len--) {
		*p = p[1];
		p++;
	}
	*p = 0;
	return (char *)s;
}
