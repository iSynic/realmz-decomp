/*
 * sound_hw.c -- PlayerPRO 4 / MADLibrary Sound Manager, ASC/VBL, AWAC & MIDI
 */

#include "PlayerPRO4.h"

/* -------------------------------------------------------------------------
 * Sound Manager Double-Buffer Driver (Modes 3, 4, 5, 9, 10)
 * ------------------------------------------------------------------------- */

SndChannelPtr CreateSndChannel(long init)
{
	SndChannelPtr ch;
	OSErr err;

	ch = 0L;
	err = SndNewChannel(&ch, sampledSynth, init, 0L);
	(void)err;
	return ch;
}

short CloseSndChannel(void)
{
	short i;
	OSErr err;

	err = SndDisposeChannel(gSndChanDB, true);
	(void)err;
	gSndChanDB = 0L;
	gDBHeader.dbhDoubleBack = 0L;
	for (i = 0; i <= 1; i++) {
		DisposePtr((Ptr)gDBHeader.dbhBufferPtr[i]);
		gDBHeader.dbhBufferPtr[i] = 0L;
	}
	return P4_NO_ERR;
}

short OpenSndChannel(long init)
{
	short err;

	err = 0;
	gSndChanDB = 0L;
	gSndChanDB = CreateSndChannel(init);
	if (!gSndChanDB)
		return P4_ERR_MEM;
	err = StartDoubleBuffer(gSndChanDB);
	return err;
}

short GetSoundHeaderLen(void)
{
	short status[3];
	OSErr err;

	err = P4_SndManagerStatus(6, (Ptr)status);
	(void)err;
	return status[2];
}

short StartDoubleBuffer(SndChannelPtr ch)
{
	short i, err;
	SndDoubleBufferPtr db;
	long curA5;

	i = 0;
	db = 0L;
	gDBHeader.dbhCompressionID = 0;
	gDBHeader.dbhPacketSize = 0;
	gDBHeader.dbhDoubleBack = (ProcPtr)MyDoubleBackProc;
	for (i = 0; i <= 1; i++) {
		switch (gDriverMode) {
		case P4_MODE_SM_8MONO:
			gDBHeader.dbhSampleRate = 0x56EE8BA3L;
			gDBHeader.dbhSampleSize = 8;
			gDBHeader.dbhNumChannels = 1;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize + 0x26);
			break;
		case P4_MODE_SM_8STEREO:
		case P4_MODE_SM_8STEREO_PAN:
			gDBHeader.dbhSampleRate = 0x56EE8BA3L;
			gDBHeader.dbhSampleSize = 8;
			gDBHeader.dbhNumChannels = 2;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 2 + 0x26);
			break;
		case P4_MODE_SM_16STEREO:
		case P4_MODE_SM_16STEREO_PAN:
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
#if defined(THINK_C) || defined(__MWERKS__)
		asm {
			move.l a5, curA5
		}
#else
		curA5 = SetCurrentA5();
#endif
		db->dbUserInfo[0] = curA5;
		MyDoubleBackProc(ch, db);
		gDBHeader.dbhBufferPtr[i] = db;
	}
	err = P4_SndPlayDoubleBuffer(ch, &gDBHeader);
	if (err)
		DebugStr("\pError in SndPlayDoubleBuffer");
	return err;
}

void StopDoubleBuffer(void)
{
	SndCommand cmd;

	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0;
	SndDoImmediate(gSndChanDB, &cmd);
	cmd.cmd = flushCmd;
	cmd.param1 = 0;
	cmd.param2 = 0;
	SndDoImmediate(gSndChanDB, &cmd);
}

void RestartDoubleBuffer(void)
{
	OSErr err;

	MyDoubleBackProc(gSndChanDB, gDBHeader.dbhBufferPtr[0]);
	MyDoubleBackProc(gSndChanDB, gDBHeader.dbhBufferPtr[1]);
	err = P4_SndPlayDoubleBuffer(gSndChanDB, &gDBHeader);
	(void)err;
}

pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf)
{
	long oldA5, newA5;
	Ptr savedPtr;

	(void)ch;
	newA5 = buf->dbUserInfo[0];
#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l newA5, d0
		exg d0, a5
		move.l d0, oldA5
	}
#else
	oldA5 = SetA5(newA5);
