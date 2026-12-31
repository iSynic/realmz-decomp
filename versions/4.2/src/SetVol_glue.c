/* Realmz 3.3 -- SetVol_glue.c */

/************************* SetVol_glue (CODE 15 + 0x3F56, 32B) ***************************/
OSErr SetVol_glue(StringPtr volName, short vRefNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.volumeParam.ioNamePtr = volName;
	pb.volumeParam.ioVRefNum = vRefNum;
	asm {
		lea     pb, A0
		dc.w    0xA015
		move.w  D0, err
	}
	return err;
}
