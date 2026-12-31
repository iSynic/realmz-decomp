/*
 * loader.c -- MADH File/Resource/Memory Loader, MAD1 RLE & Song Status/Seek
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x0971A..0x0978B, 0x09814..0x0A5F9,
 * 0x0A66C..0x0A7CF, 0x0AAF6..0x0AC0B, 0x0AEFE..0x0AFC3).
 * 8 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* -------------------------------------------------------------------------
 * Pattern Command Lookup (CODE 1 @ 0x0ABB6)
 * ------------------------------------------------------------------------- */

Cmd *GetMADCommand(short row, short track, PatHeader *pat)
{
	Cmd *base;

	if (row < 0) {
		row = 0;
	} else if ((long)row >= pat->size) {
		row = (short)(pat->size - 1);
	}
	base = (Cmd *)((char *)pat + sizeof(PatHeader));
	return base + ((long)track * pat->size + (long)row);
}

/* -------------------------------------------------------------------------
 * MAD1 RLE Pattern Decompressor (CODE 1 @ 0x0AEFE)
 * ------------------------------------------------------------------------- */

PatHeader *DecompressMAD1(MADMusic *theMusic, PatHeader *src)
{
	long totalCells;
	long outBytes;
	PatHeader *dst;
	unsigned char *inP;
	unsigned char *outP;
	unsigned char flags;

	totalCells = src->size * (long)theMusic->header->numChn;
	outBytes = totalCells * (long)sizeof(Cmd) + (long)sizeof(PatHeader);
	dst = (PatHeader *)MADNewPtr(outBytes, gMADLib);
	if (dst == 0L) {
		return 0L;
	}

	BlockMove((Ptr)src, (Ptr)dst, (long)sizeof(PatHeader));
	dst->compMode = 'NONE';

	inP = (unsigned char *)src + sizeof(PatHeader);
	outP = (unsigned char *)dst + sizeof(PatHeader);

	while (totalCells > 0L) {
		totalCells--;
		MADClearCmd((Cmd *)outP);
		flags = *inP++;
		if ((flags & 0x01) != 0) {
			outP[0] = *inP++;
		}
		if ((flags & 0x02) != 0) {
			outP[1] = *inP++;
		}
		if ((flags & 0x04) != 0) {
			outP[2] = *inP++;
		}
		if ((flags & 0x08) != 0) {
			outP[3] = *inP++;
		}
		if ((flags & 0x10) != 0) {
			outP[4] = *inP++;
		}
		outP += sizeof(Cmd);
	}

	return dst;
}

/* -------------------------------------------------------------------------
 * Instrument & Music Disposal (CODE 1 @ 0x0A66C, 0x0AAF6)
 * ------------------------------------------------------------------------- */

OSErr MADFreeInstrument(MADMusic *theMusic, short ins)
{
	InstrData *id;
	Boolean prevMod;
	short i;
	sData *sd;

	if (theMusic == 0L || theMusic->header == 0L) {
		return P5_ERR_MEM;
	}

	id = &theMusic->header->fid[ins];
	prevMod = theMusic->musicUnderModification;
	theMusic->musicUnderModification = true;

	for (i = 0; i < id->numSamples && i < P5_MAX_SAMPLES_PER_INS; i++) {
		sd = theMusic->sample[ins][i];
		if (sd != 0L) {
			if (sd->data != 0L) {
				DisposPtr(sd->data);
				sd->data = 0L;
			}
			DisposPtr((Ptr)sd);
			theMusic->sample[ins][i] = 0L;
		}
	}

	for (i = 0; i < 32; i++) {
		id->name[i] = 0;
	}
	id->type = 0;
	id->numSamples = 0;
	for (i = 0; i < 96; i++) {
		id->what[i] = 0;
	}
	for (i = 0; i < P5_MAX_ENVELOPE_PTS; i++) {
		id->volEnv[i].pos = 0;
		id->volEnv[i].val = 0;
		id->pannEnv[i].pos = 0;
		id->pannEnv[i].val = 0;
	}
	id->volSize = 0;
	id->pannSize = 0;
	id->volSus = 0;
	id->volBeg = 0;
	id->volEnd = 0;
	id->pannSus = 0;
	id->pannBeg = 0;
	id->pannEnd = 0;
	id->volType = 0;
	id->pannType = 0;
	id->volFade = 300;
	id->vibDepth = 0;
	id->vibRate = 0;

	theMusic->musicUnderModification = prevMod;
	return P5_NO_ERR;
}

