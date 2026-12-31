/*
 * driver.c -- PlayerPRO 5 Driver Lifecycle, Settings, Tables & Playback Control
 *
 * Reconstructed from Realmz 6.1.2 (CODE 1, 0x08CDC..0x0960D, 0x096D2..0x09719,
 * 0x0A5FA..0x0A66B, 0x0A7D0..0x0AEBB, 0x0D3C8..0x0D559).
 * 25 functions. Pure C89.
 */

#include "PlayerPRO5.h"

/* Quadra AV AWAC hardware registers (68k memory-mapped I/O) */
#if defined(THINK_C) || defined(__MWERKS__)
#define AWAC_CTRL_REG (*(volatile unsigned char *)0x50F14010L)
#define AWAC_STAT_REG (*(volatile unsigned char *)0x50F14018L)
#define ASC_SOUND_ACTIVE (*(volatile unsigned char *)0x0000027EL)
#else
static unsigned char gP5AwacCtrlStub = 0;
static unsigned char gP5AwacStatStub = 0;
static unsigned char gP5AscActiveStub = 0;
#define AWAC_CTRL_REG gP5AwacCtrlStub
#define AWAC_STAT_REG gP5AwacStatStub
#define ASC_SOUND_ACTIVE gP5AscActiveStub
#endif

/* -------------------------------------------------------------------------
 * Hardware Detection & Default Settings (CODE 1 @ 0x08CDC)
 * ------------------------------------------------------------------------- */

