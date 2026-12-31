/*
 * Realmz 3.3 CODE 16 Part E (functions 74..90, 0x57B2..0x6A0B)
 * MADLibrary / PlayerPRO Sound Manager double-buffer driver,
 * audio interpolation, sequencer tick update, and MOD <-> MAD converters.
 */

#include <Memory.h>
#include <Files.h>
#include <Sound.h>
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
	char name[22];
	unsigned short length;
	unsigned char fineTune;
	unsigned char vol;
	unsigned short loopBeg;
	unsigned short loopSize;
} MODSample;

typedef struct {
	char name[20];
	MODSample fid[31];
	unsigned char numPointers;
	unsigned char restart;
	unsigned char oPointers[128];
	OSType sig;
} MODFile;

typedef struct {
	unsigned char b[4];
} MODCmd;

/* Inline SoundDispatch traps */
pascal OSErr SndManagerStatusTrap(short theLength, Ptr theStatus) = { 0x203C, 0x0014, 0x0008, 0xA800 };
pascal OSErr SndPlayDoubleBufferTrap(SndChannelPtr chan, SndDoubleBufferHeaderPtr theParams) = { 0x203C, 0x0020, 0x0008, 0xA800 };

/* Cross-segment MacTraps glue (CODE 15) */
extern pascal OSErr stub_FSOpen(Str255 fileName, short vRefNum, short *refNum);
extern pascal OSErr stub_GetEOF(short refNum, long *logEOF);
extern pascal OSErr stub_FSClose(short refNum);
extern pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
extern pascal long stub_GetPtrSize(Ptr p);
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define FSOpen stub_FSOpen
#define GetEOF stub_GetEOF
#define FSClose stub_FSClose
#define FSRead stub_FSRead
#define GetPtrSize stub_GetPtrSize
#define NumToString stub_NumToString

/* Globals */
extern MADMusic gMadMusic;
extern MADSpec *gCurMusic;
extern Channel gChan[32];
extern short gDriverMode;
extern short gPL;
extern short gPat;
extern short gPartitionReader;
extern short gMadSpeed;
extern short gTempo;
extern short gTempoDiv;
extern short gNumTracks;
extern Boolean gReading;
extern Boolean gMusicEnd;
extern Boolean gAntiAliasing;
extern short gSpeedCounter;
extern long gBufSize;
extern short gBufSizeW;
extern Ptr gIntDataPtr;
extern Ptr gIntDataPtr2;
extern Boolean gRepeatMusic;
extern Boolean gPlayMode;
extern short gPeriodTable[88][16];
extern long gTickDiv;
extern long gBufCounter;
extern long gTickCounter;
extern SndDoubleBufferHeader gDBHeader;
extern SndChannelPtr gSndChanDB;

/* External / cross-part functions */
extern void MADClearChannels(void);
extern void MADSetPeriod(Channel *ch, Boolean flag);
extern void MADDoTickEffect(Channel *ch, short speed);
extern void MADReadNote(Channel *ch, Cmd *cmd);
extern Cmd *GetMADCommand(short row, short track, PatHeader *pat);
extern void Sampler16Stereo(void);
extern void Sampler16StereoInterp(void);
extern void Sampler8StereoInterp(void);
extern void Sampler8Stereo(void);
extern void Sampler8Mono(void);

/* Forward declarations */
short StartDoubleBuffer(SndChannelPtr ch);
pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf);
short ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst);

#include "CreateSndChannel.c"
#include "CloseSndChannel.c"
#include "OpenSndChannel.c"
#include "GetSoundHeaderLen.c"
#include "StartDoubleBuffer.c"
#include "StopDoubleBuffer.c"
#include "RestartDoubleBuffer.c"
#include "NoteTickUpdate.c"
#include "Interpolate8Mono.c"
#include "Interpolate8Stereo.c"
#include "Interpolate16Stereo.c"
#include "MyDoubleBackProc.c"
#include "TestMODFormat.c"
#include "FindNoteFromPeriod.c"
#include "LoadMODFile.c"
#include "GetMODCommandPtr.c"
#include "ConvertMODToMAD.c"
#include "ConvertMADToMOD.c"