OSErr MADDisposeMusic(MADMusic **theMusic)
{
	MADMusic *m;
	short i;

	if (theMusic == 0L || *theMusic == 0L) {
		return P5_NO_ERR;
	}

	m = *theMusic;
	m->musicUnderModification = true;

	if (m->header != 0L) {
		for (i = 0; i < (short)m->header->numPat && i < P5_MAX_PATTERNS; i++) {
			if (m->partition[i] != 0L) {
				DisposPtr((Ptr)m->partition[i]);
				m->partition[i] = 0L;
			}
		}
		for (i = 0; i < P5_MAX_INSTRUMENTS; i++) {
			MADFreeInstrument(m, i);
		}
		DisposPtr((Ptr)m->header);
		m->header = 0L;
	}

	DisposPtr((Ptr)m);
	*theMusic = 0L;
	return P5_NO_ERR;
}

/* -------------------------------------------------------------------------
 * MADH File / Resource / Memory Loader (CODE 1 @ 0x0971A, 0x0A02C)
 * ------------------------------------------------------------------------- */

static void p5_read_bytes(short mode, short refNum, Handle rsrcH, Ptr memPtr,
                          long *offset, Ptr dst, long count)
{
	if (mode == 1) {
		iFileRead(count, dst, refNum);
	} else if (mode == 2) {
		P5_ReadPartialResource(rsrcH, *offset, dst, count);
		*offset += count;
	} else if (mode == 3) {
		BlockMove(memPtr + *offset, dst, count);
		*offset += count;
	}
}