void MADGetBestDriver(MADDriverSettings *DriverInitParam)
{
	long resp;
	NumVersion sndVer;
	Boolean hasSM3;
	Boolean hasSM31;
	Boolean p5HasASC;

	hasSM3 = false;
	hasSM31 = false;
	p5HasASC = false;

	resp = 0;
	if (Gestalt('snd ', &resp) == noErr) {
		p5HasASC = (BitTst(&resp, 28) != 0);
	}
	sndVer = SndSoundManagerVersion();
	if (sndVer.majorRev >= 3) {
		hasSM3 = true;
#ifdef THINK_C
		if (sndVer.minorRev >= 1) {
#else
		if (sndVer.minorAndBugRev >= 0x10) {
#endif
			hasSM31 = true;
		}
	}

	DriverInitParam->numChn = 4;
	DriverInitParam->antiAliasing = false;
	DriverInitParam->surround = false;
	DriverInitParam->repeatMusic = true;
	DriverInitParam->sysMemory = false;
	DriverInitParam->Interpolation = false;
	DriverInitParam->MicroDelay = false;
	DriverInitParam->MicroDelaySize = 30L;
	DriverInitParam->Reverb = false;
	DriverInitParam->ReverbSize = 100L;
	DriverInitParam->ReverbStrength = 20L;
	DriverInitParam->Oversampling = false;
	DriverInitParam->outPutMode = P5_OUT_MONO;

	if (hasSM3) {
		DriverInitParam->driverMode = P5_DRV_SNDMGR;
		if (hasSM31) {
			DriverInitParam->outPutBits = 16;
			DriverInitParam->outPutRate = 0xAC440000UL; /* 44100 Hz */
			DriverInitParam->outPutMode = P5_OUT_STEREO;
			return;
		}
		DriverInitParam->outPutBits = 8;
		DriverInitParam->outPutRate = P5_DEFAULT_RATE;
	} else if (p5HasASC) {
		DriverInitParam->driverMode = P5_DRV_ASC;
		DriverInitParam->outPutBits = 8;
		DriverInitParam->outPutRate = P5_DEFAULT_RATE;
	} else {
		DriverInitParam->driverMode = P5_DRV_SNDMGR;
		DriverInitParam->outPutBits = 8;
		DriverInitParam->outPutRate = P5_DEFAULT_RATE;
	}
}

/* -------------------------------------------------------------------------
 * Buffer, MicroDelay & Reverb Allocation (CODE 1 @ 0x08E7E..0x0904F)
 * ------------------------------------------------------------------------- */

OSErr MADCalcMicroDelay(MADDriverRec *intDriver)
{
	unsigned long rateHz;

	rateHz = intDriver->DriverSettings.outPutRate >> 16;
	intDriver->microDelaySamples =
		(long)((unsigned long)intDriver->DriverSettings.MicroDelaySize * rateHz / 1000UL);
	return P5_NO_ERR;
}

void MADCloseReverb(MADDriverRec *intDriver)
{
	if (intDriver->DriverSettings.Reverb && intDriver->reverbBuf != 0L) {
		DisposPtr(intDriver->reverbBuf);
	}
	intDriver->reverbBuf = 0L;
}

OSErr MADInitReverb(MADDriverRec *intDriver)
{
	long i;
	unsigned long rateHz;

	if (intDriver->DriverSettings.Reverb) {
		rateHz = intDriver->DriverSettings.outPutRate >> 16;
		intDriver->reverbSamples =
			(long)((unsigned long)intDriver->DriverSettings.ReverbSize * rateHz / 1000UL);
		if (intDriver->DriverSettings.outPutBits == 8) {
			intDriver->reverbBuf = NewPtr(intDriver->reverbSamples * 2L);
			if (intDriver->reverbBuf == 0L) {
				return P5_ERR_MEM;
			}
			for (i = 0; i < intDriver->reverbSamples * 2L; i++) {
				intDriver->reverbBuf[i] = (char)0x80;
			}
		} else if (intDriver->DriverSettings.outPutBits == 16) {
			intDriver->reverbBuf = NewPtrClear(intDriver->reverbSamples * 4L);
			if (intDriver->reverbBuf == 0L) {
				return P5_ERR_MEM;
			}
		}
	}
	return P5_NO_ERR;
}

void MADKillMixBuf(MADDriverRec *intDriver)
{
	if (intDriver->IntDataPtr != 0L) {
		DisposPtr(intDriver->IntDataPtr);
	}
	intDriver->IntDataPtr = 0L;
}

OSErr MADInitMixBuf(MADDriverRec *intDriver)
{
	long byteSize;

	byteSize = intDriver->BufSize;
	if (intDriver->DriverSettings.outPutMode == P5_OUT_STEREO ||
	    intDriver->DriverSettings.outPutMode == P5_OUT_DELUXE) {
		byteSize *= 2L;
	}
	if (intDriver->DriverSettings.outPutBits == 16) {
		byteSize *= 2L;
	}
	intDriver->IntDataPtr = MADNewPtr(byteSize, gMADLib);
	if (intDriver->IntDataPtr == 0L) {
		return P5_ERR_MEM;
	}
	intDriver->BufByteSize = byteSize;
	intDriver->IntDataPtr2 = intDriver->IntDataPtr;
	return P5_NO_ERR;
}

OSErr MADCalcBufSize(MADDriverRec *intDriver)
{
	unsigned long rateHz;

	rateHz = intDriver->DriverSettings.outPutRate >> 16;
	intDriver->FreqBase = (long)((rateHz * 125UL) / 50UL);
	intDriver->mixTracks = intDriver->DriverSettings.numChn;
	if (intDriver->DriverSettings.outPutMode == P5_OUT_STEREO) {
		intDriver->mixTracks = (short)(intDriver->mixTracks / 2);
	}
	return P5_NO_ERR;
}

/* -------------------------------------------------------------------------
 * Driver Creation & Disposal (CODE 1 @ 0x09050..0x0960D)
 * ------------------------------------------------------------------------- */

OSErr MADCreateDriver(MADDriverSettings *DriverInitParam, MADDriverRec **returnDriver)
{
	MADDriverRec *drv;
	short i;
	OSErr err;
	short mode;
	unsigned long rateHz;

	*returnDriver = 0L;
	if (gMADLib == 0L) {
		return P5_ERR_NO_LIB;
	}

	drv = (MADDriverRec *)MADNewPtrClear(sizeof(MADDriverRec), gMADLib);
	if (drv == 0L) {
		return P5_ERR_MEM;
	}

	/* Force even track count in [2..32] */
	if ((DriverInitParam->numChn & 1) != 0) {
		DriverInitParam->numChn = (short)((DriverInitParam->numChn / 2) * 2);
	}
	if (DriverInitParam->numChn < 2 || DriverInitParam->numChn > P5_MAX_TRACKS) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}
	if (DriverInitParam->outPutBits != 8 && DriverInitParam->outPutBits != 16) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}
	if (DriverInitParam->outPutRate < P5_MIN_RATE || DriverInitParam->outPutRate > P5_MAX_RATE) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}
	if (DriverInitParam->outPutMode < P5_OUT_MONO || DriverInitParam->outPutMode > P5_OUT_MULTI) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}

	mode = DriverInitParam->driverMode;
	if (mode != P5_DRV_ASC && mode != P5_DRV_DSP16 && mode != P5_DRV_MIDI &&
	    mode != P5_DRV_SNDMGR && mode != P5_DRV_DIRECT && mode != P5_DRV_WAVE &&
	    mode != P5_DRV_AIFF && mode != P5_DRV_NOHW) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}
	if (DriverInitParam->MicroDelay &&
	    (DriverInitParam->MicroDelaySize < 0 || DriverInitParam->MicroDelaySize > 1000)) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}
	if (DriverInitParam->Reverb &&
	    (DriverInitParam->ReverbSize < 25 || DriverInitParam->ReverbSize > 1000 ||
	     DriverInitParam->ReverbStrength < 0 || DriverInitParam->ReverbStrength > 70)) {
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}

	drv->lib = gMADLib;
	drv->curMusic = 0L;
	drv->Reading = false;

	MADInitVibTab(drv);

	for (i = 0; i < P5_MAX_TRACKS; i++) {
		drv->trackVol[i] = 64L;
		drv->trackPan[i] = ((i & 1) == 0) ? 30 : 70;
	}

	drv->DriverSettings = *DriverInitParam;
	drv->musicEnd = false;
	drv->Reading = false;
	drv->oneMoreByPass = true;
	drv->speedCounter = 128;
	drv->BufCounter = 0;
	drv->TickCounter = 0;
	drv->speed = 6;
	drv->tempo = 125;
	drv->speedFactor = 80;
	drv->pitchFactor = 80;
	drv->VolGlobal = 64L;

	drv->minPeriod = GetPeriod(95, P5_DEFAULT_C2SPD, drv);
	drv->maxPeriod = GetPeriod(0, P5_DEFAULT_C2SPD, drv);
	MADResetChannels(drv);

	switch (drv->DriverSettings.driverMode) {
	case P5_DRV_ASC:
		drv->ascChan = 0L;
		SndNewChannel(&drv->ascChan, 0, 0L, 0L);
		drv->BufSize = 370L; /* 0x172 */
		drv->DriverSettings.outPutBits = 8;
		drv->DriverSettings.outPutRate = P5_DEFAULT_RATE;
		break;
	case P5_DRV_DSP16:
		drv->ascChan = 0L;
		SndNewChannel(&drv->ascChan, 0, 0L, 0L);
		drv->BufSize = 1024L;
		drv->DriverSettings.outPutBits = 16;
		drv->DriverSettings.outPutRate = 0xAC440000UL;
		if (drv->DriverSettings.outPutMode == P5_OUT_MONO) {
			drv->DriverSettings.outPutMode = P5_OUT_STEREO;
		}
		break;
	case P5_DRV_MIDI:
		drv->ascChan = 0L;
		SndNewChannel(&drv->ascChan, 0, 0L, 0L);
		drv->BufSize = 370L;
		drv->DriverSettings.outPutBits = 8;
		drv->DriverSettings.outPutRate = P5_DEFAULT_RATE;
		break;
	case P5_DRV_SNDMGR:
		rateHz = drv->DriverSettings.outPutRate >> 16;
		drv->BufSize = (long)((370UL * rateHz) / 22254UL);
		drv->BufSize = (drv->BufSize / 2L) * 2L;
		if (drv->BufSize < 370L) {
			drv->BufSize = 370L;
		}
		break;
	case P5_DRV_DIRECT:
		drv->BufSize = 1024L;
		if (drv->DriverSettings.outPutBits == 8) {
			drv->BufSize *= 2L;
		}
		break;
	case P5_DRV_WAVE:
	case P5_DRV_AIFF:
		drv->BufSize = 7500L; /* 0x1D4C */
		break;
	case P5_DRV_NOHW:
		drv->BufSize = 1024L;
		break;
	default:
		DisposPtr((Ptr)drv);
		return P5_ERR_PARAMS;
	}

	err = MADInitMixBuf(drv);
	if (err != P5_NO_ERR) {
		DisposPtr((Ptr)drv);
		return err;
	}
	err = MADCalcBufSize(drv);
	if (err != P5_NO_ERR) {
		MADDisposeDriver(drv);
		return err;
	}
	err = MADInitReverb(drv);
	if (err != P5_NO_ERR) {
		MADDisposeDriver(drv);
		return err;
	}
	err = MADInitTables(drv);
	if (err != P5_NO_ERR) {
		MADDisposeDriver(drv);
		return err;
	}

	switch (drv->DriverSettings.driverMode) {
	case P5_DRV_ASC:
		InitVBLTask(drv);
		break;
	case P5_DRV_DSP16:
		InitAWACDriver(drv);
		break;
	case P5_DRV_MIDI:
		InitVBLTask(drv);
		drv->midiRefNum = -1;
		MADMIDISignInGlue('SNPL', 'out ', 2, 0L, 0L, &drv->midiRefNum);
		break;
	case P5_DRV_SNDMGR:
		if (drv->DriverSettings.outPutMode == P5_OUT_MONO) {
			err = OpenSndChannel(drv, 0x80L);
		} else {
			err = OpenSndChannel(drv, 0xC0L);
		}
		if (err != P5_NO_ERR) {
			MADDisposeDriver(drv);
			return err;
		}
		break;
	default:
		break;
	}

	*returnDriver = drv;
	return P5_NO_ERR;
}

