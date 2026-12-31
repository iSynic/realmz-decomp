/*
 * PlayerPRO5.h -- Standalone 68k PlayerPRO 5 / MADLibrary 5 (MADH) Music Engine
 *
 * Reconstructed from Classic Mac 68k PlayerPRO 5 / MADLibrary 5 (Antoine Rosset)
 * as statically embedded in Realmz 6.1.2 (CODE 1, 0x0834A..0x116E4).
 *
 * Pure C89, compatible with THINK C 5/6/7, Metrowerks CodeWarrior 68k,
 * and Retro68 (GCC 68k). Zero Realmz dependencies.
 */

#ifndef PLAYERPRO5_H
#define PLAYERPRO5_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef REALMZ_UNIFIED_BUILD
#include <Types.h>
#include <Memory.h>
#include <Resources.h>
#include <Files.h>
#include <Sound.h>
#include <Retrace.h>
#include <OSUtils.h>
#include <GestaltEqu.h>
#endif

#ifdef THINK_C
typedef VBLProcPtr           VBLUPP;
typedef SndDoubleBackProcPtr SndDoubleBackUPP;
#endif

#ifndef __cplusplus
#ifndef true
#define true 1
#endif
#ifndef false
#define false 0
#endif
#endif

/* -------------------------------------------------------------------------
 * Driver Hardware Modes (MADDriverSettings.driverMode)
 * ------------------------------------------------------------------------- */
#define P5_DRV_ASC                1   /* Direct Apple Sound Chip + VBL */
#define P5_DRV_DSP16              2   /* Quadra AV AWAC 16-bit DMA interrupt */
#define P5_DRV_MIDI               3   /* Apple MIDI Manager + VBL clock */
#define P5_DRV_SNDMGR             4   /* Sound Manager SndPlayDoubleBuffer */
#define P5_DRV_DIRECT             7   /* Offline DirectSave rendering */
#define P5_DRV_WAVE               8   /* Offline WAVE rendering */
#define P5_DRV_AIFF               9   /* Offline AIFF rendering */
#define P5_DRV_NOHW               10  /* No-hardware / software-only driver */

/* -------------------------------------------------------------------------
 * Output Mixing Modes (MADDriverSettings.outPutMode)
 * ------------------------------------------------------------------------- */
#define P5_OUT_MONO               1   /* Mono mix */
#define P5_OUT_STEREO             2   /* Hard-panned L/R stereo mix */
#define P5_OUT_DELUXE             3   /* Deluxe panned stereo + MicroDelay/Surround */
#define P5_OUT_POLY               4   /* Polyphonic multi-channel */
#define P5_OUT_MULTI              5   /* Multi-channel interleaved */

/* -------------------------------------------------------------------------
 * Error Codes & Engine Limits
 * ------------------------------------------------------------------------- */
#define P5_NO_ERR                 0
#define P5_ERR_MEM                (-1)
#define P5_ERR_FILE               (-2)
#define P5_ERR_FORMAT             (-3)
#define P5_ERR_PARAMS             (-5)
#define P5_ERR_MEM_FREE           (-6)
#define P5_ERR_SNDMGR             (-7)
#define P5_ERR_NO_PLUG            (-10)
#define P5_ERR_NO_MUSIC           (-12)
#define P5_ERR_TOO_SMALL          (-36)
#define P5_ERR_NO_LIB             (-45)

#define P5_MAX_TRACKS             32
#define P5_MAX_INSTRUMENTS        64
#define P5_MAX_SAMPLES_PER_INS    25
#define P5_MAX_PATTERNS           200
#define P5_MAX_ORDERS             256
#define P5_MAX_PLUGS              40
#define P5_MAX_ENVELOPE_PTS       12
#define P5_DEFAULT_RATE           0x56EE8BA3UL /* 22254.545 Hz (Fixed 16.16) */
#define P5_MIN_RATE               0x15BB9B5CUL /* ~5563 Hz */
#define P5_MAX_RATE               0xBB800000UL /* 48000 Hz */
#define P5_DEFAULT_C2SPD          8363L
#define P5_DEFAULT_PERIOD         0x1092L      /* 4242 */
#define P5_NOTE_NONE              0xFF
#define P5_NOTE_OFF               0xFE

/* Envelope flags (InstrData.volType / pannType) */
#define P5_ENV_ON                 0x01
#define P5_ENV_SUSTAIN            0x02
#define P5_ENV_LOOP               0x04

