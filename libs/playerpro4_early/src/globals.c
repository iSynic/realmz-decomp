/*
 * globals.c -- Early PlayerPRO 4 / MADLibrary global state & static DATA 0 tables
 */

#include "PlayerPRO4Early.h"

MADMusic gMusic = { 0 };
MADSpec *gCurMusic = 0L;
Channel gChan[P4E_MAX_TRACKS] = { 0 };

/* 64-entry vibrato sine table (-511..+512, 2x ProTracker scale, DATA 0) */
short gVibTab[64] = {
	   0,   50,  100,  149,  196,  241,  284,  325,
	 362,  396,  426,  452,  473,  490,  502,  510,
	 512,  510,  502,  490,  473,  452,  426,  396,
	 362,  325,  284,  241,  196,  149,  100,   50,
	   0,  -49,  -99, -148, -195, -240, -283, -324,
	-361, -395, -425, -451, -472, -489, -501, -509,
	-511, -509, -501, -489, -472, -451, -425, -395,
	-361, -324, -283, -240, -195, -148,  -99,  -49
};

/*
 * 85-entry 10x-scaled Amiga period table (notes 1..84, C-0..B-6, DATA 0).
 * Replaces the external 'BGGB' 128 resource introduced in later PlayerPRO 4.
 */
short gPeriodTable[85] = {
	    0,
	17161, 16198, 15289, 14430, 13621, 12856, 12134, 11453, 10811, 10204,  9631,  9091,
	 8581,  8099,  7645,  7216,  6811,  6428,  6068,  5727,  5406,  5102,  4816,  4546,
	 4290,  4050,  3822,  3608,  3405,  3214,  3034,  2863,  2703,  2551,  2408,  2273,
	 2145,  2025,  1911,  1804,  1703,  1607,  1517,  1432,  1351,  1276,  1204,  1136,
	 1073,  1012,   956,   902,   851,   804,   758,   716,   676,   638,   602,   568,
	  536,   506,   478,   451,   426,   402,   379,   358,   338,   319,   301,   284,
	  268,   253,   239,   226,   213,   201,   190,   179,   169,   159,   151,   142
};

/* 65-entry 1x Amiga period table for ConvertMADToMOD (DATA 0) */
short gMODPeriodTable[65] = {
	   0,
	1712, 1616, 1525, 1440, 1357, 1281, 1209, 1141, 1077, 1017,  961,  907,
	 856,  808,  762,  720,  678,  640,  604,  570,  538,  508,  480,  453,
	 428,  404,  381,  360,  339,  320,  302,  285,  269,  254,  240,  226,
	 214,  202,  190,  180,  170,  160,  151,  143,  135,  127,  120,  113,
	 107,  101,   95,   90,   85,   80,   76,   71,   67,   64,   60,   57,
	   0,    0,    0,    0
};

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
Boolean gStereo = false;
unsigned char gCurBuf = 0;

short gChanVol[P4E_MAX_TRACKS] = { 0 };
short gTrackVol[P4E_MAX_TRACKS] = { 0 };
short gInsVol[P4E_MAX_INSTRUMENTS] = { 0 };
short gInsChan[P4E_MAX_INSTRUMENTS] = { 0 };

long gBufSize = 0;
short gBufSizeW = 0;
unsigned short **gFreqTable = 0L;
Ptr gVBLStubPtr = 0L;
Ptr gVolTable = 0L;
Ptr gIntDataPtr[2] = { 0L, 0L };
Ptr gIntDataCur[2] = { 0L, 0L };

long gTickRate = 750;
long gTickStep = 1;
long gTickTarget = 0;
long gBufCounter = 0;

MyVBLTask gVBLTask = { 0 };
SndDoubleBufferHeader gDBHeader = { 0 };
SndChannelPtr gSndChanDB = 0L;
short gMIDIRefNum = 0;
short gMIDIIns[P4E_MAX_TRACKS] = { 0 };
short gMIDINote[P4E_MAX_TRACKS] = { 0 };
short gMIDIVel[P4E_MAX_TRACKS] = { 0 };
