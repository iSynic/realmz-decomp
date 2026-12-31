/*
 * PlayerPRO4Early.h -- Standalone 68k Early PlayerPRO 4 / MADLibrary Engine
 *
 * Reconstructed from Classic Mac 68k Early PlayerPRO 4 / MADLibrary
 * (Antoine Rosset, pre-'BGGB' edition) as embedded in Realmz 2.2 (CODE 18)
 * and Realmz 2.2.2 - 2.5 (CODE 14) (14,038 bytes, 64 functions).
 *
 * Pure C89, compatible with THINK C 5/6/7, Metrowerks CodeWarrior 68k,
 * Retro68 (GCC 68k), and MSVC /TC (with tools/mac_stubs).
 */

#ifndef PLAYERPRO4_EARLY_H
#define PLAYERPRO4_EARLY_H

#include <Types.h>
#include <Memory.h>
#include <Resources.h>
#include <Files.h>
#include <Sound.h>
#include <Retrace.h>
#include <OSUtils.h>

#ifndef true
#define true 1
#endif
#ifndef false
#define false 0
#endif

/* -------------------------------------------------------------------------
 * Driver Output Modes (passed to RInitMusic / MADDirectSave)
 * ------------------------------------------------------------------------- */
#define P4E_MODE_ASC_MONO         1   /* 22 kHz 8-bit mono via ASC + VBL */
#define P4E_MODE_ASC_STEREO       2   /* 22 kHz 8-bit stereo via ASC + VBL */
#define P4E_MODE_SM_8MONO         3   /* 22 kHz 8-bit mono via Sound Manager DB */
#define P4E_MODE_SM_8STEREO       4   /* 22 kHz 8-bit stereo via Sound Manager DB */
#define P4E_MODE_SM_16STEREO      5   /* 44 kHz 16-bit stereo via Sound Manager DB */
#define P4E_MODE_MULTI            6   /* Multi-channel offline direct save */
#define P4E_MODE_MIDI             7   /* Apple MIDI Manager output + VBL */

/* -------------------------------------------------------------------------
 * Error Codes & Limits
 * ------------------------------------------------------------------------- */
#define P4E_NO_ERR                0
#define P4E_ERR_MEM               (-1)
#define P4E_ERR_FORMAT            (-3)

#define P4E_MAX_TRACKS            32
#define P4E_MAX_INSTRUMENTS       64
#define P4E_MAX_PATTERNS          200
#define P4E_MAX_ORDERS            128
#define P4E_NUM_NOTES             84
#define P4E_PERIOD_MIN            142     /* 0x008E (10x scaled) */
#define P4E_PERIOD_MAX            17161   /* 0x4309 (10x scaled) */
#define P4E_FREQ_TABLE_ENTRIES    1716    /* 0x06B4 (17161 / 10) */
#define P4E_FREQ_TABLE_BYTES      0x1AE4L /* 1721 pointers */
#define P4E_FREQ_CLOCK            0x02019BACL

/* -------------------------------------------------------------------------
 * Data Structures (Exact 68k Binary Layout)
 * ------------------------------------------------------------------------- */

/* 4-byte pattern cell command */
typedef struct Cmd {
	unsigned char ins;      /* Instrument number (1..64, 0 = none) */
	unsigned char note;     /* Note index (1..84, 0 = none) */
	unsigned char cmd;      /* Effect command (0..15) */
	unsigned char arg;      /* Effect parameter byte */
} Cmd;

/* 36-byte (0x24) MADG/MAD1 pattern header */
typedef struct PatHeader {
	long size;              /* +0x00: Number of rows in pattern (typically 64) */
	OSType compMode;        /* +0x04: 'NONE' or 'MAD1' */
	char name[20];          /* +0x08: Pattern name */
	long patBytes;          /* +0x1C: Compressed byte size when compMode == 'MAD1' */
	long unused2;           /* +0x20: Reserved */
} PatHeader;

/* 52-byte (0x34) MAD instrument descriptor */
typedef struct InstrData {
	char name[32];          /* +0x00: Instrument name */
	long size;              /* +0x20: Sample data length in bytes */
	unsigned char fineTune; /* +0x24: Fine-tune index */
	unsigned char vol;      /* +0x25: Default volume (0..64) */
	long numSamples;        /* +0x26: Sub-sample / rate flag (set to 1 in MOD convert) */
	unsigned char bits;     /* +0x2A: Sample bit depth (8 or 16) */
	unsigned char pad2b;    /* +0x2B: Padding */
	long loopBeg;           /* +0x2C: Loop start offset in bytes */
	long loopSize;          /* +0x30: Loop length in bytes (0 = no loop) */
} InstrData;