/* -------------------------------------------------------------------------
 * Data Structures (Exact 68k Binary Layout)
 * ------------------------------------------------------------------------- */

/* 4-byte volume/panning envelope control point */
typedef struct EnvRec {
	short pos;              /* +0x00: Tick position */
	short val;              /* +0x02: Envelope value (0..64) */
} EnvRec;

/* 6-byte MADH pattern cell command */
typedef struct Cmd {
	unsigned char ins;      /* +0x00: Instrument number (1..64, 0 = none) */
	unsigned char note;     /* +0x01: Note index (0..95, 0xFF = none, 0xFE = note-off) */
	unsigned char cmd;      /* +0x02: Effect command (0..15) */
	unsigned char arg;      /* +0x03: Effect parameter byte */
	unsigned char vol;      /* +0x04: Volume column (0x10..0x50 set vol, 0x60..0x9F slide, 0xFF none) */
	unsigned char unused;   /* +0x05: Reserved / padding */
} Cmd;

/* 48-byte (0x30) MADH / MAD1 pattern header */
typedef struct PatHeader {
	long size;              /* +0x00: Number of rows in pattern (typically 64) */
	OSType compMode;        /* +0x04: 'NONE' or 'MAD1' */
	char name[32];          /* +0x08: Pattern name */
	long patBytes;          /* +0x28: Compressed byte length when compMode == 'MAD1' */
	long unused2;           /* +0x2C: Reserved */
} PatHeader;

/* 242-byte (0xF2) MADH instrument descriptor */
typedef struct InstrData {
	char name[32];          /* +0x00: Instrument name */
	unsigned char type;     /* +0x20: Instrument type */
	unsigned char no;       /* +0x21: Instrument index */
	short numSamples;       /* +0x22: Number of sub-samples (0..25) */
	unsigned char what[96]; /* +0x24: Note-to-sample mapping table (96 notes) */
	EnvRec volEnv[12];      /* +0x84: Volume envelope points */
	EnvRec pannEnv[12];     /* +0xB4: Panning envelope points */
	unsigned char volSize;  /* +0xE4: Active volume envelope point count */
	unsigned char pannSize; /* +0xE5: Active panning envelope point count */
	unsigned char volSus;   /* +0xE6: Volume sustain point index */
	unsigned char volBeg;   /* +0xE7: Volume loop start point index */
	unsigned char volEnd;   /* +0xE8: Volume loop end point index */
	unsigned char pannSus;  /* +0xE9: Panning sustain point index */
	unsigned char pannBeg;  /* +0xEA: Panning loop start point index */
	unsigned char pannEnd;  /* +0xEB: Panning loop end point index */
	unsigned char volType;  /* +0xEC: Volume envelope flags (P5_ENV_*) */
	unsigned char pannType; /* +0xED: Panning envelope flags (P5_ENV_*) */
	unsigned short volFade; /* +0xEE: Fadeout speed after note-off (default 300) */
	unsigned char vibDepth; /* +0xF0: Auto-vibrato depth */
	unsigned char vibRate;  /* +0xF1: Auto-vibrato rate */
} InstrData;

/* 56-byte (0x38) MADH sample descriptor */
typedef struct sData {
	long size;              /* +0x00: Sample length in bytes */
	long loopBeg;           /* +0x04: Loop start offset in bytes */
	long loopSize;          /* +0x08: Loop length in bytes (< 3 = no loop) */
	unsigned char vol;      /* +0x0C: Default sample volume (0..64) */
	unsigned char pad0D;    /* +0x0D: Padding */
	unsigned short c2spd;   /* +0x0E: C-2 playback sample rate (Hz, e.g. 8363) */
	unsigned char loopType; /* +0x10: Loop mode */
	unsigned char amp;      /* +0x11: Sample bit depth (8 or 16) */
	char pad12;             /* +0x12: Padding */
	signed char relNote;    /* +0x13: Relative note transpose (-48..+48) */
	char name[32];          /* +0x14: Sample name */
	Ptr data;               /* +0x34: Pointer to raw PCM sample buffer */
} sData;

