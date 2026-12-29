/*
 * Realmz 3.3 CODE 16 Part C (functions 23..47, 0x37AA..0x49DD)
 * MADLibrary / PlayerPRO music driver core: loading, playback control,
 * MIDI, volume/frequency tables, MAD1 compression, AWAC & VBL drivers.
 */

#include <Memory.h>
#include <Resources.h>
#include <Files.h>
#include <Sound.h>
#include <Retrace.h>
#include <OSUtils.h>

typedef struct {
	unsigned char ins;
	unsigned char note;
	unsigned char cmd;
	unsigned char arg;
} Cmd;

typedef struct {
	long size;
	OSType compMode;
	char name[20];
	long patBytes;
	long unused2;
} PatHeader;

typedef struct {
	char name[32];
	long size;
	unsigned char fineTune;
	unsigned char vol;
	short amp;
	short numSamples;
	unsigned char bits;
	unsigned char pad2b;
	long loopBeg;
	long loopSize;
} InstrData;

typedef struct {
	OSType MAD;
	char name[32];
	InstrData fid[64];
	unsigned char numPat;
	unsigned char numPointers;
	unsigned char oPointers[128];
	unsigned char numChn;
	unsigned char padDA7;
} MADSpec;

typedef struct {
	MADSpec *header;
	PatHeader *partition[200];
	char *sample[64];
} MADMusic;

typedef struct {
	char *maxPtr;
	char *curPtr;
	char *begPtr;
	long loopBeg;
	long loopSize;
	short ins;
	short insOld;
	short fineTune;
	short note;
	short noteOld;
	short period;
	short periodOld;
	short pad22;
	short vol;
	short cmd;
	unsigned char arg;
	unsigned char pad29;
	char pad2a[8];
	short amp;
	char pad34[18];
	short ID;
	short ampBits;
	char *samplePtr;
	Boolean loopFlag;
	char pad4f;
} Channel;

typedef struct {
	VBLTask task;
	long savedA5;
} MyVBLTask;

/* Inline SoundDispatch / ResourceDispatch traps */
pascal void MIDISignOut(short refNum) = { 0x203C, 0x004C, 0x0004, 0xA800 };
pascal short MIDIWritePacket(short refNum, Ptr packet) = { 0x203C, 0x006C, 0x0004, 0xA800 };
pascal void Exp1to6Trap(Ptr inBuf, Ptr outBuf, unsigned long cnt, Ptr inState, Ptr outState, unsigned long numChannels, unsigned long whichChannel) = { 0x203C, 0x0008, 0x0010, 0xA800 };
pascal void ReadPartialResourceTrap(Handle theResource, long offset, Ptr buffer, long count) = { 0x7001, 0xA822 };

/* File Manager glue (cross-segment MacTraps in CODE 15) */
extern pascal OSErr stub_FSOpen(Str255 fileName, short vRefNum, short *refNum);
extern pascal OSErr stub_GetEOF(short refNum, long *logEOF);
extern pascal OSErr stub_FSClose(short refNum);
extern pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
extern pascal OSErr stub_SetFPos(short refNum, short posMode, long posOff);
#define FSOpen stub_FSOpen
#define GetEOF stub_GetEOF
#define FSClose stub_FSClose
#define FSRead stub_FSRead
#define SetFPos stub_SetFPos

/* MADDriver globals */
extern MADMusic gMadMusic;
extern MADSpec *gCurMusic;
extern Channel gChan[32];
extern short gDriverMode;
extern short gTrackVol[32];
extern short gPL;
extern short gPat;
extern short gPartitionReader;
extern short gChanVol[32];
extern short gMadSpeed;
extern short gTempo;
extern short gInsVol[64];
extern short gTempoDiv;
extern short gNumTracks;
extern short gOutBits;
extern Boolean gSysHeap;
extern Boolean gReading;
extern Boolean gMusicEnd;
extern Boolean gAntiAliasing;
extern short gSpeedCounter;
extern short gMixTracks;
extern long gBufSize;
extern short gBufSizeW;
extern long gFreqBase;
extern unsigned short **gFreqTable;
extern short gInsChan[64];
extern Ptr gVBLStubPtr;
extern Ptr gVolTable;
extern Ptr gIntDataPtr;
extern Ptr gIntDataPtr2;
extern Boolean gRepeatMusic;
extern Boolean gPlayMode;
extern Boolean gStereo;
extern short gPeriodTable[88][16];
extern long gTickDiv;
extern long gBufCounter;
extern long gTickCounter;
extern MyVBLTask gVBLTask;
extern short gMIDIRefNum;
extern SndChannelPtr gSndChan;
extern short gMIDIIns[32];
extern short gMIDINote[32];
extern short gMIDIVel[32];

/* External / cross-part functions */
extern void MADClearChannels(void);
extern void MADSetPeriod(Channel *ch, Boolean flag);
extern void MADDoEffect(Channel *ch);
extern void MADDoTickEffect(Channel *ch, short speed);
extern void MADDriverInitMode(short mode);
extern void Sampler16StereoInterp(void);
extern void Sampler8StereoInterp(void);
extern Cmd *GetMADCommand(short row, short track, PatHeader *pat);
extern void Sampler16Stereo(void);
extern void Sampler16Multi(void);
extern void Sampler16Mono(void);
extern void Sampler8Mono(void);
extern void Sampler8Stereo(void);
extern void Sampler8Multi(void);
extern void CloseSndChannel(void);
extern void StopDoubleBuffer(void);
extern void RestartDoubleBuffer(void);
extern void NoteTickUpdate(void);
extern void Interpolate16Stereo(Ptr buf);
extern void RemoveVBLDummy(void);
extern void KillVBLTask(void);
extern void CopyASCMono(void);
extern void CopyASCStereo(void);

/* Forward declarations within Part C */
short MADReset(void);
void KillVolTable(void);
void KillFreqTable(void);
void MIDINoteOff(short ch, short note, short vel);
void MIDINoteOn(Channel *chan, short ch, short note);
void ASCSoundEnable(void);
void ASCSoundWait(void);
void ASCSoundClear(void);
PatHeader *DecompressMAD1(PatHeader *pat);
short MADLoadMusic(short refNum, short mode, Handle rsrcH, Ptr memPtr);

#include "playerpro_seg16.c"
#include "MIDINoteOff.c"
#include "MIDINoteOn.c"
#include "KillVolTable.c"
#include "InitVolTable.c"
#include "MADChangeTracks.c"
#include "KillFreqTable.c"
#include "LoadPeriodTable.c"
#include "InitFreqTable.c"
#include "MADPlaySoundData.c"
#include "ASCSoundEnable.c"
#include "ASCSoundWait.c"
#include "ASCSoundClear.c"
#include "MADAttachDriver.c"
#include "DecompressMAD1.c"
#include "CompressMAD1.c"
#include "MACEExpand.c"
#include "MADIdentity.c"
#include "AWACReset.c"
#include "AWACInterrupt.c"
#include "VBLSoundProc.c"
#include "MADDirectSave.c"
