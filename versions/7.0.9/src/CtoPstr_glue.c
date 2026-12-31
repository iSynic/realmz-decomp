/* Realmz 3.3 -- CtoPstr_glue.c */

/************************* CtoPstr_glue (CODE 15 + 0x3B90, 28B) **************************/
unsigned char *CtoPstr_glue(char *s)
{
	char *p = s;
	char prev = 0, ch;

	do {
		ch = *p;
		*p++ = prev;
		prev = ch;
	} while (ch != 0);
	*s = (char)((p - s) - 1);
	return (unsigned char *)s;
}