#endif
	NoteTickUpdate();
	savedPtr = gIntDataPtr;
	gIntDataPtr = (Ptr)&buf->dbSoundData[0];
	switch (gDriverMode) {
	case P4_MODE_SM_16STEREO:
		Sampler16Stereo();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		break;
	case P4_MODE_SM_16STEREO_PAN:
		DirectSaveStereo16();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		break;
	case P4_MODE_SM_8STEREO_PAN:
		DirectSaveStereo8();
		if (gAntiAliasing) {
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[0]);
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[1]);
		}
		break;
	case P4_MODE_SM_8STEREO:
		Sampler8Stereo();
		if (gAntiAliasing) {
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[0]);
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[1]);
		}
		break;
	case P4_MODE_SM_8MONO:
		Sampler8Mono();
		if (gAntiAliasing)
			Interpolate8Mono((unsigned char *)&buf->dbSoundData[0]);
		break;
	}
	gIntDataPtr = savedPtr;
	gIntDataPtr2 = (Ptr)&buf->dbSoundData[0];
	buf->dbNumFrames = gBufSize;
	buf->dbFlags |= dbBufferReady;
#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
#else
	SetA5(oldA5);
#endif
}

/* -------------------------------------------------------------------------
 * Apple Sound Chip (ASC) & VBL Interrupt Driver (Modes 1, 2, 7)
 * ------------------------------------------------------------------------- */

void ASCSoundEnable(void)
{
	unsigned char *via;
	unsigned char *asc;

	via = *(unsigned char **)0x01D4L;
	*via |= 0x80;
	asc = *(unsigned char **)0x0CC0L;
	if (asc[0x801] == 0) {
		asc[0x801] = 1;
		asc[0x806] = 0xFF;
	}
	asc[0x802] |= 2;
}

void ASCSoundWait(void)
{
	unsigned char *via;

	via = *(unsigned char **)0x01D4L;
	*via |= 0x80;
	*(unsigned char *)0x027EL = 5;
}

void ASCSoundClear(void)
{
	unsigned char *via;

	via = *(unsigned char **)0x01D4L;
	if (*via & 0x80) {
		*via &= ~0x80;
		*(unsigned char *)0x027EL = 5;
	}
}

void CopyASCMono(void)
{
	BlockMove(gIntDataPtr, *(Ptr *)0x0CC0L, 0x172L);
}

void CopyASCStereo(void)
{
	unsigned char *src;
	unsigned char *ascL;
	unsigned char *ascR;
	short i;

	src = (unsigned char *)gIntDataPtr;
	ascL = *(unsigned char **)0x0CC0L;
	ascR = ascL + 0x400;
	i = 0x172;
	while (i-- > 0) {
		*ascL++ = *src++;
		*ascR++ = *src++;
	}
}

void SetSoundVector(Ptr proc, long mask, long slot)
{
	long *tbl;

	tbl = *(long **)(*(char **)0x02B6L + 0x210);
	tbl[slot * 2 + 1] = mask;
	tbl[slot * 2 + 2] = (long)proc;
}

void ClearSoundVector(long slot)
{
	long *tbl;

	tbl = *(long **)(*(char **)0x02B6L + 0x210);
	tbl[slot * 2 + 1] = 0x60;
	tbl[slot * 2 + 2] = 0;
}

void InitVBLTask0(void)
{
	long curA5;

	gVBLTask.task.qLink = 0L;
	gVBLTask.task.qType = 0;
	gVBLTask.task.vblCount = 0;
	gVBLTask.task.vblPhase = 0;
#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l a5, curA5
	}
#else
	curA5 = SetCurrentA5();
#endif
	gVBLTask.savedA5 = curA5;
}

void RemoveVBLDummy(void)
{
}

void InitVBLTask(void)
{
	long curA5;

	gVBLTask.task.qLink = 0L;
	gVBLTask.task.qType = vType;
	gVBLTask.task.vblAddr = (ProcPtr)VBLSoundProc;
	gVBLTask.task.vblCount = 0;
	gVBLTask.task.vblPhase = 0;
#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l a5, curA5
	}
#else
	curA5 = SetCurrentA5();
#endif
	gVBLTask.savedA5 = curA5;
	InstallVBLTask(&gVBLTask.task);
}

