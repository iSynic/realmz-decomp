/* Realmz 3.3 -- FSClose_glue.c */

/************************* FSClose_glue (CODE 15 + 0x3E5A, 26B) **************************/
OSErr FSClose_glue(short refNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	asm {
		lea     pb, A0
		dc.w    0xA001
		move.w  D0, err
	}
	return err;
}