OSErr MADDisposeDriver(MADDriverRec *intDriver)
{
	if (intDriver == 0L || intDriver->IntDataPtr == 0L) {
		return P5_NO_ERR;
	}

	intDriver->Reading = false;
	MADResetChannels(intDriver);

	switch (intDriver->DriverSettings.driverMode) {
	case P5_DRV_ASC:
		KillVBLTask(intDriver);
		if (intDriver->ascChan != 0L) {
			SndDisposeChannel(intDriver->ascChan, true);
			intDriver->ascChan = 0L;
		}
		break;
	case P5_DRV_DSP16:
		CloseAWACDriver();
		if (intDriver->ascChan != 0L) {
			SndDisposeChannel(intDriver->ascChan, true);
			intDriver->ascChan = 0L;
		}
		break;
	case P5_DRV_MIDI:
		KillVBLTask(intDriver);
		break;
	case P5_DRV_SNDMGR:
		CloseSndChannel(intDriver);
		break;
	default:
		break;
	}

	MADKillMixBuf(intDriver);
	MADKillTables(intDriver);
	MADCloseReverb(intDriver);
	DisposPtr((Ptr)intDriver);
	return P5_NO_ERR;
}

/* -------------------------------------------------------------------------
 * Music Attachment & Playback Control (CODE 1 @ 0x096D2, 0x0A5FA..0x0AEBB)
 * ------------------------------------------------------------------------- */