void KillVBLTask(void)
{
	OSErr err;

	err = VRemove((QElemPtr)&gVBLTask.task);
	(void)err;
	if (gVBLStubPtr) {
		DisposePtr(gVBLStubPtr);
		gVBLStubPtr = 0L;
	}
}

void InstallVBLTask(VBLTask *vbl)
{
	OSErr err;

	gVBLStubPtr = NewPtrSys(6);
	if (!gVBLStubPtr)
		DebugStr("\pNewPtrSys Error");
	*(short *)gVBLStubPtr = 0x4EF9;
	*(long *)(gVBLStubPtr + 2) = (long)vbl->vblAddr;
	vbl->vblAddr = (ProcPtr)gVBLStubPtr;
	err = VInstall((QElemPtr)vbl);
	if (err)
		DebugStr("\pError in VInstall");
}

void VBLSoundProc(void)
{
	MyVBLTask *vbl;
	long oldA5;
	long newA5;

#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l a0, vbl
	}
	newA5 = vbl->savedA5;
	asm {
		move.l newA5, d0
		exg d0, a5
		move.l d0, oldA5
	}
#else
	__asm__ volatile ("move.l %%a0, %0" : "=r"(vbl));
	newA5 = vbl->savedA5;
	oldA5 = SetA5(newA5);
#endif
	vbl->task.vblCount = 1;
	NoteTickUpdate();
	ASCSoundEnable();
	switch (gDriverMode) {
	case P4_MODE_ASC_STEREO:
		Sampler8Stereo();
		ASCSoundWait();
		CopyASCStereo();
		ASCSoundClear();
		break;
	case P4_MODE_ASC_MONO:
		Sampler8Mono();
		ASCSoundWait();
		CopyASCMono();
		ASCSoundClear();
		break;
	}
#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
#else
	SetA5(oldA5);
#endif
}

/* -------------------------------------------------------------------------
 * Quadra AV AWAC 16-bit DMA Driver (Mode 8)
 * ------------------------------------------------------------------------- */

void AWACReset(void)
{
	*(unsigned char *)0x50F14010L |= 1;
}

void AWACInterrupt(void)
{
	Ptr savedPtr;
	Ptr dmaPtr;
	Boolean ready;
	long off;

	savedPtr = 0L;
	dmaPtr = 0L;
	ready = false;
	if ((*(unsigned char *)0x50F14018L) & 0x40) {
		off = 0x10000L;
		*(unsigned char *)0x50F14018L |= 0x40;
		dmaPtr = (Ptr)(0x61000000L + off);
		ready = true;
	}
	if ((*(signed char *)0x50F14018L) < 0) {
		off = 0x12000L;
		*(unsigned char *)0x50F14018L |= 0x80;
		dmaPtr = (Ptr)(0x61000000L + off);
		ready = true;
	}
	if ((*(unsigned char *)0x50F14018L) & 0x20) {
		*(unsigned char *)0x50F14018L |= 0x20;
		*(unsigned char *)0x50F14010L |= 1;
		return;
	}
	if (ready) {
		savedPtr = gIntDataPtr;
		gIntDataPtr = dmaPtr;
		*(unsigned char *)0x50F14018L &= 0xF1;
		Sampler16Stereo();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		*(unsigned char *)0x50F14018L |= 0x0E;
		gIntDataPtr2 = gIntDataPtr;
		gIntDataPtr = savedPtr;
		NoteTickUpdate();
	}
}

/* -------------------------------------------------------------------------
 * Apple MIDI Manager Output (Mode 7)
 * ------------------------------------------------------------------------- */

void MIDINoteOff(short ch, short note, short vel)
{
	unsigned char pkt[256];

	(void)ch;
	(void)vel;
	pkt[0] = 0x80;
	pkt[1] = 0x09;
	*(long *)(pkt + 2) = 0;
	pkt[6] = 0x80;
	pkt[7] = (unsigned char)(note + 47);
	pkt[8] = 0x78;
	P4_MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}

void MIDINoteOn(Channel *chan, short ch, short note)
{
	unsigned char pkt[256];

	(void)chan;
	(void)ch;
	pkt[0] = 0x80;
	pkt[1] = 0x09;
	*(long *)(pkt + 2) = 0;
	pkt[6] = 0x90;
	pkt[7] = (unsigned char)(note + 47);
	pkt[8] = 0x78;
	P4_MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}
