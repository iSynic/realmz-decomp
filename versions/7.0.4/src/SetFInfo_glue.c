/* Realmz 3.3 -- SetFInfo_glue.c */

/************************ SetFInfo_glue (CODE 15 + 0x3F76, 58B) **************************/
OSErr SetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo)
{
	ParamBlockRec pb;
	OSErr err;

	pb.fileParam.ioNamePtr = fileName;
	pb.fileParam.ioVRefNum = vRefNum;
	pb.fileParam.ioFVersNum = 0;
	pb.fileParam.ioFDirIndex = 0;
	asm {
		lea     pb, A0
		dc.w    0xA00C
	}
	BlockMove(fndrInfo, &pb.fileParam.ioFlFndrInfo, 16L);
	asm {
		lea     pb, A0
		dc.w    0xA00D
		move.w  D0, err
	}
	return err;
}
