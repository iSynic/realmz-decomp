/*
 * sound_hw.c -- Sound Manager Double-Buffer, ASC/VBL, AWAC DMA & MIDI Manager
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x0AEBC..0x0AEFD, 0x0AFC4..0x0B3CB,
 * 0x0C8B6..0x0CABF, 0x11634..0x116D3).
 * 22 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* Classic Mac low-memory sound globals (68k hardware) */
#if defined(THINK_C) || defined(__MWERKS__)
#define LM_ASC_BASE       (*(unsigned char **)0x00000CC0L)
#define LM_EXPAND_MEM     (*(unsigned char **)0x000002B6L)
#define AWAC_CTRL_REG     (*(volatile unsigned char *)0x50F14010L)
#define AWAC_STAT_REG     (*(volatile unsigned char *)0x50F14018L)
#else
static unsigned char gP5AscDummy[0x900];
static unsigned char gP5ExpDummy[0x300];
static unsigned char *gP5AscBase = gP5AscDummy;
static unsigned char *gP5ExpMem = gP5ExpDummy;
static unsigned char gP5HwAwacCtrl = 0;
static unsigned char gP5HwAwacStat = 0;
#define LM_ASC_BASE       gP5AscBase
#define LM_EXPAND_MEM     gP5ExpMem
#define AWAC_CTRL_REG     gP5HwAwacCtrl
#define AWAC_STAT_REG     gP5HwAwacStat
#endif

/* -------------------------------------------------------------------------
 * Apple Sound Chip (ASC) & Interrupt Vector Helpers (CODE 1 @ 0x0AEBC, 0x0AFC4..0x0B19D)
 * ------------------------------------------------------------------------- */

void ASCSoundEnable(void)
{
	unsigned char *asc;

	asc = LM_ASC_BASE;
	if (asc != 0L && asc[0x801] == 0) {
		asc[0x801] = 1;
		asc[0x806] = 0xFF;
	}
}

void SetSoundVector(OSType tag, Ptr proc, long slot)
{
	long *table;

	table = *(long **)(LM_EXPAND_MEM + 0x210);
	if (table != 0L) {
		table[slot * 2L + 1L] = (long)proc;
		table[slot * 2L + 2L] = (long)tag;
	}
}

void ClearSoundVector(long slot)
{
	long *table;

	table = *(long **)(LM_EXPAND_MEM + 0x210);
	if (table != 0L) {
		table[slot * 2L + 1L] = 0x60L;
		table[slot * 2L + 2L] = 0L;
	}
}

void InitAWACDriver(MADDriverRec *intDriver)
{
	intDriver->vblTask.task.qLink = 0L;
	intDriver->vblTask.task.qType = 0;
	intDriver->vblTask.task.vblCount = 0;
	intDriver->vblTask.task.vblPhase = 0;
	AWAC_CTRL_REG = (unsigned char)((AWAC_CTRL_REG & 0xF9) | 0x04);
	AWAC_STAT_REG |= 0xC0;
	gAWACProc = (Ptr)MyDoubleBackProc;
	SetSoundVector('JoeB', gAWACProc, 9L);
}

void CloseAWACDriver(void)
{
	ClearSoundVector(9L);
	gAWACProc = 0L;
}

void InitVBLTask(MADDriverRec *intDriver)
{
	intDriver->vblTask.task.qLink = 0L;
	intDriver->vblTask.task.qType = vType;
	intDriver->vblTask.task.vblAddr = (VBLUPP)CopyASCMono;
	intDriver->vblTask.task.vblCount = 0;
	intDriver->vblTask.task.vblPhase = 0;
	intDriver->vblTask.driver = intDriver;
	InstallVBLTask(intDriver, &intDriver->vblTask.task);
}

void KillVBLTask(MADDriverRec *intDriver)
{
	VRemove((QElemPtr)&intDriver->vblTask.task);
	if (intDriver->vblStub != 0L) {
		DisposPtr(intDriver->vblStub);
		intDriver->vblStub = 0L;
	}
}

void InstallVBLTask(MADDriverRec *intDriver, VBLTask *vbl)
{
	unsigned short *tramp;

	intDriver->vblStub = NewPtrSys(6L);
	if (intDriver->vblStub != 0L) {
		tramp = (unsigned short *)intDriver->vblStub;
		tramp[0] = 0x4EF9; /* 68k JMP abs.l */
		*(long *)(intDriver->vblStub + 2) = (long)vbl->vblAddr;
		vbl->vblAddr = (VBLUPP)intDriver->vblStub;
	}
	VInstall((QElemPtr)vbl);
}

