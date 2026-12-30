/* Realmz 3.3 -- GetFInfo_glue.c */

/************************ GetFInfo_glue (CODE 15 + 0x3EFE, 54B) **************************/
OSErr GetFInfo_glue(StringPtr fileName, short vRefNum, FInfo *fndrInfo)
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
		move.w  D0, err
	}
	BlockMove(&pb.fileParam.ioFlFndrInfo, fndrInfo, 16L);
	return err;
}