OSErr MADLoadMusicInternal(MADMusic **theMusic, short mode, short refNum,
                           Handle rsrcH, Ptr memPtr)
{
	MADMusic *m;
	MADSpec *hdr;
	long offset;
	short i;
	short j;
	PatHeader tmpPat;
	PatHeader *pat;
	PatHeader *unpacked;
	long patBytes;
	sData *sd;

	*theMusic = 0L;
	offset = 0L;

	m = (MADMusic *)MADNewPtrClear(sizeof(MADMusic), gMADLib);
	if (m == 0L) {
		return P5_ERR_MEM;
	}
	m->musicUnderModification = false;

	hdr = (MADSpec *)MADNewPtr(sizeof(MADSpec), gMADLib);
	if (hdr == 0L) {
		DisposPtr((Ptr)m);
		return P5_ERR_MEM;
	}
	m->header = hdr;

	p5_read_bytes(mode, refNum, rsrcH, memPtr, &offset, (Ptr)hdr, sizeof(MADSpec));

	MADDebugStr((long *)&hdr->MAD);
	MADDebugStr2(&hdr->speed);
	MADDebugStr2(&hdr->tempo);
	for (i = 0; i < P5_MAX_INSTRUMENTS; i++) {
		MADDebugStr2(&hdr->fid[i].numSamples);
		MADDebugStr2((short *)&hdr->fid[i].volFade);
		for (j = 0; j < P5_MAX_ENVELOPE_PTS; j++) {
			MADDebugStr2(&hdr->fid[i].volEnv[j].pos);
			MADDebugStr2(&hdr->fid[i].volEnv[j].val);
			MADDebugStr2(&hdr->fid[i].pannEnv[j].pos);
			MADDebugStr2(&hdr->fid[i].pannEnv[j].val);
		}
	}

	if (hdr->MAD != 'MADH') {
		DisposPtr((Ptr)hdr);
		DisposPtr((Ptr)m);
		return P5_ERR_FORMAT;
	}

	for (i = (short)hdr->numPat; i < P5_MAX_PATTERNS; i++) {
		m->partition[i] = 0L;
	}

	for (i = 0; i < (short)hdr->numPat; i++) {
		if (mode == 1) {
			iFileRead(sizeof(PatHeader), (Ptr)&tmpPat, refNum);
			iFileSeek(-(long)sizeof(PatHeader), refNum);
		} else if (mode == 2) {
			P5_ReadPartialResource(rsrcH, offset, (Ptr)&tmpPat, sizeof(PatHeader));
		} else if (mode == 3) {
			BlockMove(memPtr + offset, (Ptr)&tmpPat, sizeof(PatHeader));
		}

		MADDebugStr(&tmpPat.size);
		MADDebugStr((long *)&tmpPat.compMode);
		MADDebugStr(&tmpPat.patBytes);
		MADDebugStr(&tmpPat.unused2);

		if (tmpPat.compMode == 'MAD1') {
			patBytes = tmpPat.patBytes + (long)sizeof(PatHeader);
		} else if (tmpPat.compMode == 'NONE') {
			patBytes = tmpPat.size * (long)hdr->numChn * (long)sizeof(Cmd) +
			           (long)sizeof(PatHeader);
		} else {
			MADDisposeMusic(&m);
			return P5_ERR_FORMAT;
		}

		pat = (PatHeader *)MADNewPtr(patBytes, gMADLib);
		if (pat == 0L) {
			MADDisposeMusic(&m);
			return P5_ERR_MEM;
		}
		m->partition[i] = pat;
		p5_read_bytes(mode, refNum, rsrcH, memPtr, &offset, (Ptr)pat, patBytes);

		if (pat->compMode == 'MAD1') {
			unpacked = DecompressMAD1(m, pat);
			if (unpacked == 0L) {
				MADDisposeMusic(&m);
				return P5_ERR_MEM;
			}
			DisposPtr((Ptr)pat);
			m->partition[i] = unpacked;
		}
	}

	for (i = 0; i < P5_MAX_INSTRUMENTS; i++) {
		for (j = 0; j < hdr->fid[i].numSamples && j < P5_MAX_SAMPLES_PER_INS; j++) {
			sd = (sData *)MADNewPtr(sizeof(sData), gMADLib);
			if (sd == 0L) {
				MADDisposeMusic(&m);
				return P5_ERR_MEM;
			}
			m->sample[i][j] = sd;
			p5_read_bytes(mode, refNum, rsrcH, memPtr, &offset, (Ptr)sd, sizeof(sData));

			MADDebugStr(&sd->size);
			MADDebugStr(&sd->loopBeg);
			MADDebugStr(&sd->loopSize);
			MADDebugStr2((short *)&sd->c2spd);

			sd->data = MADNewPtr(sd->size, gMADLib);
			if (sd->data == 0L) {
				MADDisposeMusic(&m);
				return P5_ERR_MEM;
			}
			p5_read_bytes(mode, refNum, rsrcH, memPtr, &offset, sd->data, sd->size);
		}
	}

	hdr->MAD = 'MADH';
	*theMusic = m;
	return P5_NO_ERR;
}

OSErr MADLoadMusicFileInternal(MADMusic **theMusic, char *fName)
{
	short refNum;
	OSErr err;

	refNum = iFileOpenReadPermission(fName);
	if (refNum == 0) {
		return P5_ERR_FILE;
	}
	err = MADLoadMusicInternal(theMusic, 1, refNum, 0L, 0L);
	iFileClose(refNum);
	if (err != P5_NO_ERR) {
		MADDisposeMusic(theMusic);
	}
	return err;
}

/* -------------------------------------------------------------------------
 * Song Duration & Seek Position (CODE 1 @ 0x09814, 0x09B5A)
 * Time units: 1/60 second ticks (matching Classic Mac TickCount)
 * ------------------------------------------------------------------------- */

