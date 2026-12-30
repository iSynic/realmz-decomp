/* Realmz 3.3 -- GetEOF_glue.c */

/************************* GetEOF_glue (CODE 15 + 0x3FB0, 34B) ***************************/
OSErr GetEOF_glue(short refNum, long *logEOF)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	asm {
		lea     pb, A0
		dc.w    0xA011
		move.w  D0, err
	}
	*logEOF = (long)pb.ioParam.ioMisc;
	return err;
}
