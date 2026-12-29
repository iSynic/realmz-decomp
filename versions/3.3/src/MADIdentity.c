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
		gMadMusic.header = (MADSpec *)NewPtrSys(inOutCount);
	else
		gMadMusic.header = (MADSpec *)NewPtr(inOutCount);
	if (!gMadMusic.header)
		DebugStr("\pMemory Prob3");

	switch (mode) {
	case 2:
		offset = 0;
		ReadPartialResourceTrap(rsrcH, 0, (Ptr)gMadMusic.header, inOutCount);
		offset += inOutCount;
		break;
	case 3:
		offset = 0;
		BlockMove(memPtr, (Ptr)gMadMusic.header, inOutCount);
		offset += inOutCount;
		break;
	case 1:
		sig = FSRead(refNum, &inOutCount, (Ptr)gMadMusic.header);
		break;
	}

	gCurMusic = gMadMusic.header;
	sig = gCurMusic->MAD;
	if (sig == 'MADF')
		isMADF = true;
	else if (sig == 'MADG')
		isMADF = false;
	else
		return -3;

	for (i = gCurMusic->numPat; i < 200; i++)
		gMadMusic.partition[i] = 0L;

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
			gMadMusic.partition[i] = (PatHeader *)NewPtrSys(inOutCount);
		else
			gMadMusic.partition[i] = (PatHeader *)NewPtr(inOutCount);
		if (!gMadMusic.partition[i])
			DebugStr("\pMemory Prob1");

		if (isMADF) {
			gMadMusic.partition[i] = (PatHeader *)((char *)gMadMusic.partition[i] + sizeof(PatHeader));
			inOutCount -= sizeof(PatHeader);
		}
		switch (mode) {
		case 2:
			ReadPartialResourceTrap(rsrcH, offset, (Ptr)gMadMusic.partition[i], inOutCount);
			offset += inOutCount;
			break;
		case 3:
			BlockMove(memPtr + offset, (Ptr)gMadMusic.partition[i], inOutCount);
			offset += inOutCount;
			break;
		case 1:
			sig = FSRead(refNum, &inOutCount, (Ptr)gMadMusic.partition[i]);
			break;
		}
		if (isMADF) {
			gMadMusic.partition[i] = (PatHeader *)((char *)gMadMusic.partition[i] - sizeof(PatHeader));
			gMadMusic.partition[i]->size = 64;
			gMadMusic.partition[i]->compMode = 'NONE';
			for (j = 0; j < 20; j++)
				gMadMusic.partition[i]->name[j] = 0;
			gMadMusic.partition[i]->unused2 = 0;
		}
		if (gMadMusic.partition[i]->compMode == 'MAD1') {
			unpacked = DecompressMAD1(gMadMusic.partition[i]);
			DisposePtr((Ptr)gMadMusic.partition[i]);
			gMadMusic.partition[i] = unpacked;
		}
	}

	for (i = 0; i < 64; i++) {
		long sSize = gCurMusic->fid[i].size;
		if (sSize > 0) {
			inOutCount = sSize;
			if (gSysHeap)
				gMadMusic.sample[i] = NewPtrSys(inOutCount);
			else
				gMadMusic.sample[i] = NewPtr(inOutCount);
			if (!gMadMusic.sample[i])
				DebugStr("\pMemory Prob1");
			switch (mode) {
			case 2:
				ReadPartialResourceTrap(rsrcH, offset, gMadMusic.sample[i], inOutCount);
				offset += inOutCount;
				break;
			case 3:
				BlockMove(memPtr + offset, gMadMusic.sample[i], inOutCount);
				offset += inOutCount;
				break;
			case 1:
				sig = FSRead(refNum, &inOutCount, gMadMusic.sample[i]);
				break;
			}
			if (gCurMusic->fid[i].amp != 0) {
			}
		} else {
			gMadMusic.sample[i] = 0L;
		}
	}
	gCurMusic->MAD = 'MADG';
	MADClearChannels();
	return 0;
}
