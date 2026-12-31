/* Realmz 3.3 -- StringToNum_glue.c */

/*********************** StringToNum_glue (CODE 15 + 0x402A, 20B) ************************/
void StringToNum_glue(StringPtr theString, long *theNum)
{
	long n;

	asm {
		movea.l theString, A0
		move.w  #1, -(SP)
		dc.w    0xA9EE
		move.l  D0, n
	}
	*theNum = n;
}
