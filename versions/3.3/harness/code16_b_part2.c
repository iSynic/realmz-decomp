/*
 * Realmz 3.3 CODE 16 Part B2 (Segment 16, Functions 12..22)
 *
 * Functions:
 *  12: SampleInt8Stereo16  (0xA0102914,  386 B)
 *  13: SampleInt16Stereo16 (0xA0102A96,  390 B)
 *  14: SampleStereo16      (0xA0102C1C,   50 B)
 *  15: DirectSaveStereo16  (0xA0102C4E,  102 B)
 *  16: SampleInt8Stereo8   (0xA0102CB4,  374 B)
 *  17: SampleInt16Stereo8  (0xA0102E2A,  386 B)
 *  18: SampleStereo8       (0xA0102FAC,   50 B)
 *  19: DirectSaveStereo8   (0xA0102FDE,   80 B)
 *  20: GetMADCommand       (0xA010302E,   64 B)
 *  21: CleanDriver         (0xA010306E,  182 B)
 *  22: RInitMusic          (0xA0103124, 1670 B)
 */

typedef Ptr SndChannelPtr;
pascal OSErr SndNewChannel(SndChannelPtr *chan, short synth, long init, Ptr userRoutine)
	= 0xA807;

typedef struct {
	unsigned char *maxPtr;  /* +0x00 */
	unsigned char *curPtr;  /* +0x04 */
	long pad08;             /* +0x08 */
	long loopBeg;           /* +0x0C */
	long loopSize;          /* +0x10 */
	short ins;              /* +0x14 */
	short prevIns;          /* +0x16 */
	short fineTune;         /* +0x18 */
	short note;             /* +0x1A */
	short noteOld;          /* +0x1C */
	short periodOld;        /* +0x1E */
	short period;           /* +0x20 */
	short vibPeriod;        /* +0x22 */
	short vol;              /* +0x24 */
	short cmd;              /* +0x26 */
	unsigned char arg;      /* +0x28 */
	char pad29;             /* +0x29 */
	short arp[3];           /* +0x2A */
	short arpindex;         /* +0x30 */
	short viboffset;        /* +0x32 */
	short vibdepth;         /* +0x34 */
	short slide;            /* +0x36 */
	short pitchgoal;        /* +0x38 */
	short pitchrate;        /* +0x3A */
	short pitchrateOld;     /* +0x3C */
	short volcmd;           /* +0x3E */
	short vibrato;          /* +0x40 */
	short vibOld;           /* +0x42 */
	short pad44;            /* +0x44 */
	short ID;               /* +0x46 */
	short amp;              /* +0x48 */
	long curSample;         /* +0x4A */
	char pad4e;             /* +0x4E */
	char pad4f;             /* +0x4F */
} Channel;

typedef struct {
	long size;
	char pad[0x20];
	long Cmds[1];
} PatData;

typedef struct {
	long type;
	short count;
	char pad[0x116];
} SndOutParams;

pascal OSErr SndOpenOutput(long sig, short id, long *ref, SndOutParams *params)
	= { 0x203C, 0x001C, 0x0004, 0xA800 };

extern short **NoteTable[10];
extern Channel chan[32];
extern short gMode;
extern short gMadSpeed;
extern short gTempo;
extern unsigned char gTrackVol[32];
extern short gTrackPan[32];
extern short gMasterVol1;
extern short gMasterVol2;
extern short gNumTracks;
extern short gBits;
extern char gUseSysHeap;
extern char gPlaying;
extern char gEndReached;
extern char gAutoRepeat;
extern char gLoopMusic;
extern char gUseFilter;
extern char gStereo;
extern short gCurTrackCount;
extern long gBufSize;
extern long gSampleRateDiv;
extern long gBaseOffset;
extern Ptr gVolTable;
extern Ptr gMixOutBuf;
extern Ptr gMixOutBuf2;
extern long gSndRateFixed;
extern long gBufBytes;
extern long gCurTick;
extern long gMaxTick;
extern SndChannelPtr gSndChan;
extern long gSndOutRef;
extern long *gMixBuf16;
extern short *gMixBuf8;
extern unsigned char *gClipTab;

extern void InitMixBuf(short mode);
extern short CheckSoundManager(void);
extern short CreateVolumeTable(long tracks, long bits, Boolean stereo);
extern short CreateNoteTable(long rate, long bufSize);
extern void InstallDBRoutine(void);
extern void InitCase8(void);
extern short InitDirectSound(long flags);

#include "SampleInt8Stereo16.c"
#include "SampleInt16Stereo16.c"
#include "SampleStereo16.c"
#include "DirectSaveStereo16.c"
#include "SampleInt8Stereo8.c"
#include "SampleInt16Stereo8.c"
#include "SampleStereo8.c"
#include "DirectSaveStereo8.c"
#include "GetMADCommand.c"
#include "CleanDriver.c"
#include "playerpro.c"
