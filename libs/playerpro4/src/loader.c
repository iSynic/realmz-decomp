/*
 * loader.c -- PlayerPRO 4 / MADLibrary MADF/MADG/MOD loaders & converters
 */

#include "PlayerPRO4.h"

#if defined(THINK_C) || defined(__MWERKS__)
#include <Packages.h>
#else
#include <TextUtils.h>
#endif

/* -------------------------------------------------------------------------
 * MADF / MADG Loading & Compression
 * ------------------------------------------------------------------------- */

short MADLoadMusicRsrc(OSType resType, short resID)
{
	Handle h;

	SetResLoad(false);
	h = GetResource(resType, resID);
	if (!h)
		return P4_ERR_MEM;
	MADLoadMusic(0, 2, h, 0L);
	ReleaseResource(h);
	SetResLoad(true);
	MADReset();
	return P4_NO_ERR;
}

short MADLoadMusicPtr(Ptr memPtr)
{
	MADLoadMusic(0, 3, 0L, memPtr);
	MADReset();
	return P4_NO_ERR;
}

short MADLoadMusicFile(Str255 fName)
{
	short refNum;
	long eof;
	short err;

	CleanDriver();
	err = FSOpen(fName, 0, &refNum);
	if (err)
		return err;
	GetEOF(refNum, &eof);
	MADLoadMusic(refNum, 1, 0L, 0L);
	err = FSClose(refNum);
	MADReset();
	return P4_NO_ERR;
}

PatHeader *DecompressMAD1(PatHeader *src)
{
	PatHeader *dst;
	unsigned char *inPtr;
	Cmd *outPtr;
	short count;
	long sz;

	sz = (long)gCurMusic->numChn * src->size * 4L + sizeof(PatHeader);
	if (gSysHeap)
		dst = (PatHeader *)NewPtrSys(sz);
	else
		dst = (PatHeader *)NewPtr(sz);
	if (!dst)
		Debugger();
	BlockMove((Ptr)src, (Ptr)dst, sizeof(PatHeader));
	inPtr = (unsigned char *)src + sizeof(PatHeader);
	outPtr = (Cmd *)((char *)dst + sizeof(PatHeader));
	count = (short)((short)gCurMusic->numChn * (short)dst->size);
	while (count != 0) {
		count--;
		switch (*inPtr) {
		case 3:
			inPtr++;
			*(short *)outPtr = *(short *)inPtr;
			*((short *)outPtr + 1) = *((short *)inPtr + 1);
			inPtr += 4;
			break;
		case 2:
			inPtr++;
			*(short *)outPtr = *(short *)inPtr;
			*((short *)outPtr + 1) = 0;
			inPtr += 2;
			break;
		case 1:
			inPtr++;
			*(short *)outPtr = 0;
			*((short *)outPtr + 1) = *(short *)inPtr;
			inPtr += 2;
			break;
		case 0:
			inPtr++;
			*(long *)outPtr = 0;
			break;
		default:
			DebugStr("\pDecompress MAD1 failed.");
			break;
		}
		outPtr++;
	}
	return dst;
}

PatHeader *CompressMAD1(PatHeader *src)
{
	PatHeader *dst;
	unsigned char *outPtr;
	Cmd *inPtr;
	short count;
	long bytes;

	dst = (PatHeader *)NewPtr((long)gCurMusic->numChn * src->size * 5L + sizeof(PatHeader));
	if (!dst)
		Debugger();
	BlockMove((Ptr)src, (Ptr)dst, sizeof(PatHeader));
	outPtr = (unsigned char *)dst + sizeof(PatHeader);
	inPtr = (Cmd *)((char *)src + sizeof(PatHeader));
	count = (short)((short)gCurMusic->numChn * (short)src->size);
	bytes = 0;
	while (count != 0) {
		count--;
		if (*(long *)inPtr == 0) {
			*outPtr++ = 0;
			bytes += 1;
		} else if (*(short *)inPtr == 0) {
			*outPtr++ = 1;
			*(short *)outPtr = *((short *)inPtr + 1);
			outPtr += 2;
			bytes += 3;
		} else if (*((short *)inPtr + 1) == 0) {
			*outPtr++ = 2;
			*(short *)outPtr = *(short *)inPtr;
			outPtr += 2;
			bytes += 3;
		} else {
			*outPtr++ = 3;
			*(long *)outPtr = *(long *)inPtr;
			outPtr += 4;
			bytes += 5;
		}
		inPtr++;
	}
	dst->patBytes = bytes;
	SetPtrSize((Ptr)dst, bytes + sizeof(PatHeader));
	return dst;
}