/* 3496-byte (0xDA8) MADF/MADG music header */
typedef struct MADSpec {
	OSType MAD;             /* +0x000: 'MADF' or 'MADG' */
	char name[32];          /* +0x004: Song title */
	InstrData fid[64];      /* +0x024: 64 instrument descriptors */
	unsigned char numPat;   /* +0xD24: Number of patterns (1..200) */
	unsigned char numPointers; /* +0xD25: Song length in order list (1..128) */
	unsigned char oPointers[128]; /* +0xD26: Pattern order table */
	unsigned char numChn;   /* +0xDA6: Number of channels (1..32) */
	unsigned char padDA7;   /* +0xDA7: Padding */
} MADSpec;

/* Loaded MAD music container */
typedef struct MADMusic {
	MADSpec *header;
	PatHeader *partition[200];
	char *sample[64];
} MADMusic;

/* 70-byte (0x46) runtime playback channel state */
typedef struct Channel {
	char *maxPtr;           /* +0x00: End of active sample or loop */
	char *curPtr;           /* +0x04: Current sample read cursor */
	char *begPtr;           /* +0x08: Start of sample data */
	long loopBeg;           /* +0x0C: Loop start offset in bytes */
	long loopSize;          /* +0x10: Loop length in bytes */
	short ins;              /* +0x14: Current instrument index (0..63) */
	short insOld;           /* +0x16: Remembered instrument number (1..64) */
	short note;             /* +0x18: Current note index (0..84) */
	short noteOld;          /* +0x1A: Previous note index */
	short periodFreq;       /* +0x1C: Snapped index into gFreqTable (period / 10) */
	short period;           /* +0x1E: Logical 10x Amiga period (142..17161) */
	short vol;              /* +0x20: Channel volume (0..64) */
	short cmd;              /* +0x22: Active effect command (0..15) */
	unsigned char arg;      /* +0x24: Active effect parameter */
	unsigned char pad25;    /* +0x25: Padding */
	short arp[3];           /* +0x26: Arpeggio 10x period triad */
	short arpindex;         /* +0x2C: Arpeggio step index (0..2) */
	short viboffset;        /* +0x2E: Vibrato sine table offset (0..63) */
	short vibdepth;         /* +0x30: Vibrato depth (0..15) */
	short slide;            /* +0x32: Portamento up/down speed */
	short pitchgoal;        /* +0x34: Tone portamento target 10x period */
	short pitchrate;        /* +0x36: Tone portamento step rate */
	short pitchrateOld;     /* +0x38: Remembered tone portamento rate */
	short volcmd;           /* +0x3A: Volume slide delta per tick */
	short vibrato;          /* +0x3C: Vibrato speed */
	short vibOld;           /* +0x3E: Remembered vibrato parameter */
	short pad40;            /* +0x40: Padding */
	short ID;               /* +0x42: Channel index (0..31) */
	short ampBits;          /* +0x44: Sample bit depth (8 or 16) */
} Channel;

/* VBL task wrapper with saved A5 world pointer */
typedef struct MyVBLTask {
	VBLTask task;
	long savedA5;
} MyVBLTask;

/* Amiga ProTracker/SoundTracker MOD structures */
typedef struct MODSample {
	char name[22];
	unsigned short length;   /* Length in 16-bit words */
	unsigned char fineTune;
	unsigned char vol;
	unsigned short loopBeg;  /* Loop start in 16-bit words */
	unsigned short loopSize; /* Loop length in 16-bit words */
} MODSample;

typedef struct MODFile {
	char name[20];
	MODSample fid[31];
	unsigned char numPointers;
	unsigned char restart;
	unsigned char oPointers[128];
	OSType sig;
} MODFile;

typedef struct MODCmd {
	unsigned char b[4];
} MODCmd;

/* MIDI Manager sign-in parameter block (mode 7) */
typedef struct MIDIPortParams {
	long type;              /* +0x00: 'out ' */
	short count;            /* +0x04: 2 */
	short reserved;         /* +0x06: 0 */
	long flags;             /* +0x08: 0x80000000 */
	long timeBase;          /* +0x0C: 0 */
	long refCon;            /* +0x10: 0 */
	char pad[0x108];
} MIDIPortParams;

