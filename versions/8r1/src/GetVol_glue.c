/* Realmz 3.3 -- GetVol_glue.c */

/************************* GetVol_glue (CODE 15 + 0x3F34, 34B) ***************************/
OSErr GetVol_glue(StringPtr volName, short *vRefNum)
{
	ParamBlockRec pb;
	OSErr err;

	pb.volumeParam.ioNamePtr = volName;
	asm {
		lea     pb, A0
		dc.w    0xA014
		move.w  D0, err
	}
	*vRefNum = pb.volumeParam.ioVRefNum;
	return err;
}
