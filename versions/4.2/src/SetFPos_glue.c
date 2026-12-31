/* Realmz 3.3 -- SetFPos_glue.c */

/************************* SetFPos_glue (CODE 15 + 0x3FD2, 38B) **************************/
OSErr SetFPos_glue(short refNum, short posMode, long posOff)
{
	ParamBlockRec pb;
	OSErr err;

	pb.ioParam.ioRefNum = refNum;
	pb.ioParam.ioPosMode = posMode;
	pb.ioParam.ioPosOffset = posOff;
	asm {
		lea     pb, A0
		dc.w    0xA044
		move.w  D0, err
	}
	return err;
}