/* -------------------------------------------------------------------------
 * 68k Toolbox Inline Traps (THINK C / CodeWarrior / Retro68 / MSVC stubs)
 * ------------------------------------------------------------------------- */
#if defined(THINK_C) || defined(__MWERKS__)
pascal OSErr P4E_MIDISignIn(long sig, short id, short *ref, MIDIPortParams *params)
	= { 0x203C, 0x001C, 0x0004, 0xA800 };
pascal void P4E_MIDISignOut(short refNum)
	= { 0x203C, 0x004C, 0x0004, 0xA800 };
pascal short P4E_MIDIWritePacket(short refNum, Ptr packet)
	= { 0x203C, 0x006C, 0x0004, 0xA800 };
pascal void P4E_ReadPartialResource(Handle theResource, long offset, Ptr buffer, long count)
	= { 0x7001, 0xA822 };
pascal OSErr P4E_SndManagerStatus(short theLength, Ptr theStatus)
	= { 0x203C, 0x0014, 0x0008, 0xA800 };
pascal long P4E_SndSoundManagerVersion(void)
	= { 0x203C, 0x000C, 0x0008, 0xA800 };
pascal OSErr P4E_SndPlayDoubleBuffer(SndChannelPtr chan, SndDoubleBufferHeaderPtr theParams)
	= { 0x203C, 0x0020, 0x0008, 0xA800 };
#elif defined(_MSC_VER)
void Debugger(void);
void DebugStr(const unsigned char *s);
OSErr P4E_MIDISignIn(long sig, short id, short *ref, MIDIPortParams *params);
void P4E_MIDISignOut(short refNum);
short P4E_MIDIWritePacket(short refNum, Ptr packet);
void P4E_ReadPartialResource(Handle theResource, long offset, Ptr buffer, long count);
OSErr P4E_SndManagerStatus(short theLength, Ptr theStatus);
long P4E_SndSoundManagerVersion(void);
OSErr P4E_SndPlayDoubleBuffer(SndChannelPtr chan, SndDoubleBufferHeaderPtr theParams);
long SetCurrentA5(void);
long SetA5(long newA5);
#else
#include <MIDI.h>
#define P4E_MIDISignIn(sig, id, ref, params)  MIDISignIn((sig), (id), 0L, (StringPtr)(params))
#define P4E_MIDISignOut(ref)                  MIDISignOut((ref))
#define P4E_MIDIWritePacket(ref, pkt)         MIDIWritePacket((ref), (MIDIPacketPtr)(pkt))
#define P4E_ReadPartialResource(h, o, b, c)   ReadPartialResource((h), (o), (b), (c))
#define P4E_SndManagerStatus(l, s)            SndManagerStatus((l), (SMStatusPtr)(s))
#define P4E_SndSoundManagerVersion()          SndSoundManagerVersion()
#define P4E_SndPlayDoubleBuffer(c, p)         SndPlayDoubleBuffer((c), (p))
#endif

/* -------------------------------------------------------------------------
 * Global Engine State (defined in src/globals.c)
 * ------------------------------------------------------------------------- */
extern MADMusic gMusic;
extern MADSpec *gCurMusic;
extern Channel gChan[P4E_MAX_TRACKS];

/* Static DATA 0 tables (no 'BGGB' resource required) */
extern short gVibTab[64];
extern short gPeriodTable[85];
extern short gMODPeriodTable[65];

extern short gDriverMode;
extern short gPL;
extern short gPat;
extern short gPartitionReader;
extern short gSpeed;
extern short gTempo;
extern short gTempoDiv;
extern short gPitchDiv;
extern short gNumTracks;
extern short gOutBits;
extern short gSpeedCounter;
extern short gMixTracks;

extern Boolean gSysHeap;
extern Boolean gReading;
extern Boolean gMusicEnd;
extern Boolean gRepeatMusic;
extern Boolean gPlayMode;
extern Boolean gStereo;
extern unsigned char gCurBuf;

extern short gChanVol[P4E_MAX_TRACKS];
extern short gTrackVol[P4E_MAX_TRACKS];
extern short gInsVol[P4E_MAX_INSTRUMENTS];
extern short gInsChan[P4E_MAX_INSTRUMENTS];

extern long gBufSize;
extern short gBufSizeW;
extern unsigned short **gFreqTable;
extern Ptr gVBLStubPtr;
extern Ptr gVolTable;
extern Ptr gIntDataPtr[2];
extern Ptr gIntDataCur[2];

extern long gTickRate;
extern long gTickStep;
extern long gTickTarget;
extern long gBufCounter;