Ptr MACEExpand(Ptr src, long *sizePtr)
{
	Ptr outState, inState, dst;

	outState = NewPtrClear(128);
	inState = NewPtrClear(128);
	dst = NewPtr((*sizePtr) * 6L);
	if (!dst)
		DebugStr("\pMusicDriver needs more memory");
	P4_Exp1to6(src, dst, *sizePtr, inState, outState, 1, 1);
	DisposePtr(src);
	src = dst;
	DisposePtr(inState);
	DisposePtr(outState);
	return src;
}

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
	offset = 0;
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
		P4_ReadPartialResource(rsrcH, 0, (Ptr)gMusic.header, inOutCount);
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
		return P4_ERR_FORMAT;

	for (i = gCurMusic->numPat; i < P4_MAX_PATTERNS; i++)
		gMusic.partition[i] = 0L;

	for (i = 0; i < gCurMusic->numPat; i++) {
		if (!isMADF) {
			inOutCount = sizeof(PatHeader);
			switch (mode) {
			case 2:
				P4_ReadPartialResource(rsrcH, offset, (Ptr)&tmpPat, inOutCount);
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
			tmpPat.compMode = 'NONE';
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
			P4_ReadPartialResource(rsrcH, offset, (Ptr)gMusic.partition[i], inOutCount);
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

	for (i = 0; i < P4_MAX_INSTRUMENTS; i++) {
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
				P4_ReadPartialResource(rsrcH, offset, gMusic.sample[i], inOutCount);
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
	CleanDriver();
	return P4_NO_ERR;
}

/* -------------------------------------------------------------------------
 * Amiga ProTracker / SoundTracker MOD <-> MAD Converters
 * ------------------------------------------------------------------------- */

void TestMODFormat(OSType sig, short *numIns, long *patSize, short *numChn, Ptr modPtr)
{
	*numIns = 31;
	switch (sig) {
	case 'M.K.':
	case 'M!K!':
	case 'FLT4':
		*patSize = 0x400;
		*numChn = 4;
		break;
	case '5CHN':
		*patSize = 0x500;
		*numChn = 5;
		break;
	case '6CHN':
		*patSize = 0x600;
		*numChn = 6;
		break;
	case '7CHN':
		*patSize = 0x700;
		*numChn = 7;
		break;
	case '8CHN':
		*patSize = 0x800;
		*numChn = 8;
		break;
	case '9CHN':
		*patSize = 0x900;
		*numChn = 9;
		break;
	case '10CH':
		*patSize = 0xA00;
		*numChn = 10;
		break;
	case '11CH':
		*patSize = 0xB00;
		*numChn = 11;
		break;
	case '12CH':
		*patSize = 0xC00;
		*numChn = 12;
		break;
	case '13CH':
		*patSize = 0xD00;
		*numChn = 13;
		break;
	case '14CH':
		*patSize = 0xE00;
		*numChn = 14;
		break;
	case '15CH':
		*patSize = 0xF00;
		*numChn = 15;
		break;
	case '16CH':
		*patSize = 0x1000;
		*numChn = 16;
		break;
	case '17CH':
		*patSize = 0x1100;
		*numChn = 17;
		break;
	case '18CH':
		*patSize = 0x1200;
		*numChn = 18;
		break;
	case '19CH':
		*patSize = 0x1300;
		*numChn = 19;
		break;
	case '20CH':
		*patSize = 0x1400;
		*numChn = 20;
		break;
	case '21CH':
		*patSize = 0x1500;
		*numChn = 21;
		break;
	case '22CH':
		*patSize = 0x1600;
		*numChn = 22;
		break;
	case '23CH':
		*patSize = 0x1700;
		*numChn = 23;
		break;
	case '24CH':
		*patSize = 0x1800;
		*numChn = 24;
		break;
	case '25CH':
		*patSize = 0x1900;
		*numChn = 25;
		break;
	case '26CH':
		*patSize = 0x1A00;
		*numChn = 26;
		break;
	case '27CH':
		*patSize = 0x1B00;
		*numChn = 27;
		break;
	case '28CH':
		*patSize = 0x1C00;
		*numChn = 28;
		break;
	case '29CH':
		*patSize = 0x1D00;
		*numChn = 29;
		break;
	case '30CH':
		*patSize = 0x1E00;
		*numChn = 30;
		break;
	case '31CH':
		*patSize = 0x1F00;
		*numChn = 31;
		break;
	case '32CH':
		*patSize = 0x2000;
		*numChn = 32;
		break;
	default:
		{
			Boolean ok = true;
			long totalLen = 0;
			long i;
			MODSample *s;

			*patSize = 0x400;
			*numChn = 4;
			for (i = 0; i < 15; i++) {
				unsigned short len, lim;
				s = (MODSample *)(modPtr + 20 + i * 30);
				len = s->length;
				lim = len + 2;
				if (s->loopBeg > lim)
					ok = false;
				if (s->loopSize > lim)
					ok = false;
				if (s->vol > 64)
					ok = false;
				totalLen += len;
			}
			if (totalLen == 0)
				ok = false;
			if (ok)
				*numIns = 15;
			else
				*numIns = 0;
		}
		break;
	}
}

short FindNoteFromPeriod(short period)
{
	short i;

	for (i = 1; i < 85; i++) {
		if (period >= gPeriodTable[i][0])
			return i;
	}
	return 0;
}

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

MODCmd *GetMODCommandPtr(short row, short track, short pat, short numChn, Ptr patBase)
{
	Ptr p;

	p = patBase + (long)pat * 64L * (long)numChn * 4L + (long)row * (long)numChn * 4L;
	return (MODCmd *)(p + (long)track * 4L);
}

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
		return P4_ERR_MOD;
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
	for (i = numIns; i < P4_MAX_INSTRUMENTS; i++) {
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
				cmdOut = GetMADCommand(j, k, dst->partition[i]);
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
	for (i = dst->header->numPat; i < P4_MAX_PATTERNS; i++)
		dst->partition[i] = 0L;
	return P4_NO_ERR;
}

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
	(void)totalSize;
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
				Cmd *c = GetMADCommand(j, k, src->partition[i]);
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
