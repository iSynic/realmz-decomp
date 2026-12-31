/* Realmz 3.3 -- ConvertMADToMOD.c */

/* [90] 0x666C (928B) */
Ptr ConvertMADToMOD(MADMusic *src)
{
	static short kPeriods[65] = {
		0,
		1712, 1616, 1525, 1440, 1357, 1281, 1209, 1141, 1077, 1017, 961, 907,
		856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453,
		428, 404, 381, 360, 339, 320, 302, 285, 269, 254, 240, 226,
		214, 202, 190, 180, 170, 160, 151, 143, 135, 127, 120, 113,
		107, 101, 95, 90, 85, 80, 76, 71, 67, 64, 60, 57,
		0, 0, 0, 0
	};
	short periods[65];
	short numIns, i, j, k;
	long totalSize, sampleTotal, patBytes;
	Ptr samplePtrs[64];
	MODFile *mod;
	Ptr modEnd;
	Boolean foundMax;
	Str255 numStr;
	char sigBuf[4];

	BlockMove((Ptr)kPeriods, (Ptr)periods, sizeof(periods));
	numIns = 31;
	totalSize = (long)src->header->numChn * (long)src->header->numPat * 256L + sizeof(MADSpec);
	sampleTotal = 0;
	for (i = 0; i < numIns; i++) {
		long sLen;
		samplePtrs[i] = src->sample[i];
		sLen = src->header->fid[i].size;
		totalSize += sLen;
		sampleTotal += sLen;
	}
	mod = (MODFile *)NewPtr((long)src->header->numChn * 64L * (long)src->header->numPat * 4L + sampleTotal + 0x43C);
	mod->sig = 'M.K.';
	if (src->header->numChn > 4) {
		NumToString((long)src->header->numChn, numStr);
		if (numStr[0] == 2) {
			sigBuf[0] = (char)numStr[1];
			sigBuf[1] = (char)numStr[2];
			sigBuf[2] = 'C';
			sigBuf[3] = 'H';
		} else if (numStr[0] == 1) {
			sigBuf[0] = (char)numStr[1];
			sigBuf[1] = 'C';
			sigBuf[2] = 'H';
			sigBuf[3] = 'N';
		} else {
			DebugStr("\pYaouauyua o!");
		}
		mod->sig = *(OSType *)sigBuf;
	}
	modEnd = (Ptr)mod + GetPtrSize((Ptr)mod);
	for (i = 0; i < 20; i++)
		mod->name[i] = src->header->name[i];
	foundMax = false;
	mod->numPointers = src->header->numPointers;
	for (i = 0; i < 128; i++) {
		mod->oPointers[i] = src->header->oPointers[i];
		if (mod->oPointers[i] == src->header->numPat - 1)
			foundMax = true;
	}
	if (!foundMax)
		mod->oPointers[mod->numPointers + 1] = src->header->numPat - 1;

	for (i = 0; i < numIns; i++) {
		MODSample *ms = &mod->fid[i];
		InstrData *id = &src->header->fid[i];

		for (j = 0; j < 22; j++)
			ms->name[j] = id->name[j];
		if (id->size / 2 > 0xFFFFL)
			ms->length = 0xFFFF;
		else
			ms->length = (unsigned short)(id->size / 2);
		ms->fineTune = id->fineTune;
		ms->vol = id->vol;
		ms->loopBeg = (unsigned short)(id->loopBeg / 2);
		ms->loopSize = (unsigned short)(id->loopSize / 2);
	}

	sampleTotal = 0;
	patBytes = (long)src->header->numPat * 256L * (long)src->header->numChn + 0x43C;
	for (i = 0; i < numIns; i++) {
		Ptr dstS = (Ptr)mod + patBytes + sampleTotal;
		long lenB = (long)mod->fid[i].length * 2;
		if (dstS + lenB <= modEnd)
			BlockMove(samplePtrs[i], dstS, lenB);
		else
			DebugStr("\pInstrument Error");
		sampleTotal += lenB;
	}

	for (i = 0; i < src->header->numPat; i++) {
		for (j = 0; j < 64; j++) {
			for (k = 0; k < src->header->numChn; k++) {
				Cmd *c = (Cmd *)GetMADCommand(j, k, src->partition[i]);
				MODCmd *mc = GetMODCommandPtr(j, k, i, src->header->numChn, (Ptr)mod + 0x43C);
				short per;

				if ((Ptr)mc > modEnd)
					DebugStr("\pCommand Error");
				per = (c->note > 0) ? periods[c->note - 1] : 0;
				mc->b[0] = (unsigned char)((c->ins & 0xF0) | ((per >> 8) & 0x0F));
				mc->b[1] = (unsigned char)(per & 0xFF);
				mc->b[2] = (unsigned char)(((c->ins & 0x0F) << 4) | (c->cmd & 0x0F));
				mc->b[3] = c->arg;
			}
		}
	}
	return (Ptr)mod;
}
