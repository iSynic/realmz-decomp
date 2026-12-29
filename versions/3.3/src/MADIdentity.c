/* Realmz 3.3 -- MADIdentity.c */

/* [43] 0x43DC (12B) */
long MADIdentity(long val)
{
	char unused[16];

	(void)unused;
	return val;
}

/* [44a] 0x43E8 (804B) */
short MADLoadMusic(short refNum, short mode, Handle rsrcH, Ptr memPtr)
{
	long inOutCount;
	PatHeader tmpPat;
	long offset;
	short i, j;
	Boolean isMADF;
	long sig;
	PatHeader *unpacked;

	sig = 0;
	isMADF = false;
	inOutCount = sizeof(MADSpec);
	if (gSysHeap)
		gMusic.header = (MADSpec *)NewPtrSys(inOutCount);
	else
		gMusic.header = (MADSpec *)NewPtr(inOutCount);
	if (!gMusic.header)
		DebugStr("\pMemory Prob3");

	switch (mode) {
	case 2:
		offset = 0;
		ReadPartialResourceTrap(rsrcH, 0, (Ptr)gMusic.header, inOutCount);
		offset += inOutCount;
		break;
	case 3:
		offset = 0;
		BlockMove(memPtr, (Ptr)gMusic.header, inOutCount);
		offset += inOutCount;
		break;
	case 1:
		sig = FSRead(refNum, &inOutCount, (Ptr)gMusic.header);
		break;
	}

	gCurMusic = gMusic.header;
	sig = gCurMusic->MAD;
	if (sig == 'MADF')
		isMADF = true;
	else if (sig == 'MADG')
		isMADF = false;
	else
		return -3;

	for (i = gCurMusic->numPat; i < 200; i++)
		gMusic.partition[i] = 0L;

	for (i = 0; i < gCurMusic->numPat; i++) {
		if (!isMADF) {
			inOutCount = sizeof(PatHeader);
			switch (mode) {
			case 2:
				ReadPartialResourceTrap(rsrcH, offset, (Ptr)&tmpPat, inOutCount);
				break;
			case 3:
				BlockMove(memPtr + offset, (Ptr)&tmpPat, inOutCount);
				break;
			case 1:
				sig = FSRead(refNum, &inOutCount, (Ptr)&tmpPat);
				sig = SetFPos(refNum, fsFromMark, -(long)sizeof(PatHeader));
				break;
			}
		} else {
			tmpPat.size = 64;
		}
		if (tmpPat.compMode == 'MAD1')
			inOutCount = tmpPat.patBytes + sizeof(PatHeader);
		else
			inOutCount = (long)gCurMusic->numChn * tmpPat.size * 4L + sizeof(PatHeader);

		if (gSysHeap)
			gMusic.partition[i] = (PatHeader *)NewPtrSys(inOutCount);
		else
			gMusic.partition[i] = (PatHeader *)NewPtr(inOutCount);
		if (!gMusic.partition[i])
			DebugStr("\pMemory Prob1");

		if (isMADF) {
			gMusic.partition[i] = (PatHeader *)((char *)gMusic.partition[i] + sizeof(PatHeader));
			inOutCount -= sizeof(PatHeader);
		}
		switch (mode) {
		case 2:
			ReadPartialResourceTrap(rsrcH, offset, (Ptr)gMusic.partition[i], inOutCount);
			offset += inOutCount;
			break;
		case 3:
			BlockMove(memPtr + offset, (Ptr)gMusic.partition[i], inOutCount);
			offset += inOutCount;
			break;
		case 1:
			sig = FSRead(refNum, &inOutCount, (Ptr)gMusic.partition[i]);
			break;
		}
		if (isMADF) {
			gMusic.partition[i] = (PatHeader *)((char *)gMusic.partition[i] - sizeof(PatHeader));
			gMusic.partition[i]->size = 64;
			gMusic.partition[i]->compMode = 'NONE';
			for (j = 0; j < 20; j++)
				gMusic.partition[i]->name[j] = 0;
			gMusic.partition[i]->unused2 = 0;
		}
		if (gMusic.partition[i]->compMode == 'MAD1') {
			unpacked = DecompressMAD1(gMusic.partition[i]);
			DisposePtr((Ptr)gMusic.partition[i]);
			gMusic.partition[i] = unpacked;
		}
	}

	for (i = 0; i < 64; i++) {
		long sSize = gCurMusic->fid[i].size;
		if (sSize > 0) {
			inOutCount = sSize;
			if (gSysHeap)
				gMusic.sample[i] = NewPtrSys(inOutCount);
			else
				gMusic.sample[i] = NewPtr(inOutCount);
			if (!gMusic.sample[i])
				DebugStr("\pMemory Prob1");
			switch (mode) {
			case 2:
				ReadPartialResourceTrap(rsrcH, offset, gMusic.sample[i], inOutCount);
				offset += inOutCount;
				break;
			case 3:
				BlockMove(memPtr + offset, gMusic.sample[i], inOutCount);
				offset += inOutCount;
				break;
			case 1:
				sig = FSRead(refNum, &inOutCount, gMusic.sample[i]);
				break;
			}
			if (gCurMusic->fid[i].amp != 0) {
			}
		} else {
			gMusic.sample[i] = 0L;
		}
	}
	gCurMusic->MAD = 'MADG';
	MADClearChannels();
	return 0;
}