/* 16044-byte (0x3EAC) MADH song header */
typedef struct MADSpec {
	OSType MAD;             /* +0x0000: 'MADH' */
	char name[32];          /* +0x0004: Song title */
	char infos[256];        /* +0x0024: Song info / comments */
	unsigned char numPat;         /* +0x0124: Number of patterns (0..200) */
	unsigned char numChn;         /* +0x0125: Number of tracks (1..32) */
	unsigned char numPointers;    /* +0x0126: Song order list length */
	unsigned char oPointers0;     /* +0x0127: First order entry (scalar avoids THINK C even-array pad!) */
	unsigned char oPointersRest[256]; /* +0x0128..+0x0227: Remaining 255 entries + pad227 */
	short speed;                  /* +0x0228: Initial speed (ticks/row) */
	short tempo;                  /* +0x022A: Initial tempo (BPM) */
	InstrData fid[64];            /* +0x022C: 64 instrument descriptors */
} MADSpec;

/* Contiguous accessor for MADSpec.oPointers[0..255] starting at +0x0127 */
#define P5_OPOINTER(hdr, idx) ((&((hdr)->oPointers0))[(idx)])

/* 7206-byte (0x1C26) loaded MADH music container */
typedef struct MADMusic {
	MADSpec *header;                                    /* +0x0000 */
	PatHeader *partition[P5_MAX_PATTERNS];              /* +0x0004 */
	sData *sample[P5_MAX_INSTRUMENTS][P5_MAX_SAMPLES_PER_INS]; /* +0x0324 */
	Boolean musicUnderModification;                     /* +0x1C24 */
	char pad1C25;                                       /* +0x1C25 */
} MADMusic;

/* 214-byte (0xD6) external format plug-in descriptor */
typedef struct PlugInfo {
	Handle hPlug;           /* +0x00: Loaded 'CODE' resource handle */
	Str63 MenuName;         /* +0x04: Human-readable plug-in name */
	Str63 AuthorString;     /* +0x44: Plug-in author string */
	FSSpec file;            /* +0x84: File location (vRefNum, parID, name) */
	char type[5];           /* +0xCA: 4-char format ID + NUL (e.g. "MOD ") */
	char mode;              /* +0xCF: Import/export capability flag */
	short resID;            /* +0xD0: Resource ID (5000+i) */
	short padD2;            /* +0xD2: Reserved */
	short padD4;            /* +0xD4: Reserved */
} PlugInfo;

/* 60-byte (0x3C) MADLibrary global context */
typedef struct MADLibrary {
	OSType IDType;          /* +0x00: 'MADD' when active, 'XXXX' when disposed */
	Boolean sysMemory;      /* +0x04: Allocate in System Heap */
	char pad05;             /* +0x05: Padding */
	unsigned long mytab[12];/* +0x06: Octave-0 12-semitone base period table */
	PlugInfo *ThePlug;      /* +0x36: Array of up to 40 PlugInfo records */
	short TotalPlug;        /* +0x3A: Number of loaded format plug-ins */
} MADLibrary;

/* 34-byte (0x22) driver configuration settings */
typedef struct MADDriverSettings {
	short numChn;           /* +0x00: Active track count (2..32, even) */
	short outPutBits;       /* +0x02: 8 or 16 */
	unsigned long outPutRate; /* +0x04: Fixed 16.16 sample rate */
	short outPutMode;       /* +0x08: P5_OUT_MONO..P5_OUT_MULTI */
	short driverMode;       /* +0x0A: P5_DRV_ASC..P5_DRV_NOHW */
	Boolean antiAliasing;   /* +0x0C: 2-point output anti-aliasing filter */
	Boolean repeatMusic;    /* +0x0D: Loop song at end */
	Boolean sysMemory;      /* +0x0E: System heap allocations */
	Boolean Interpolation;  /* +0x0F: Linear sample interpolation */
	Boolean MicroDelay;     /* +0x10: Stereo micro-delay effect */
	char pad11;             /* +0x11: Padding */
	long MicroDelaySize;    /* +0x12: Micro-delay in ms (0..1000) */
	Boolean surround;       /* +0x16: Phase-inverted surround effect */
	Boolean Reverb;         /* +0x17: Feedback reverb effect */
	long ReverbSize;        /* +0x18: Reverb delay buffer in ms (25..1000) */
	long ReverbStrength;    /* +0x1C: Reverb wet mix % (0..70) */
	Boolean Oversampling;   /* +0x20: Anti-click de-clicking enabled */
	char pad21;             /* +0x21: Padding */
} MADDriverSettings;

