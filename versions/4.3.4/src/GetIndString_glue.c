/* Realmz 3.3 -- GetIndString_glue.c */

/********************** GetIndString_glue (CODE 15 + 0x4066, 70B) ************************/
void GetIndString_glue(Str255 theString, short strListID, short index)
{
	Handle h;
	unsigned char *p;
	unsigned short count, i;

	h = GetResource('STR#', strListID);
	theString[0] = 0;
	if (h && index > 0) {
		p = (unsigned char *)*h;
		count = *(unsigned short *)p;
		p += 2;
		if ((unsigned short)index <= count) {
			for (i = index - 1; i > 0; i--) p += *p + 1;
			BlockMove(p, theString, (long)(*p + 1));
		}
	}
}
