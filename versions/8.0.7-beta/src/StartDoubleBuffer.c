/* Realmz 3.3 -- StartDoubleBuffer.c */

/* [78] 0x586A (266B) */
short StartDoubleBuffer(SndChannelPtr ch)
{
	short i, err;
	SndDoubleBufferPtr db;
	long curA5;

	i = 0;
	gDBHeader.dbhCompressionID = 0;
	gDBHeader.dbhPacketSize = 0;
	gDBHeader.dbhDoubleBack = (ProcPtr)MyDoubleBackProc;
	for (i = 0; i <= 1; i++) {
		switch (gDriverMode) {
		case 3:
			gDBHeader.dbhSampleRate = 0x56EE8BA3L;
			gDBHeader.dbhSampleSize = 8;
			gDBHeader.dbhNumChannels = 1;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize + 0x26);
			break;
		case 4:
		case 10:
			gDBHeader.dbhSampleRate = 0x56EE8BA3L;
			gDBHeader.dbhSampleSize = 8;
			gDBHeader.dbhNumChannels = 2;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 2 + 0x26);
			break;
		case 5:
		case 9:
			gDBHeader.dbhSampleRate = 0xAC440000L;
			gDBHeader.dbhSampleSize = 16;
			gDBHeader.dbhNumChannels = 2;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 8 + 0x26);
			break;
		}
		if (!db)
			return *(short *)0x0220L;
		db->dbNumFrames = 0;
		db->dbFlags = 0;
		asm {
			move.l a5, curA5
		}
		db->dbUserInfo[0] = curA5;
		MyDoubleBackProc(ch, db);
		gDBHeader.dbhBufferPtr[i] = db;
	}
	err = SndPlayDoubleBufferTrap(ch, &gDBHeader);
	if (err)
		DebugStr("\pError in SndPlayDoubleBuffer");
	return err;
}
