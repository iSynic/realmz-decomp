/* Realmz 3.3 -- GetPtrSize_glue.c */

/*********************** GetPtrSize_glue (CODE 15 + 0x3DD4, 14B) *************************/
Size GetPtrSize_glue(Ptr p)
{
	Size sz;

	asm {
		movea.l p, A0
		dc.w    0xA021
		tst.l   D0
		bpl.s   @ok
		moveq   #0, D0
	@ok:
		move.l  D0, sz
	}
	return sz;
}
