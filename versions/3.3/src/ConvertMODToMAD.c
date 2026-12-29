/* Realmz 3.3 -- ConvertMODToMAD.c */

/* [89] 0x6180 (1260B) */
short ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst)
{
	short numIns, numChn, maxPat, i, j, k;
	long patSize, off;
	Ptr modEnd, patBase;
	Ptr samplePtrs[64];
	MODFile *mod;
	MODFile *modAdj;
	Cmd *cmdOut;
	MODCmd *mc;
	Ptr patEnd;

	mod = (MODFile *)modPtr;
	modEnd = modPtr + modSize;
	TestMODFormat(mod->sig, &numIns, &patSize, &numChn, modPtr);
	if (numIns == 0)
		return -888;
	if (numIns == 15) {
		modAdj = (MODFile *)(modPtr - 0x1E0);
		patBase = (Ptr)modAdj + 0x438;
		maxPat = 0;
		for (i = 0; i < 64; i++) {
			if (modAdj->oPointers[i] > 128)
				modAdj->oPointers[i] = 0;
			if (modAdj->oPointers[i] >= maxPat)
				maxPat = modAdj->oPointers[i];
		}
		maxPat++;
		off = (long)maxPat * patSize + 0x258;
	} else {
		modAdj = mod;
		patBase = (Ptr)modAdj + 0x43C;
		maxPat = 0;
		for (i = 0; i < 128; i++) {
			if (modAdj->oPointers[i] > 128)
				modAdj->oPointers[i] = 0;
			if (modAdj->oPointers[i] >= maxPat)
				maxPat = modAdj->oPointers[i];
		}
		maxPat++;
		off = (long)maxPat * patSize + 0x43C;
	}

	for (i = 0; i < numIns; i++) {
		long lenW, lenB;
		MODSample *ms = &mod->fid[i];

		samplePtrs[i] = modPtr + off;
		lenW = ms->length;
		lenB = lenW * 2;
		if (samplePtrs[i] + lenB > modEnd) {
			ms->length = (unsigned short)(modEnd - samplePtrs[i]);
			ms->length = (unsigned short)((long)ms->length / 2);
			lenW = ms->length;
			lenB = lenW * 2;
		}
		off += lenB;
		if (ms->loopSize > 2 && lenB > 0) {
			if ((long)ms->loopBeg + (long)ms->loopSize > lenW) {
				ms->loopSize = ms->length - ms->loopBeg;
				if ((long)ms->loopBeg + (long)ms->loopSize > (long)ms->length) {
					ms->loopBeg = 0;
					ms->loopSize = 0;
				}
			}
		} else {
			ms->loopBeg = 0;
			ms->loopSize = 0;
		}
	}

	dst->header = (MADSpec *)NewPtrClear(sizeof(MADSpec));
	if (!dst->header)
		DebugStr("\pHeader: I NEED MEMORY !!! NOW !");
	dst->header->MAD = 'MADG';
	for (i = 0; i < 22; i++)
		dst->header->name[i] = mod->name[i];
	dst->header->numPat = (unsigned char)maxPat;
	dst->header->numPointers = modAdj->numPointers;
	for (i = 0; i < 128; i++)
		dst->header->oPointers[i] = modAdj->oPointers[i];
	dst->header->numChn = (unsigned char)numChn;

	for (i = 0; i < numIns; i++) {
		MODSample *ms = &mod->fid[i];
		InstrData *id = &dst->header->fid[i];

		for (j = 0; j < 22; j++)
			id->name[j] = ms->name[j];
		id->size = (long)ms->length * 2;
		id->fineTune = ms->fineTune;
		id->vol = ms->vol;
		id->numSamples = 1;
		id->bits = 8;
		id->loopBeg = (long)ms->loopBeg * 2;
		id->loopSize = (long)ms->loopSize * 2;
		if (id->size > 0) {
			dst->sample[i] = NewPtr(id->size);
			if (!dst->sample[i])
				DebugStr("\pInstruments: I NEED MEMORY !!! NOW !");
			BlockMove(samplePtrs[i], dst->sample[i], id->size);
		} else {
			dst->sample[i] = 0L;
		}
	}
	for (i = numIns; i < 64; i++) {
		dst->sample[i] = 0L;
		dst->header->fid[i].vol = 64;
		dst->header->fid[i].numSamples = 1;
		dst->header->fid[i].bits = 8;
	}

	for (i = 0; i < dst->header->numPat; i++) {
		long pSz = (long)dst->header->numChn * 64L * 4L + sizeof(PatHeader);
		dst->partition[i] = (PatHeader *)NewPtrClear(pSz);
		if (!dst->partition[i])
			DebugStr("\p!Patterns: I NEED MEMORY !!! NOW !");
		dst->partition[i]->size = 64;
		dst->partition[i]->compMode = 'NONE';
		for (j = 0; j < 20; j++)
			dst->partition[i]->name[j] = 0;
		dst->partition[i]->patBytes = 0;
		dst->partition[i]->unused2 = 0;
		patEnd = (Ptr)dst->partition[i] + pSz;
		for (j = 0; j < 64; j++) {
			for (k = 0; k < dst->header->numChn; k++) {
				short period;
				cmdOut = (Cmd *)GetMADCommand(j, k, dst->partition[i]);
				if ((Ptr)cmdOut + 4 > patEnd)
					DebugStr("\pConversion ERROR");
				mc = GetMODCommandPtr(j, k, i, dst->header->numChn, patBase);
				cmdOut->ins = (unsigned char)(((mc->b[0] & 0xF0)) + ((mc->b[2] >> 4) & 0x0F));
				period = (short)(((short)(mc->b[0] & 0x0F) << 8) | mc->b[1]);
				cmdOut->note = (unsigned char)FindNoteFromPeriod(period);
				cmdOut->cmd = (unsigned char)(mc->b[2] & 0x0F);
				cmdOut->arg = mc->b[3];
			}
		}
	}
	for (i = dst->header->numPat; i < 200; i++)
		dst->partition[i] = 0L;
	return 0;
}
