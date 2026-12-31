/*
 * sound_hw.c -- Early PlayerPRO 4 / MADLibrary Sound Manager DB, ASC/VBL & MIDI
 */

#include "PlayerPRO4Early.h"

/* -------------------------------------------------------------------------
 * Sound Manager Double-Buffer Driver (Modes 3, 4, 5)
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
	for (i = 0; i <= 1; i++)
		DisposePtr((Ptr)gDBHeader.dbhBufferPtr[i]);
	return P4E_NO_ERR;
}

short OpenSndChannel(long init)
{
	long ver;
	short err;

	ver = P4E_SndSoundManagerVersion();
	(void)ver;
	gBufCounter = 0;
	gTickTarget = 0;
	gSndChanDB = CreateSndChannel(init);
	if (!gSndChanDB)
		return P4E_ERR_MEM;
	err = StartDoubleBuffer(gSndChanDB);
	return err;
}

short GetSoundHeaderLen(void)
{
	short status[3];
	OSErr err;

	err = P4E_SndManagerStatus(6, (Ptr)status);
	(void)err;
	return status[2];
}

short StartDoubleBuffer(SndChannelPtr ch)
{
	short i, err;
	SndDoubleBufferPtr db;
	long curA5;

	gBufCounter = 0;
	switch (gDriverMode) {
	case P4E_MODE_SM_16STEREO:
		gDBHeader.dbhSampleSize = 16;
		gDBHeader.dbhNumChannels = 2;
		break;
	case P4E_MODE_SM_8STEREO:
		gDBHeader.dbhSampleSize = 8;
		gDBHeader.dbhNumChannels = 2;
		break;
	case P4E_MODE_SM_8MONO:
		gDBHeader.dbhSampleSize = 8;
		gDBHeader.dbhNumChannels = 1;
		break;
	default:
		return P4E_ERR_FORMAT;
	}

	gDBHeader.dbhCompressionID = 0;
	gDBHeader.dbhPacketSize = 0;
	gDBHeader.dbhSampleRate = 0x56EE8BA3L;
	gDBHeader.dbhDoubleBack = (ProcPtr)MyDoubleBackProc;

	for (i = 0; i <= 1; i++) {
		db = 0L;
		switch (gDriverMode) {
		case P4E_MODE_SM_8MONO:
			db = (SndDoubleBufferPtr)NewPtr(gBufSize + 0x26L);
			break;
		case P4E_MODE_SM_8STEREO:
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 2L + 0x26L);
			break;
		case P4E_MODE_SM_16STEREO:
			gDBHeader.dbhSampleRate = (long)0xAC440000UL;
			db = (SndDoubleBufferPtr)NewPtr(gBufSize * 8L + 0x26L);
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

	err = P4E_SndPlayDoubleBuffer(ch, &gDBHeader);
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

	err = P4E_SndPlayDoubleBuffer(gSndChanDB, &gDBHeader);
	(void)err;
}

pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf)
{
	long oldA5, newA5;
	long count;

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

	switch (gDriverMode) {
	case P4E_MODE_SM_16STEREO:
		{
			short *dst = (short *)&buf->dbSoundData[0];
			short *srcL = (short *)gIntDataPtr[gCurBuf];
			short *srcR = (short *)(gIntDataPtr[gCurBuf] + gBufSize * 2L);

			Sampler16Stereo();
			count = gBufSize;
			while (count > 0) {
				count--;
				*dst++ = *srcL++;
				*dst++ = *srcR++;
			}
		}
		break;

	case P4E_MODE_SM_8STEREO:
		{
			unsigned char *dst = (unsigned char *)&buf->dbSoundData[0];
			unsigned char *srcL = (unsigned char *)gIntDataPtr[gCurBuf];
			unsigned char *srcR = (unsigned char *)(gIntDataPtr[gCurBuf] + gBufSize);

			Sampler8Stereo();
			count = gBufSize;
			while (count > 0) {
				count--;
				*dst++ = *srcL++;
				*dst++ = *srcR++;
			}
		}
		break;

	case P4E_MODE_SM_8MONO:
		{
			Ptr saved = gIntDataPtr[gCurBuf];
			Ptr dst = (Ptr)&buf->dbSoundData[0];

			gIntDataPtr[gCurBuf] = dst;
			gIntDataCur[0] = dst;
			gIntDataCur[1] = dst;
			Sampler8Mono();
			gIntDataPtr[gCurBuf] = saved;
		}
		break;
	}

	buf->dbNumFrames = gBufSize;
	buf->dbFlags = dbBufferReady;
	gCurBuf = (unsigned char)(!gCurBuf);
	NoteTickUpdate();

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
		*via &= (unsigned char)(~0x80);
		*(unsigned char *)0x027EL = 5;
	}
}

void VBLSoundProc(void)
{
	MyVBLTask *vbl;
	long oldA5, newA5;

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
#elif defined(__GNUC__) && defined(__m68k__)
	__asm__ volatile ("move.l %%a0, %0" : "=r"(vbl));
	newA5 = vbl->savedA5;
	oldA5 = SetA5(newA5);
#else
	vbl = &gVBLTask;
	newA5 = vbl->savedA5;
	oldA5 = SetA5(newA5);
#endif
	vbl->task.vblCount = 1;
	ASCSoundEnable();
	switch (gDriverMode) {
	case P4E_MODE_ASC_STEREO:
		Sampler8Stereo();
		ASCSoundWait();
		CopyASCStereo();
		ASCSoundClear();
		break;
	case P4E_MODE_ASC_MONO:
		Sampler8Mono();
		ASCSoundWait();
		CopyASCMono();
		ASCSoundClear();
		break;
	}
	gCurBuf = (unsigned char)(!gCurBuf);
	NoteTickUpdate();
#if defined(THINK_C) || defined(__MWERKS__)
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
#else
	SetA5(oldA5);
#endif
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

void CopyASCMono(void)
{
	unsigned char *src;
	unsigned char *asc;
	short i;

	src = (unsigned char *)gIntDataPtr[gCurBuf];
	asc = *(unsigned char **)0x0CC0L;
	for (i = 0; i < 0x172; i++)
		*asc++ = *src++;
}

void CopyASCStereo(void)
{
	unsigned char *srcL;
	unsigned char *srcR;
	unsigned char *ascL;
	unsigned char *ascR;
	short i;

	srcL = (unsigned char *)gIntDataPtr[gCurBuf];
	srcR = (unsigned char *)(gIntDataPtr[gCurBuf] + gBufSize);
	ascL = *(unsigned char **)0x0CC0L;
	ascR = ascL + 0x400;
	for (i = 0; i < 0x172; i++)
		*ascL++ = *srcL++;
	for (i = 0; i < 0x172; i++)
		*ascR++ = *srcR++;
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
	P4E_MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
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
	P4E_MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}