/* 236-byte (0xEC) per-track runtime playback state */
typedef struct Channel {
	long ID;                /* +0x00: Track index (0..31) */
	Ptr begPtr;             /* +0x04: Start of sample data */
	Ptr maxPtr;             /* +0x08: End of active sample or loop */
	Ptr curPtr;             /* +0x0C: Current sample read cursor */
	long sizePtr;           /* +0x10: Total sample byte size */
	long amp;               /* +0x14: Sample bit depth (8 or 16) */
	long loopBeg;           /* +0x18: Loop start offset in bytes */
	long loopSize;          /* +0x1C: Loop length in bytes (0 = no loop) */
	long ins;               /* +0x20: Current instrument index (0..63) */
	long insOld;            /* +0x24: Remembered instrument number (1..64) */
	long samp;              /* +0x28: Current sub-sample index (0..24) */
	long fineTune;          /* +0x2C: Sample c2spd rate (Hz) */
	long note;              /* +0x30: Current note index (0..95, 0xFF=none) */
	long noteOld;           /* +0x34: Previous note index */
	long period;            /* +0x38: Current playback period */
	long periodOld;         /* +0x3C: Saved base period for vibrato */
	long vol;               /* +0x40: Channel volume (0..64) */
	long cmd;               /* +0x44: Active effect command (0..15) */
	unsigned char arg;      /* +0x48: Active effect parameter */
	unsigned char volcmd;   /* +0x49: Active volume-column command */
	long arp[3];            /* +0x4A: Arpeggio period triad */
	long arpindex;          /* +0x56: Arpeggio step index (0..2) */
	long viboffset;         /* +0x5A: Vibrato sine table offset (0..63) */
	long vibdepth;          /* +0x5E: Vibrato depth (0..15) */
	long vibrato;           /* +0x62: Vibrato speed (0..15) */
	long slide;             /* +0x66: Portamento up/down speed */
	long pitchgoal;         /* +0x6A: Tone portamento target period */
	long pitchrate;         /* +0x6E: Tone portamento step rate */
	long volSlide;          /* +0x72: Volume slide delta per tick */
	long oldArg[16];        /* +0x76: Per-effect remembered parameter */
	long samplePtr;         /* +0xB6: Non-zero when overridden by SFX */
	Boolean KeyOn;          /* +0xBA: Key held (false triggers fadeout) */
	char padBB;             /* +0xBB: Padding */
	short a;                /* +0xBC: Current volume envelope segment start */
	short b;                /* +0xBE: Current volume envelope segment end */
	short p;                /* +0xC0: Current volume envelope tick position */
	long volEnv;            /* +0xC2: Current interpolated envelope value (0..64) */
	long volFade;           /* +0xC6: Current fadeout multiplier (0..32767) */
	unsigned long lAC;      /* +0xCA: Fixed-point 8-bit sample phase accumulator */
	Ptr lastBegPtr;         /* +0xCE: Previous sample begPtr for de-clicking */
	long lastVal;           /* +0xD2: Last rendered sample value (16-bit scaled) */
	long declickVal;        /* +0xD6: De-click step amplitude */
	long declickCnt;        /* +0xDA: Remaining de-click ramp samples */
	long lastVol;           /* +0xDE: Previous effective volume */
	long declickVol;        /* +0xE2: Volume for active de-click ramp */
	Boolean trig;           /* +0xE6: Note-delay (EDx) pending flag */
	char padE7;             /* +0xE7: Padding */
	short trigPat;          /* +0xE8: Pattern index of delayed note */
	short trigRow;          /* +0xEA: Row index of delayed note */
} Channel;

/* VBL task wrapper carrying MADDriverRec pointer */
typedef struct MyVBLTask5 {
	VBLTask task;           /* +0x00 (14 bytes) */
	struct MADDriverRec *driver; /* +0x0E */
} MyVBLTask5;

