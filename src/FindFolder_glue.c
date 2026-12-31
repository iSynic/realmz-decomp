/* Realmz 3.3 -- FindFolder_glue.c */

/*********************** FindFolder_glue (CODE 15 + 0x40AC, 350B) ************************/
OSErr FindFolder_glue(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID)
{
	long resp;
	OSErr err;

	if ((Gestalt_glue('fold', &resp) == 0) && (resp & 1)) {
		asm {
			subq.l  #2, SP
			move.w  vRefNum, -(SP)
			move.l  folderType, -(SP)
			move.b  createFolder, -(SP)
			move.l  foundVRefNum, -(SP)
			move.l  foundDirID, -(SP)
			moveq   #0, D0
			dc.w    0xA823
			move.w  (SP)+, err
		}
		return err;
	}
	if ((folderType == 'macs') || (folderType == 'temp') || (folderType == 'pref') ||
		(folderType == 'extn') || (folderType == 'ctrl') || (folderType == 'amnu') ||
		(folderType == 'strt') || (folderType == 'prnt')) {
		HParamBlockRec pb;
		pb.volumeParam.ioNamePtr = 0L;
		pb.volumeParam.ioVRefNum = (vRefNum == -32768) ? *(short *)0x0A58 : vRefNum;
		pb.volumeParam.ioVolIndex = 0;
		asm {
			lea     pb, A0
			dc.w    0xA207
			move.w  D0, err
		}
		if (err == 0) {
			*foundVRefNum = pb.volumeParam.ioVRefNum;
			*foundDirID = pb.volumeParam.ioVFndrInfo[0];
			if (!(*foundDirID)) err = -43;
		}
		return err;
	}
	return -50;
}
