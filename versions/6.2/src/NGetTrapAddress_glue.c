/* Realmz 3.3 -- NGetTrapAddress_glue.c */

/******************** NGetTrapAddress_glue (CODE 15 + 0x3DE2, 20B) ***********************/
long NGetTrapAddress_glue(short trapNum, short tTyp)
{
	long addr;

	asm {
		move.w  trapNum, D0
		tst.w   tTyp
		beq.s   @ostrap
		dc.w    0xA746
		bra.s   @done
	@ostrap:
		dc.w    0xA346
	@done:
		move.l  A0, addr
	}
	return addr;
}