OSErr MADAttachDriverToMusic(MADDriverRec *intDriver, MADMusic *music)
{
	if (intDriver == 0L || music == 0L) {
		return P5_ERR_MEM;
	}
	intDriver->curMusic = music;
	MADReset(intDriver);
	MADCheckTracks(intDriver);
	return P5_NO_ERR;
}

void MADCleanCurrentMusic(MADDriverRec *intDriver)
{
	short i;

	for (i = 0; i < intDriver->DriverSettings.numChn; i++) {
		intDriver->chan[i].lastBegPtr = 0L;
		intDriver->chan[i].curPtr = intDriver->chan[i].maxPtr;
		intDriver->chan[i].samplePtr = 0L;
		intDriver->chan[i].lAC = 0UL;
		intDriver->chan[i].loopBeg = 0L;
		intDriver->chan[i].loopSize = 0L;
	}
}

OSErr MADClearCmd(Cmd *cmd)
{
	cmd->ins = 0;
	cmd->note = P5_NOTE_NONE;
	cmd->cmd = 0;
	cmd->arg = 0;
	cmd->vol = P5_NOTE_NONE;
	return P5_NO_ERR;
}

void MADScanSpeedTempo(MADMusic *music, MADDriverRec *intDriver)
{
	Boolean foundSpeed;
	Boolean foundTempo;
	short pl;
	short row;
	short trk;
	PatHeader *pat;
	Cmd *c;

	foundSpeed = false;
	foundTempo = false;
	if (music == 0L || music->header == 0L || intDriver == 0L) {
		return;
	}

	for (pl = intDriver->PL; pl >= 0; pl--) {
		pat = music->partition[P5_OPOINTER(music->header, pl)];
		if (pat == 0L) {
			continue;
		}
		if (pl == intDriver->PL) {
			row = intDriver->PartitionReader;
			if ((long)row >= pat->size) {
				row = (short)(pat->size - 1);
			}
		} else {
			row = (short)(pat->size - 1);
		}
		for (; row >= 0; row--) {
			for (trk = (short)(music->header->numChn - 1); trk >= 0; trk--) {
				c = GetMADCommand(row, trk, pat);
				if (c->cmd == 0x0F && c->arg != 0) {
					if (c->arg < 0x20) {
						if (!foundSpeed) {
							intDriver->speed = (short)c->arg;
							foundSpeed = true;
						}
					} else {
						if (!foundTempo) {
							intDriver->tempo = (short)c->arg;
							foundTempo = true;
						}
					}
				}
			}
			if (foundSpeed && foundTempo) {
				return;
			}
		}
	}

	if (!foundSpeed) {
		intDriver->speed = music->header->speed;
	}
	if (!foundTempo) {
		intDriver->tempo = music->header->tempo;
	}
}