/* -------------------------------------------------------------------------
 * Sound Manager Double-Buffer Backend (CODE 1 @ 0x0B19E..0x0B3CB, 0x0C8B6)
 * ------------------------------------------------------------------------- */

SndChannelPtr CreateSndChannel(long init)
{
	SndChannelPtr ch;

	ch = 0L;
	if (SndNewChannel(&ch, sampledSynth, init, 0L) != noErr) {
		return 0L;
	}
	return ch;
}

OSErr CloseSndChannel(MADDriverRec *intDriver)
{
	short i;

	if (intDriver->sndChan != 0L) {
		SndDisposeChannel(intDriver->sndChan, true);
		intDriver->sndChan = 0L;
	}
	intDriver->dbHeader.dbhDoubleBack = 0L;
	for (i = 0; i < 2; i++) {
		if (intDriver->dbHeader.dbhBufferPtr[i] != 0L) {
			DisposPtr((Ptr)intDriver->dbHeader.dbhBufferPtr[i]);
			intDriver->dbHeader.dbhBufferPtr[i] = 0L;
		}
	}
	return P5_NO_ERR;
}

OSErr OpenSndChannel(MADDriverRec *intDriver, long init)
{
	intDriver->sndChan = CreateSndChannel(init);
	if (intDriver->sndChan == 0L) {
		return P5_ERR_SNDMGR;
	}
	return StartDoubleBuffer(intDriver, intDriver->sndChan);
}

OSErr StartDoubleBuffer(MADDriverRec *intDriver, SndChannelPtr chan)
{
	short i;
	SndDoubleBufferPtr db;
	OSErr err;

	intDriver->dbHeader.dbhCompressionID = 0;
	intDriver->dbHeader.dbhPacketSize = 0;
	intDriver->dbHeader.dbhDoubleBack = (SndDoubleBackUPP)MyDoubleBackProc;
	intDriver->dbHeader.dbhSampleRate = (unsigned long)intDriver->DriverSettings.outPutRate;
	intDriver->dbHeader.dbhSampleSize = intDriver->DriverSettings.outPutBits;
	intDriver->dbHeader.dbhNumChannels =
		(intDriver->DriverSettings.outPutMode == P5_OUT_MONO) ? 1 : 2;

	for (i = 0; i < 2; i++) {
		db = (SndDoubleBufferPtr)MADNewPtrClear(
			intDriver->BufByteSize + (long)sizeof(SndDoubleBuffer), intDriver->lib);
		if (db == 0L) {
			return P5_ERR_MEM;
		}
		db->dbNumFrames = 0L;
		db->dbFlags = 0L;
		db->dbUserInfo[0] = (long)intDriver;
#ifdef THINK_C
		db->dbUserInfo[1] = SetCurrentA5();
#else
		db->dbUserInfo[1] = 0L;
#endif
		MyDoubleBackProc(chan, db);
		intDriver->dbHeader.dbhBufferPtr[i] = db;
	}

	err = P5_SndPlayDoubleBuffer(chan, &intDriver->dbHeader);
	return (err == noErr) ? P5_NO_ERR : P5_ERR_SNDMGR;
}

OSErr StopDoubleBuffer(MADDriverRec *intDriver)
{
	SndCommand cmd;

	if (intDriver->sndChan == 0L) {
		return P5_NO_ERR;
	}
	cmd.cmd = flushCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	SndDoImmediate(intDriver->sndChan, &cmd);

	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	SndDoImmediate(intDriver->sndChan, &cmd);
	return P5_NO_ERR;
}

OSErr RestartDoubleBuffer(MADDriverRec *intDriver)
{
	if (intDriver->sndChan == 0L) {
		return P5_NO_ERR;
	}
	MyDoubleBackProc(intDriver->sndChan, intDriver->dbHeader.dbhBufferPtr[0]);
	MyDoubleBackProc(intDriver->sndChan, intDriver->dbHeader.dbhBufferPtr[1]);
	return P5_SndPlayDoubleBuffer(intDriver->sndChan, &intDriver->dbHeader);
}