extern MyVBLTask gVBLTask;
extern SndDoubleBufferHeader gDBHeader;
extern SndChannelPtr gSndChanDB;
extern short gMIDIRefNum;
extern short gMIDIIns[P4E_MAX_TRACKS];
extern short gMIDINote[P4E_MAX_TRACKS];
extern short gMIDIVel[P4E_MAX_TRACKS];

/* -------------------------------------------------------------------------
 * Driver Lifecycle & Table Setup (src/driver.c -- 14 functions)
 * ------------------------------------------------------------------------- */
void UpdateTickRate(void);
void CleanDriver(void);
short RInitMusic(short mode, short tracks);
short MADStartDriver(void);
short MADStopDriver(void);
short MADDisposeDriver(void);
short MADReset(void);
short MADDisposeMusic(void);
short MADAttachDriver(MADMusic music);
void KillVolTable(void);
short InitVolTable(long numChn, long bits, Boolean stereo);
void MADChangeTracks(short numTracks);
void KillFreqTable(void);
short InitFreqTable(long rate, long bufSize);

/* -------------------------------------------------------------------------
 * Sequencer & ProTracker/MAD Effects (src/effects.c -- 8 functions)
 * ------------------------------------------------------------------------- */
Cmd *GetMADCommand(short row, short track, PatHeader *pat);
void DoVolSlide(Channel *ch, unsigned char arg);
void CheckPeriod(Channel *ch, Boolean dir);
void DoEffect(Channel *ch, short tick);
void SetUpEffect(Channel *ch);
void MADReadNote(Channel *ch, Cmd *cmd);
void NoteTickUpdate(void);
Boolean MADDirectSave(Ptr buf, unsigned char mode, short bits);

/* -------------------------------------------------------------------------
 * 16-bit Planar Mixers (src/mixer_16.c -- 6 functions)
 * ------------------------------------------------------------------------- */
void SampleInt16_8(Channel *ch, short *dst);
void SampleInt16_16(Channel *ch, short *dst);
void SampleInt16(Channel *ch, short *dst);
void Sampler16Stereo(void);
void Sampler16Multi(void);
void Sampler16Mono(void);

/* -------------------------------------------------------------------------
 * 8-bit Planar Mixers (src/mixer_8.c -- 6 functions)
 * ------------------------------------------------------------------------- */
void SampleInt8_8(Channel *ch, unsigned char *dst);
void SampleInt8_16(Channel *ch, unsigned char *dst);
void SampleInt8(Channel *ch, unsigned char *dst);
void Sampler8Mono(void);
void Sampler8Multi(void);
void Sampler8Stereo(void);

/* -------------------------------------------------------------------------
 * Sound Manager DB, ASC/VBL & MIDI Drivers (src/sound_hw.c -- 19 functions)
 * ------------------------------------------------------------------------- */
SndChannelPtr CreateSndChannel(long init);
short CloseSndChannel(void);
short OpenSndChannel(long init);
short GetSoundHeaderLen(void);
short StartDoubleBuffer(SndChannelPtr ch);
void StopDoubleBuffer(void);
void RestartDoubleBuffer(void);
pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf);
void ASCSoundEnable(void);
void ASCSoundWait(void);
void ASCSoundClear(void);
void VBLSoundProc(void);
void InitVBLTask(void);
void KillVBLTask(void);
void InstallVBLTask(VBLTask *vbl);
void CopyASCMono(void);
void CopyASCStereo(void);
void MIDINoteOff(short ch, short note, short vel);
void MIDINoteOn(Channel *chan, short ch, short note);

/* -------------------------------------------------------------------------
 * MAD/MOD File Loaders, Compression & Converters (src/loader.c -- 11 functions)
 * ------------------------------------------------------------------------- */
short MADLoadMusicRsrc(OSType resType, short resID);
short MADLoadMusicFile(Str255 fName);
PatHeader *DecompressMAD1(PatHeader *src);
PatHeader *CompressMAD1(PatHeader *src);
short MADLoadMusic(short refNum, Boolean isRsrc, Handle rsrcH);
short FindNoteFromPeriod(short period);
void LoadMODFile(Str255 fName, short vRefNum);
MODCmd *GetMODCommandPtr(short row, short track, short pat, short numChn, Ptr patBase);
void TestMODFormat(OSType sig, short *numIns, long *patSize, short *numChn);
void ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst);
Ptr ConvertMADToMOD(MADMusic *src);

#endif /* PLAYERPRO4_EARLY_H */
