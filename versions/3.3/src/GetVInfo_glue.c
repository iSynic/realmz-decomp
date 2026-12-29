/* Realmz 3.3 -- GetVInfo_glue.c */

/************************ GetVInfo_glue (CODE 15 + 0x3EBC, 66B) **************************/
OSErr GetVInfo_glue(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes)
{
	HParamBlockRec pb;
	OSErr err;

	pb.volumeParam.ioNamePtr = volName;
	pb.volumeParam.ioVRefNum = drvNum;
	pb.volumeParam.ioVolIndex = 0;
	asm {
		lea     pb, A0
		dc.w    0xA207
		move.w  D0, err
	}
	*vRefNum = pb.volumeParam.ioVRefNum;
	*freeBytes = ((pb.volumeParam.ioVAlBlkSiz >> 9) * (unsigned short)pb.volumeParam.ioVFrBlk) << 9;
	return err;
}
