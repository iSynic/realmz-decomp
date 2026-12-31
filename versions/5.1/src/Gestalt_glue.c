/* Realmz 3.3 -- Gestalt_glue.c */

/************************* Gestalt_glue (CODE 15 + 0x3BC6, 526B) *************************/
OSErr Gestalt_glue(OSType selector, long *response)
{
	OSErr err;
	long resp;

	asm {
		move.l  #0x0000A89F, D0
		dc.w    0xA746
		move.l  A0, -(SP)
		move.l  #0x0000A0AD, D0
		dc.w    0xA346
		cmpa.l  (SP)+, A0
		beq.s   @nogestalt
		move.l  selector, D0
		dc.w    0xA1AD
		move.l  A0, resp
		move.w  D0, err
		bra.s   @done
	@nogestalt:
		move.w  #-5551, err
		clr.l   resp
	@done:
	}
	if (response) *response = resp;
	return err;
}