OSErr MADGetMusicStatus(MADDriverRec *intDriver, long *fullTime, long *curTime)
{
	MADMusic *m;
	MADSpec *hdr;
	long totalTicks;
	long curTicks;
	long speed;
	long tempo;
	long rows;
	short pl;
	short row;
	short trk;
	PatHeader *pat;
	Cmd *c;

	if (intDriver == 0L || intDriver->curMusic == 0L || intDriver->curMusic->header == 0L) {
		if (curTime != 0L) {
			*curTime = 0L;
		}
		if (fullTime != 0L) {
			*fullTime = 1L;
		}
		return P5_ERR_MEM;
	}

	m = intDriver->curMusic;
	hdr = m->header;
	totalTicks = 0L;
	curTicks = -1L;
	rows = 0L;
	speed = (long)hdr->speed;
	tempo = (long)hdr->tempo;
	if (speed <= 0L) {
		speed = 6L;
	}
	if (tempo <= 0L) {
		tempo = 125L;
	}

	for (pl = 0; pl < (short)hdr->numPointers; pl++) {
		pat = m->partition[P5_OPOINTER(hdr, pl)];
		if (pat == 0L) {
			continue;
		}
		for (row = 0; (long)row < pat->size; row++) {
			rows++;
			if (pl == intDriver->PL && row == intDriver->PartitionReader) {
				curTicks = totalTicks + (speed * rows * 125L * 60L) / (tempo * 50L);
			}
			for (trk = 0; trk < (short)hdr->numChn; trk++) {
				c = GetMADCommand(row, trk, pat);
				if (c->cmd == 0x0F && c->arg != 0) {
					totalTicks += (speed * rows * 125L * 60L) / (tempo * 50L);
					rows = 0L;
					if (c->arg < 0x20) {
						speed = (long)c->arg;
					} else {
						tempo = (long)c->arg;
					}
				}
				if (c->cmd == 0x0D) {
					row = (short)pat->size;
					break;
				}
			}
		}
	}

	totalTicks += (speed * rows * 125L * 60L) / (tempo * 50L);
	if (fullTime != 0L) {
		*fullTime = (totalTicks > 0L) ? totalTicks : 1L;
	}
	if (curTime != 0L) {
		*curTime = (curTicks < 0L) ? totalTicks : curTicks;
	}
	return P5_NO_ERR;
}

OSErr MADSetMusicStatus(MADDriverRec *intDriver, long minVal, long maxVal, long curVal)
{
	MADMusic *m;
	MADSpec *hdr;
	long fullTime;
	long dummyCur;
	long targetTicks;
	long accTicks;
	long estTicks;
	long speed;
	long tempo;
	long rows;
	short pl;
	short row;
	short trk;
	PatHeader *pat;
	Cmd *c;

	if (intDriver == 0L || intDriver->curMusic == 0L || intDriver->curMusic->header == 0L) {
		return P5_ERR_MEM;
	}
	if (maxVal <= minVal) {
		return P5_ERR_PARAMS;
	}

	MADGetMusicStatus(intDriver, &fullTime, &dummyCur);
	targetTicks = (fullTime * (curVal - minVal)) / (maxVal - minVal);

	m = intDriver->curMusic;
	hdr = m->header;
	accTicks = 0L;
	rows = 0L;
	speed = (long)hdr->speed;
	tempo = (long)hdr->tempo;
	if (speed <= 0L) {
		speed = 6L;
	}
	if (tempo <= 0L) {
		tempo = 125L;
	}

	for (pl = 0; pl < (short)hdr->numPointers; pl++) {
		pat = m->partition[P5_OPOINTER(hdr, pl)];
		if (pat == 0L) {
			continue;
		}
		for (row = 0; (long)row < pat->size; row++) {
			rows++;
			estTicks = accTicks + (speed * rows * 125L * 60L) / (tempo * 50L);
			if (estTicks >= targetTicks) {
				intDriver->PL = pl;
				intDriver->Pat = (short)P5_OPOINTER(hdr, pl);
				intDriver->PartitionReader = row;
				intDriver->speed = (short)speed;
				intDriver->tempo = (short)tempo;
				return P5_NO_ERR;
			}
			for (trk = 0; trk < (short)hdr->numChn; trk++) {
				c = GetMADCommand(row, trk, pat);
				if (c->cmd == 0x0F && c->arg != 0) {
					accTicks += (speed * rows * 125L * 60L) / (tempo * 50L);
					rows = 0L;
					if (c->arg < 0x20) {
						speed = (long)c->arg;
					} else {
						tempo = (long)c->arg;
					}
				}
				if (c->cmd == 0x0D) {
					row = (short)pat->size;
					break;
				}
			}
		}
	}

	return P5_ERR_MEM;
}
