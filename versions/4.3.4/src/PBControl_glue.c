/* Realmz 3.3 -- PBControl_glue.c */

/************************ PBControl_glue (CODE 15 + 0x3DF6, 18B) *************************/
OSErr PBControl_glue(ParmBlkPtr pb, Boolean async)
{
	OSErr err;

	asm {
		movea.l pb, A0
		tst.b   async
		bne.s   @as
		dc.w    0xA004
		bra.s   @done
	@as:
		dc.w    0xA404
	@done:
		move.w  D0, err
	}
	return err;
}