OSErr MADPlayMusic(MADDriverRec *intDriver)
{
	if (intDriver == 0L) {
		return P5_ERR_PARAMS;
	}
	if (intDriver->curMusic == 0L) {
		return P5_ERR_NO_MUSIC;
	}
	intDriver->Reading = true;
	return P5_NO_ERR;
}

OSErr MADStopMusic(MADDriverRec *intDriver)
{
	if (intDriver == 0L) {
		return P5_ERR_PARAMS;
	}
	if (intDriver->curMusic == 0L) {
		return P5_ERR_NO_MUSIC;
	}
	intDriver->Reading = false;
	return P5_NO_ERR;
}

OSErr MADStartDriver(MADDriverRec *intDriver)
{
	intDriver->driverActive = true;
	intDriver->Reading = false;
	intDriver->musicEnd = false;
	MADResetChannels(intDriver);
	MADScanSpeedTempo(intDriver->curMusic, intDriver);

	switch (intDriver->DriverSettings.driverMode) {
	case P5_DRV_ASC:
	case P5_DRV_MIDI:
		ASCSoundEnable();
		intDriver->vblTask.task.vblCount = 1;
		break;
	case P5_DRV_DSP16:
		AWAC_CTRL_REG |= 0x01;
		AWAC_STAT_REG |= 0xEE;
		break;
	case P5_DRV_SNDMGR:
		RestartDoubleBuffer(intDriver);
		break;
	default:
		break;
	}
	return P5_NO_ERR;
}

