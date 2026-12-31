/* Realmz 3.3 -- FSRead_glue.c */

/************************* FSRead_glue (CODE 15 + 0x3E74, 72B) ***************************/
OSErr FSRead_glue(short refNum, long *count, Ptr buffPtr)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	pb.ioParam.ioBuffer = buffPtr;
	pb.ioParam.ioReqCount = *count;
	pb.ioParam.ioPosMode = 0;
	pb.ioParam.ioPosOffset = 0;
	asm {
		lea     pb, A0
		dc.w    0xA002
		move.w  D0, err
	}
	*count = pb.ioParam.ioActCount;
	return err;
}