/* Full PlayerPRO 5 runtime driver instance (0x21A8 bytes) */
typedef struct MADDriverRec {
	MADDriverSettings DriverSettings; /* +0x0000 (34 bytes) */
	MADMusic *curMusic;               /* +0x0022 */
	MADLibrary *lib;                  /* +0x0026 */
	Channel chan[P5_MAX_TRACKS];      /* +0x002A (32 * 236 = 7552 = 0x1D80) */
	Boolean musicEnd;                 /* +0x1DAA */
	char pad1DAB;                     /* +0x1DAB */
	short trackVu[P5_MAX_TRACKS];     /* +0x1DAC (64 bytes) */
	short PartitionReader;            /* +0x1DEC */
	short Pat;                        /* +0x1DEE */
	short PL;                         /* +0x1DF0 */
	long trackVol[P5_MAX_TRACKS];     /* +0x1DF2 (128 bytes) */
	long VolGlobal;                   /* +0x1E72 (0..64, scaled in mix) */
	short speed;                      /* +0x1E76 */
	short tempo;                      /* +0x1E78 */
	short insVu[P5_MAX_INSTRUMENTS];  /* +0x1E7A (128 bytes) */
	short speedFactor;                /* +0x1EFA (default 80) */
	short pitchFactor;                /* +0x1EFC (default 80) */
	Boolean Reading;                  /* +0x1EFE */
	char pad1EFF;                     /* +0x1EFF */
	short trackPan[P5_MAX_TRACKS];    /* +0x1F00 (64 bytes, 0..100) */
	short pad1F40[6];                 /* +0x1F40 */
	short speedCounter;               /* +0x1F4C */
	short mixTracks;                  /* +0x1F4E */
	short pad1F50[2];                 /* +0x1F50 */
	short insChan[P5_MAX_INSTRUMENTS];/* +0x1F54 (128 bytes) */
	Ptr vblStub;                      /* +0x1FD4 */
	Ptr volTable;                     /* +0x1FD8 */
	Ptr IntDataPtr;                   /* +0x1FDC */
	Ptr IntDataPtr2;                  /* +0x1FE0 */
	Boolean oneMoreByPass;            /* +0x1FE4 */
	Boolean patChanged;               /* +0x1FE5 */
	Boolean driverActive;             /* +0x1FE6 */
	char pad1FE7;                     /* +0x1FE7 */
	long BufSize;                     /* +0x1FE8 (frames per buffer) */
	long BufByteSize;                 /* +0x1FEC */
	long FreqBase;                    /* +0x1FF0 */
	long BufCounter;                  /* +0x1FF4 */
	long TickCounter;                 /* +0x1FF8 */
	short vibTab[64];                 /* +0x1FFC (128 bytes) */
	short pad207C;                    /* +0x207C */
	short midiRefNum;                 /* +0x207E */
	short midiIns[P5_MAX_TRACKS];     /* +0x2080 */
	short midiNote[P5_MAX_TRACKS];    /* +0x20C0 */
	short midiVel[P5_MAX_TRACKS];     /* +0x2100 */
	Boolean trackActive[P5_MAX_TRACKS]; /* +0x2140 */
	unsigned char *clipTab;           /* +0x2160 */
	long *mixBuf16;                   /* +0x2164 */
	short *mixBuf8;                   /* +0x2168 */
	long microDelaySamples;           /* +0x216C */
	long reverbSamples;               /* +0x2170 */
	Ptr reverbBuf;                    /* +0x2174 */
	SndDoubleBufferHeader dbHeader;   /* +0x2178 (24 bytes) */
	SndChannelPtr ascChan;            /* +0x2190 */
	MyVBLTask5 vblTask;               /* +0x2194 (18 bytes) */
	SndChannelPtr sndChan;            /* +0x21A6 (placed at +8000 in 68k) */
	long minPeriod;                   /* Computed high-note period clamp */
	long maxPeriod;                   /* Computed low-note period clamp */
} MADDriverRec;

/* -------------------------------------------------------------------------
 * 68k Toolbox Inline Traps (THINK C / CodeWarrior vs Universal Interfaces)
 * ------------------------------------------------------------------------- */
#if defined(THINK_C) || defined(__MWERKS__)
pascal OSErr P5_SndPlayDoubleBuffer(SndChannelPtr chan, SndDoubleBufferHeaderPtr theParams)
	= { 0x203C, 0x0020, 0x0008, 0xA800 };
pascal OSErr P5_GetSoundOutputInfo(long outputDevice, OSType selector, void *infoPtr)
	= { 0x203C, 0x0038, 0x0008, 0xA800 };
pascal void P5_ReadPartialResource(Handle theResource, long offset, Ptr buffer, long count)
	= { 0x7001, 0xA822 };
pascal OSErr P5_MIDISignIn(OSType clientID, long refCon, Handle icon, ConstStr255Param name)
	= { 0x203C, 0x0004, 0x0004, 0xA800 };
pascal short P5_MIDIWritePacket(short refNum, Ptr packet)
	= { 0x203C, 0x006C, 0x0004, 0xA800 };
pascal short P5_HOpenResFile(short vRefNum, long dirID, ConstStr255Param fileName, char permission)
	= 0xA81A;