OSErr MADStopDriver(MADDriverRec *intDriver)
{
	intDriver->driverActive = false;
	switch (intDriver->DriverSettings.driverMode) {
	case P5_DRV_ASC:
	case P5_DRV_MIDI:
		intDriver->vblTask.task.vblCount = 0;
		ASC_SOUND_ACTIVE = 0;
		break;
	case P5_DRV_DSP16:
		AWAC_CTRL_REG &= 0xFE;
		AWAC_STAT_REG = (unsigned char)((AWAC_STAT_REG & 0xF1) | 0x20);
		break;
	case P5_DRV_SNDMGR:
		StopDoubleBuffer(intDriver);
		break;
	default:
		break;
	}
	MADResetChannels(intDriver);
	return P5_NO_ERR;
}

OSErr MADReset(MADDriverRec *intDriver)
{
	MADResetChannels(intDriver);
	intDriver->BufCounter = 0L;
	intDriver->TickCounter = 0L;
	intDriver->speedCounter = 128;
	intDriver->PL = 0;
	intDriver->PartitionReader = 0;
	if (intDriver->curMusic != 0L && intDriver->curMusic->header != 0L) {
		intDriver->Pat = (short)P5_OPOINTER(intDriver->curMusic->header, intDriver->PL);
		intDriver->speed = intDriver->curMusic->header->speed;
		intDriver->tempo = intDriver->curMusic->header->tempo;
	}
	return P5_NO_ERR;
}

/* -------------------------------------------------------------------------
 * Volume & Panning Mixing Tables (CODE 1 @ 0x0AC0C..0x0AEBB, 0x0D3C8..0x0D559)
 * ------------------------------------------------------------------------- */

void MADKillTables(MADDriverRec *intDriver)
{
	if (intDriver->DriverSettings.outPutMode == P5_OUT_DELUXE) {
		MADKillPanTables(intDriver);
	}
	if (intDriver->volTable != 0L) {
		DisposPtr(intDriver->volTable);
	}
	intDriver->volTable = 0L;
}

OSErr MADInitTables(MADDriverRec *intDriver)
{
	long divChn;
	long vol;
	long smp;
	long sVal;
	long tabBytes;
	short *tab16;
	signed char *tab8;

	divChn = (long)intDriver->DriverSettings.numChn;
	MADCalcMicroDelay(intDriver);

	switch (intDriver->DriverSettings.outPutMode) {
	case P5_OUT_STEREO:
		divChn /= 2L;
		break;
	case P5_OUT_DELUXE:
		divChn = 1L;
		MADInitPanTables(intDriver);
		break;
	case P5_OUT_POLY:
	case P5_OUT_MULTI:
		divChn = 1L;
		break;
	default:
		break;
	}
	if (divChn < 1L) {
		divChn = 1L;
	}

	tabBytes = ((long)intDriver->DriverSettings.outPutBits * 0x4200L) / 8L;
	intDriver->volTable = MADNewPtr(tabBytes, gMADLib);
	if (intDriver->volTable == 0L) {
		return P5_ERR_MEM;
	}

	if (intDriver->DriverSettings.outPutBits == 16) {
		tab16 = (short *)intDriver->volTable;
		for (vol = 0; vol < 65L; vol++) {
			for (smp = 0; smp < 256L; smp++) {
				sVal = (smp > 127L) ? (smp - 255L) : smp;
				tab16[vol * 256L + smp] = (short)((vol * sVal * 4L) / divChn);
			}
		}
	} else {
		tab8 = (signed char *)intDriver->volTable;
		for (vol = 0; vol < 65L; vol++) {
			for (smp = 0; smp < 256L; smp++) {
				sVal = (smp > 127L) ? (smp - 255L) : smp;
				tab8[vol * 256L + smp] = (signed char)((vol * sVal) / (divChn << 6));
			}
		}
	}
	return P5_NO_ERR;
}

