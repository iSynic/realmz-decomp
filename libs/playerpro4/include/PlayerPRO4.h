/*
 * PlayerPRO4.h -- Standalone 68k PlayerPRO 4 / MADLibrary Music Engine
 *
 * Reconstructed from Classic Mac 68k PlayerPRO 4 / MADLibrary (Antoine Rosset)
 * as embedded in Realmz 3.3 (CODE 16).
 *
 * Pure C89, compatible with THINK C 5/6/7, Metrowerks CodeWarrior 68k,
 * and Retro68 (GCC 68k).
 */

#ifndef PLAYERPRO4_H
#define PLAYERPRO4_H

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
#define P4_MODE_ASC_MONO          1   /* 22 kHz 8-bit mono via ASC + VBL */
#define P4_MODE_ASC_STEREO        2   /* 22 kHz 8-bit stereo via ASC + VBL */
#define P4_MODE_SM_8MONO          3   /* 22 kHz 8-bit mono via Sound Manager DB */
#define P4_MODE_SM_8STEREO        4   /* 22 kHz 8-bit stereo via Sound Manager DB */
#define P4_MODE_SM_16STEREO       5   /* 44 kHz 16-bit stereo via Sound Manager DB */
#define P4_MODE_MULTI             6   /* Multi-channel direct save */
#define P4_MODE_MIDI              7   /* Apple MIDI Manager output + VBL */
#define P4_MODE_AWAC_16STEREO     8   /* 44 kHz 16-bit stereo via Quadra AV AWAC DMA */
#define P4_MODE_SM_16STEREO_PAN   9   /* 44 kHz 16-bit panned stereo via Sound Manager DB */
#define P4_MODE_SM_8STEREO_PAN    10  /* 22 kHz 8-bit panned stereo via Sound Manager DB */

/* -------------------------------------------------------------------------
 * Error Codes & Limits
 * ------------------------------------------------------------------------- */
#define P4_NO_ERR                 0
#define P4_ERR_MEM                (-1)
#define P4_ERR_FORMAT             (-3)
#define P4_ERR_SNDMGR             (-5)
#define P4_ERR_MOD                (-888)

#define P4_MAX_TRACKS             32
#define P4_MAX_INSTRUMENTS        64
#define P4_MAX_PATTERNS           200
#define P4_MAX_ORDERS             128
#define P4_MAX_PERIODS            1923
#define P4_PERIOD_MIN             13
#define P4_PERIOD_MAX             1918

/* -------------------------------------------------------------------------
 * Data Structures (Exact 68k Binary Layout)
 * ------------------------------------------------------------------------- */

