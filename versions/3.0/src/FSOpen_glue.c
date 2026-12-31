/* Realmz 3.3 -- FSOpen_glue.c */

/************************* FSOpen_glue (CODE 15 + 0x3E1A, 64B) ***************************/
OSErr FSOpen_glue(StringPtr fileName, short vRefNum, short *refNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioNamePtr = fileName;
	pb.ioParam.ioVRefNum = vRefNum;
	pb.ioParam.ioVersNum = 0;
	pb.ioParam.ioPermssn = 0;
	pb.ioParam.ioMisc = 0L;
	asm {
		lea     pb, A0
		moveq   #0x1A, D0
		dc.w    0xA060
		cmpi.w  #-50, D0
		bne.s   @done
		dc.w    0xA000
	@done:
		move.w  D0, err
	}
	*refNum = pb.ioParam.ioRefNum;
	return err;
}