pascal void MyDoubleBackProc(SndChannelPtr chan, SndDoubleBufferPtr buf)
{
	MADDriverRec *drv;
	Ptr savedPtr;
#ifdef THINK_C
	long savedA5;
#endif

	(void)chan;
	if (buf == 0L) {
		return;
	}
#ifdef THINK_C
	savedA5 = SetA5(buf->dbUserInfo[1]);
#endif
	drv = (MADDriverRec *)buf->dbUserInfo[0];
	if (drv == 0L) {
#ifdef THINK_C
		SetA5(savedA5);
#endif
		return;
	}

	savedPtr = drv->IntDataPtr;
	drv->IntDataPtr = (Ptr)buf->dbSoundData;
	MADNoteTickUpdate(drv);
	drv->IntDataPtr = savedPtr;
	drv->IntDataPtr2 = (Ptr)buf->dbSoundData;

	buf->dbNumFrames = drv->BufSize;
	buf->dbFlags |= dbBufferReady;
#ifdef THINK_C
	SetA5(savedA5);
#endif
}

/* -------------------------------------------------------------------------
 * ASC FIFO Copy Routines (CODE 1 @ 0x0C96A, 0x0C99A)
 * ------------------------------------------------------------------------- */

void CopyASCMono(MADDriverRec *intDriver)
{
	unsigned char *asc;

	asc = LM_ASC_BASE;
	if (asc != 0L && intDriver != 0L && intDriver->IntDataPtr != 0L) {
		BlockMove(intDriver->IntDataPtr, (Ptr)asc, 370L);
	}
}

void CopyASCStereo(MADDriverRec *intDriver)
{
	unsigned char *src;
	unsigned char *dstL;
	unsigned char *dstR;
	short n;

	if (LM_ASC_BASE == 0L || intDriver == 0L || intDriver->IntDataPtr == 0L) {
		return;
	}
	src = (unsigned char *)intDriver->IntDataPtr;
	dstL = LM_ASC_BASE;
	dstR = LM_ASC_BASE + 0x400;
	for (n = 370; n > 0; n--) {
		*dstL++ = *src++;
		*dstR++ = *src++;
	}
}

/* -------------------------------------------------------------------------
 * Apple MIDI Manager Output & Glue (CODE 1 @ 0x0C9D4, 0x0CA48, 0x11634..0x116D3)
 * ------------------------------------------------------------------------- */

void MIDINoteOff(short ch, short note, short vel, MADDriverRec *intDriver)
{
	unsigned char pkt[22];

	if (intDriver->midiRefNum == -1) {
		return;
	}
	pkt[8] = 0;
	pkt[9] = 3;
	pkt[14] = (unsigned char)(0x80 | (ch & 0x0F));
	pkt[15] = (unsigned char)(note + 12);
	pkt[16] = (unsigned char)((vel < 64) ? (vel + 63) : 127);
	MADMIDIWriteGlue(intDriver->midiRefNum, (Ptr)pkt);
}

void MIDINoteOn(Channel *chan, short ch, short note, MADDriverRec *intDriver)
{
	unsigned char pkt[22];

	if (intDriver->midiRefNum == -1) {
		return;
	}
	pkt[8] = 0;
	pkt[9] = 3;
	pkt[14] = (unsigned char)(0x90 | (ch & 0x0F));
	pkt[15] = (unsigned char)(note + 12);
	pkt[16] = (unsigned char)((chan->vol < 64L) ? (chan->vol + 63L) : 127L);
	MADMIDIWriteGlue(intDriver->midiRefNum, (Ptr)pkt);
}

OSErr MADMIDISignInGlue(OSType sig, OSType portType, short iconID,
                        long refCon, Ptr proc, short *refOut)
{
	(void)sig;
	(void)portType;
	(void)iconID;
	(void)refCon;
	(void)proc;
	if (refOut != 0L) {
		*refOut = -1;
	}
	return P5_NO_ERR;
}

void MADMIDIDispatchGlue(short selector)
{
	(void)selector;
}

short MADMIDIWriteGlue(short refNum, Ptr packet)
{
#if defined(THINK_C) || defined(__MWERKS__)
	return P5_MIDIWritePacket(refNum, packet);
#else
	(void)refNum;
	(void)packet;
	return 0;
#endif
}