/* 4-byte pattern cell command */
typedef struct Cmd {
	unsigned char ins;      /* Instrument number (1..64, 0 = none) */
	unsigned char note;     /* Note index (1..83, 0 = none) */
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
	unsigned char fineTune; /* +0x24: Fine-tune index (0..15) */
	unsigned char vol;      /* +0x25: Default volume (0..64) */
	short amp;              /* +0x26: Compression/amplitude flag */
	short numSamples;       /* +0x28: Sample rate multiplier / sub-sample count */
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

/* 80-byte (0x50) runtime playback channel state */
typedef struct Channel {
	char *maxPtr;           /* +0x00: End of active sample or loop */
	char *curPtr;           /* +0x04: Current sample read cursor */
	char *begPtr;           /* +0x08: Start of sample data */
	long loopBeg;           /* +0x0C: Loop start offset in bytes */
	long loopSize;          /* +0x10: Loop length in bytes */
	short ins;              /* +0x14: Current instrument index (0..63) */
	short insOld;           /* +0x16: Remembered instrument number (1..64) */
	short fineTune;         /* +0x18: Fine-tune index (0..15) */
	short note;             /* +0x1A: Current note index (0..83) */
	short noteOld;          /* +0x1C: Previous note index */
	short periodFreq;       /* +0x1E: Snapped period index into gFreqTable */
	short period;           /* +0x20: Logical Amiga period */
	short vibPeriod;        /* +0x22: Base period saved for vibrato */
	short vol;              /* +0x24: Channel volume (0..64) */
	short cmd;              /* +0x26: Active effect command (0..15) */
	unsigned char arg;      /* +0x28: Active effect parameter */
	unsigned char pad29;    /* +0x29: Padding */
	short arp[3];           /* +0x2A: Arpeggio period triad */
	short arpindex;         /* +0x30: Arpeggio step index (0..2) */
	short viboffset;        /* +0x32: Vibrato sine table offset (0..63) */
	short vibdepth;         /* +0x34: Vibrato depth (0..15) */
	short slide;            /* +0x36: Portamento up/down speed */
	short pitchgoal;        /* +0x38: Tone portamento target period */
	short pitchrate;        /* +0x3A: Tone portamento step rate */
	short pitchrateOld;     /* +0x3C: Remembered tone portamento rate */
	short volcmd;           /* +0x3E: Volume slide delta per tick */
	short vibrato;          /* +0x40: Vibrato speed */
	short vibOld;           /* +0x42: Remembered vibrato parameter */
	short pad44;            /* +0x44: Padding */
	short ID;               /* +0x46: Channel index (0..31) */
	short ampBits;          /* +0x48: Sample bit depth (8 or 16) */
	char *samplePtr;        /* +0x4A: One-shot SFX override pointer */
	Boolean loopFlag;       /* +0x4E: Loop/retrigger flag */
	char pad4f;             /* +0x4F: Padding */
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
	long type;
	short count;
	char pad[0x116];
} MIDIPortParams;

/* -------------------------------------------------------------------------
 * 68k Toolbox Inline Traps (THINK C / CodeWarrior vs Universal Interfaces)
 * ------------------------------------------------------------------------- */
#if defined(THINK_C) || defined(__MWERKS__)
pascal OSErr P4_MIDISignIn(long sig, short id, short *ref, MIDIPortParams *params)
	= { 0x203C, 0x001C, 0x0004, 0xA800 };
pascal void P4_MIDISignOut(short refNum)
	= { 0x203C, 0x004C, 0x0004, 0xA800 };
pascal short P4_MIDIWritePacket(short refNum, Ptr packet)
	= { 0x203C, 0x006C, 0x0004, 0xA800 };
pascal void P4_Exp1to6(Ptr inBuf, Ptr outBuf, unsigned long cnt, Ptr inState, Ptr outState, unsigned long numChannels, unsigned long whichChannel)
	= { 0x203C, 0x0008, 0x0010, 0xA800 };
pascal void P4_ReadPartialResource(Handle theResource, long offset, Ptr buffer, long count)
	= { 0x7001, 0xA822 };
pascal OSErr P4_SndManagerStatus(short theLength, Ptr theStatus)
	= { 0x203C, 0x0014, 0x0008, 0xA800 };
pascal OSErr P4_SndPlayDoubleBuffer(SndChannelPtr chan, SndDoubleBufferHeaderPtr theParams)
	= { 0x203C, 0x0020, 0x0008, 0xA800 };
#else
#include <MIDI.h>
#define P4_MIDISignIn(sig, id, ref, params)  MIDISignIn((sig), (id), 0L, (StringPtr)(params))
#define P4_MIDISignOut(ref)                  MIDISignOut((ref))
#define P4_MIDIWritePacket(ref, pkt)         MIDIWritePacket((ref), (MIDIPacketPtr)(pkt))
#define P4_Exp1to6(a, b, c, d, e, f, g)      Exp1to6((a), (b), (c), (d), (e), (f), (g))
#define P4_ReadPartialResource(h, o, b, c)   ReadPartialResource((h), (o), (b), (c))
#define P4_SndManagerStatus(l, s)            SndManagerStatus((l), (SMStatusPtr)(s))
#define P4_SndPlayDoubleBuffer(c, p)         SndPlayDoubleBuffer((c), (p))
#endif

/* -------------------------------------------------------------------------
 * Global Engine State (defined in src/globals.c)
 * ------------------------------------------------------------------------- */
extern MADMusic gMusic;
extern MADSpec *gCurMusic;
extern Channel gChan[P4_MAX_TRACKS];
extern short gVibTab[64];
extern short gPeriodTable[88][16];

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
extern Boolean gAntiAliasing;
extern Boolean gStereo;

extern short gChanVol[P4_MAX_TRACKS];
extern short gTrackPan[P4_MAX_TRACKS];
extern short gTrackVol[P4_MAX_TRACKS];
extern short gInsVol[P4_MAX_INSTRUMENTS];
extern short gInsChan[P4_MAX_INSTRUMENTS];

extern long gBufSize;
extern short gBufSizeW;
extern long gFreqBase;
extern unsigned short **gFreqTable;
extern Ptr gVBLStubPtr;
extern Ptr gVolTable;
extern Ptr gIntDataPtr;
extern Ptr gIntDataPtr2;
extern long *gMixBuf16;
extern short *gMixBuf8;
extern unsigned char *gClipTab;

extern long gTickDiv;
extern long gBufCounter;
extern long gTickCounter;

extern MyVBLTask gVBLTask;
extern SndDoubleBufferHeader gDBHeader;
extern SndChannelPtr gSndChan;
extern SndChannelPtr gSndChanDB;
extern short gMIDIRefNum;
extern short gMIDIIns[P4_MAX_TRACKS];
extern short gMIDINote[P4_MAX_TRACKS];
extern short gMIDIVel[P4_MAX_TRACKS];

/* -------------------------------------------------------------------------
 * Driver Lifecycle & Table Setup (src/driver.c)
 * ------------------------------------------------------------------------- */
void CleanDriver(void);
short RInitMusic(short mode, short tracks, Boolean useSysHeap);
short MADStartDriver(void);
short MADStopDriver(void);
short MADDisposeDriver(void);
short MADReset(void);
short MADDisposeMusic(void);
short MADAttachDriver(MADMusic music);
void MADChangeTracks(short numTracks);
short MADPlaySoundData(Ptr soundPtr, long size, long ch, long note, long ampBits, long loopBeg, long loopSize);
void KillVolTable(void);
short InitVolTable(long numChn, long bits, Boolean stereo);
void KillFreqTable(void);
short LoadPeriodTable(void);
short InitFreqTable(long rate, long bufSize);
void InitMixBuf(short mode);
void CloseMixBuf(short mode);
long MADIdentity(long val);
short MADStubZero(void);

/* -------------------------------------------------------------------------
 * Sequencer & ProTracker/MAD Effects (src/effects.c)
 * ------------------------------------------------------------------------- */
Cmd *GetMADCommand(short row, short track, PatHeader *pat);
void DoVolSlide(Channel *ch, unsigned char arg);
void CheckPeriod(Channel *ch, Boolean dir);
void DoEffect(Channel *ch, short tick);
void SetUpEffect(Channel *ch);
void MADReadNote(Channel *ch, Cmd *cmd);
void NoteTickUpdate(void);
Boolean MADDirectSave(Ptr buf, short mode, short bits);

/* -------------------------------------------------------------------------
 * Panned Stereo Mixers & Anti-Aliasing Filters (src/mixer_pan.c)
 * ------------------------------------------------------------------------- */
void SampleInt8Stereo16(Channel *ch, long *buf);
void SampleInt16Stereo16(Channel *ch, long *buf);
void SampleStereo16(Channel *ch, long *buf);
void DirectSaveStereo16(void);
void SampleInt8Stereo8(Channel *ch, short *buf);
void SampleInt16Stereo8(Channel *ch, short *buf);
void SampleStereo8(Channel *ch, short *buf);
void DirectSaveStereo8(void);
void Interpolate8Mono(unsigned char *buf);
void Interpolate8Stereo(unsigned char *buf);
void Interpolate16Stereo(short *buf);

/* -------------------------------------------------------------------------
 * 16-bit Standard Mixers (src/mixer_16.c)
 * ------------------------------------------------------------------------- */
void SampleInt16_8(Channel *ch, short *dst);
void SampleInt16_16(Channel *ch, short *dst);
void SampleInt16(Channel *ch, short *dst);
void Sampler16Stereo(void);
void SampleInt16Multi_8(Channel *ch, short *dst, short stride);
void SampleInt16Multi_16(Channel *ch, short *dst, short stride);
void SampleInt16Multi(Channel *ch, short *dst, short stride);
void Sampler16Multi(void);
void Sampler16Mono(void);

/* -------------------------------------------------------------------------
 * 8-bit Standard Mixers (src/mixer_8.c)
 * ------------------------------------------------------------------------- */
void SampleInt8_8(Channel *ch, unsigned char *dst);
void SampleInt8_16(Channel *ch, unsigned char *dst);
void SampleInt8Multi_8(Channel *ch, unsigned char *dst, short stride);
void SampleInt8Multi_16(Channel *ch, unsigned char *dst, short stride);
void SampleInt8(Channel *ch, unsigned char *dst);
void SampleInt8Multi(Channel *ch, unsigned char *dst, short stride);
void Sampler8Mono(void);
void Sampler8Stereo(void);
void Sampler8Multi(void);

/* -------------------------------------------------------------------------
 * Sound Manager, ASC/VBL, AWAC DMA & MIDI Drivers (src/sound_hw.c)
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
void CopyASCMono(void);
void CopyASCStereo(void);
void SetSoundVector(Ptr proc, long mask, long slot);
void ClearSoundVector(long slot);
void InitVBLTask0(void);
void RemoveVBLDummy(void);
void InitVBLTask(void);
void KillVBLTask(void);
void InstallVBLTask(VBLTask *vbl);
void VBLSoundProc(void);
void AWACReset(void);
void AWACInterrupt(void);
void MIDINoteOff(short ch, short note, short vel);
void MIDINoteOn(Channel *chan, short ch, short note);

/* -------------------------------------------------------------------------
 * MAD/MOD File Loaders, Compression & Converters (src/loader.c)
 * ------------------------------------------------------------------------- */
short MADLoadMusicRsrc(OSType resType, short resID);
short MADLoadMusicPtr(Ptr memPtr);
short MADLoadMusicFile(Str255 fName);
short MADLoadMusic(short refNum, short mode, Handle rsrcH, Ptr memPtr);
PatHeader *DecompressMAD1(PatHeader *src);
PatHeader *CompressMAD1(PatHeader *src);
Ptr MACEExpand(Ptr src, long *sizePtr);
void TestMODFormat(OSType sig, short *numIns, long *patSize, short *numChn, Ptr modPtr);
short FindNoteFromPeriod(short period);
void LoadMODFile(Str255 fName, short vRefNum);
MODCmd *GetMODCommandPtr(short row, short track, short pat, short numChn, Ptr patBase);
short ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst);
Ptr ConvertMADToMOD(MADMusic *src);

#endif /* PLAYERPRO4_H */
