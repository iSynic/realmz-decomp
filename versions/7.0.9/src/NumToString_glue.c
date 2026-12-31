/* Realmz 3.3 -- NumToString_glue.c */

/*********************** NumToString_glue (CODE 15 + 0x403E, 18B) ************************/
void NumToString_glue(long theNum, Str255 theString)
{
	asm {
		movea.l theString, A0
		move.l  theNum, D0
		clr.w   -(SP)
		dc.w    0xA9EE
	}
}
