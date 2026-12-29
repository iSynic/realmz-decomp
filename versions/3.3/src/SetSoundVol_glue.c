/* Realmz 3.3 -- SetSoundVol_glue.c */

/*********************** SetSoundVol_glue (CODE 15 + 0x3FF8, 44B) ************************/
void SetSoundVol_glue(short level)
{
	ParamBlockRec pb;

	pb.cntrlParam.ioCRefNum = -4;
	pb.cntrlParam.csCode = 2;
	pb.cntrlParam.csParam[0] = level;
	asm {
		lea     pb, A0
		dc.w    0xA204
	}
}