#define HOpenResFile P5_HOpenResFile
#else
#define P5_SndPlayDoubleBuffer(c, p)         SndPlayDoubleBuffer((c), (p))
#define P5_ReadPartialResource(h, o, b, c)   ReadPartialResource((h), (o), (b), (c))
#endif

#ifdef REALMZ_UNIFIED_BUILD
pascal OSErr realmz_HSetVol(StringPtr volName, short vRefNum, long dirID);
#undef HSetVol
#define HSetVol realmz_HSetVol
#endif

/* -------------------------------------------------------------------------
 * Global State & Tables (src/globals.c)
 * ------------------------------------------------------------------------- */
extern MADLibrary *gMADLib;
extern MADLibrary *gPlugLib;
extern Ptr gAWACProc;
extern const unsigned long gMADNoteTab[12];
extern const short gMADVibTab[64];

/* -------------------------------------------------------------------------
 * File, String & Memory Utilities (src/globals.c)
 * ------------------------------------------------------------------------- */
short iFileOpenReadPermission(char *fName);
long iFileGetLength(short refNum);
OSErr iFileRead(long count, Ptr buf, short refNum);
OSErr iFileSeek(long offset, short refNum);
OSErr iFileClose(short refNum);
void MADDebugStr(long *val);
void MADDebugStr2(short *val);
void MADstrcpy(char *dst, const char *src);
short MADstrcmp(const char *s1, const char *s2);
Ptr MADNewPtr(long size, MADLibrary *lib);
Ptr MADNewPtrClear(long size, MADLibrary *lib);
void MADCopyPStr(unsigned char *dst, const unsigned char *src);

/* -------------------------------------------------------------------------
 * Library & Plug-in Manager (src/library.c)
 * ------------------------------------------------------------------------- */
OSErr MADInitLibrary(char *PlugsFolderName, Boolean sysMemory);
OSErr MADDisposeLibrary(void);
Boolean MADPlugAvailable(const char *type);
OSErr MADPlugIdentify(char *type, char *fName);
OSErr MADPlugLoad(const char *type, char *fName, MADMusic **theMusic);
OSErr MADTestMADHFile(char *fName);
OSErr MADMusicIdentifyCString(char *type, char *fName);
OSErr MADLoadMusicFileCString(MADMusic **theMusic, const char *type, char *fName);
Handle MADFindPlugResource(OSType resType, short resID, MADLibrary *lib);
OSErr MADCallPlug(short plugIdx, OSType order, char *fName, MADMusic *theMusic);
void MADScanPlugFolder(long dirID, short vRefNum, MADLibrary *lib);
void MADSearchPlugFiles(short vRefNum, long dirID, unsigned char *folderName);
void MADLoadPlugResources(short refNum, MADLibrary *lib);
void MADInitPlugs(char *folderName);
void MADClosePlugs(void);
MADLibrary *MADGetPlugFolder(void);

/* -------------------------------------------------------------------------
 * Driver Lifecycle & Control (src/driver.c)
 * ------------------------------------------------------------------------- */
void MADGetBestDriver(MADDriverSettings *DriverInitParam);
OSErr MADCalcMicroDelay(MADDriverRec *intDriver);
void MADCloseReverb(MADDriverRec *intDriver);
OSErr MADInitReverb(MADDriverRec *intDriver);
void MADKillMixBuf(MADDriverRec *intDriver);
OSErr MADInitMixBuf(MADDriverRec *intDriver);
OSErr MADCalcBufSize(MADDriverRec *intDriver);
OSErr MADCreateDriver(MADDriverSettings *DriverInitParam, MADDriverRec **returnDriver);
OSErr MADDisposeDriver(MADDriverRec *intDriver);
OSErr MADAttachDriverToMusic(MADDriverRec *intDriver, MADMusic *music);
OSErr MADPlayMusic(MADDriverRec *intDriver);
OSErr MADStopMusic(MADDriverRec *intDriver);
OSErr MADStartDriver(MADDriverRec *intDriver);
OSErr MADStopDriver(MADDriverRec *intDriver);
OSErr MADReset(MADDriverRec *intDriver);
void MADKillTables(MADDriverRec *intDriver);
OSErr MADInitTables(MADDriverRec *intDriver);
void MADChangeTracks(MADDriverRec *intDriver, short numTracks);
void MADCheckTracks(MADDriverRec *intDriver);
OSErr MADInitVibTab(MADDriverRec *intDriver);
void MADCleanCurrentMusic(MADDriverRec *intDriver);
OSErr MADClearCmd(Cmd *cmd);
void MADScanSpeedTempo(MADMusic *music, MADDriverRec *intDriver);
OSErr MADInitPanTables(MADDriverRec *intDriver);
void MADKillPanTables(MADDriverRec *intDriver);

