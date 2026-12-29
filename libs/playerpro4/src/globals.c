/*
 * globals.c -- PlayerPRO 4 / MADLibrary global engine state
 */

#include "PlayerPRO4.h"

MADMusic gMusic;
MADSpec *gCurMusic = 0L;
Channel gChan[P4_MAX_TRACKS];

/* 64-entry ProTracker/PlayerPRO vibrato sine table (-255..+255) */
short gVibTab[64] = {
	   0,   24,   49,   74,   97,  120,  141,  161,
	 180,  197,  212,  224,  235,  244,  250,  253,
	 255,  253,  250,  244,  235,  224,  212,  197,
	 180,  161,  141,  120,   97,   74,   49,   24,
	   0,  -24,  -49,  -74,  -97, -120, -141, -161,
	-180, -197, -212, -224, -235, -244, -250, -253,
	-255, -253, -250, -244, -235, -224, -212, -197,
	-180, -161, -141, -120,  -97,  -74,  -49,  -24
};

short gPeriodTable[88][16];

short gDriverMode = 0;
short gPL = 0;
short gPat = 0;
short gPartitionReader = 0;
short gSpeed = 6;
short gTempo = 125;
short gTempoDiv = 80;
short gPitchDiv = 80;
short gNumTracks = 4;
short gOutBits = 8;
short gSpeedCounter = 0;
short gMixTracks = 4;

Boolean gSysHeap = false;
Boolean gReading = false;
Boolean gMusicEnd = false;
Boolean gRepeatMusic = true;
Boolean gPlayMode = true;
Boolean gAntiAliasing = true;
Boolean gStereo = false;

short gChanVol[P4_MAX_TRACKS];
short gTrackPan[P4_MAX_TRACKS];
short gTrackVol[P4_MAX_TRACKS];
short gInsVol[P4_MAX_INSTRUMENTS];
short gInsChan[P4_MAX_INSTRUMENTS];

long gBufSize = 0;
short gBufSizeW = 0;
long gFreqBase = 0;
unsigned short **gFreqTable = 0L;
Ptr gVBLStubPtr = 0L;
Ptr gVolTable = 0L;
Ptr gIntDataPtr = 0L;
Ptr gIntDataPtr2 = 0L;
long *gMixBuf16 = 0L;
short *gMixBuf8 = 0L;
unsigned char *gClipTab = 0L;

long gTickDiv = 0;
long gBufCounter = 0;
long gTickCounter = 0;

MyVBLTask gVBLTask;
SndDoubleBufferHeader gDBHeader;
SndChannelPtr gSndChan = 0L;
SndChannelPtr gSndChanDB = 0L;
short gMIDIRefNum = 0;
short gMIDIIns[P4_MAX_TRACKS];
short gMIDINote[P4_MAX_TRACKS];
short gMIDIVel[P4_MAX_TRACKS];
