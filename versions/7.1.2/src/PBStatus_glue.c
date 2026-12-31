/* Realmz 3.3 -- PBStatus_glue.c */

/************************ PBStatus_glue (CODE 15 + 0x3E08, 18B) **************************/
OSErr PBStatus_glue(ParmBlkPtr pb, Boolean async)
{
	OSErr err;

	asm {
		movea.l pb, A0
		tst.b   async
		bne.s   @as
		dc.w    0xA005
		bra.s   @done
	@as:
		dc.w    0xA405
	@done:
		move.w  D0, err
	}
	return err;
}