/* -------------------------------------------------------------------------
 * MADH Loader, MAD1 RLE & Playback Status (src/loader.c)
 * ------------------------------------------------------------------------- */
OSErr MADLoadMusicFileInternal(MADMusic **theMusic, char *fName);
OSErr MADLoadMusicInternal(MADMusic **theMusic, short mode, short refNum, Handle rsrcH, Ptr memPtr);
OSErr MADDisposeMusic(MADMusic **theMusic);
OSErr MADFreeInstrument(MADMusic *theMusic, short ins);
PatHeader *DecompressMAD1(MADMusic *theMusic, PatHeader *src);
OSErr MADGetMusicStatus(MADDriverRec *intDriver, long *fullTime, long *curTime);
OSErr MADSetMusicStatus(MADDriverRec *intDriver, long minVal, long maxVal, long curVal);
Cmd *GetMADCommand(short row, short track, PatHeader *pat);

/* -------------------------------------------------------------------------
 * Sequencer, Envelopes & ProTracker/MADH Effects (src/effects.c)
 * ------------------------------------------------------------------------- */
void DoVolCmd(Channel *ch, unsigned char arg);
void DoEffect(Channel *ch, short call, MADDriverRec *intDriver);
void SetUpEffect(Channel *ch, MADDriverRec *intDriver);
void DoVolEffect(Channel *ch, short call);
long MADCalcChanVol(Channel *ch);
void MADResetChannels(MADDriverRec *intDriver);
long MADInterpolateEnv(long p, long p1, long p2, long v1, long v2);
long MADEvalEnvPoint(long p, EnvRec *e1, EnvRec *e2);
void MADProcessFadeOut(Channel *ch, MADDriverRec *intDriver);
void MADProcessVolEnv(Channel *ch, MADDriverRec *intDriver);
void MADResetEnvelope(Channel *ch);
long GetPeriod(short note, long c2spd, MADDriverRec *intDriver);
void MADReadNote(Channel *ch, Cmd *cmd, MADDriverRec *intDriver);
void MADZeroBuf32(long *buf, long pairs);
void MADReverbMix8(unsigned char *src, unsigned char *dst, long count, long strength);
void MADReverbMix16(short *src, short *dst, long count, long strength);
void MADNoteTickUpdate(MADDriverRec *intDriver);
void MADDirectSave(MADDriverRec *intDriver);

/* -------------------------------------------------------------------------
 * Hardware Backends: Sound Manager, ASC/VBL, AWAC DMA & MIDI (src/sound_hw.c)
 * ------------------------------------------------------------------------- */
void ASCSoundEnable(void);
void SetSoundVector(OSType tag, Ptr proc, long slot);
void ClearSoundVector(long slot);
void InitAWACDriver(MADDriverRec *intDriver);
void CloseAWACDriver(void);
void InitVBLTask(MADDriverRec *intDriver);
void KillVBLTask(MADDriverRec *intDriver);
void InstallVBLTask(MADDriverRec *intDriver, VBLTask *vbl);
SndChannelPtr CreateSndChannel(long init);
OSErr CloseSndChannel(MADDriverRec *intDriver);
OSErr OpenSndChannel(MADDriverRec *intDriver, long init);
OSErr StartDoubleBuffer(MADDriverRec *intDriver, SndChannelPtr chan);
OSErr StopDoubleBuffer(MADDriverRec *intDriver);
OSErr RestartDoubleBuffer(MADDriverRec *intDriver);
pascal void MyDoubleBackProc(SndChannelPtr chan, SndDoubleBufferPtr buf);
void CopyASCMono(MADDriverRec *intDriver);
void CopyASCStereo(MADDriverRec *intDriver);
void MIDINoteOff(short ch, short note, short vel, MADDriverRec *intDriver);
void MIDINoteOn(Channel *chan, short ch, short note, MADDriverRec *intDriver);
OSErr MADMIDISignInGlue(OSType sig, OSType portType, short iconID, long refCon, Ptr proc, short *refOut);
void MADMIDIDispatchGlue(short selector);
short MADMIDIWriteGlue(short refNum, Ptr packet);

