/* Realmz 3.3 -- LoadMODFile.c */

/* [87] 0x60D2 (106B) */
void LoadMODFile(Str255 fName, short vRefNum)
{
	short refNum;
	long eof;
	Ptr buf;
	OSErr err;
	MADMusic tmp;

	err = FSOpen(fName, vRefNum, &refNum);
	GetEOF(refNum, &eof);
	buf = NewPtr(eof);
	err = FSRead(refNum, &eof, buf);
	FSClose(refNum);
	ConvertMODToMAD(buf, eof, &tmp);
	DisposePtr(buf);
	(void)err;
}