void MADChangeTracks(MADDriverRec *intDriver, short numTracks)
{
	Boolean wasActive;
	Boolean wasReading;

	wasActive = intDriver->driverActive;
	wasReading = intDriver->Reading;
	MADStopDriver(intDriver);
	intDriver->DriverSettings.numChn = numTracks;
	MADKillTables(intDriver);
	MADInitTables(intDriver);
	intDriver->mixTracks = numTracks;
	if (intDriver->DriverSettings.outPutMode == P5_OUT_STEREO) {
		intDriver->mixTracks = (short)(intDriver->mixTracks / 2);
	}
	if (wasActive) {
		MADStartDriver(intDriver);
	}
	if (wasReading) {
		MADPlayMusic(intDriver);
	}
}

void MADCheckTracks(MADDriverRec *intDriver)
{
	short chn;

	if (intDriver->curMusic != 0L && intDriver->curMusic->header != 0L) {
		chn = (short)intDriver->curMusic->header->numChn;
		if (chn != intDriver->DriverSettings.numChn) {
			MADChangeTracks(intDriver, chn);
		}
	}
}

OSErr MADInitVibTab(MADDriverRec *intDriver)
{
	short i;

	for (i = 0; i < 64; i++) {
		intDriver->vibTab[i] = gMADVibTab[i];
	}
	return P5_NO_ERR;
}

OSErr MADInitPanTables(MADDriverRec *intDriver)
{
	long i;
	long bufBytes;
	unsigned char *clip;

	if (intDriver->DriverSettings.outPutBits == 8) {
		if (intDriver->DriverSettings.MicroDelay) {
			bufBytes = intDriver->microDelaySamples * 8L + intDriver->BufSize * 4L;
		} else {
			bufBytes = intDriver->BufSize * 4L;
		}
		intDriver->mixBuf8 = (short *)MADNewPtrClear(bufBytes, intDriver->lib);

		clip = (unsigned char *)MADNewPtrClear(0x2000L, intDriver->lib);
		intDriver->clipTab = clip;
		if (clip != 0L) {
			for (i = 0; i < 0x1000L; i++) {
				clip[i] = 0;
			}
			for (i = 0x1000L; i < 0x1100L; i++) {
				clip[i] = (unsigned char)(i - 0x1000L);
			}
			for (i = 0x1100L; i < 0x2000L; i++) {
				clip[i] = 0xFF;
			}
			intDriver->clipTab = clip + 0x1080L;
		}
	} else if (intDriver->DriverSettings.outPutBits == 16) {
		if (intDriver->DriverSettings.MicroDelay) {
			bufBytes = intDriver->microDelaySamples * 16L + intDriver->BufSize * 8L;
		} else {
			bufBytes = intDriver->BufSize * 8L;
		}
		intDriver->mixBuf16 = (long *)MADNewPtrClear(bufBytes, intDriver->lib);
	}
	return P5_NO_ERR;
}

void MADKillPanTables(MADDriverRec *intDriver)
{
	if (intDriver->DriverSettings.outPutBits == 8) {
		if (intDriver->clipTab != 0L) {
			DisposPtr((Ptr)(intDriver->clipTab - 0x1080L));
			intDriver->clipTab = 0L;
		}
		if (intDriver->mixBuf8 != 0L) {
			DisposPtr((Ptr)intDriver->mixBuf8);
			intDriver->mixBuf8 = 0L;
		}
	} else if (intDriver->DriverSettings.outPutBits == 16) {
		if (intDriver->mixBuf16 != 0L) {
			DisposPtr((Ptr)intDriver->mixBuf16);
			intDriver->mixBuf16 = 0L;
		}
	}
}