/* -------------------------------------------------------------------------
 * Deluxe Panned Stereo, MicroDelay & Post-Filter Mixers (src/mixer_pan.c)
 * ------------------------------------------------------------------------- */
void SampleInt8Deluxe16(Channel *ch, long *buf, MADDriverRec *intDriver);
void SampleInt16Deluxe16(Channel *ch, long *buf, MADDriverRec *intDriver);
void SampleDeluxe16(Channel *ch, long *buf, MADDriverRec *intDriver);
void DirectSaveDeluxe16(MADDriverRec *intDriver);
void SampleInt8Deluxe8(Channel *ch, short *buf, MADDriverRec *intDriver);
void SampleInt16Deluxe8(Channel *ch, short *buf, MADDriverRec *intDriver);
void SampleDeluxe8(Channel *ch, short *buf, MADDriverRec *intDriver);
void DirectSaveDeluxe8(MADDriverRec *intDriver);
void SampleInt8Delay16(Channel *ch, long *buf, MADDriverRec *intDriver);
void SampleInt16Delay16(Channel *ch, long *buf, MADDriverRec *intDriver);
void SampleDelay16(Channel *ch, long *buf, MADDriverRec *intDriver);
void DirectSaveDelay16(MADDriverRec *intDriver);
void SampleInt8Delay8(Channel *ch, short *buf, MADDriverRec *intDriver);
void SampleInt16Delay8(Channel *ch, short *buf, MADDriverRec *intDriver);
void SampleDelay8(Channel *ch, short *buf, MADDriverRec *intDriver);
void DirectSaveDelay8(MADDriverRec *intDriver);
void Interpolate8Mono(unsigned char *buf, MADDriverRec *intDriver);
void Interpolate8Stereo(unsigned char *buf, MADDriverRec *intDriver);
void Interpolate16Stereo(short *buf, MADDriverRec *intDriver);
void ApplyAntiAliasing(MADDriverRec *intDriver);
void ApplySurround(MADDriverRec *intDriver);
void DeclickTail(Channel *ch, long *left, long *right, long count, short valL, short valR);
void DeclickRamp(long count, Channel *ch, long *left, long *right, MADDriverRec *intDriver);
void DeclickStart(Channel *ch, long *left, long *right, MADDriverRec *intDriver);
void DeclickLoop16(long count, Channel *ch, long *left, long *right, MADDriverRec *intDriver, long delta);
void DeclickLoop8(long count, Channel *ch, long *left, long *right, MADDriverRec *intDriver, long delta);

/* -------------------------------------------------------------------------
 * Standard 8-bit & 16-bit Mono/Stereo/Multi Mixers (src/mixer_std.c)
 * ------------------------------------------------------------------------- */
void SampleInt8Stereo(Channel *ch, unsigned char *dst, MADDriverRec *intDriver);
void SampleInt16Stereo8(Channel *ch, unsigned char *dst, MADDriverRec *intDriver);
void SampleInt8Multi(Channel *ch, unsigned char *dst, long stride, MADDriverRec *intDriver);
void SampleInt16Multi8(Channel *ch, unsigned char *dst, long stride, MADDriverRec *intDriver);
void Sample8Stereo(Channel *ch, unsigned char *dst, MADDriverRec *intDriver);
void Sample8Multi(Channel *ch, unsigned char *dst, long stride, MADDriverRec *intDriver);
void Sampler8Mono(MADDriverRec *intDriver);
void Sampler8Stereo(MADDriverRec *intDriver);
void Sampler8Multi(MADDriverRec *intDriver);
void SampleInt8Stereo16(Channel *ch, short *dst, MADDriverRec *intDriver);
void SampleInt16Stereo16(Channel *ch, short *dst, MADDriverRec *intDriver);
void Sample16Stereo(Channel *ch, short *dst, MADDriverRec *intDriver);
void Sampler16Stereo(MADDriverRec *intDriver);
void SampleInt8Multi16(Channel *ch, short *dst, long stride, MADDriverRec *intDriver);
void SampleInt16Multi16(Channel *ch, short *dst, long stride, MADDriverRec *intDriver);
void Sample16Multi(Channel *ch, short *dst, long stride, MADDriverRec *intDriver);
void Sampler16Multi(MADDriverRec *intDriver);
void Sampler16Mono(MADDriverRec *intDriver);

#ifdef __cplusplus
}
#endif

#endif /* PLAYERPRO5_H */
